#include "ssd1306.h"


// Screenbuffer
static uint8_t SSD1306_Buffer[SSD1306_WIDTH * SSD1306_HEIGHT / 8];

// Screen object
static SSD1306_t SSD1306;


#define SSD1306_RIGHT_HORIZONTAL_SCROLL              0x26
#define SSD1306_LEFT_HORIZONTAL_SCROLL               0x27
#define SSD1306_VERTICAL_AND_RIGHT_HORIZONTAL_SCROLL 0x29
#define SSD1306_VERTICAL_AND_LEFT_HORIZONTAL_SCROLL  0x2A
#define SSD1306_DEACTIVATE_SCROLL                    0x2E // Stop scroll
#define SSD1306_ACTIVATE_SCROLL                      0x2F // Start scroll
#define SSD1306_SET_VERTICAL_SCROLL_AREA             0xA3 // Set scroll range

#define SSD1306_NORMALDISPLAY       0xA6
#define SSD1306_INVERTDISPLAY       0xA7

//
//  Send a byte to the command register
//
static uint8_t ssd1306_WriteCommand(I2C_HandleTypeDef *hi2c, uint8_t command)
{
    return HAL_I2C_Mem_Write(hi2c, SSD1306_I2C_ADDR, 0x00, 1, &command, 1, 10);
}

void ssd1306_SagaKaydir(I2C_HandleTypeDef *hi2c,uint8_t start_row, uint8_t end_row)
{
	ssd1306_WriteCommand(hi2c, SSD1306_RIGHT_HORIZONTAL_SCROLL);  // send 0x26
	ssd1306_WriteCommand(hi2c,0x00);  // send dummy
	ssd1306_WriteCommand(hi2c,start_row);  // start page address
	ssd1306_WriteCommand(hi2c,0X00);  // time interval 5 frames
	ssd1306_WriteCommand(hi2c,end_row);  // end page address
	ssd1306_WriteCommand(hi2c,0X00);
	ssd1306_WriteCommand(hi2c,0XFF);
	ssd1306_WriteCommand(hi2c,SSD1306_ACTIVATE_SCROLL); // start scroll
}

void ssd1306_SolaKaydir(I2C_HandleTypeDef *hi2c,uint8_t start_row, uint8_t end_row)
{
	ssd1306_WriteCommand(hi2c,SSD1306_LEFT_HORIZONTAL_SCROLL);  // send 0x26
	ssd1306_WriteCommand(hi2c,0x00);  // send dummy
	ssd1306_WriteCommand(hi2c,start_row);  // start page address
	ssd1306_WriteCommand(hi2c,0X00);  // time interval 5 frames
	ssd1306_WriteCommand(hi2c,end_row);  // end page address
	ssd1306_WriteCommand(hi2c,0X00);
	ssd1306_WriteCommand(hi2c,0XFF);
	ssd1306_WriteCommand(hi2c,SSD1306_ACTIVATE_SCROLL); // start scroll
}

void ssd1306_SagCaprazKaydir(I2C_HandleTypeDef *hi2c,uint8_t start_row, uint8_t end_row)
{
	ssd1306_WriteCommand(hi2c,SSD1306_SET_VERTICAL_SCROLL_AREA);  // sect the area
	ssd1306_WriteCommand(hi2c,0x00);   // write dummy
	ssd1306_WriteCommand(hi2c,SSD1306_HEIGHT);

	ssd1306_WriteCommand(hi2c,SSD1306_VERTICAL_AND_RIGHT_HORIZONTAL_SCROLL);
	ssd1306_WriteCommand(hi2c,0x00);
	ssd1306_WriteCommand(hi2c,start_row);
	ssd1306_WriteCommand(hi2c,0X00);
	ssd1306_WriteCommand(hi2c,end_row);
	ssd1306_WriteCommand(hi2c,0x01);
	ssd1306_WriteCommand(hi2c,SSD1306_ACTIVATE_SCROLL);
}

