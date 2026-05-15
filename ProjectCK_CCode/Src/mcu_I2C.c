/*
 * mcu_I2C1.c
 *
 *  Created on: Apr 16, 2026
 *      Author: vuxua
 */

#include "mcu_I2C.h"
#include "stm32f103c8t6_registers.h"
#include "stm32f103c8t6_macros.h"



// I2C1_CR1
#define ENABLE_I2C1 SET_BITS(I2C1_CR1, 0);
#define DISABLE_I2C1 CLR_BITS(I2C1_CR1, 0);
#define SEND_START SET_BITS(I2C1_CR1, 8);
#define SEND_STOP SET_BITS(I2C1_CR1, 9);
#define SEND_ACK SET_BITS(I2C1_CR1, 10);
#define SEND_NACK CLR_BITS(I2C1_CR1, 10);

// I2C1_SR1
#define GENERATED_START (1 == GET_BIT(I2C1_SR1, 0))
#define ADDR (GET_BIT(I2C1_SR1, 1))
// Bit ADDR kiem tra xem da gui dia chi slave thanh cong hay chua, neu roi thi set len 1

#define BYTE_DONE (1 == GET_BIT(I2C1_SR1, 2)) // bit BTF: Byte transfer finished
#define Slave_Saw_STOP (GET_BIT(I2C1_SR1, 4)) // STOPF: Stop detection (slave mode)
#define RxNE (1 == GET_BIT(I2C1_SR1, 6)) // Data register not empty (receivers)
#define TxE (1 == GET_BIT(I2C1_SR1, 7)) //  Data register empty (transmitters)
#define ACK (0 == GET_BIT(I2C1_SR1, 10)) // AF: Acknowledge failure
#define NACK (1 == GET_BIT(I2C1_SR1, 10))
// 0: No acknowledge failure, 1: Acknowledge failure
#define DATA I2C1_DR // 8 byte

// I2C1_SR2
#define BUSY (1 == GET_BIT(I2C1_SR2, 1))
#define SLAVE_MODE (0 == GET_BIT(I2C1_SR2, 0))
#define MASTER_MODE (1 == GET_BIT(I2C1_SR2, 0))
#define TRA (GET_BIT(I2C1_SR2, 2))

// I2C1_CCR
#define SET_I2C_STANDARD_MODE (CLR_BITS(I2C1_CCR, 15))
#define SET_I2C_FAST_MODE SET_BITS(I2C1_CCR, 15);
#define STANDARD_MODE (0 == GET_BIT(I2C1_CCR, 15))
#define FAST_MODE (1 == GET_BIT(I2C1_CCR, 15))
#define DUTY (1 == GET_BIT(I2C1_CCR, 14)) //  chỉ giành cho FAST MODE
#define ENABLE_DUTY_CYCLE_16_9 (SET_BITS(I2C1_CCR, 14))// chi sai voi dieu kien Fast mode,
#define ENABLE_DUTY_CYCLE_2_1 (CLR_BITS(I2C1_CCR, 14))//  neu trong Standard mode thi bit nay khong quan trong, bo qua
#define CCR_Value(DATA) (I2C1_CCR |= ((DATA)<<0)) // tinh toan gia tri CCR de gan vao thanh ghi I2C1_CCR
#define FPCLK1 8000000 // Fclk1 8MHz (default)
#define F_SM 200000 // Max frequency cua Standard mode 200kHz
#define F_FM 400000 // Max frequency cua Fast mode 400kHz
#define RISE_TIME_SCL_SMODE (float)(1/1000000) // 1000ns --> Max rise time cua SM
#define FALL_TIME_SCL_SMODE (float)(3/10000000) // 300ns --> Max fall time cua SM
#define RISE_TIME_SCL_FMODE (float)(3/10000000) // 300ns --> Max rise time cua FM
#define FALL_TIME_SCL_FMODE (float)(3/10000000) // 300ns --> Max fall time cua FM

