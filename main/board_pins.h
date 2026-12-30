#pragma once

/*
 * LILYGO T-Embed CC1101 Plus board reference.
 * Keep pin definitions centralized and validate against the exact PCB revision
 * before enabling peripherals. Some published pin tables contain overlaps.
 */

#define DOTCH1R_PIN_DISPLAY_BL       21
#define DOTCH1R_PIN_DISPLAY_DC       16
#define DOTCH1R_PIN_DISPLAY_CS       41
#define DOTCH1R_PIN_DISPLAY_SCLK     11
#define DOTCH1R_PIN_DISPLAY_MOSI      9
#define DOTCH1R_PIN_DISPLAY_MISO     10
#define DOTCH1R_PIN_DISPLAY_RST      40

#define DOTCH1R_PIN_SD_CS            13
#define DOTCH1R_PIN_CC1101_CS        12
#define DOTCH1R_PIN_CC1101_GDO0       3
#define DOTCH1R_PIN_CC1101_GDO2      38

#define DOTCH1R_PIN_IR_RX             1
#define DOTCH1R_PIN_IR_ENABLE         2
#define DOTCH1R_PIN_RGB_LED           14

#define DOTCH1R_PIN_ENCODER_A         4
#define DOTCH1R_PIN_ENCODER_B         5
#define DOTCH1R_PIN_ENCODER_BUTTON    0
#define DOTCH1R_PIN_AUX_BUTTON        6

#define DOTCH1R_PIN_NFC_SDA           8
#define DOTCH1R_PIN_NFC_SCL          18
#define DOTCH1R_PIN_NFC_RESET        45
#define DOTCH1R_PIN_NFC_IRQ          17

#define DOTCH1R_PIN_MIC_DATA         42
#define DOTCH1R_PIN_MIC_CLK          39
#define DOTCH1R_PIN_SPEAKER_BCLK     46
#define DOTCH1R_PIN_SPEAKER_WCLK     40
#define DOTCH1R_PIN_SPEAKER_DOUT      7

#define DOTCH1R_PIN_QWIIC_SDA         8
#define DOTCH1R_PIN_QWIIC_SCL        18
#define DOTCH1R_PIN_UART_TX          43
#define DOTCH1R_PIN_UART_RX          44

/*
 * Known documentation overlaps:
 * - GPIO40 appears as display reset and speaker WCLK.
 * - GPIO4 appears as encoder A and battery-voltage sensing.
 * Do not initialize both functions until the exact board revision is verified.
 */