void ssd1306_SolCaprazKaydir(I2C_HandleTypeDef *hi2c,uint8_t start_row, uint8_t end_row)
{
	ssd1306_WriteCommand(hi2c,SSD1306_SET_VERTICAL_SCROLL_AREA);  // sect the area
	ssd1306_WriteCommand(hi2c,0x00);   // write dummy
	ssd1306_WriteCommand(hi2c,SSD1306_HEIGHT);

	ssd1306_WriteCommand(hi2c,SSD1306_VERTICAL_AND_LEFT_HORIZONTAL_SCROLL);
	ssd1306_WriteCommand(hi2c,0x00);
	ssd1306_WriteCommand(hi2c,start_row);
	ssd1306_WriteCommand(hi2c,0X00);
	ssd1306_WriteCommand(hi2c,end_row);
	ssd1306_WriteCommand(hi2c,0x01);
	ssd1306_WriteCommand(hi2c,SSD1306_ACTIVATE_SCROLL);
}

void ssd1306_KaydirmayiDurdur(I2C_HandleTypeDef *hi2c)
{
	ssd1306_WriteCommand(hi2c,SSD1306_DEACTIVATE_SCROLL);
}

void ssd1306_EkranRenginiTersle (I2C_HandleTypeDef *hi2c,int i)
{
  if (i) ssd1306_WriteCommand(hi2c,SSD1306_INVERTDISPLAY);

  else ssd1306_WriteCommand(hi2c,SSD1306_NORMALDISPLAY);

}


void ssd1306_BitmapCiz(int16_t x, int16_t y, const unsigned char* bitmap, int16_t w, int16_t h, uint16_t color)
{

    int16_t byteWidth = (w + 7) / 8; // Bitmap scanline pad = whole byte
    uint8_t byte = 0;

    for(int16_t j=0; j<h; j++, y++)
    {
        for(int16_t i=0; i<w; i++)
        {
            if(i & 7)
            {
               byte <<= 1;
            }
            else
            {
               byte = (*(const unsigned char *)(&bitmap[j * byteWidth + i / 8]));
            }
            if(byte & 0x80) ssd1306_PixelCiz(x+i, y, color);
        }
    }
}

void ssd1306_EkraniTemizle (I2C_HandleTypeDef *hi2c)
{
	ssd1306_EkraniBoya(0);
	ssd1306_EkraniGuncelle(hi2c);
}


void ssd1306_OlediAc(I2C_HandleTypeDef *hi2c)
{
	ssd1306_WriteCommand(hi2c,0x8D);
	ssd1306_WriteCommand(hi2c,0x14);
	ssd1306_WriteCommand(hi2c,0xAF);
}

void ssd1306_OlediKapat(I2C_HandleTypeDef *hi2c)
{
	ssd1306_WriteCommand(hi2c,0x8D);
	ssd1306_WriteCommand(hi2c,0x10);
	ssd1306_WriteCommand(hi2c,0xAE);
}

void ssd1306_CizgiCiz(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, SSD1306_COLOR c) {
	int16_t dx, dy, sx, sy, err, e2, i, tmp;

	/* Check for overflow */
	if (x0 >= SSD1306_WIDTH) {
		x0 = SSD1306_WIDTH - 1;
	}
	if (x1 >= SSD1306_WIDTH) {
		x1 = SSD1306_WIDTH - 1;
	}
	if (y0 >= SSD1306_HEIGHT) {
		y0 = SSD1306_HEIGHT - 1;
	}
	if (y1 >= SSD1306_HEIGHT) {
		y1 = SSD1306_HEIGHT - 1;
	}

	dx = (x0 < x1) ? (x1 - x0) : (x0 - x1);
	dy = (y0 < y1) ? (y1 - y0) : (y0 - y1);
	sx = (x0 < x1) ? 1 : -1;
	sy = (y0 < y1) ? 1 : -1;
	err = ((dx > dy) ? dx : -dy) / 2;

	if (dx == 0) {
		if (y1 < y0) {
			tmp = y1;
			y1 = y0;
			y0 = tmp;
		}

		if (x1 < x0) {
			tmp = x1;
			x1 = x0;
			x0 = tmp;
		}

		/* Vertical line */
		for (i = y0; i <= y1; i++) {
			ssd1306_PixelCiz(x0, i, c);
		}

		/* Return from function */
		return;
	}

	if (dy == 0) {
		if (y1 < y0) {
			tmp = y1;
			y1 = y0;
			y0 = tmp;
		}

		if (x1 < x0) {
			tmp = x1;
			x1 = x0;
			x0 = tmp;
		}

		/* Horizontal line */
		for (i = x0; i <= x1; i++) {
			ssd1306_PixelCiz(i, y0, c);
		}

		/* Return from function */
		return;
	}

	while (1) {
		ssd1306_PixelCiz(x0, y0, c);
		if (x0 == x1 && y0 == y1) {
			break;
		}
		e2 = err;
		if (e2 > -dx) {
			err -= dy;
			x0 += sx;
		}
		if (e2 < dy) {
			err += dx;
			y0 += sy;
		}
	}
}

