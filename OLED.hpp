#ifndef OLED_HPP
#define OLED_HPP

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SW      128        // Screen width
#define SH      64         // Screen height
#define SDA     5          // GPIO pin used for SDA
#define SCL     4          // GPIO pin used for SCL
#define ADDR    0x3C       // Memory address for OLED screen
#define FRAME   50         // Frame duration

#endif
