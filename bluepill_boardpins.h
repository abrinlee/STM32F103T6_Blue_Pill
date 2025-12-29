#ifndef BOARDPINS_H
#define BOARDPINS_H

/*
  BoardPins.h - STM32F103 "Blue Pill" (STM32F103C8/CB, LQFP-48)
  IDE-independent board pin definitions.

  Notes:
  - "Blue Pill" clones vary. Common differences:
      * LED polarity: usually PC13 is LED (active-low), but check your board.
      * BOOT1: often tied to PB2 and sometimes not jumpered.
      * Some boards label "C13" as LED.
  - This header intentionally avoids tying you to HAL/LL/Arduino.
*/

#include <stdint.h>
#include <stdbool.h>

/* ========= Pin encoding =========
   Encode a pin as: [7:4]=port (A=0, B=1, C=2, D=3, ...), [3:0]=pin (0..15)
   Example: PA5 => (0<<4)|5 = 0x05
*/
typedef uint8_t board_pin_t;

#define PORT_A   (0u)
#define PORT_B   (1u)
#define PORT_C   (2u)
#define PORT_D   (3u)
#define PORT_E   (4u)

#define PIN_ENCODE(port, pin)   ((board_pin_t)(((port) << 4) | ((pin) & 0x0Fu)))
#define PIN_PORT(p)             ((uint8_t)((p) >> 4))
#define PIN_NUM(p)              ((uint8_t)((p) & 0x0Fu))

/* Helper named constants for readability */
#define PA0  PIN_ENCODE(PORT_A, 0u)
#define PA1  PIN_ENCODE(PORT_A, 1u)
#define PA2  PIN_ENCODE(PORT_A, 2u)
#define PA3  PIN_ENCODE(PORT_A, 3u)
#define PA4  PIN_ENCODE(PORT_A, 4u)
#define PA5  PIN_ENCODE(PORT_A, 5u)
#define PA6  PIN_ENCODE(PORT_A, 6u)
#define PA7  PIN_ENCODE(PORT_A, 7u)
#define PA8  PIN_ENCODE(PORT_A, 8u)
#define PA9  PIN_ENCODE(PORT_A, 9u)
#define PA10 PIN_ENCODE(PORT_A, 10u)
#define PA11 PIN_ENCODE(PORT_A, 11u)
#define PA12 PIN_ENCODE(PORT_A, 12u)
#define PA13 PIN_ENCODE(PORT_A, 13u)
#define PA14 PIN_ENCODE(PORT_A, 14u)
#define PA15 PIN_ENCODE(PORT_A, 15u)

#define PB0  PIN_ENCODE(PORT_B, 0u)
#define PB1  PIN_ENCODE(PORT_B, 1u)
#define PB2  PIN_ENCODE(PORT_B, 2u)
#define PB3  PIN_ENCODE(PORT_B, 3u)
#define PB4  PIN_ENCODE(PORT_B, 4u)
#define PB5  PIN_ENCODE(PORT_B, 5u)
#define PB6  PIN_ENCODE(PORT_B, 6u)
#define PB7  PIN_ENCODE(PORT_B, 7u)
#define PB8  PIN_ENCODE(PORT_B, 8u)
#define PB9  PIN_ENCODE(PORT_B, 9u)
#define PB10 PIN_ENCODE(PORT_B, 10u)
#define PB11 PIN_ENCODE(PORT_B, 11u)
#define PB12 PIN_ENCODE(PORT_B, 12u)
#define PB13 PIN_ENCODE(PORT_B, 13u)
#define PB14 PIN_ENCODE(PORT_B, 14u)
#define PB15 PIN_ENCODE(PORT_B, 15u)