//  Maximum rise time in Fm/Sm mode (Master mode)
// These bits should provide the maximum duration of the SCL feedback loop in master mode.
// The purpose is to keep a stable SCL frequency whatever the SCL rising edge duration.
// These bits must be programmed with the maximum SCL rise time given in the I2C bus
// specification, incremented by 1.
// For instance: in Sm mode, the  maximum allowed SCL rise time is 1000 ns.
// If, in the I2C_CR2 register, the value of FREQ[5:0] bits is equal to 0x08 and TPCLK1 = 125 ns
// therefore the TRISE[5:0] bits must be programmed with 09h.
// (1000 ns / 125 ns = 8 + 1)
#define TRISE_SM(FREQUENCY) (I2C1_TRISE = (int)(((RISE_TIME_SCL_SMODE)/(1/FREQUENCY))+1))
#define TRISE_FM(FREQUENCY) (I2C1_TRISE = (int)(((RISE_TIME_SCL_FMODE)/(1/FREQUENCY))+1))

#define ADDMODE_7bit CLR_BITS(I2C1_OAR1, 15)
#define ADDMODE_10bit SET_BITS(I2C1_OAR1, 15)
// chon dia chi neu chip la slave
#define ADDRESS_7bit(addresss)  (I2C1_OAR1 |= ((addresss) << 1))
#define ADDRESS_10bit(addresss) (I2C1_OAR1 |= ((addresss) << 0))

#define ADDMODE (GET_BIT(I2C1_OAR1, 15))
// Bit ADDMODE kiem tra xem dang o che do 7bit dia chi hay 10bit

void I2C_Bus_Recovery(void)
{
    // Enable GPIOB clock (IOPBEN is bit 3)
    RCC_APB2ENR |= (1 << 3);

    // 1. Configure PB6 (SCL) and PB7 (SDA) as General Purpose Output Open-Drain (50MHz)
    // Clear CNF and MODE bits for pins 6 and 7 (bits 24 to 31)
    GPIOB_CRL &= ~(0xFF << 24);
    // Set to 0111 (0x7) per pin: General Purpose Output Open-Drain, 50MHz
    GPIOB_CRL |= (0x77 << 24);

    // Set SDA and SCL high initially using BSRR (Set bits 6 and 7)
    GPIOB_BSRR = (1 << 6) | (1 << 7);

    // 2. Toggle SCL up to 9 times to clock out the MPU6050
    for (int i = 0; i < 9; i++) {
        // SCL High
        GPIOB_BSRR = (1 << 6);
        for (volatile int j = 0; j < 1000; j++); // Brief delay

        // If SDA goes high, the MPU6050 has released the bus
        if (GPIOB_IDR & (1 << 7)) {
            break;
        }

        // SCL Low using BSRR reset half (bit 6 + 16 = 22)
        GPIOB_BSRR = (1 << 22);
        for (volatile int j = 0; j < 1000; j++); // Brief delay
    }

    // 3. Generate a manual STOP condition
    GPIOB_BSRR = (1 << 22); // SCL Low
    for (volatile int j = 0; j < 1000; j++);
    GPIOB_BSRR = (1 << 23); // SDA Low (bit 7 + 16 = 23)
    for (volatile int j = 0; j < 1000; j++);
    GPIOB_BSRR = (1 << 6); // SCL High
    for (volatile int j = 0; j < 1000; j++);
    GPIOB_BSRR = (1 << 7); // SDA High (STOP: SDA low-to-high while SCL is high)
    for (volatile int j = 0; j < 1000; j++);

    // 4. Reconfigure PB6 and PB7 back to Alternate Function Open-Drain (50MHz)
    GPIOB_CRL &= ~(0xFF << 24);
    // Set to 1111 (0xF) per pin: Alternate Function Open-Drain, 50MHz
    GPIOB_CRL |= (0xFF << 24);

    // 5. Software Reset the I2C Peripheral
    I2C1_CR1 |= (1 << 15); // Set SWRST
    for (volatile int i = 0; i < 1000; i++);
    I2C1_CR1 &= ~(1 << 15); // Clear SWRST
}

