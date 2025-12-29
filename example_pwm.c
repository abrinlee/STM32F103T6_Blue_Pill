/*
  example_pwm.c - Hardware PWM example for STM32F103 Blue Pill

  This example demonstrates hardware PWM using TIM3 to control LED brightness.
  Three LEDs are connected to TIM3 channels and fade in/out at different rates.

  Hardware connections:
  - PA6 (TIM3_CH1): LED + 220Ω resistor to GND
  - PA7 (TIM3_CH2): LED + 220Ω resistor to GND
  - PB0 (TIM3_CH3): LED + 220Ω resistor to GND

  This example shows how to:
  - Configure timer for PWM output
  - Set PWM frequency and duty cycle
  - Create smooth LED fading effects
*/

#include "stm32f103xb.h"
#include "core_cm3.h"
#define BOARDPINS_USE_CMSIS
#include "bluepill_boardpins.h"

/* PWM Configuration */
#define PWM_FREQUENCY_HZ    (1000)              /* 1kHz PWM frequency */
#define PWM_PERIOD          (1000)              /* 0-1000 for 0.1% resolution */

/* Initialize TIM3 for PWM on channels 1, 2, and 3 */
void pwm_init(void)
{
    /* Enable TIM3 clock (on APB1) */
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    /* Configure GPIO pins for alternate function (TIM3 channels) */
    board_gpio_set_mode(BOARD_TIM3_CH1_PIN, PIN_MODE_AF_PP);  /* PA6 */
    board_gpio_set_mode(BOARD_TIM3_CH2_PIN, PIN_MODE_AF_PP);  /* PA7 */
    board_gpio_set_mode(BOARD_TIM3_CH3_PIN, PIN_MODE_AF_PP);  /* PB0 */

    /* Calculate prescaler for desired PWM frequency
       TIM3 is on APB1 (36MHz)
       PWM_freq = APB1_freq / ((PSC + 1) * (ARR + 1))
       For 1kHz: 36000000 / ((35 + 1) * (1000 + 1)) = 1000 Hz
    */
    TIM3->PSC = 35;                    /* Prescaler: 36MHz / 36 = 1MHz */
    TIM3->ARR = PWM_PERIOD - 1;        /* Auto-reload: 1MHz / 1000 = 1kHz */

    /* Configure channels 1, 2, 3 as PWM mode 1 (output high when CNT < CCR) */
    /* Channel 1 (PA6) */
    TIM3->CCMR1 |= (6 << TIM_CCMR1_OC1M_Pos) |  /* PWM mode 1 */
                   TIM_CCMR1_OC1PE;              /* Preload enable */

    /* Channel 2 (PA7) */
    TIM3->CCMR1 |= (6 << TIM_CCMR1_OC2M_Pos) |  /* PWM mode 1 */
                   TIM_CCMR1_OC2PE;              /* Preload enable */

    /* Channel 3 (PB0) */
    TIM3->CCMR2 |= (6 << TIM_CCMR2_OC3M_Pos) |  /* PWM mode 1 */
                   TIM_CCMR2_OC3PE;              /* Preload enable */

    /* Enable capture/compare outputs */
    TIM3->CCER |= TIM_CCER_CC1E |      /* Enable CH1 output */
                  TIM_CCER_CC2E |      /* Enable CH2 output */
                  TIM_CCER_CC3E;       /* Enable CH3 output */

    /* Enable auto-reload preload */
    TIM3->CR1 |= TIM_CR1_ARPE;

    /* Initialize all channels to 0% duty cycle */
    TIM3->CCR1 = 0;
    TIM3->CCR2 = 0;
    TIM3->CCR3 = 0;

    /* Start the timer */
    TIM3->CR1 |= TIM_CR1_CEN;
}

/* Set PWM duty cycle for a specific channel (0-1000) */
void pwm_set_duty(uint8_t channel, uint16_t duty)
{
    if (duty > PWM_PERIOD) duty = PWM_PERIOD;

    switch (channel) {
        case 1: TIM3->CCR1 = duty; break;
        case 2: TIM3->CCR2 = duty; break;
        case 3: TIM3->CCR3 = duty; break;
    }
}

int main(void)
{
    /* Initialize board */
    board_init();

    /* Initialize PWM */
    pwm_init();

    /* Variables for LED fade control */
    uint16_t brightness1 = 0;
    uint16_t brightness2 = 333;    /* Start at different phases */
    uint16_t brightness3 = 666;
    bool dir1 = true, dir2 = true, dir3 = true;

    /* Heartbeat on onboard LED */
    uint32_t last_heartbeat = 0;

    while (1) {
        /* Update LED1 (fast fade) */
        if (dir1) {
            brightness1 += 5;
            if (brightness1 >= PWM_PERIOD) dir1 = false;
        } else {
            brightness1 -= 5;
            if (brightness1 == 0) dir1 = true;
        }
        pwm_set_duty(1, brightness1);

        /* Update LED2 (medium fade) */
        if (dir2) {
            brightness2 += 3;
            if (brightness2 >= PWM_PERIOD) dir2 = false;
        } else {
            brightness2 -= 3;
            if (brightness2 == 0) dir2 = true;
        }
        pwm_set_duty(2, brightness2);

        /* Update LED3 (slow fade) */
        if (dir3) {
            brightness3 += 2;
            if (brightness3 >= PWM_PERIOD) dir3 = false;
        } else {
            brightness3 -= 2;
            if (brightness3 == 0) dir3 = true;
        }
        pwm_set_duty(3, brightness3);

        /* Heartbeat blink on onboard LED */
        if (board_timeout_elapsed(last_heartbeat, 500)) {
            board_led_toggle();
            last_heartbeat = board_get_tick_ms();
        }

        /* Small delay for smooth fading */
        board_delay_ms(10);
    }

    return 0;
}
