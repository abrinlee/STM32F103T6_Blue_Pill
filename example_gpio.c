/*
  example_gpio.c - GPIO input/output example for STM32F103 Blue Pill

  This example demonstrates:
  - Digital output (LED and external pin)
  - Digital input with pullup
  - PWM-like dimming using software delay
  - Reading and writing multiple pins

  Connections:
  - PA0: Input with pull-up (connect button to GND)
  - PA1: Digital output (connect LED + resistor to GND)
  - PC13: Onboard LED (active-low)
*/

#include "bluepill_boardpins.h"

int main(void)
{
    /* Initialize board */
    board_init();

    /* Configure PA0 as input with pull-up (for button) */
    board_gpio_set_mode(PA0, PIN_MODE_INPUT_PULLUP);

    /* Configure PA1 as output (for external LED) */
    board_gpio_set_mode(PA1, PIN_MODE_OUTPUT_PP);

    /* Variables for LED brightness control */
    uint8_t brightness = 0;
    bool increasing = true;

    while (1) {
        /* Read button on PA0 (active-low when pressed) */
        bool button_pressed = !board_gpio_read(PA0);

        if (button_pressed) {
            /* Fast blink when button pressed */
            board_led_toggle();
            board_gpio_write(PA1, true);
            board_delay_ms(100);
        } else {
            /* Software PWM on external LED (PA1) for dimming effect */
            board_gpio_write(PA1, true);
            board_delay_us(brightness * 10);
            board_gpio_write(PA1, false);
            board_delay_us((100 - brightness) * 10);

            /* Slowly fade brightness up and down */
            static uint32_t last_update = 0;
            if (board_timeout_elapsed(last_update, 20)) {
                if (increasing) {
                    brightness++;
                    if (brightness >= 100) increasing = false;
                } else {
                    brightness--;
                    if (brightness == 0) increasing = true;
                }
                last_update = board_get_tick_ms();
            }

            /* Heartbeat on onboard LED */
            static uint32_t last_heartbeat = 0;
            if (board_timeout_elapsed(last_heartbeat, 1000)) {
                board_led_toggle();
                last_heartbeat = board_get_tick_ms();
            }
        }
    }

    return 0;
}
