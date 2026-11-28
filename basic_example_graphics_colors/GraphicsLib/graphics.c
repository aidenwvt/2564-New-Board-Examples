#include "graphics.h"
#include "display.h"

void Graphics_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    if (x >= 128 || y >= 128)
    {
        return;
    }

    LCD_SetAddressWindow(x, y, x, y);

    LCD_StartWrite();

    LCD_WritePixel(color);

    LCD_EndWrite();
}

void Graphics_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    int16_t dx = (x2 > x1) ? (x2 - x1) : (x1 - x2);
    int16_t dy = (y2 > y1) ? (y2 - y1) : (y1 - y2);
    int16_t sx = (x1 < x2) ? 1 : -1;
    int16_t sy = (y1 < y2) ? 1 : -1;
    int16_t error = dx - dy;
    int16_t error2;

    while (1)
    {
        Graphics_DrawPixel(x1, y1, color);

        if (x1 == x2 && y1 == y2)
        {
            break;
        }

        error2 = 2 * error;

        if (error2 > -dy)
        {
            error -= dy;
            x1 += sx;
        }

        if (error2 < dx)
        {
            error += dx;
            y1 += sy;
        }
    }
}

void Graphics_DrawLineH(uint16_t x1, uint16_t x2, uint16_t y, uint16_t color)
{
    uint16_t temp, i;

    if (x1 > x2) { temp = x1; x1 = x2; x2 = temp; }
    if (x1 >= 128 || y >= 128) return;
    if (x2 >= 128) x2 = 127;

    LCD_SetAddressWindow(x1, y, x2, y);
    LCD_StartWrite();
    for (i = x1; i <= x2; i++) LCD_WritePixel(color);
    LCD_EndWrite();
}

void Graphics_DrawLineV(uint16_t x, uint16_t y1, uint16_t y2, uint16_t color)
{
    uint16_t temp, i;

    if (y1 > y2) { temp = y1; y1 = y2; y2 = temp; }
    if (x >= 128 || y1 >= 128) return;
    if (y2 >= 128) y2 = 127;

    LCD_SetAddressWindow(x, y1, x, y2);
    LCD_StartWrite();
    for (i = y1; i <= y2; i++) LCD_WritePixel(color);
    LCD_EndWrite();
}

static void Graphics_SpanH(int x1, int x2, int y, uint16_t color)
{
    if (y < 0 || y > 127 || x2 < 0 || x1 > 127) return;
    Graphics_DrawLineH(x1 < 0 ? 0 : x1, x2, y, color);
}

void Graphics_DrawRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    Graphics_DrawLineH(x1, x2, y1, color);
    Graphics_DrawLineH(x1, x2, y2, color);
    Graphics_DrawLineV(x1, y1, y2, color);
    Graphics_DrawLineV(x2, y1, y2, color);
}

void Graphics_FillRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    uint16_t temp;
    uint32_t i, n;

    if (x1 > x2) { temp = x1; x1 = x2; x2 = temp; }
    if (y1 > y2) { temp = y1; y1 = y2; y2 = temp; }
    if (x1 >= 128 || y1 >= 128) return;
    if (x2 >= 128) x2 = 127;
    if (y2 >= 128) y2 = 127;

    n = (uint32_t)(x2 - x1 + 1) * (y2 - y1 + 1);
    LCD_SetAddressWindow(x1, y1, x2, y2);
    LCD_StartWrite();
    for (i = 0; i < n; i++) LCD_WritePixel(color);
    LCD_EndWrite();
}

void Graphics_DrawCircle(uint16_t x, uint16_t y, uint16_t radius, uint16_t color)
{
    int a = 0, b = radius, d = 3 - 2 * (int)radius;

    while (a <= b)
    {
        Graphics_DrawPixel(x + a, y + b, color); Graphics_DrawPixel(x - a, y + b, color);
        Graphics_DrawPixel(x + a, y - b, color); Graphics_DrawPixel(x - a, y - b, color);
        Graphics_DrawPixel(x + b, y + a, color); Graphics_DrawPixel(x - b, y + a, color);
        Graphics_DrawPixel(x + b, y - a, color); Graphics_DrawPixel(x - b, y - a, color);
        if (d < 0) d += 4 * a + 6; else { d += 4 * (a - b) + 10; b--; }
        a++;
    }
}

void Graphics_FillCircle(uint16_t x, uint16_t y, uint16_t radius, uint16_t color)
{
    int a = 0, b = radius, d = 3 - 2 * (int)radius;

    while (a <= b)
    {
        Graphics_SpanH(x - b, x + b, y + a, color);
        Graphics_SpanH(x - b, x + b, y - a, color);
        Graphics_SpanH(x - a, x + a, y + b, color);
        Graphics_SpanH(x - a, x + a, y - b, color);
        if (d < 0) d += 4 * a + 6; else { d += 4 * (a - b) + 10; b--; }
        a++;
    }
}

void Graphics_FillScreen(uint16_t color)
{
    uint32_t i;

    LCD_SetAddressWindow(0, 0, 127, 127);

    LCD_StartWrite();

    for (i = 0; i < 16384UL; i++)
    {
        LCD_WritePixel(color);
    }

    LCD_EndWrite();
}

void Graphics_DrawChar(uint16_t x, uint16_t y, char character, uint16_t color)
{
    uint8_t column;
    uint8_t row;
    uint8_t ascii;

    ascii = (uint8_t)character;

    if (ascii < 32 || ascii > 126)
    {
        return;
    }

    for (column = 0; column < 5; column++)
    {
        for (row = 0; row < 7; row++)
        {
            if (font5x7[ascii][column] & (1U << row))
            {
                Graphics_DrawPixel(x + column, y + row, color);
            }
        }
    }
}

void Graphics_DrawString(uint16_t x, uint16_t y, const char *string, uint16_t color)
{
    while (*string)
    {
        Graphics_DrawChar(x, y, *string, color);
        x += 6;
        string++;
    }
}