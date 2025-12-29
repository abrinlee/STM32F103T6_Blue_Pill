# STM32F103 Blue Pill Complete Pinout Reference

Quick reference for all alternate functions available on the Blue Pill board.

## Pin-by-Pin Breakdown

### Port A Pins

| Pin | 5V Tol | Primary GPIO | Alt Function 1 | Alt Function 2 | Alt Function 3 | Notes |
|-----|--------|--------------|----------------|----------------|----------------|-------|
| PA0 | No | GPIO | ADC1_IN0 / ADC2_IN0 | TIM2_CH1_ETR | WKUP | Wakeup from standby |
| PA1 | No | GPIO | ADC1_IN1 / ADC2_IN1 | TIM2_CH2 | - | |
| PA2 | No | GPIO | ADC1_IN2 / ADC2_IN2 | TIM2_CH3 | USART2_TX | |
| PA3 | No | GPIO | ADC1_IN3 / ADC2_IN3 | TIM2_CH4 | USART2_RX | |
| PA4 | No | GPIO | ADC1_IN4 / ADC2_IN4 | SPI1_NSS | - | DAC_OUT1 on larger chips |
| PA5 | No | GPIO | ADC1_IN5 / ADC2_IN5 | SPI1_SCK | - | DAC_OUT2 on larger chips |
| PA6 | No | GPIO | ADC1_IN6 / ADC2_IN6 | SPI1_MISO | TIM3_CH1 | |
| PA7 | No | GPIO | ADC1_IN7 / ADC2_IN7 | SPI1_MOSI | TIM3_CH2 | |
| PA8 | Yes | GPIO | TIM1_CH1 | USART1_CK | MCO | Master clock output |
| PA9 | Yes | GPIO | TIM1_CH2 | USART1_TX | - | |
| PA10 | Yes | GPIO | TIM1_CH3 | USART1_RX | - | |
| PA11 | Yes | GPIO | TIM1_CH4 | USB_DM | CAN_RX | USB or CAN (not both) |
| PA12 | Yes | GPIO | TIM1_ETR | USB_DP | CAN_TX | USB or CAN (not both) |
| PA13 | Yes | GPIO | SWDIO | JTMS | - | **SWD programming** |
| PA14 | Yes | GPIO | SWCLK | JTCK | - | **SWD programming** |
| PA15 | Yes | GPIO | JTDI | TIM2_CH1_ETR | SPI1_NSS | JTAG disabled by board lib |

### Port B Pins

| Pin | 5V Tol | Primary GPIO | Alt Function 1 | Alt Function 2 | Alt Function 3 | Notes |
|-----|--------|--------------|----------------|----------------|----------------|-------|
| PB0 | No | GPIO | ADC1_IN8 / ADC2_IN8 | TIM3_CH3 | - | |
| PB1 | No | GPIO | ADC1_IN9 / ADC2_IN9 | TIM3_CH4 | - | |
| PB2 | Yes | GPIO | BOOT1 | - | - | Tied to BOOT1 pin |
| PB3 | Yes | GPIO | JTDO | TIM2_CH2 | SPI1_SCK | JTAG disabled by board lib |
| PB4 | Yes | GPIO | JTRST | TIM3_CH1 | SPI1_MISO | JTAG disabled by board lib |
| PB5 | No | GPIO | - | TIM3_CH2 | SPI1_MOSI | |
| PB6 | Yes | GPIO | I2C1_SCL | TIM4_CH1 | USART1_TX | |
| PB7 | Yes | GPIO | I2C1_SDA | TIM4_CH2 | USART1_RX | |
| PB8 | Yes | GPIO | TIM4_CH3 | I2C1_SCL | CAN_RX | Remap options |
| PB9 | Yes | GPIO | TIM4_CH4 | I2C1_SDA | CAN_TX | Remap options |
| PB10 | Yes | GPIO | I2C2_SCL | USART3_TX | TIM2_CH3 | |
| PB11 | Yes | GPIO | I2C2_SDA | USART3_RX | TIM2_CH4 | |
| PB12 | Yes | GPIO | SPI2_NSS | TIM1_BKIN | I2C2_SMBA | |
| PB13 | Yes | GPIO | SPI2_SCK | TIM1_CH1N | USART3_CTS | Complementary output |
| PB14 | Yes | GPIO | SPI2_MISO | TIM1_CH2N | USART3_RTS | Complementary output |
| PB15 | Yes | GPIO | SPI2_MOSI | TIM1_CH3N | - | Complementary output |

### Port C Pins

