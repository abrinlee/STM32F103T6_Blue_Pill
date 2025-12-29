# 👋 START HERE

## What Is This?

This is a **complete bare-metal development environment** for STM32F103C6T6 microcontrollers. Everything you need to build professional STM32 applications without frameworks like Arduino or ST HAL.

## ⚡ Quick Start (5 Minutes)

1. **Verify you have:**
   - ARM GCC installed: `arm-none-eabi-gcc --version`
   - Make installed: `make --version`
   - STM32CubeProgrammer or st-flash
   - ST-Link V2 programmer

2. **Get CMSIS headers** (one time setup):
   - See [QUICK_START.md](QUICK_START.md) for download links
   - Place in `CMSIS/` directory

3. **Build the blink example:**
   ```bash
   make clean
   make
   ```

4. **Flash to your Blue Pill:**
   - Open STM32CubeProgrammer
   - Load `build/firmware.bin`
   - Flash to address `0x08000000`
   - Press RESET on board

5. **Watch it blink!** 🎉

## 📚 Documentation Guide

| Read This... | When You Want To... |
|--------------|---------------------|
| [QUICK_START.md](QUICK_START.md) | Get blinking in 5 minutes |
| [README_TEMPLATE.md](README_TEMPLATE.md) | Quick API reference |
| [README.md](README.md) | Complete API documentation |
| [BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md) | Detailed build setup |
| [PINOUT_REFERENCE.md](PINOUT_REFERENCE.md) | Find pin alternate functions |
| [REPOSITORY_INFO.md](REPOSITORY_INFO.md) | Understand repo structure |

## 🎯 Common Tasks

### Create a New Project
1. Copy this entire directory
2. Create `my_app.c`:
   ```c
   #include "stm32f103xb.h"
   #include "core_cm3.h"
   #define BOARDPINS_USE_CMSIS
   #include "bluepill_boardpins.h"

   int main(void) {
       board_init();
       // Your code here
       while (1) { }
   }
   ```
3. Edit `Makefile` line 20-22:
   ```makefile
   C_SOURCES =  \
   bluepill_board.c \
   my_app.c
   ```
4. Build: `make clean && make`

### Try the Examples
```bash
# Example is already configured in Makefile
make clean
make
# Flash and enjoy!

# To try other examples, edit Makefile C_SOURCES:
# - example_blink.c  (LED blink)
# - example_gpio.c   (Button + GPIO)
# - example_pwm.c    (Hardware PWM)
```

### Build from VSCode
- Press `Ctrl+Shift+B` to build
- Select task from menu

## ⚠️ Important Notes

### Your Chip Type
This is configured for **STM32F103C6T6** (32KB Flash, 10KB RAM).

**Check your chip marking:**
- `STM32F103C6T6A` ✅ You're good to go!
- `STM32F103C8T6` ⚠️ See README.md "Configuration Notes" to update for 64KB/20KB

### First Time Issues?

**Build fails:**
- Install ARM GCC: See [BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md)
- Get CMSIS headers: See [QUICK_START.md](QUICK_START.md)

**LED doesn't blink:**
- Press RESET button after flashing
- Verify BOOT0 jumper is at position 0
- Disconnect ST-Link debugger
- Check you have C6T6 chip (not C8T6)

**Flash programming fails:**
- Check ST-Link connections (SWDIO, SWCLK, GND, 3.3V)
- Try different USB port
- Update ST-Link firmware

## 🚀 Next Steps

1. **Read** [QUICK_START.md](QUICK_START.md)
2. **Build** the blink example
3. **Try** modifying the blink rate
4. **Explore** the other examples
5. **Create** your own application

## 💡 Pro Tips

- Use `make size` to check memory usage
- Use `make disasm` to see assembly output
- Read the examples to learn the API
- Check PINOUT_REFERENCE.md for all pin functions
- Start simple, add complexity gradually

---

**Ready? Start with [QUICK_START.md](QUICK_START.md)!**

**Questions? Check [REPOSITORY_INFO.md](REPOSITORY_INFO.md) for full details.**
