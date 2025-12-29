# STM32F103C6T6 Blue Pill Board Support Library

A lightweight, framework-independent board support package for the STM32F103C6T6 "Blue Pill" development board.

⚠️ **Configured for STM32F103C6T6** (32KB Flash / 10KB RAM). If you have a C8T6 (64KB/20KB), see "Configuration Notes" below.

## Features

- **Zero dependencies** on ST HAL or Arduino - uses CMSIS only
- **72MHz system clock** from 8MHz external crystal (HSE)
- **Simple GPIO API** with flexible pin modes
- **Hardware abstraction** - pin encoding works across projects
- **LED and button helpers** with automatic active-low handling
- **Timing functions** - millisecond and microsecond delays
- **All peripheral pins defined** - USART, SPI, I2C, ADC, USB

## Files

| File | Description |
|------|-------------|
| `bluepill_boardpins.h` | Board pin definitions and API declarations |
| `bluepill_board.c` | Board support implementation (CMSIS-based) |
| `example_blink.c` | Simple LED blink example |
| `example_gpio.c` | GPIO input/output with button and PWM example |

## Hardware Information

### STM32F103C8T6 Blue Pill
- **MCU**: STM32F103C8T6 (ARM Cortex-M3)
- **Flash**: 64KB (some clones have 128KB)
- **RAM**: 20KB
- **Clock**: 72MHz max, 8MHz external crystal (HSE)
- **GPIO**: 37 pins (Port A, B, C, D)
- **Peripherals**: 3x USART, 2x SPI, 2x I2C, 2x ADC (12-bit), USB 2.0 FS
- **LED**: PC13 (active-low on most boards)

### Pin Mapping

#### Port A (PA0-PA15)
- PA0-PA7: ADC channels 0-7, general GPIO
- PA2, PA3: USART2 TX/RX
- PA4-PA7: SPI1 NSS/SCK/MISO/MOSI
- PA9, PA10: USART1 TX/RX (console)
- PA11, PA12: USB D-/D+
- PA13, PA14: SWD (SWDIO/SWCLK - used for programming)

#### Port B (PB0-PB15)
- PB0, PB1: ADC channels 8-9
- PB2: BOOT1 (tied to BOOT1 pin)
- PB6, PB7: I2C1 SCL/SDA
- PB10, PB11: I2C2 or USART3 (remapped)
- PB12-PB15: SPI2 NSS/SCK/MISO/MOSI

#### Port C (PC0-PC15)
- PC0-PC5: ADC channels 10-15
- PC13: Onboard LED (active-low)
- PC14, PC15: OSC32 (if using RTC crystal)

## Quick Start

### 1. Add to Your Project

Copy these files to your project:
```
bluepill_boardpins.h
bluepill_board.c
```

### 2. Include CMSIS Headers

Your project needs STM32 CMSIS headers. Make sure you have:
```
stm32f103xb.h
core_cm3.h
system_stm32f1xx.c (optional)
```

### 3. Basic Usage

```c
#include "bluepill_boardpins.h"

int main(void)
{
    // Initialize board (must be called first)
    board_init();

    // Blink LED
    while (1) {
        board_led_toggle();
        board_delay_ms(500);
    }
}
```

### 4. GPIO Control

```c
// Configure pin as output
board_gpio_set_mode(PA5, PIN_MODE_OUTPUT_PP);

// Write high/low
board_gpio_write(PA5, true);   // High
board_gpio_write(PA5, false);  // Low

// Configure pin as input with pull-up
board_gpio_set_mode(PA0, PIN_MODE_INPUT_PULLUP);

// Read pin state
bool state = board_gpio_read(PA0);
```

### 5. Pin Modes

Available pin modes:
- `PIN_MODE_INPUT_ANALOG` - Analog input
- `PIN_MODE_INPUT_FLOATING` - Digital input, floating
- `PIN_MODE_INPUT_PULLUP` - Digital input with pull-up
- `PIN_MODE_INPUT_PULLDOWN` - Digital input with pull-down
- `PIN_MODE_OUTPUT_PP` - Output push-pull, 2MHz
- `PIN_MODE_OUTPUT_OD` - Output open-drain, 2MHz
- `PIN_MODE_OUTPUT_PP_50MHZ` - Output push-pull, 50MHz
- `PIN_MODE_OUTPUT_OD_50MHZ` - Output open-drain, 50MHz
- `PIN_MODE_AF_PP` - Alternate function push-pull
- `PIN_MODE_AF_OD` - Alternate function open-drain