void I2C_Init(I2C_Config *tmp)
{
	unsigned long long freq = (tmp->clock)*1000000;
	I2C_Bus_Recovery();

	SET_BIT(RCC_APB2ENR, 3);
	SET_BITS(RCC_APB1ENR, 21);
	DISABLE_I2C1;
	I2C1_CR2 |= (tmp->clock << 0); // gan gia tri tan so cua ABP1 vao CR2 (max 36MHz)
	// Chon mode hoat dong cho master
	// mode = 0 --> Standard mode
	// mode = 1 --> Fast mode
	if(I2C_FastMode == tmp->mode) {SET_I2C_FAST_MODE;}

	else {SET_I2C_STANDARD_MODE;}

	if(FAST_MODE)
	{
	if(!DUTY) 	{CCR_Value(FPCLK1/(3*F_FM));}
	else {CCR_Value(FPCLK1/(25*F_FM));}
	TRISE_FM(freq);
	}
	else
	{
		CCR_Value(FPCLK1/(2*F_SM));
		TRISE_SM(freq);
	}

if(0x0 != tmp->address) // Slave
{
	CLR_BITS(GPIOB_CRL, 24,25,26,27,28,29,30,31);
	SET_BITS(GPIOB_CRL, 24,25,26,27,28,29,30,31);
	if(0 == ADDMODE) {ADDRESS_7bit(tmp->address);}
	else {ADDRESS_10bit(tmp->address);}
}
else // Master
{
	CLR_BITS(GPIOB_CRL, 24,25,26,27,28,29,30,31);
	SET_BITS(GPIOB_CRL, 24,25,26,27,28,29,30,31);
}

ENABLE_I2C1;
}
unsigned char Master_Transmit(unsigned char address_slave, unsigned char adr_reg, unsigned char data)
{
	while(BUSY) {;}
	if(!BUSY)
	SEND_START;

	while(!GENERATED_START) ;

	//while(!TxE);

	I2C1_DR = ((address_slave<<1) | 0);

	while(0 == ADDR) ;
	(void)I2C1_SR1; // doc SR1 de clear bit ADDR
	(void)I2C1_SR2; // doc SR2 de clear bit ADDR

	I2C1_DR = adr_reg;
	while(!BYTE_DONE);
	(void)I2C1_SR1; // clear bit BTF
	while(!TxE); I2C1_DR = data;

	while(!BYTE_DONE);
	(void)I2C1_SR1; // clear bit BTF
	SEND_STOP;

	return 0;

}
// parameter của hàm này sẽ là địa chỉ của slave mà master muốn đọc được , như ở đây ta đang cấu hình là 7 bit
// trong hàm có xử lý để biến đổi thành 8bit, bit LSB thường là 0 / 1
// 0 : Write
// 1 : Read
// 0 là để thực hiện chức năng gửi tới slave
// Mục đích là trước tiên  phải gọi tới con slave nào mà master muốn đọc, slave để truyền data ngược lại.
unsigned char Master_Receive(unsigned char address_slave, unsigned char address_register, unsigned char *read_buffer, unsigned int size)
{
	unsigned char new_address = ((address_slave<<1)|0);  // ghi 0 vao LSB để gửi data tới slave.

	while(BUSY) {;} // chờ nếu bus đang truyền điện
	if(!BUSY) // kiểm tra bus nếu bus đang không communication
	SEND_START; //bắt đầu gửi data

	while(!GENERATED_START) ; // check lỗi nếu, START không gửi được thì thoát hàm

	//while(!TxE);
	I2C1_DR = new_address; // Send address to slave, để yêu cầu slave hoạt động
    while(0 == ADDR);
	new_address |= (1<<0); // ghi 1 vao LSB để đọc data từ slave
	(void)I2C1_SR1; // doc SR1 de clear bit ADDR
	(void)I2C1_SR2; // doc SR2 de clear bit ADDR

	while(!TxE); I2C1_DR = address_register;

	while(!BYTE_DONE);
	(void)I2C1_SR1; // clear bit BTF


		SEND_START; // gửi start lại lần nữa
		while(!GENERATED_START);

		I2C1_DR = new_address; // gửi lại 1 lần nữa, nhưng lần này là yêu cầu đọc data
		while(0 == ADDR); // chờ địa chỉ đã được gửi thành công.

if(1 == size)
{       SEND_NACK;(void)I2C1_SR1; (void)I2C1_SR2;SEND_STOP;
		while(!BYTE_DONE);
	    (void)I2C1_SR1; // doc SR1 de clear bit BTF
		while(!RxNE); //read_buffer = I2C1_DR;
		read_buffer[0] = I2C1_DR;
}
else
{
	SEND_ACK;(void)I2C1_SR1; (void)I2C1_SR2;
	for(unsigned int i = 0; i<size;i++)
	{
		if(i == size - 1)
		{
			SEND_NACK;
			SEND_STOP;
		}
		while(!RxNE); //read_buffer = I2C1_DR;
		read_buffer[i] = I2C1_DR;
	}
}
	return 0;
}
