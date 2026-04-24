/*
 * mcu_I2C1.c
 *
 *  Created on: Apr 16, 2026
 *      Author: vuxua
 */

#include "mcu_I2C.h"
#include "stm32f103c8t6_registers.h"
#include "stm32f103c8t6_macros.h"



// I2C_CR1(I2C1_BASE)
#define ENABLE_I2C1 SET_BITS(I2C_CR1(I2C1_BASE), 0);
#define DISABLE_I2C1 CLR_BITS(I2C_CR1(I2C1_BASE), 0);
#define SEND_START SET_BITS(I2C_CR1(I2C1_BASE), 8);
#define SEND_STOP SET_BITS(I2C_CR1(I2C1_BASE), 9);
#define SEND_ACK SET_BITS(I2C_CR1(I2C1_BASE), 10);
#define SEND_NACK CLR_BITS(I2C_CR1(I2C1_BASE), 10);

// I2C_SR1(I2C1_BASE)
#define GENERATED_START (1 == GET_BIT(I2C_SR1(I2C1_BASE), 0))
#define ADDR (GET_BIT(I2C_SR1(I2C1_BASE), 1))
// Bit ADDR kiem tra xem da gui dia chi slave thanh cong hay chua, neu roi thi set len 1

#define BYTE_DONE (1 == GET_BIT(I2C_SR1(I2C1_BASE), 2)) // bit BTF: Byte transfer finished
#define Slave_Saw_STOP (GET_BIT(I2C_SR1(I2C1_BASE), 4)) // STOPF: Stop detection (slave mode)
#define RxNE (1 == GET_BIT(I2C_SR1(I2C1_BASE), 6)) // Data register not empty (receivers)
#define TxE (1 == GET_BIT(I2C_SR1(I2C1_BASE), 7)) //  Data register empty (transmitters)
#define ACK (0 == GET_BIT(I2C_SR1(I2C1_BASE), 10)) // AF: Acknowledge failure
#define NACK (1 == GET_BIT(I2C_SR1(I2C1_BASE), 10))
// 0: No acknowledge failure, 1: Acknowledge failure
#define DATA I2C_DR(I2C1_BASE) // 8 byte

// I2C_SR2(I2C1_BASE)
#define BUSY (1 == GET_BIT(I2C_SR2(I2C1_BASE), 1))
#define SLAVE_MODE (0 == GET_BIT(I2C_SR2(I2C1_BASE), 0))
#define MASTER_MODE (1 == GET_BIT(I2C_SR2(I2C1_BASE), 0))
#define TRA (GET_BIT(I2C_SR2(I2C1_BASE), 2))

// I2C_CCR(I2C1_BASE)
#define SET_I2C_STANDARD_MODE (CLR_BITS(I2C_CCR(I2C1_BASE), 15))
#define SET_I2C_FAST_MODE SET_BITS(I2C_CCR(I2C1_BASE), 15);
#define STANDARD_MODE (0 == GET_BIT(I2C_CCR(I2C1_BASE), 15))
#define FAST_MODE (1 == GET_BIT(I2C_CCR(I2C1_BASE), 15))
#define DUTY (1 == GET_BIT(I2C_CCR(I2C1_BASE), 14)) //  chỉ giành cho FAST MODE
#define ENABLE_DUTY_CYCLE_16_9 (SET_BITS(I2C_CCR(I2C1_BASE), 14))// chi sai voi dieu kien Fast mode,
#define ENABLE_DUTY_CYCLE_2_1 (CLR_BITS(I2C_CCR(I2C1_BASE), 14))//  neu trong Standard mode thi bit nay khong quan trong, bo qua
#define CCR_Value(DATA) (I2C_CCR(I2C1_BASE) |= ((DATA)<<0)) // tinh toan gia tri CCR de gan vao thanh ghi I2C_CCR(I2C1_BASE)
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
#define TRISE_SM(FREQUENCY) (I2C_TRISE(I2C1_BASE) = (int)(((RISE_TIME_SCL_SMODE)/(1/FREQUENCY))+1))
#define TRISE_FM(FREQUENCY) (I2C_TRISE(I2C1_BASE) = (int)(((RISE_TIME_SCL_FMODE)/(1/FREQUENCY))+1))

#define ADDMODE_7bit CLR_BITS(I2C_OAR1(I2C1_BASE), 15)
#define ADDMODE_10bit SET_BITS(I2C_OAR1(I2C1_BASE), 15)
// chon dia chi neu chip la slave
#define ADDRESS_7bit(addresss)  (I2C_OAR1(I2C1_BASE) |= ((addresss) << 1))
#define ADDRESS_10bit(addresss) (I2C_OAR1(I2C1_BASE) |= ((addresss) << 0))

