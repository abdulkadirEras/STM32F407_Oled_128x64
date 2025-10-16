/**
 * This Library is written and optimized by Olivier Van den Eede(4ilo) in 2016
 * for Stm32 Uc and HAL-i2c lib's.
 *
 * To use this library with ssd1306 oled display you will need to customize the defines below.
 *
 * This library uses 2 extra files (fonts.c/h).
 * In this files are 3 different fonts you can use:
 *     - Font_7x10
 *     - Font_11x18
 *     - Font_16x26
 *
 */

#ifndef _SSD1306_H
#define _SSD1306_H

#include "stm32f4xx_hal.h"
#include "fonts.h"

// I2c address
#ifndef SSD1306_I2C_ADDR
#define SSD1306_I2C_ADDR        0x3c
#endif // SSD1306_I2C_ADDR

// SSD1306 width in pixels
#ifndef SSD1306_WIDTH
#define SSD1306_WIDTH           128
#endif // SSD1306_WIDTH

// SSD1306 LCD height in pixels
#ifndef SSD1306_HEIGHT
#define SSD1306_HEIGHT          64
#endif // SSD1306_HEIGHT


//
//  Enumeration for screen colors
//
typedef enum {
    Black = 0x00,   // Black color, no pixel
    White = 0x01,   // Pixel is set. Color depends on LCD
} SSD1306_COLOR;

//
//  Struct to store transformations
//
typedef struct {
    uint16_t CurrentX;
    uint16_t CurrentY;
    uint8_t Inverted;
    uint8_t Initialized;
} SSD1306_t;

//
//  Function definitions
//

uint8_t ssd1306_Init(I2C_HandleTypeDef *hi2c);
void ssd1306_EkraniGuncelle(I2C_HandleTypeDef *hi2c);
void ssd1306_EkraniBoya(SSD1306_COLOR color);
void ssd1306_PixelCiz(uint8_t x, uint8_t y, SSD1306_COLOR color);
char ssd1306_CharYaz(char ch, FontDef Font, SSD1306_COLOR color);
char ssd1306_StringYaz(char* str, FontDef Font, SSD1306_COLOR color);
void ssd1306_CursoruAyarla(uint8_t x, uint8_t y);
void ssd1306_CizileninRenkleriniTersCevir(void);

//DENEME

void ssd1306_SagaKaydir(I2C_HandleTypeDef *hi2c,uint8_t start_row, uint8_t end_row);
void ssd1306_SolaKaydir(I2C_HandleTypeDef *hi2c,uint8_t start_row, uint8_t end_row);
void ssd1306_SagCaprazKaydir(I2C_HandleTypeDef *hi2c,uint8_t start_row, uint8_t end_row);
void ssd1306_SolCaprazKaydir(I2C_HandleTypeDef *hi2c,uint8_t start_row, uint8_t end_row);
void ssd1306_KaydirmayiDurdur(I2C_HandleTypeDef *hi2c);
void ssd1306_EkranRenginiTersle (I2C_HandleTypeDef *hi2c,int i);
void ssd1306_BitmapCiz(int16_t x, int16_t y, const unsigned char* bitmap, int16_t w, int16_t h, uint16_t color);
void ssd1306_EkraniTemizle (I2C_HandleTypeDef *hi2c);
void ssd1306_OlediAc(I2C_HandleTypeDef *hi2c);
void ssd1306_OlediKapat(I2C_HandleTypeDef *hi2c) ;

//DENEME2
void ssd1306_CizgiCiz(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, SSD1306_COLOR c);

#endif  // _SSD1306_H
