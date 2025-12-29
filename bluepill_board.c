/*
  bluepill_board.c - STM32F103 "Blue Pill" Board Support Implementation

  This file provides the implementation for the board API defined in bluepill_boardpins.h
  Uses CMSIS (STM32F103xb.h) for direct register access - no HAL dependency.

  Features:
  - System clock configuration (72MHz from 8MHz HSE crystal)
  - GPIO control with flexible pin modes
  - Millisecond and microsecond delays using SysTick

  Usage:
    1. Include this file in your build
    2. Call board_init() at startup
    3. Use the board API functions from bluepill_boardpins.h
*/

#include "stm32f103xb.h"
#include "core_cm3.h"
#define BOARDPINS_USE_CMSIS
#include "bluepill_boardpins.h"

/* System clock variable (required by CMSIS) */
uint32_t SystemCoreClock = 72000000UL;

/* Private: SysTick counter for millisecond delays */
static volatile uint32_t s_tick_ms = 0;

/*===========================================================================*/
/* System Clock Configuration                                                */
/*===========================================================================*/

/*
  Configures system clock to 72MHz using external 8MHz crystal (HSE).
  PLL configuration: HSE (8MHz) * 9 = 72MHz

  Clock tree:
  - SYSCLK: 72MHz
  - AHB: 72MHz
  - APB1: 36MHz (max is 36MHz)
  - APB2: 72MHz
*/
static void board_system_clock_config(void)
{
    /* Enable HSE (external 8MHz crystal) */
    RCC->CR |= RCC_CR_HSEON;

    /* Wait for HSE to be ready */
    while (!(RCC->CR & RCC_CR_HSERDY));

    /* Configure Flash latency: 2 wait states for 72MHz */
    FLASH->ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_2;

    /* Configure PLL: HSE * 9 = 72MHz */
    RCC->CFGR = RCC_CFGR_PLLSRC |           /* PLL source = HSE */
                RCC_CFGR_PLLMULL9 |         /* PLL multiplier = 9 */
                RCC_CFGR_PPRE1_DIV2 |       /* APB1 = HCLK/2 = 36MHz */
                RCC_CFGR_PPRE2_DIV1 |       /* APB2 = HCLK = 72MHz */
                RCC_CFGR_HPRE_DIV1;         /* AHB = SYSCLK = 72MHz */

    /* Enable PLL */
    RCC->CR |= RCC_CR_PLLON;

    /* Wait for PLL to be ready */
    while (!(RCC->CR & RCC_CR_PLLRDY));

    /* Select PLL as system clock source */
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_PLL;

    /* Wait until PLL is used as system clock */
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);

    /* Update SystemCoreClock variable */
    SystemCoreClock = 72000000UL;
}

/*===========================================================================*/
/* SysTick Interrupt Handler                                                 */
/*===========================================================================*/

void SysTick_Handler(void)
{
    s_tick_ms++;
}

/*===========================================================================*/
/* Board Initialization                                                       */
/*===========================================================================*/

void board_init(void)
{
    /* Configure system clock to 72MHz */
    board_system_clock_config();

    /* Enable GPIO port clocks */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN |    /* Port A */
                    RCC_APB2ENR_IOPBEN |    /* Port B */
                    RCC_APB2ENR_IOPCEN |    /* Port C */
                    RCC_APB2ENR_IOPDEN |    /* Port D */
                    RCC_APB2ENR_AFIOEN;     /* Alternate functions */

    /* Configure SysTick for 1ms interrupts */
    SysTick_Config(SystemCoreClock / 1000);

    /* Initialize LED pin as output (PC13, active-low) */
    if (BOARD_LED_PIN != PIN_NONE) {
        board_gpio_set_mode(BOARD_LED_PIN, PIN_MODE_OUTPUT_PP);
        board_led_off();  /* Start with LED off */
    }

    /* Disable JTAG to free up PB3, PB4, PA15 for GPIO use
       (SWD remains enabled for debugging) */
    AFIO->MAPR = (AFIO->MAPR & ~AFIO_MAPR_SWJ_CFG_Msk) | AFIO_MAPR_SWJ_CFG_JTAGDISABLE;
}

/*===========================================================================*/
/* GPIO Control Functions                                                    */
/*===========================================================================*/