//
//  Initialize the oled screen
//
uint8_t ssd1306_Init(I2C_HandleTypeDef *hi2c)
{
    // Wait for the screen to boot
    HAL_Delay(100);
    int status = 0;

    // Init LCD
    status += ssd1306_WriteCommand(hi2c, 0xAE);   // Display off
    status += ssd1306_WriteCommand(hi2c, 0x20);   // Set Memory Addressing Mode
    status += ssd1306_WriteCommand(hi2c, 0x10);   // 00,Horizontal Addressing Mode;01,Vertical Addressing Mode;10,Page Addressing Mode (RESET);11,Invalid
    status += ssd1306_WriteCommand(hi2c, 0xB0);   // Set Page Start Address for Page Addressing Mode,0-7
    status += ssd1306_WriteCommand(hi2c, 0xC8);   // Set COM Output Scan Direction
    status += ssd1306_WriteCommand(hi2c, 0x00);   // Set low column address
    status += ssd1306_WriteCommand(hi2c, 0x10);   // Set high column address
    status += ssd1306_WriteCommand(hi2c, 0x40);   // Set start line address
    status += ssd1306_WriteCommand(hi2c, 0x81);   // set contrast control register
    status += ssd1306_WriteCommand(hi2c, 0xFF);
    status += ssd1306_WriteCommand(hi2c, 0xA1);   // Set segment re-map 0 to 127
    status += ssd1306_WriteCommand(hi2c, 0xA6);   // Set normal display

    status += ssd1306_WriteCommand(hi2c, 0xA8);   // Set multiplex ratio(1 to 64)
    status += ssd1306_WriteCommand(hi2c, SSD1306_HEIGHT - 1);

    status += ssd1306_WriteCommand(hi2c, 0xA4);   // 0xa4,Output follows RAM content;0xa5,Output ignores RAM content
    status += ssd1306_WriteCommand(hi2c, 0xD3);   // Set display offset
    status += ssd1306_WriteCommand(hi2c, 0x00);   // No offset
    status += ssd1306_WriteCommand(hi2c, 0xD5);   // Set display clock divide ratio/oscillator frequency
    status += ssd1306_WriteCommand(hi2c, 0xF0);   // Set divide ratio
    status += ssd1306_WriteCommand(hi2c, 0xD9);   // Set pre-charge period
    status += ssd1306_WriteCommand(hi2c, 0x22);

    status += ssd1306_WriteCommand(hi2c, 0xDA);   // Set com pins hardware configuration
#ifdef SSD1306_COM_LR_REMAP
    status += ssd1306_WriteCommand(hi2c, 0x32);   // Enable COM left/right remap
#else
    status += ssd1306_WriteCommand(hi2c, 0x12);   // Do not use COM left/right remap
#endif // SSD1306_COM_LR_REMAP

    status += ssd1306_WriteCommand(hi2c, 0xDB);   // Set vcomh
    status += ssd1306_WriteCommand(hi2c, 0x20);   // 0x20,0.77xVcc
    status += ssd1306_WriteCommand(hi2c, 0x8D);   // Set DC-DC enable
    status += ssd1306_WriteCommand(hi2c, 0x14);   //
    status += ssd1306_WriteCommand(hi2c, 0xAF);   // Turn on SSD1306 panel

    if (status != 0) {
        return 1;
    }

    // Clear screen
    ssd1306_EkraniBoya(Black);

    // Flush buffer to screen
    ssd1306_EkraniGuncelle(hi2c);

    // Set default values for screen object
    SSD1306.CurrentX = 0;
    SSD1306.CurrentY = 0;

    SSD1306.Initialized = 1;

    return 0;
}