#define ADDMODE (GET_BIT(I2C_OAR1(I2C1_BASE), 15))
// Bit ADDMODE kiem tra xem dang o che do 7bit dia chi hay 10bit



typedef struct
{
	I2C_Mode mode;
	// mode = 0 --> Standard mode
	// mode = 1 --> Fast mode
	unsigned int clock; // gia tri tan so cua ABP1 (max 36MHz)
	unsigned char address;
	// đặt địa chỉ nếu là slave, nếu là master thì address = 0
	unsigned char duty;
	// chi sai voi dieu kien Fast mode, neu i trong Standard mode thi bit nay khong quan trong, bo qua
	// duty = 0 , Tlow = 2*Thigh
	// duty = 1 , Tlow chiem 16 phan, Thigh chiem 9 phan
}I2C_Config1;

void I2C1_Init(I2C_Config *tmp)
{
	unsigned long long freq = (tmp->clock)*1000000;
	SET_BITS(RCC_APB1ENR, 3,21);
	DISABLE_I2C1;
	I2C_CR2(I2C1_BASE) |= (tmp->clock << 0); // gan gia tri tan so cua ABP1 vao CR2 (max 36MHz)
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
	CLR_BITS(GPIO_CRL(GPIOB_BASE), 26,27,28,29,30,31);
	SET_BITS(GPIO_CRL(GPIOB_BASE), 26,27,28,29,30,31);
	if(0 == ADDMODE) {ADDRESS_7bit(tmp->address);}
	else {ADDRESS_10bit(tmp->address);}
}
else // Master
{
	CLR_BITS(GPIO_CRL(GPIOB_BASE), 26,27,28,29,30,31);
	SET_BITS(GPIO_CRL(GPIOB_BASE), 26,27,28,29,30,31);
}

ENABLE_I2C1;
}
unsigned char Master_Transmit(unsigned char data, unsigned char address_slave)
{
	while(BUSY) {;}
	if(!BUSY)
	SEND_START;

	while(!GENERATED_START) ;

	while(!TxE) I2C_DR(I2C1_BASE) |= ((address_slave<<1) | 0);

	while(!ADDR) ;
	(void)I2C_SR1(I2C1_BASE); // doc SR1 de clear bit ADDR
	(void)I2C_SR2(I2C1_BASE); // doc SR2 de clear bit ADDR

	while(!TxE) I2C_DR(I2C1_BASE) = data;

	while(!BYTE_DONE);

	SEND_STOP;

	return 0;

}
// parameter của hàm này sẽ là địa chỉ của slave mà master muốn đọc được , như ở đây ta đang cấu hình là 7 bit
// trong hàm có xử lý để biến đổi thành 8bit, bit LSB thường là 0 / 1
// 0 : Write
// 1 : Read
// 0 là để thực hiện chức năng gửi tới slave
// Mục đích là trước tiên  phải gọi tới con slave nào mà master muốn đọc, slave để truyền data ngược lại.
unsigned char Master_Receive(unsigned char address_register, unsigned char address_slave)
{
	unsigned char new_address = ((address_slave<<1)|0);  // ghi 0 vao LSB để gửi data tới slave.
	unsigned int read_buffer;
	while(BUSY) {;} // chờ nếu bus đang truyền điện
	if(!BUSY) // kiểm tra bus nếu bus đang không communication
	SEND_START; //bắt đầu gửi data

	while(!GENERATED_START) ; // check lỗi nếu, START không gửi được thì thoát hàm

	while(!TxE);
	I2C_DR(I2C1_BASE) = new_address; // Send address to slave, để yêu cầu slave hoạt động
    while(0 == ADDR);
	new_address |= (1<<0); // ghi 1 vao LSB để đọc data từ slave
	(void)I2C_SR1(I2C1_BASE); // doc SR1 de clear bit ADDR
	(void)I2C_SR2(I2C1_BASE); // doc SR2 de clear bit ADDR

	while(!TxE) I2C_DR(I2C1_BASE) = address_register;

	while(!BYTE_DONE);
	(void)I2C_SR1(I2C1_BASE); // clear bit BTF

	if(!TxE){
		SEND_START; // gửi start lại lần nữa
		while(!GENERATED_START);
		SEND_NACK;
		I2C_DR(I2C1_BASE) = new_address; // gửi lại 1 lần nữa, nhưng lần này là yêu cầu đọc data
		while(0 == ADDR); // chờ địa chỉ đã được gửi thành công.
		(void)I2C_SR1(I2C1_BASE); (void)I2C_SR2(I2C1_BASE); SEND_STOP;
	}

		while(!BYTE_DONE);
	    (void)I2C_SR1(I2C1_BASE); // doc SR1 de clear bit BTF
		while(!RxNE); //read_buffer = I2C_DR(I2C1_BASE);


	return (unsigned char)I2C_DR(I2C1_BASE);
}
