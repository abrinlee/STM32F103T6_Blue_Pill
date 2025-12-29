# STM32F103C6T6 Blue Pill - Board Support Package

Professional bare-metal development environment for STM32F103C6T6 (32KB Flash, 10KB RAM).

## 📋 Quick Info

| Item | Details |
|------|---------|
| **MCU** | STM32F103C6T6 (ARM Cortex-M3) |
| **Flash** | 32KB |
| **RAM** | 10KB |
| **Clock** | 72MHz (from 8MHz HSE) |
| **Compiler** | ARM GCC (arm-none-eabi) |
| **Framework** | Bare metal (CMSIS only, no HAL) |

## 🚀 Quick Start

### 1. Prerequisites
- ARM GCC toolchain installed and in PATH
- Make (mingw32-make on Windows)
- STM32CubeProgrammer or st-flash
- ST-Link V2 programmer

### 2. Build
```bash
make clean
make
```

### 3. Flash
```bash
# Using STM32CubeProgrammer: flash build/firmware.bin to 0x08000000
# OR using st-flash:
st-flash write build/firmware.bin 0x8000000
```

### 4. Reset and Run
Press the reset button on your Blue Pill.

## 📁 Project Structure

```
.
├── bluepill_boardpins.h      # Pin definitions & board API
├── bluepill_board.c          # Board implementation (clocks, GPIO, delays)
├── startup_stm32f103c6tx.s   # Startup code & vector table
├── STM32F103C6Tx_FLASH.ld    # Linker script (32KB flash, 10KB RAM)
├── Makefile                  # Build system
├── example_blink.c           # LED blink example
├── example_gpio.c            # GPIO input/output example
├── example_pwm.c             # Hardware PWM example
├── CMSIS/                    # CMSIS headers (you provide)
│   ├── Include/
│   └── Device/ST/STM32F1xx/Include/
└── build/                    # Build outputs (generated)
```

## 🔧 Board API

### Initialization
```c
#include "stm32f103xb.h"
#include "core_cm3.h"
#define BOARDPINS_USE_CMSIS
#include "bluepill_boardpins.h"

int main(void) {
    board_init();  // Initialize clocks, GPIO, SysTick
    // Your code here
}
```

### GPIO Control
```c
// Set pin mode
board_gpio_set_mode(PA5, PIN_MODE_OUTPUT_PP);

// Write pin
board_gpio_write(PA5, true);   // High
board_gpio_write(PA5, false);  // Low

// Read pin
bool state = board_gpio_read(PA0);
```

### LED Control
```c
board_led_on();
board_led_off();
board_led_toggle();
```

### Delays
```c
board_delay_ms(1000);  // 1 second
board_delay_us(100);   // 100 microseconds
```

### Timing
```c
uint32_t start = board_get_tick_ms();
// Do something...
if (board_timeout_elapsed(start, 1000)) {
    // 1 second elapsed
}
```

## 📌 Pin Definitions

All pins are defined with meaningful names:

```c
// GPIO pins
PA0, PA1, PA2, ... PA15
PB0, PB1, PB2, ... PB15
PC0, PC1, ... PC15

// Peripherals
BOARD_USART1_TX_PIN    // PA9
BOARD_USART1_RX_PIN    // PA10
BOARD_SPI1_SCK_PIN     // PA5
BOARD_I2C1_SCL_PIN     // PB6
BOARD_ADC_IN0          // PA0
BOARD_TIM2_CH1_PIN     // PA0
// ... see bluepill_boardpins.h for complete list
```

## 🎯 Creating a New Project

1. **Copy this template directory**
2. **Create your main.c**:
   ```c
   #include "stm32f103xb.h"
   #include "core_cm3.h"
   #define BOARDPINS_USE_CMSIS
   #include "bluepill_boardpins.h"

   int main(void) {
       board_init();

       // Your application code
       while (1) {
           // Main loop
       }
   }
   ```

3. **Update Makefile** `C_SOURCES`:
   ```makefile
   C_SOURCES =  \
   bluepill_board.c \
   your_main.c
   ```

4. **Build and flash**:
   ```bash
   make clean
   make
   # Flash build/firmware.bin
   ```

## ⚙️ Memory Configuration

**STM32F103C6T6 Specifications:**
- Flash: 32KB (0x08000000 - 0x08007FFF)
- RAM: 10KB (0x20000000 - 0x20002FFF)

If you have a C8T6 (64KB/20KB), update:
- `STM32F103C6Tx_FLASH.ld`: Change `LENGTH = 32K` to `64K`, RAM to `20K`
- `Makefile`: Change `-DSTM32F103x6` to `-DSTM32F103xB`

## 🔍 Troubleshooting

**Build fails:**
- Ensure ARM GCC is in PATH: `arm-none-eabi-gcc --version`
- Ensure CMSIS headers are in `CMSIS/` directory

**Flash fails:**
- Check ST-Link connection (SWDIO, SWCLK, GND, 3.3V)
- Verify BOOT0 jumper is at position 0

**Code doesn't run:**
- Press RESET button after flashing
- Disconnect debugger/programmer
- Check BOOT0 is at position 0

**LED doesn't blink:**
- Verify you have C6T6 chip (check chip markings)
- Ensure linker script matches your chip's memory

## 📚 Documentation

- [README.md](README.md) - Full board API documentation
- [PINOUT_REFERENCE.md](PINOUT_REFERENCE.md) - Complete pin mapping
- [BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md) - Detailed build guide
- [QUICK_START.md](QUICK_START.md) - 5-minute quickstart

## 🛠️ VSCode Integration

Press `Ctrl+Shift+B` to build, or use tasks:
- Build Firmware
- Clean Build
- Rebuild All
- Flash with ST-Link
- Show Size

## 📦 What's Included

- ✅ Complete board support library
- ✅ All peripheral pin definitions
- ✅ Hardware abstraction (GPIO, delays, timers)
- ✅ Multiple examples (blink, GPIO, PWM)
- ✅ Makefile build system
- ✅ VSCode tasks
- ✅ No HAL dependency - pure CMSIS
- ✅ Optimized for size (-Os)
- ✅ Production-ready code

## 📄 License

Use freely in your projects. This is a board support package for STM32F103 development.

---

**Ready to build something awesome? Let's go! 🚀**