### 6. Delay Functions

```c
board_delay_ms(1000);  // Delay 1 second
board_delay_us(100);   // Delay 100 microseconds
```

### 7. Timing Helpers

```c
uint32_t start = board_get_tick_ms();

// Do something...

if (board_timeout_elapsed(start, 1000)) {
    // 1 second has elapsed
}
```

## API Reference

### Initialization
```c
void board_init(void);
```
Initializes system clock (72MHz), GPIO clocks, and SysTick timer. **Must be called first.**

### GPIO Control
```c
void board_gpio_set_mode(board_pin_t pin, board_pin_mode_t mode);
void board_gpio_write(board_pin_t pin, bool level);
bool board_gpio_read(board_pin_t pin);
```

### LED Control
```c
void board_led_on(void);
void board_led_off(void);
void board_led_toggle(void);
void board_led_set(bool on);
```

### Button Control
```c
bool board_btn_pressed(void);  // Returns true when pressed
```

### Delays
```c
void board_delay_ms(uint32_t ms);
void board_delay_us(uint32_t us);
```

### Timing
```c
uint32_t board_get_tick_ms(void);
bool board_timeout_elapsed(uint32_t start_tick, uint32_t timeout_ms);
```

## Pin Naming

Pins are encoded as single bytes for efficiency:
```c
board_pin_t my_pin = PA5;  // Port A, pin 5
board_pin_t led = PC13;    // Port C, pin 13 (onboard LED)
```

You can also use peripheral pin aliases:
```c
BOARD_LED_PIN          // PC13
BOARD_USART1_TX_PIN    // PA9
BOARD_USART1_RX_PIN    // PA10
BOARD_SPI1_SCK_PIN     // PA5
BOARD_SPI1_MISO_PIN    // PA6
BOARD_SPI1_MOSI_PIN    // PA7
BOARD_I2C1_SCL_PIN     // PB6
BOARD_I2C1_SDA_PIN     // PB7
BOARD_ADC_IN0          // PA0 (ADC channel 0)
BOARD_TIM2_CH1_PIN     // PA0 (Timer 2 channel 1)
BOARD_TIM3_CH1_PIN     // PA6 (Timer 3 channel 1)
BOARD_CAN_RX_PIN       // PA11
BOARD_CAN_TX_PIN       // PA12
// ... see header file for complete list
```

## Alternate Functions Quick Reference

### Communication Peripherals
| Peripheral | Pins | Notes |
|------------|------|-------|
| USART1 | TX=PA9, RX=PA10 | Default serial console |
| USART2 | TX=PA2, RX=PA3 | Alternate serial port |
| USART3 | TX=PB10, RX=PB11 | Requires remap |
| SPI1 | SCK=PA5, MISO=PA6, MOSI=PA7, NSS=PA4 | Primary SPI |
| SPI2 | SCK=PB13, MISO=PB14, MOSI=PB15, NSS=PB12 | Secondary SPI |
| I2C1 | SCL=PB6, SDA=PB7 | Primary I2C |
| I2C2 | SCL=PB10, SDA=PB11 | Secondary I2C |
| CAN | RX=PA11, TX=PA12 | Shares pins with USB |
| USB | D-=PA11, D+=PA12 | Shares pins with CAN |

### Timers (PWM / Input Capture)
| Timer | Channels | Notes |
|-------|----------|-------|
| TIM1 | CH1=PA8, CH2=PA9, CH3=PA10, CH4=PA11 | Advanced timer with complementary outputs |
| TIM1N | CH1N=PB13, CH2N=PB14, CH3N=PB15 | Complementary outputs for motor control |
| TIM2 | CH1=PA0, CH2=PA1, CH3=PA2, CH4=PA3 | General purpose, 4 channels |
| TIM3 | CH1=PA6, CH2=PA7, CH3=PB0, CH4=PB1 | General purpose, 4 channels |
| TIM4 | CH1=PB6, CH2=PB7, CH3=PB8, CH4=PB9 | General purpose, 4 channels |

