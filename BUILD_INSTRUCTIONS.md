# Build Instructions for STM32F103 Blue Pill

Complete guide to building your Blue Pill firmware using ARM GCC.

## 📁 What You Have Now

- ✅ `bluepill_boardpins.h` - Board definitions
- ✅ `bluepill_board.c` - Board implementation
- ✅ `example_blink.c` - Example program
- ✅ `Makefile` - Build system
- ✅ `STM32F103C6Tx_FLASH.ld` - Linker script
- ✅ `startup_stm32f103c6tx.s` - Startup code
- ✅ ARM GCC toolchain installed
- ✅ Make installed

## 📦 What You Still Need: CMSIS Headers

The CMSIS (Cortex Microcontroller Software Interface Standard) provides register definitions for STM32.

### Option 1: Download from ST (Recommended)

1. Download STM32CubeF1 from ST:
   https://www.st.com/en/embedded-software/stm32cubef1.html

2. Extract the archive

3. Copy these folders to your Blue Pill directory:
   ```
   STM32Cube_FW_F1_VX.X.X/
   └── Drivers/
       └── CMSIS/
           ├── Include/           -> Copy to your project as CMSIS/Include/
           └── Device/
               └── ST/
                   └── STM32F1xx/
                       └── Include/  -> Copy to your project as CMSIS/Device/ST/STM32F1xx/Include/
   ```

### Option 2: Download Minimal CMSIS (Faster)

Create a `CMSIS` folder structure and download just these files:

**CMSIS/Include/** (ARM CMSIS core):
- Download from: https://github.com/ARM-software/CMSIS_5/tree/develop/CMSIS/Core/Include
- Files needed:
  - `core_cm3.h`
  - `cmsis_version.h`
  - `cmsis_compiler.h`
  - `cmsis_gcc.h`

**CMSIS/Device/ST/STM32F1xx/Include/** (STM32F1 specific):
- Download from: https://github.com/STMicroelectronics/cmsis_device_f1/tree/master/Include
- Files needed:
  - `stm32f103xb.h`
  - `stm32f1xx.h`
  - `system_stm32f1xx.h`

### Your Directory Structure Should Look Like:

```
C:\Projects\Thermocouple Welder\Datasheets\STM32F103 Blue Pill\
├── bluepill_boardpins.h
├── bluepill_board.c
├── example_blink.c
├── example_gpio.c
├── example_pwm.c
├── Makefile
├── STM32F103C6Tx_FLASH.ld
├── startup_stm32f103c6tx.s
├── CMSIS/
│   ├── Include/
│   │   ├── core_cm3.h
│   │   ├── cmsis_version.h
│   │   ├── cmsis_compiler.h
│   │   └── cmsis_gcc.h
│   └── Device/
│       └── ST/
│           └── STM32F1xx/
│               └── Include/
│                   ├── stm32f103xb.h
│                   ├── stm32f1xx.h
│                   └── system_stm32f1xx.h
└── build/          (created by make)
```

## 🔨 Building Your Firmware

### 1. Build

Open PowerShell in the Blue Pill directory and run:

```powershell
make
```

This will:
- Compile all `.c` files
- Assemble the startup file
- Link everything together
- Create `build/firmware.elf`, `firmware.hex`, and `firmware.bin`

### 2. Check Size

```powershell
make size
```

Shows how much flash/RAM your code uses. Example output:
```
   text    data     bss     dec     hex filename
   2048      12     548    2608     a30 build/firmware.elf
```

### 3. Clean Build Directory

```powershell
make clean
```

### 4. Full Rebuild

```powershell
make clean
make
```

## 🔍 Build Outputs

After running `make`, you'll get:

| File | Description | Use For |
|------|-------------|---------|
| `firmware.elf` | Executable with debug symbols | Debugging with GDB |
| `firmware.hex` | Intel HEX format | Some programmers |
| `firmware.bin` | Raw binary | ST-Link flash tool |
| `firmware.map` | Memory map | Analyzing memory usage |

## 📤 Flashing to Blue Pill

### Option 1: ST-Link V2 (Recommended - $2-5 on Amazon)

**Install st-flash tool:**
```powershell
# Download from: https://github.com/stlink-org/stlink/releases
# Or use chocolatey:
choco install stlink
```

**Flash:**
```powershell
make flash
```

Or manually:
```powershell
st-flash write build/firmware.bin 0x8000000
```

### Option 2: USB Bootloader (Built-in, Free!)

Blue Pills can boot into USB DFU mode:

1. Set BOOT0 jumper to 1 (3.3V)
2. Press reset
3. Install dfu-util: `choco install dfu-util`
4. Flash:
   ```powershell
   dfu-util -a 0 -s 0x08000000 -D build/firmware.bin
   ```
5. Set BOOT0 back to 0 (GND)
6. Press reset

### Option 3: Serial Bootloader

Using a USB-to-Serial adapter:

1. Install stm32flash: `choco install stm32flash`
2. Set BOOT0 to 1
3. Connect: RX→PA9 (TX), TX→PA10 (RX), GND→GND
4. Flash:
   ```powershell
   stm32flash -w build/firmware.bin -v -g 0x0 COM3
   ```
5. Set BOOT0 to 0

## 🐛 Debugging

### With OpenOCD and GDB

**Install OpenOCD:**
```powershell
choco install openocd
```

**Start OpenOCD (in one terminal):**
```powershell
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg
```

**Start GDB (in another terminal):**
```powershell
arm-none-eabi-gdb build/firmware.elf
```

**In GDB:**
```gdb
target remote localhost:3333
monitor reset halt
load
break main
continue
```

## 🎯 Common Build Issues

### "CMSIS files not found"
**Solution:** Download CMSIS headers (see above)

### "make: command not found" (Windows)
**Solution:** Use `mingw32-make` instead of `make`, or create alias (see earlier instructions)

### "arm-none-eabi-gcc not found"
**Solution:** Close and reopen terminal. Check PATH includes ARM GCC bin folder.

### Build works but Blue Pill doesn't run
**Checklist:**
- BOOT0 jumper is set to 0 (GND) after flashing
- Press reset button after flashing
- LED should blink (example_blink.c)
- Check ST-Link connection (SWDIO, SWCLK, GND, 3.3V)

## 🔄 Switching Between Examples

Edit `Makefile` line 18 to change which example builds:

```makefile
# For blink:
C_SOURCES =  \
bluepill_board.c \
example_blink.c

# For GPIO example:
C_SOURCES =  \
bluepill_board.c \
example_gpio.c

# For PWM example:
C_SOURCES =  \
bluepill_board.c \
example_pwm.c
```

Then rebuild:
```powershell
make clean
make
```

## 📊 Analyzing Your Build

**View disassembly:**
```powershell
make disasm
# Creates build/firmware.dis
```

**See symbol sizes:**
```powershell
make size-full
```

**Memory map:**
```powershell
# View build/firmware.map in text editor
```

## 🚀 Next Steps

1. Download CMSIS files
2. Run `make`
3. Flash to your Blue Pill
4. See LED blink!
5. Modify `example_blink.c` to experiment
6. Try other examples

Happy coding! 🎉
