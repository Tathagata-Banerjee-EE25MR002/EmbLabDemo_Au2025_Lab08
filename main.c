#include <stdint.h>
#include "tm4c123gh6pm.h"

volatile int duty = 160;

void Timer0A_PWM_Init(void) {
    SYSCTL_RCGCTIMER_R |= 1;
    SYSCTL_RCGCGPIO_R  |= 0x02;
    GPIO_PORTB_AFSEL_R |= 0x40;
    GPIO_PORTB_PCTL_R  &= ~0x0F000000;
    GPIO_PORTB_PCTL_R  |=  0x07000000;
    GPIO_PORTB_DEN_R   |=  0x40;
    TIMER0_CTL_R  &= ~0x01;
    TIMER0_CFG_R   = 0x04;
    TIMER0_TAMR_R  = 0x0A;
    TIMER0_TAILR_R = 319;
    TIMER0_TAMATCHR_R = duty;
    TIMER0_CTL_R  |= 0x01;
}

void GPIOF_Init(void) {
    SYSCTL_RCGCGPIO_R |= 0x20;
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R   = 0x1F;
    GPIO_PORTF_DIR_R &= ~0x11;
    GPIO_PORTF_DEN_R |= 0x11;
    GPIO_PORTF_PUR_R |= 0x11;
}

int main(void) {
    GPIOF_Init();
    Timer0A_PWM_Init();

    while(1) {
        if((GPIO_PORTF_DATA_R & 0x10) == 0) {
            if(duty < 319) duty += 16;
            TIMER0_TAMATCHR_R = duty;
            while((GPIO_PORTF_DATA_R & 0x10) == 0);
        }
        if((GPIO_PORTF_DATA_R & 0x01) == 0) {
            if(duty > 0) duty -= 16;
            TIMER0_TAMATCHR_R = duty;
            while((GPIO_PORTF_DATA_R & 0x01) == 0);
        }
    }
}