### ADC (Analog Inputs)
| Channel | Pin | Shared With |
|---------|-----|-------------|
| IN0-IN7 | PA0-PA7 | TIM2 CH1-4, TIM3 CH1-2 |
| IN8-IN9 | PB0-PB1 | TIM3 CH3-4 |
| IN10-IN15 | PC0-PC5 | GPIO only |

### Special Functions
| Function | Pin | Notes |
|----------|-----|-------|
| WKUP | PA0 | Wakeup from standby mode |
| TAMPER-RTC | PC13 | Shares with LED! |
| OSC32_IN/OUT | PC14/PC15 | For 32.768kHz RTC crystal |
| SWDIO/SWCLK | PA13/PA14 | SWD programming interface |

## System Clock Configuration

The board initializes with:
- **SYSCLK**: 72MHz (from HSE x9 PLL)
- **AHB**: 72MHz
- **APB1**: 36MHz (max for STM32F103)
- **APB2**: 72MHz

The 8MHz external crystal (HSE) is required. Most Blue Pill clones have this installed.

## Notes

### JTAG Disabled
The library disables JTAG (keeping SWD enabled) to free up PB3, PB4, and PA15 for GPIO use. You can still program and debug via SWD.

### LED Polarity
The onboard LED on PC13 is active-low on most Blue Pill boards. The library handles this automatically.

### USB Support
USB pins (PA11/PA12) are defined but USB peripheral initialization is not included. You'll need to add USB library support separately if needed.

### Clone Variations
Blue Pill boards are clones and may vary:
- LED polarity (most are active-low on PC13)
- Crystal frequency (this library assumes 8MHz HSE)
- Flash size (64KB vs 128KB)
- BOOT pin accessibility

## Build Example (GCC/Make)

```makefile
# Compiler
CC = arm-none-eabi-gcc

# CMSIS include path
INCLUDES = -I./CMSIS/Include -I./CMSIS/Device/ST/STM32F1xx/Include

# Source files
SOURCES = main.c bluepill_board.c startup_stm32f103xb.s

# Compiler flags
CFLAGS = -mcpu=cortex-m3 -mthumb -DSTM32F103xB -Os $(INCLUDES)

# Linker flags
LDFLAGS = -T STM32F103C6Tx_FLASH.ld -specs=nosys.specs

# Build
main.elf: $(SOURCES)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@
```

## Examples

See included example files:
- **example_blink.c** - Simple LED blink
- **example_gpio.c** - GPIO input/output, button, software PWM
- **example_pwm.c** - Hardware PWM with TIM3

## Configuration Notes

### For STM32F103C8T6 (64KB/20KB) Users

If your chip is marked **STM32F103C8T6**, update these files:

**1. STM32F103C6Tx_FLASH.ld** (line 22-24):
```ld
MEMORY
{
  RAM    (xrw)  : ORIGIN = 0x20000000, LENGTH = 20K
  FLASH  (rx)   : ORIGIN = 0x08000000, LENGTH = 64K
}
```

**2. Makefile** (line 75):
```makefile
C_DEFS =  \
-DSTM32F103xB \
-DBOARDPINS_USE_CMSIS
```

Then rebuild: `make clean && make`

### Verify Your Chip

Check the marking on your STM32 chip:
- **C6T6** = 32KB Flash, 10KB RAM (current config)
- **C8T6** = 64KB Flash, 20KB RAM (needs changes above)

## License

This is a board support library for use with your STM32F103 projects. Use freely in your projects.

## Support

For STM32F103 reference:
- [STM32F103 Datasheet](https://www.st.com/resource/en/datasheet/stm32f103c8.pdf)
- [STM32F103 Reference Manual](https://www.st.com/resource/en/reference_manual/cd00171190.pdf)

Happy making! 🚀