//
// Tüm ekranı verilen renkle doldurun (Fill the whole screen with the given color)
//
void ssd1306_EkraniBoya(SSD1306_COLOR color)
{
    // Fill screenbuffer with a constant value (color)
    uint32_t i;

    for(i = 0; i < sizeof(SSD1306_Buffer); i++)
    {
        SSD1306_Buffer[i] = (color == Black) ? 0x00 : 0xFF;
    }
}

//
//  Write the screenbuffer with changed to the screen
//
void ssd1306_EkraniGuncelle(I2C_HandleTypeDef *hi2c)
{
    uint8_t i;

    for (i = 0; i < 8; i++) {
        ssd1306_WriteCommand(hi2c, 0xB0 + i);
        ssd1306_WriteCommand(hi2c, 0x00);
        ssd1306_WriteCommand(hi2c, 0x10);

        HAL_I2C_Mem_Write(hi2c, SSD1306_I2C_ADDR, 0x40, 1, &SSD1306_Buffer[SSD1306_WIDTH * i], SSD1306_WIDTH, 100);
    }
}

//
//  Draw one pixel in the screenbuffer
//  X => X Coordinate
//  Y => Y Coordinate
//  color => Pixel color
//
void ssd1306_PixelCiz(uint8_t x, uint8_t y, SSD1306_COLOR color)
{
    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT)
    {
        // Don't write outside the buffer
        return;
    }

    // Check if pixel should be inverted
    if (SSD1306.Inverted)
    {
        color = (SSD1306_COLOR)!color;
    }

    // Draw in the correct color
    if (color == White)
    {
        SSD1306_Buffer[x + (y / 8) * SSD1306_WIDTH] |= 1 << (y % 8);
    }
    else
    {
        SSD1306_Buffer[x + (y / 8) * SSD1306_WIDTH] &= ~(1 << (y % 8));
    }
}


//
//  Draw 1 char to the screen buffer
//  ch      => Character to write
//  Font    => Font to use
//  color   => Black or White
//
char ssd1306_CharYaz(char ch, FontDef Font, SSD1306_COLOR color)
{
    uint32_t i, b, j;

    // Check remaining space on current line
    if (SSD1306_WIDTH <= (SSD1306.CurrentX + Font.FontWidth) ||
        SSD1306_HEIGHT <= (SSD1306.CurrentY + Font.FontHeight))
    {
        // Not enough space on current line
        return 0;
    }

    // Translate font to screenbuffer
    for (i = 0; i < Font.FontHeight; i++)
    {
        b = Font.data[(ch - 32) * Font.FontHeight + i];
        for (j = 0; j < Font.FontWidth; j++)
        {
            if ((b << j) & 0x8000)
            {
                ssd1306_PixelCiz(SSD1306.CurrentX + j, (SSD1306.CurrentY + i), (SSD1306_COLOR) color);
            }
            else
            {
                ssd1306_PixelCiz(SSD1306.CurrentX + j, (SSD1306.CurrentY + i), (SSD1306_COLOR)!color);
            }
        }
    }

    // The current space is now taken
    SSD1306.CurrentX += Font.FontWidth;

    // Return written char for validation
    return ch;
}

//
//  Write full string to screenbuffer
//
char ssd1306_StringYaz(char* str, FontDef Font, SSD1306_COLOR color)
{
    // Write until null-byte
    while (*str)
    {
        if (ssd1306_CharYaz(*str, Font, color) != *str)
        {
            // Char could not be written
            return *str;
        }

        // Next char
        str++;
    }

    // Everything ok
    return *str;
}

//
//  Invert background/foreground colors
//
void ssd1306_CizileninRenkleriniTersCevir(void)
{
    SSD1306.Inverted = !SSD1306.Inverted;
}

//
//  Set cursor position
//
void ssd1306_CursoruAyarla(uint8_t x, uint8_t y)
{
    SSD1306.CurrentX = x;
    SSD1306.CurrentY = y;
}
