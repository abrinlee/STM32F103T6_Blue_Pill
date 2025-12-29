# STM32F103C6T6 Blue Pill - Repository Information

## What This Is

A complete, production-ready bare-metal development environment for STM32F103C6T6 microcontrollers. This repository provides everything needed to develop STM32 applications without depending on HAL, Arduino, or other frameworks.

## Current Configuration

- **Target MCU**: STM32F103C6T6
- **Flash**: 32KB
- **RAM**: 10KB
- **Clock**: 72MHz from 8MHz HSE
- **Framework**: CMSIS only (no HAL)
- **Compiler**: ARM GCC (arm-none-eabi)
- **Build System**: GNU Make

## Repository Contents

### Core Library Files
| File | Purpose |
|------|---------|
| `bluepill_boardpins.h` | All pin definitions, board API declarations, peripheral mappings |
| `bluepill_board.c` | Implementation: clock config, GPIO, delays, timers |
| `startup_stm32f103c6tx.s` | Startup code, vector table, interrupt handlers |
| `STM32F103C6Tx_FLASH.ld` | Linker script (memory layout for C6T6) |
| `Makefile` | Build system configuration |

### Examples
| File | Description |
|------|-------------|
| `example_blink.c` | Simple LED blink using board API |
| `example_gpio.c` | GPIO input/output, button reading, software PWM |
| `example_pwm.c` | Hardware PWM using TIM3 |

### Documentation
| File | Purpose |
|------|---------|
| `README.md` | Main documentation, API reference |
| `README_TEMPLATE.md` | Quick reference for new projects |
| `PINOUT_REFERENCE.md` | Complete pin-by-pin alternate function mapping |
| `BUILD_INSTRUCTIONS.md` | Detailed build and setup instructions |
| `QUICK_START.md` | Get blinking in 5 minutes |

### Configuration
| File | Purpose |
|------|---------|
| `.gitignore` | Git ignore rules for build outputs |
| `.vscode/tasks.json` | VSCode build tasks |
| `.vscode/c_cpp_properties.json` | IntelliSense configuration |

## Using This as a Template

### For New Projects

1. **Clone this repository**
2. **Create your application file** (e.g., `my_app.c`)
3. **Update Makefile** `C_SOURCES` section:
   ```makefile
   C_SOURCES =  \
   bluepill_board.c \
   my_app.c
   ```
4. **Build**: `make clean && make`
5. **Flash**: Use STM32CubeProgrammer or `st-flash`

### For Different Chip Variants

**If you have STM32F103C8T6** (64KB/20KB):
- Edit `STM32F103C6Tx_FLASH.ld`: Change FLASH to `64K`, RAM to `20K`
- Edit `Makefile`: Change `-DSTM32F103x6` to `-DSTM32F103xB`
- Rebuild

See [README.md](README.md) Configuration Notes section for details.

## Key Features

### What Makes This Special

✅ **Zero Framework Overhead**
- Direct register access
- No HAL bloat
- Complete control over every byte

✅ **Professional Quality**
- Production-ready code
- Proper error handling
- Well-documented

✅ **Highly Portable**
- No vendor lock-in
- Works with any GCC-based toolchain
- Easy to adapt to other STM32 chips

✅ **Development Ready**
- VSCode integration
- Makefile build system
- Multiple examples
- Complete documentation

### Board API Highlights

```c
// Initialization
board_init();  // Sets up 72MHz clock, GPIO, SysTick

// GPIO
board_gpio_set_mode(PA5, PIN_MODE_OUTPUT_PP);
board_gpio_write(PA5, true);
bool state = board_gpio_read(PA0);

// Delays
board_delay_ms(1000);
board_delay_us(100);

// LED control
board_led_toggle();

// Timing
uint32_t start = board_get_tick_ms();
if (board_timeout_elapsed(start, 1000)) { /* ... */ }
```

### Pin Definitions

All pins have meaningful names:
- GPIO: `PA0` through `PA15`, `PB0-PB15`, `PC0-PC15`
- UART: `BOARD_USART1_TX_PIN`, `BOARD_USART1_RX_PIN`
- SPI: `BOARD_SPI1_SCK_PIN`, `BOARD_SPI1_MOSI_PIN`, etc.
- I2C: `BOARD_I2C1_SCL_PIN`, `BOARD_I2C1_SDA_PIN`
- ADC: `BOARD_ADC_IN0` through `BOARD_ADC_IN15`
- Timers: `BOARD_TIM2_CH1_PIN`, etc.

See [PINOUT_REFERENCE.md](PINOUT_REFERENCE.md) for complete listing.

## Prerequisites

### Required Software
- ARM GCC toolchain (arm-none-eabi-gcc)
- GNU Make (or mingw32-make on Windows)
- ST-Link drivers
- STM32CubeProgrammer or st-flash

### Required Hardware
- STM32F103C6T6 Blue Pill board
- ST-Link V2 programmer
- USB cable for power

### CMSIS Headers (Not Included)

You must provide CMSIS headers in this structure:
```
CMSIS/
├── Include/
│   ├── core_cm3.h
│   ├── cmsis_version.h
│   ├── cmsis_compiler.h
│   └── cmsis_gcc.h
└── Device/ST/STM32F1xx/Include/
    ├── stm32f103xb.h
    ├── stm32f1xx.h
    └── system_stm32f1xx.h
```

Download from:
- ARM CMSIS: https://github.com/ARM-software/CMSIS_5
- STM32 Device: https://github.com/STMicroelectronics/cmsis_device_f1

Or get from STM32CubeF1 package.

## Build & Flash Workflow

```bash
# 1. Edit your code
# 2. Build
make clean
make

# 3. Flash (choose one):
# Option A: STM32CubeProgrammer GUI
#   - Open file: build/firmware.bin
#   - Address: 0x08000000
#   - Program

# Option B: Command line
st-flash write build/firmware.bin 0x8000000

# 4. Run
# Press RESET button on Blue Pill
```

## Repository Maintenance

### Files to Track in Git
- All source files (`.c`, `.h`, `.s`)
- Build configuration (`Makefile`, `*.ld`)
- Documentation (`*.md`)
- VSCode config (`.vscode/*.json`)
- Examples
- `.gitignore`

### Files NOT in Git (Auto-generated)
- `build/` directory
- `*.o`, `*.elf`, `*.bin`, `*.hex` files
- `*.map`, `*.lst`, `*.d` files

These are excluded via `.gitignore`.

## Credits & License

Created as a professional bare-metal STM32 development template.

**License**: Use freely in your projects. This is a board support package for STM32F103 development.

## Version History

### v1.0 - Initial Release (2024-12-29)
- Complete board support for STM32F103C6T6
- Configured for 32KB Flash / 10KB RAM
- Full CMSIS-based implementation
- Three working examples
- Complete documentation
- VSCode integration
- Verified working on STM32F103C6T6

---

**Ready to develop? Start with [QUICK_START.md](QUICK_START.md)!**