#define PC0  PIN_ENCODE(PORT_C, 0u)
#define PC1  PIN_ENCODE(PORT_C, 1u)
#define PC2  PIN_ENCODE(PORT_C, 2u)
#define PC3  PIN_ENCODE(PORT_C, 3u)
#define PC4  PIN_ENCODE(PORT_C, 4u)
#define PC5  PIN_ENCODE(PORT_C, 5u)
#define PC6  PIN_ENCODE(PORT_C, 6u)
#define PC7  PIN_ENCODE(PORT_C, 7u)
#define PC8  PIN_ENCODE(PORT_C, 8u)
#define PC9  PIN_ENCODE(PORT_C, 9u)
#define PC10 PIN_ENCODE(PORT_C, 10u)
#define PC11 PIN_ENCODE(PORT_C, 11u)
#define PC12 PIN_ENCODE(PORT_C, 12u)
#define PC13 PIN_ENCODE(PORT_C, 13u)
#define PC14 PIN_ENCODE(PORT_C, 14u)
#define PC15 PIN_ENCODE(PORT_C, 15u)

#define PD0  PIN_ENCODE(PORT_D, 0u)
#define PD1  PIN_ENCODE(PORT_D, 1u)
#define PD2  PIN_ENCODE(PORT_D, 2u)

/* ========= Board resources (Blue Pill defaults) ========= */

/* Power rails (names only; not actual pins) */
#define BOARD_VDD_MV            (3300u)

/* User LED: typically PC13, active-low on most Blue Pill boards */
#define BOARD_LED_PIN           (PC13)
#define BOARD_LED_ACTIVE_LOW    (1u)

/* User Button:
   Many Blue Pill boards do NOT have a user button.
   Some variants have a button on PA0 (WKUP) or PB2. Set to PIN_NONE if absent.
*/
#define PIN_NONE                ((board_pin_t)0xFFu)
#define BOARD_BTN_PIN           (PIN_NONE)
#define BOARD_BTN_ACTIVE_LOW    (0u)

/* BOOT pins
   Note: BOOT0 is typically a jumper header, not a GPIO pin.
   BOOT1 is tied to PB2 on most Blue Pills.
*/
#define BOARD_BOOT1_PIN         (PB2)

/* SWD (program/debug) */
#define BOARD_SWDIO_PIN         (PA13)
#define BOARD_SWCLK_PIN         (PA14)

/* USB FS (device) */
#define BOARD_USB_DM_PIN        (PA11)
#define BOARD_USB_DP_PIN        (PA12)

/* USART1 (common for serial console) */
#define BOARD_USART1_TX_PIN     (PA9)
#define BOARD_USART1_RX_PIN     (PA10)

/* USART2 (alternate) */
#define BOARD_USART2_TX_PIN     (PA2)
#define BOARD_USART2_RX_PIN     (PA3)

/* USART3 (if using remap) */
#define BOARD_USART3_TX_PIN     (PB10)
#define BOARD_USART3_RX_PIN     (PB11)

/* I2C1 (default pins) */
#define BOARD_I2C1_SCL_PIN      (PB6)
#define BOARD_I2C1_SDA_PIN      (PB7)

/* I2C2 (alternate) */
#define BOARD_I2C2_SCL_PIN      (PB10)
#define BOARD_I2C2_SDA_PIN      (PB11)

/* SPI1 (default pins) */
#define BOARD_SPI1_SCK_PIN      (PA5)
#define BOARD_SPI1_MISO_PIN     (PA6)
#define BOARD_SPI1_MOSI_PIN     (PA7)
#define BOARD_SPI1_NSS_PIN      (PA4)   /* if used as hardware NSS */

/* SPI2 (alternate) */
#define BOARD_SPI2_SCK_PIN      (PB13)
#define BOARD_SPI2_MISO_PIN     (PB14)
#define BOARD_SPI2_MOSI_PIN     (PB15)
#define BOARD_SPI2_NSS_PIN      (PB12)

