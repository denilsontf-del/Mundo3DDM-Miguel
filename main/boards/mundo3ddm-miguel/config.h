#pragma once
#include <driver/gpio.h>

// Provisional GPIO map for the ESP32-S3 Super Mini N4R2 (4 MB flash / 2 MB quad PSRAM).
// Confirm actual board pinout and module voltage before wiring.
#define MIGUEL_LCD_WIDTH 240
#define MIGUEL_LCD_HEIGHT 240
#define MIGUEL_LCD_MOSI GPIO_NUM_11
#define MIGUEL_LCD_SCLK GPIO_NUM_12
#define MIGUEL_LCD_CS GPIO_NUM_10
#define MIGUEL_LCD_DC GPIO_NUM_9
#define MIGUEL_LCD_RST GPIO_NUM_14
#define MIGUEL_IMU_SDA GPIO_NUM_17
#define MIGUEL_IMU_SCL GPIO_NUM_18
#define MIGUEL_MIC_WS GPIO_NUM_4
#define MIGUEL_MIC_SCK GPIO_NUM_5
#define MIGUEL_MIC_DIN GPIO_NUM_6
#define MIGUEL_SPK_DOUT GPIO_NUM_7
#define MIGUEL_SPK_BCLK GPIO_NUM_15
#define MIGUEL_SPK_WS GPIO_NUM_16
#define MIGUEL_BOOT_BUTTON GPIO_NUM_0
#define MIGUEL_MIC_RATE 16000
#define MIGUEL_SPK_RATE 24000

// Provisional sensor mounting: +Y up, +X sideways, +Z toward face.
// Signed axis indices +/-1(X), +/-2(Y), +/-3(Z); verify on assembled prototype.
#define MIGUEL_IMU_UP_AXIS 2
#define MIGUEL_IMU_SIDE_AXIS 1
#define MIGUEL_IMU_FACE_AXIS 3
