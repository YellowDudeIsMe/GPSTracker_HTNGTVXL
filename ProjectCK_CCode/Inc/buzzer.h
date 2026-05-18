/*
 * buzzer.h
 *
 *  Created on: May 15, 2026
 *      Author: vuxua
 */

#ifndef BUZZER_H_
#define BUZZER_H_

#include "stm32f103c8t6_registers.h"
#include "stm32f103c8t6_macros.h"
extern volatile unsigned char sms_printf;

extern I2C_Config myI2C;
extern IMU_DataStruct myIMUData;

extern unsigned char raw_data[14];
extern short acc_x, acc_y, acc_z;
extern short gyro_x, gyro_y, gyro_z;
extern float angle_x, angle_y, angle_z;
extern float start_ms, end_ms, dt;
extern float acc;

extern unsigned char hasCollision;

// Dinh nghia tan so cac not nhac cho quang 8 (Hz)
#define NOTE_C4  262 // Do
#define NOTE_D4  294 // Re
#define NOTE_E4  330 // Mi
#define NOTE_F4  349 // Fa
#define NOTE_G4  392 // Son
#define NOTE_A4  440 // La
#define NOTE_B4  494 // Si
#define NOTE_C5  523 // Do (cao)
#define REST     0   // Not lang (tat tieng)

// Ham delay ms
void Buzzer_Delay_ms(unsigned long ms) {
    for (unsigned long i = 0; i < ms * 25; i++) {
    	if(1 == sms_printf) return;
        asm("nop");

		IMU_ReceiveIMUData(&myIMUData, &myI2C);
		if (IMU_HasCollision(&myIMUData)) {
			hasCollision = 1;
		}
    }
}

// Ham khoi tao Timer 2 PWM tren PA1
void Buzzer_PWM_Init(void) {
    SET_BIT(RCC_APB2ENR, 2);
    SET_BIT(RCC_APB2ENR, 0);
    SET_BIT(RCC_APB1ENR, 0);

    MODIFY_FIELD(GPIO_CRL(GPIOA_BASE), 4, 7, 0x0A); // PA1: AF-PP, 2MHz

    TIM_PSC(TIM2_BASE) = 7; // Prescaler -> 1MHz (1us/tick)

    MODIFY_FIELD(TIM_CCMR1(TIM2_BASE), 12, 14, 0x06); // PWM Mode 1
    SET_BIT(TIM_CCMR1(TIM2_BASE), 11); // Preload enable
    SET_BIT(TIM_CCER(TIM2_BASE), 4);   // Channel 2 Enable
    SET_BIT(TIM_CR1(TIM2_BASE), 0);    // Timer 2 Enable
}

// Ham phat am thanh
void Play_Tone(unsigned long freq_hz, unsigned long duration_ms) {
    if (freq_hz == 0) {
        TIM_CCR2(TIM2_BASE) = 0;
    } else {
        unsigned long arr_val = 1000000 / freq_hz;
        TIM_ARR(TIM2_BASE) = arr_val - 1;
        TIM_CCR2(TIM2_BASE) = arr_val / 2;
    }
    Buzzer_Delay_ms(duration_ms);
}
void Run_Buzzer(unsigned char state)
{
    unsigned long melody[] = {
        NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4,
        NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5
    };
    // Thoi gian phat cua tung not (ms)
    // Deu nhau 500ms, rieng not Do cuoi cung ngan dai 1 giay
    unsigned long noteDurations[] = {
    		250, 250, 250, 250,
    		250, 250, 250, 500
    };

    int numNotes = sizeof(melody) / sizeof(melody[0]);
    while(state == 1)
    { for (int i = 0; i < numNotes; i++) {
        Play_Tone(melody[i], noteDurations[i]);

        // Ngat am ngan giua cac not de nghe ro tung tieng bac thang
        Play_Tone(REST, 50);
    }

    // Nghi 2 giay roi danh lai tu dau
    Play_Tone(REST, 2000);
    }
}

#endif /* BUZZER_H_ */
