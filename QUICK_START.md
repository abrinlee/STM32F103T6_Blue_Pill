# Quick Start Guide - STM32F103 Blue Pill

Get your Blue Pill blinking an LED in 5 minutes!

## ✅ Prerequisites

- [x] Windows 11
- [x] ARM GCC toolchain installed
- [x] Make installed
- [x] VSCode (optional)

## 🚀 Get CMSIS Files (Required - Do This First!)

You need STM32 register definitions to compile. Choose the easiest option:

### Quick Option: Download Minimal Files

1. Create folders:
   ```powershell
   mkdir -p CMSIS/Include
   mkdir -p CMSIS/Device/ST/STM32F1xx/Include
   ```

2. Download these files:

   **To `CMSIS/Include/`:**
   - https://raw.githubusercontent.com/ARM-software/CMSIS_5/develop/CMSIS/Core/Include/core_cm3.h
   - https://raw.githubusercontent.com/ARM-software/CMSIS_5/develop/CMSIS/Core/Include/cmsis_version.h
   - https://raw.githubusercontent.com/ARM-software/CMSIS_5/develop/CMSIS/Core/Include/cmsis_compiler.h
   - https://raw.githubusercontent.com/ARM-software/CMSIS_5/develop/CMSIS/Core/Include/cmsis_gcc.h

   **To `CMSIS/Device/ST/STM32F1xx/Include/`:**
   - https://raw.githubusercontent.com/STMicroelectronics/cmsis_device_f1/master/Include/stm32f103xb.h
   - https://raw.githubusercontent.com/STMicroelectronics/cmsis_device_f1/master/Include/stm32f1xx.h
   - https://raw.githubusercontent.com/STMicroelectronics/cmsis_device_f1/master/Include/system_stm32f1xx.h

### OR: Use STM32CubeMX (Complete Package)

1. Download: https://www.st.com/en/embedded-software/stm32cubef1.html
2. Extract and copy the CMSIS folders as described in BUILD_INSTRUCTIONS.md

## 🔨 Build Your First Firmware

1. Open PowerShell in this directory

2. Build:
   ```powershell
   make
   ```

3. You should see:
   ```
   Compiling bluepill_board.c...
   Compiling example_blink.c...
   Linking firmware.elf...
      text    data     bss     dec     hex filename
      2048      12     548    2608     a30 build/firmware.elf
   ```

## 📤 Flash to Blue Pill

### Using ST-Link ($3 programmer)

1. Install driver:
   ```powershell
   choco install stlink
   ```

2. Wire ST-Link to Blue Pill:
   ```
   ST-Link    ->    Blue Pill
   SWDIO      ->    DIO
   SWCLK      ->    DCLK
   GND        ->    GND
   3.3V       ->    3.3V
   ```

3. Flash:
   ```powershell
   make flash
   ```

4. LED on PC13 should blink every 500ms! 🎉

### Using USB Bootloader (Free!)

1. Set BOOT0 jumper to 1
2. Press Reset
3. Install DFU tool:
   ```powershell
   choco install dfu-util
   ```
4. Flash:
   ```powershell
   dfu-util -a 0 -s 0x08000000 -D build/firmware.bin
   ```
5. Set BOOT0 back to 0
6. Press Reset

## 🎨 Using VSCode

### Build with Keyboard Shortcut

1. Press `Ctrl+Shift+B` - builds firmware
2. Select "Build Firmware" from the task list

### Available Tasks

- **Build Firmware** (Ctrl+Shift+B) - Compile everything
- **Clean Build** - Remove build directory
- **Rebuild All** - Clean + Build
- **Flash with ST-Link** - Build and flash
- **Show Size** - See memory usage

Access tasks: `Ctrl+Shift+P` → "Tasks: Run Task"

## 🔧 Modify the Example

Edit [example_blink.c](example_blink.c):

```c
#include "bluepill_boardpins.h"

int main(void)
{
    board_init();

    while (1) {
        board_led_toggle();
        board_delay_ms(500);  // Change this to 100 for faster blink!
    }
}
```

Then rebuild:
```powershell
make clean
make flash
```

## 📚 Next Steps

1. ✅ Got LED blinking? Great!
2. Try [example_gpio.c](example_gpio.c) - Button input and PWM
3. Try [example_pwm.c](example_pwm.c) - Hardware PWM
4. Read [README.md](README.md) - Full API documentation
5. Read [PINOUT_REFERENCE.md](PINOUT_REFERENCE.md) - All pin functions

## 🆘 Troubleshooting

### "CMSIS files not found"
→ Download CMSIS files (see above)

### "make: command not found"
→ Use `mingw32-make` instead, or create alias

### Build works but LED doesn't blink
→ Check BOOT0 is set to 0 after flashing
→ Press reset button
→ Verify ST-Link connection

### ST-Link not detected
→ Install drivers: https://www.st.com/en/development-tools/stsw-link009.html

## 📖 Full Documentation

- [BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md) - Complete build guide
- [README.md](README.md) - API documentation
- [PINOUT_REFERENCE.md](PINOUT_REFERENCE.md) - Pin mapping

**Ready to build something awesome? Let's go! 🚀**
