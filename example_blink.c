/*
  example_blink.c - Simple LED blink example for STM32F103 Blue Pill

  This example demonstrates basic usage of the Blue Pill board library.
  The onboard LED (PC13) blinks at 1Hz.

  Hardware requirements:
  - STM32F103 Blue Pill board
  - 8MHz external crystal (HSE)

  Build requirements:
  - CMSIS headers (stm32f103xb.h, core_cm3.h)
  - bluepill_boardpins.h
  - bluepill_board.c
*/

#include "stm32f103xb.h"
#include "core_cm3.h"
#define BOARDPINS_USE_CMSIS
#include "bluepill_boardpins.h"

int main(void)
{
    /* Initialize board: clocks, GPIO, SysTick */
    board_init();

    /* Main loop: blink LED */
    while (1) {
        board_led_toggle();
        board_delay_ms(500);  /* 500ms on, 500ms off = 1Hz */
    }

    return 0;
}