void board_gpio_set_mode(board_pin_t pin, board_pin_mode_t mode)
{
    if (pin == PIN_NONE) return;

    GPIO_TypeDef* port = board_gpio_port_ptr(pin);
    uint8_t pin_num = PIN_NUM(pin);

    if (!port) return;

    /* STM32F103 uses CRL (pins 0-7) and CRH (pins 8-15) */
    __IO uint32_t* cr_reg = (pin_num < 8) ? &port->CRL : &port->CRH;
    uint8_t cr_pos = (pin_num < 8) ? pin_num : (pin_num - 8);
    uint32_t cr_shift = cr_pos * 4;

    /* Clear the 4 configuration bits for this pin */
    *cr_reg &= ~(0xFUL << cr_shift);

    uint32_t cr_value = 0;

    switch (mode) {
        case PIN_MODE_INPUT_ANALOG:
            cr_value = 0x0;  /* CNF=00 (analog), MODE=00 (input) */
            break;

        case PIN_MODE_INPUT_FLOATING:
            cr_value = 0x4;  /* CNF=01 (floating), MODE=00 (input) */
            break;

        case PIN_MODE_INPUT_PULLUP:
        case PIN_MODE_INPUT_PULLDOWN:
            cr_value = 0x8;  /* CNF=10 (pull-up/down), MODE=00 (input) */
            *cr_reg |= (cr_value << cr_shift);
            /* Set pull-up or pull-down via ODR */
            if (mode == PIN_MODE_INPUT_PULLUP) {
                port->BSRR = (1UL << pin_num);  /* Set ODR bit = pull-up */
            } else {
                port->BRR = (1UL << pin_num);   /* Clear ODR bit = pull-down */
            }
            return;

        case PIN_MODE_OUTPUT_PP:
            cr_value = 0x2;  /* CNF=00 (push-pull), MODE=10 (2MHz) */
            break;

        case PIN_MODE_OUTPUT_OD:
            cr_value = 0x6;  /* CNF=01 (open-drain), MODE=10 (2MHz) */
            break;

        case PIN_MODE_OUTPUT_PP_50MHZ:
            cr_value = 0x3;  /* CNF=00 (push-pull), MODE=11 (50MHz) */
            break;

        case PIN_MODE_OUTPUT_OD_50MHZ:
            cr_value = 0x7;  /* CNF=01 (open-drain), MODE=11 (50MHz) */
            break;

        case PIN_MODE_AF_PP:
            cr_value = 0xB;  /* CNF=10 (AF push-pull), MODE=11 (50MHz) */
            break;

        case PIN_MODE_AF_OD:
            cr_value = 0xF;  /* CNF=11 (AF open-drain), MODE=11 (50MHz) */
            break;

        default:
            return;
    }

    *cr_reg |= (cr_value << cr_shift);
}

void board_gpio_write(board_pin_t pin, bool level)
{
    if (pin == PIN_NONE) return;

    GPIO_TypeDef* port = board_gpio_port_ptr(pin);
    uint16_t mask = board_gpio_pin_mask(pin);

    if (!port) return;

    if (level) {
        port->BSRR = mask;  /* Set pin high (atomic operation) */
    } else {
        port->BRR = mask;   /* Set pin low (atomic operation) */
    }
}

bool board_gpio_read(board_pin_t pin)
{
    if (pin == PIN_NONE) return false;

    GPIO_TypeDef* port = board_gpio_port_ptr(pin);
    uint16_t mask = board_gpio_pin_mask(pin);

    if (!port) return false;

    /* Read from ODR (Output Data Register) for output pins
       or IDR (Input Data Register) for input pins.
       ODR reading allows toggle to work correctly. */
    return (port->ODR & mask) != 0;
}

/*===========================================================================*/
/* Delay Functions                                                           */
/*===========================================================================*/

void board_delay_ms(uint32_t ms)
{
    uint32_t start = s_tick_ms;
    while ((s_tick_ms - start) < ms);
}

void board_delay_us(uint32_t us)
{
    /* Simple cycle-based delay for microseconds
       At 72MHz, each loop iteration takes ~4 cycles
       So: us * (72 / 4) = us * 18 cycles */
    uint32_t cycles = us * 18;

    while (cycles--) {
        __NOP();
    }
}

/*===========================================================================*/
/* Helper Functions (optional utilities)                                     */
/*===========================================================================*/

/* Get current millisecond tick count */
uint32_t board_get_tick_ms(void)
{
    return s_tick_ms;
}

/* Check if specified milliseconds have elapsed since start_tick */
bool board_timeout_elapsed(uint32_t start_tick, uint32_t timeout_ms)
{
    return (s_tick_ms - start_tick) >= timeout_ms;
}