/* ADC inputs commonly available on headers */
#define BOARD_ADC_IN0           (PA0)   /* ADC1_IN0 / ADC2_IN0 */
#define BOARD_ADC_IN1           (PA1)   /* ADC1_IN1 / ADC2_IN1 */
#define BOARD_ADC_IN2           (PA2)   /* ADC1_IN2 / ADC2_IN2 */
#define BOARD_ADC_IN3           (PA3)   /* ADC1_IN3 / ADC2_IN3 */
#define BOARD_ADC_IN4           (PA4)   /* ADC1_IN4 / ADC2_IN4 */
#define BOARD_ADC_IN5           (PA5)   /* ADC1_IN5 / ADC2_IN5 */
#define BOARD_ADC_IN6           (PA6)   /* ADC1_IN6 / ADC2_IN6 */
#define BOARD_ADC_IN7           (PA7)   /* ADC1_IN7 / ADC2_IN7 */
#define BOARD_ADC_IN8           (PB0)   /* ADC1_IN8 / ADC2_IN8 */
#define BOARD_ADC_IN9           (PB1)   /* ADC1_IN9 / ADC2_IN9 */
#define BOARD_ADC_IN10          (PC0)   /* ADC1_IN10 / ADC2_IN10 */
#define BOARD_ADC_IN11          (PC1)   /* ADC1_IN11 / ADC2_IN11 */
#define BOARD_ADC_IN12          (PC2)   /* ADC1_IN12 / ADC2_IN12 */
#define BOARD_ADC_IN13          (PC3)   /* ADC1_IN13 / ADC2_IN13 */
#define BOARD_ADC_IN14          (PC4)   /* ADC1_IN14 / ADC2_IN14 */
#define BOARD_ADC_IN15          (PC5)   /* ADC1_IN15 / ADC2_IN15 */

/* ========= Timer PWM and Input Capture Pins ========= */

/* TIM1 (Advanced timer) */
#define BOARD_TIM1_CH1_PIN      (PA8)   /* TIM1_CH1 */
#define BOARD_TIM1_CH2_PIN      (PA9)   /* TIM1_CH2 */
#define BOARD_TIM1_CH3_PIN      (PA10)  /* TIM1_CH3 */
#define BOARD_TIM1_CH4_PIN      (PA11)  /* TIM1_CH4 */
#define BOARD_TIM1_CH1N_PIN     (PB13)  /* TIM1_CH1N (complementary) */
#define BOARD_TIM1_CH2N_PIN     (PB14)  /* TIM1_CH2N (complementary) */
#define BOARD_TIM1_CH3N_PIN     (PB15)  /* TIM1_CH3N (complementary) */
#define BOARD_TIM1_BKIN_PIN     (PB12)  /* TIM1_BKIN (break input) */
#define BOARD_TIM1_ETR_PIN      (PA12)  /* TIM1_ETR (external trigger) */

/* TIM2 (General purpose timer) */
#define BOARD_TIM2_CH1_PIN      (PA0)   /* TIM2_CH1_ETR */
#define BOARD_TIM2_CH2_PIN      (PA1)   /* TIM2_CH2 */
#define BOARD_TIM2_CH3_PIN      (PA2)   /* TIM2_CH3 */
#define BOARD_TIM2_CH4_PIN      (PA3)   /* TIM2_CH4 */

/* TIM3 (General purpose timer) */
#define BOARD_TIM3_CH1_PIN      (PA6)   /* TIM3_CH1 */
#define BOARD_TIM3_CH2_PIN      (PA7)   /* TIM3_CH2 */
#define BOARD_TIM3_CH3_PIN      (PB0)   /* TIM3_CH3 */
#define BOARD_TIM3_CH4_PIN      (PB1)   /* TIM3_CH4 */

/* TIM4 (General purpose timer) */
#define BOARD_TIM4_CH1_PIN      (PB6)   /* TIM4_CH1 */
#define BOARD_TIM4_CH2_PIN      (PB7)   /* TIM4_CH2 */
#define BOARD_TIM4_CH3_PIN      (PB8)   /* TIM4_CH3 */
#define BOARD_TIM4_CH4_PIN      (PB9)   /* TIM4_CH4 */

/* ========= CAN Bus ========= */
// Not available on the Blue pill
//#define BOARD_CAN_RX_PIN        (PA11)  /* CAN_RX */
//#define BOARD_CAN_TX_PIN        (PA12)  /* CAN_TX */

/* ========= External Interrupts (EXTI) ========= */
/* All GPIO pins can be configured as EXTI sources.
   PA0, PB0, PC0... share EXTI0
   PA1, PB1, PC1... share EXTI1, etc.
   Common usage: */
#define BOARD_WKUP_PIN          (PA0)   /* WKUP / EXTI0 - Wakeup from standby */