| Pin | 5V Tol | Primary GPIO | Alt Function 1 | Alt Function 2 | Notes |
|-----|--------|--------------|----------------|----------------|-------|
| PC0 | No | GPIO | ADC1_IN10 / ADC2_IN10 | - | |
| PC1 | No | GPIO | ADC1_IN11 / ADC2_IN11 | - | |
| PC2 | No | GPIO | ADC1_IN12 / ADC2_IN12 | - | |
| PC3 | No | GPIO | ADC1_IN13 / ADC2_IN13 | - | |
| PC4 | No | GPIO | ADC1_IN14 / ADC2_IN14 | - | |
| PC5 | No | GPIO | ADC1_IN15 / ADC2_IN15 | - | |
| PC6 | Yes | GPIO | TIM3_CH1 | - | Remap only |
| PC7 | Yes | GPIO | TIM3_CH2 | - | Remap only |
| PC8 | Yes | GPIO | TIM3_CH3 | - | Remap only |
| PC9 | Yes | GPIO | TIM3_CH4 | - | Remap only |
| PC10 | Yes | GPIO | USART3_TX | - | Remap only |
| PC11 | Yes | GPIO | USART3_RX | - | Remap only |
| PC12 | Yes | GPIO | USART3_CK | - | Remap only |
| PC13 | No | GPIO | TAMPER-RTC | - | **Onboard LED (active-low)** |
| PC14 | No | GPIO | OSC32_IN | - | 32.768kHz crystal for RTC |
| PC15 | No | GPIO | OSC32_OUT | - | 32.768kHz crystal for RTC |

### Port D Pins

| Pin | 5V Tol | Primary GPIO | Alt Function 1 | Notes |
|-----|--------|--------------|----------------|-------|
| PD0 | Yes | GPIO | OSC_IN | External 8MHz crystal (HSE) |
| PD1 | Yes | GPIO | OSC_OUT | External 8MHz crystal (HSE) |
| PD2 | Yes | GPIO | TIM3_ETR | Only if TIM3 remapped |

## Peripheral Summary

### ADC Channels (12-bit resolution)
- **ADC1 & ADC2**: 16 channels (IN0-IN15)
- Pins: PA0-PA7, PB0-PB1, PC0-PC5
- Shared with timers and other functions

### Timers
- **TIM1**: Advanced timer, 4 channels + 3 complementary, motor control
- **TIM2**: General purpose, 4 channels
- **TIM3**: General purpose, 4 channels
- **TIM4**: General purpose, 4 channels

### Communication
- **USART1**: PA9/PA10 (can remap to PB6/PB7)
- **USART2**: PA2/PA3
- **USART3**: PB10/PB11 (can remap to PC10/PC11)
- **SPI1**: PA4/PA5/PA6/PA7 (can remap to PB3/PB4/PB5)
- **SPI2**: PB12/PB13/PB14/PB15
- **I2C1**: PB6/PB7 (can remap to PB8/PB9)
- **I2C2**: PB10/PB11
- **CAN**: PA11/PA12 or PB8/PB9 (remap)
- **USB**: PA11/PA12 (conflicts with CAN)

### Important Notes

1. **5V Tolerance**: Pins marked "Yes" are 5V tolerant. Others are 3.3V max.

2. **USB vs CAN**: PA11 and PA12 are shared. You can use USB **OR** CAN, not both simultaneously.

3. **JTAG Disabled**: The board library disables JTAG to free PB3, PB4, PA15 for GPIO. SWD (PA13/PA14) remains enabled.

4. **LED Conflict**: PC13 is the onboard LED **AND** TAMPER-RTC. Using RTC tamper detection will affect the LED.

5. **Crystal Pins**:
   - PD0/PD1: 8MHz HSE (main system clock)
   - PC14/PC15: 32.768kHz LSE (RTC clock)

6. **Remapping**: Many peripherals can be remapped to alternate pins using AFIO->MAPR register. See reference manual for details.

7. **ADC Conflicts**: ADC pins can also be used as GPIO or timer channels, but not simultaneously.

## Using Alternate Functions

To use an alternate function:

1. **Enable peripheral clock** (RCC registers)
2. **Configure GPIO pin mode** as `PIN_MODE_AF_PP` or `PIN_MODE_AF_OD`
3. **Configure peripheral** (timer, USART, SPI, etc.)
4. **Enable remap if needed** (AFIO->MAPR)

Example for USART1 TX on PA9:
```c
// Enable clocks
RCC->APB2ENR |= RCC_APB2ENR_USART1EN | RCC_APB2ENR_IOPAEN;

// Configure PA9 as alternate function push-pull
board_gpio_set_mode(PA9, PIN_MODE_AF_PP);

// Configure USART1 (baud rate, enable, etc.)
// ...
```

## See Also

- [README.md](README.md) - Full library documentation
- [bluepill_boardpins.h](bluepill_boardpins.h) - Pin definitions
- [STM32F103 Datasheet](https://www.st.com/resource/en/datasheet/stm32f103c8.pdf)
- [STM32F103 Reference Manual](https://www.st.com/resource/en/reference_manual/cd00171190.pdf)
