#include "stm32f103c8t6_registers.h"
#include "stm32f103c8t6_macros.h"
#include "buzzer.h"


int main(void) {

	Buzzer_PWM_Init();
Run_Buzzer(1);

    while (1) {

    }
}