/* ========= RTC / Backup Domain ========= */
#define BOARD_OSC32_IN_PIN      (PC14)  /* OSC32_IN - 32.768kHz crystal for RTC */
#define BOARD_OSC32_OUT_PIN     (PC15)  /* OSC32_OUT */
#define BOARD_TAMPER_PIN        (PC13)  /* TAMPER-RTC - Tamper detection (shares with LED!) */

/* ========= GPIO pin modes ========= */
typedef enum {
    PIN_MODE_INPUT_ANALOG = 0,
    PIN_MODE_INPUT_FLOATING,
    PIN_MODE_INPUT_PULLUP,
    PIN_MODE_INPUT_PULLDOWN,
    PIN_MODE_OUTPUT_PP,         /* Push-pull */
    PIN_MODE_OUTPUT_OD,         /* Open-drain */
    PIN_MODE_OUTPUT_PP_50MHZ,   /* Push-pull 50MHz */
    PIN_MODE_OUTPUT_OD_50MHZ,   /* Open-drain 50MHz */
    PIN_MODE_AF_PP,             /* Alternate function push-pull */
    PIN_MODE_AF_OD              /* Alternate function open-drain */
} board_pin_mode_t;

/* ========= Board API functions =========
   Implement these in bluepill_board.c or your platform code.
*/
#ifdef __cplusplus
extern "C" {
#endif

/* Initialize board (clocks, GPIO, etc.) - call this first */
void board_init(void);

/* GPIO control */
void board_gpio_set_mode(board_pin_t pin, board_pin_mode_t mode);
void board_gpio_write(board_pin_t pin, bool level);
bool board_gpio_read(board_pin_t pin);

/* Delay functions (milliseconds and microseconds) */
void board_delay_ms(uint32_t ms);
void board_delay_us(uint32_t us);

/* Timing helper functions */
uint32_t board_get_tick_ms(void);
bool board_timeout_elapsed(uint32_t start_tick, uint32_t timeout_ms);

/* System clock frequency (set by board_init) */
extern uint32_t SystemCoreClock;

/* Convenience: LED control (handles active-low boards) */
static inline void board_led_set(bool on)
{
    if (BOARD_LED_PIN == PIN_NONE) return;

    bool level = on;
#if (BOARD_LED_ACTIVE_LOW == 1u)
    level = !level;
#endif
    board_gpio_write(BOARD_LED_PIN, level);
}

static inline void board_led_on(void)  { board_led_set(true);  }
static inline void board_led_off(void) { board_led_set(false); }

static inline void board_led_toggle(void)
{
    if (BOARD_LED_PIN == PIN_NONE) return;
    bool current = board_gpio_read(BOARD_LED_PIN);
    board_gpio_write(BOARD_LED_PIN, !current);
}

/* Button control (if present) */
static inline bool board_btn_pressed(void)
{
    if (BOARD_BTN_PIN == PIN_NONE) return false;

    bool level = board_gpio_read(BOARD_BTN_PIN);
#if (BOARD_BTN_ACTIVE_LOW == 1u)
    level = !level;
#endif
    return level;
}

#ifdef __cplusplus
}
#endif

/* ========= Optional: register-level helpers (only if you include CMSIS) =========
   If your build already includes stm32f103xb.h (CMSIS), define BOARDPINS_USE_CMSIS
   and you get a default implementation mapping encoded pins to GPIO ports.

   This section does NOT include any headers automatically to remain IDE-independent.
*/
#ifdef BOARDPINS_USE_CMSIS
/* You must include these before BoardPins.h in one compilation unit:
     #include "stm32f103xb.h"
     #include "core_cm3.h"
   and ensure RCC/GPIO clocks are enabled prior to using.
*/
static inline GPIO_TypeDef* board_gpio_port_ptr(board_pin_t pin)
{
    switch (PIN_PORT(pin))
    {
        case PORT_A: return GPIOA;
        case PORT_B: return GPIOB;
        case PORT_C: return GPIOC;
        case PORT_D: return GPIOD;
        case PORT_E: return GPIOE;
        default:     return (GPIO_TypeDef*)0;
    }
}

static inline uint16_t board_gpio_pin_mask(board_pin_t pin)
{
    return (uint16_t)(1u << PIN_NUM(pin));
}
#endif /* BOARDPINS_USE_CMSIS */

#endif /* BOARDPINS_H */
