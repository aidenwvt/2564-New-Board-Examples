#include "graphics.h"
#include "display.h"

static const uint8_t font5x7[128][5] =
{
    /*   0 */ {0x00,0x00,0x00,0x00,0x00},
    /*   1 */ {0x00,0x00,0x00,0x00,0x00},
    /*   2 */ {0x00,0x00,0x00,0x00,0x00},
    /*   3 */ {0x00,0x00,0x00,0x00,0x00},
    /*   4 */ {0x00,0x00,0x00,0x00,0x00},
    /*   5 */ {0x00,0x00,0x00,0x00,0x00},
    /*   6 */ {0x00,0x00,0x00,0x00,0x00},
    /*   7 */ {0x00,0x00,0x00,0x00,0x00},
    /*   8 */ {0x00,0x00,0x00,0x00,0x00},
    /*   9 */ {0x00,0x00,0x00,0x00,0x00},
    /*  10 */ {0x00,0x00,0x00,0x00,0x00},
    /*  11 */ {0x00,0x00,0x00,0x00,0x00},
    /*  12 */ {0x00,0x00,0x00,0x00,0x00},
    /*  13 */ {0x00,0x00,0x00,0x00,0x00},
    /*  14 */ {0x00,0x00,0x00,0x00,0x00},
    /*  15 */ {0x00,0x00,0x00,0x00,0x00},

    /*  16 */ {0x00,0x00,0x00,0x00,0x00},
    /*  17 */ {0x00,0x00,0x00,0x00,0x00},
    /*  18 */ {0x00,0x00,0x00,0x00,0x00},
    /*  19 */ {0x00,0x00,0x00,0x00,0x00},
    /*  20 */ {0x00,0x00,0x00,0x00,0x00},
    /*  21 */ {0x00,0x00,0x00,0x00,0x00},
    /*  22 */ {0x00,0x00,0x00,0x00,0x00},
    /*  23 */ {0x00,0x00,0x00,0x00,0x00},
    /*  24 */ {0x00,0x00,0x00,0x00,0x00},
    /*  25 */ {0x00,0x00,0x00,0x00,0x00},
    /*  26 */ {0x00,0x00,0x00,0x00,0x00},
    /*  27 */ {0x00,0x00,0x00,0x00,0x00},
    /*  28 */ {0x00,0x00,0x00,0x00,0x00},
    /*  29 */ {0x00,0x00,0x00,0x00,0x00},
    /*  30 */ {0x00,0x00,0x00,0x00,0x00},
    /*  31 */ {0x00,0x00,0x00,0x00,0x00},

    /*  32 ' ' */ {0x00,0x00,0x00,0x00,0x00},
    /*  33 '!' */ {0x00,0x00,0x5F,0x00,0x00},
    /*  34 '"' */ {0x00,0x07,0x00,0x07,0x00},
    /*  35 '#' */ {0x14,0x7F,0x14,0x7F,0x14},
    /*  36 '$' */ {0x24,0x2A,0x7F,0x2A,0x12},
    /*  37 '%' */ {0x23,0x13,0x08,0x64,0x62},
    /*  38 '&' */ {0x36,0x49,0x55,0x22,0x50},
    /*  39 ''' */ {0x00,0x05,0x03,0x00,0x00},
    /*  40 '(' */ {0x00,0x1C,0x22,0x41,0x00},
    /*  41 ')' */ {0x00,0x41,0x22,0x1C,0x00},
    /*  42 '*' */ {0x14,0x08,0x3E,0x08,0x14},
    /*  43 '+' */ {0x08,0x08,0x3E,0x08,0x08},
    /*  44 ',' */ {0x00,0x50,0x30,0x00,0x00},
    /*  45 '-' */ {0x08,0x08,0x08,0x08,0x08},
    /*  46 '.' */ {0x00,0x60,0x60,0x00,0x00},
    /*  47 '/' */ {0x20,0x10,0x08,0x04,0x02},

    /*  48 '0' */ {0x3E,0x51,0x49,0x45,0x3E},
    /*  49 '1' */ {0x00,0x42,0x7F,0x40,0x00},
    /*  50 '2' */ {0x42,0x61,0x51,0x49,0x46},
    /*  51 '3' */ {0x21,0x41,0x45,0x4B,0x31},
    /*  52 '4' */ {0x18,0x14,0x12,0x7F,0x10},
    /*  53 '5' */ {0x27,0x45,0x45,0x45,0x39},
    /*  54 '6' */ {0x3C,0x4A,0x49,0x49,0x30},
    /*  55 '7' */ {0x01,0x71,0x09,0x05,0x03},
    /*  56 '8' */ {0x36,0x49,0x49,0x49,0x36},
    /*  57 '9' */ {0x06,0x49,0x49,0x29,0x1E},

    /*  58 ':' */ {0x00,0x36,0x36,0x00,0x00},
    /*  59 ';' */ {0x00,0x56,0x36,0x00,0x00},
    /*  60 '<' */ {0x08,0x14,0x22,0x41,0x00},
    /*  61 '=' */ {0x14,0x14,0x14,0x14,0x14},
    /*  62 '>' */ {0x41,0x22,0x14,0x08,0x00},
    /*  63 '?' */ {0x02,0x01,0x51,0x09,0x06},
    /*  64 '@' */ {0x3E,0x41,0x5D,0x55,0x1E},

    /*  65 'A' */ {0x7E,0x11,0x11,0x11,0x7E},
    /*  66 'B' */ {0x7F,0x49,0x49,0x49,0x36},
    /*  67 'C' */ {0x3E,0x41,0x41,0x41,0x22},
    /*  68 'D' */ {0x7F,0x41,0x41,0x22,0x1C},
    /*  69 'E' */ {0x7F,0x49,0x49,0x49,0x41},
    /*  70 'F' */ {0x7F,0x09,0x09,0x09,0x01},
    /*  71 'G' */ {0x3E,0x41,0x49,0x49,0x7A},
    /*  72 'H' */ {0x7F,0x08,0x08,0x08,0x7F},
    /*  73 'I' */ {0x00,0x41,0x7F,0x41,0x00},
    /*  74 'J' */ {0x20,0x40,0x41,0x3F,0x01},
    /*  75 'K' */ {0x7F,0x08,0x14,0x22,0x41},
    /*  76 'L' */ {0x7F,0x40,0x40,0x40,0x40},
    /*  77 'M' */ {0x7F,0x02,0x0C,0x02,0x7F},
    /*  78 'N' */ {0x7F,0x04,0x08,0x10,0x7F},
    /*  79 'O' */ {0x3E,0x41,0x41,0x41,0x3E},
    /*  80 'P' */ {0x7F,0x09,0x09,0x09,0x06},
    /*  81 'Q' */ {0x3E,0x41,0x51,0x21,0x5E},
    /*  82 'R' */ {0x7F,0x09,0x19,0x29,0x46},
    /*  83 'S' */ {0x46,0x49,0x49,0x49,0x31},
    /*  84 'T' */ {0x01,0x01,0x7F,0x01,0x01},
    /*  85 'U' */ {0x3F,0x40,0x40,0x40,0x3F},
    /*  86 'V' */ {0x1F,0x20,0x40,0x20,0x1F},
    /*  87 'W' */ {0x3F,0x40,0x38,0x40,0x3F},
    /*  88 'X' */ {0x63,0x14,0x08,0x14,0x63},
    /*  89 'Y' */ {0x07,0x08,0x70,0x08,0x07},
    /*  90 'Z' */ {0x61,0x51,0x49,0x45,0x43},

    /*  91 '[' */ {0x00,0x7F,0x41,0x41,0x00},
    /*  92 '\' */ {0x02,0x04,0x08,0x10,0x20},
    /*  93 ']' */ {0x00,0x41,0x41,0x7F,0x00},
    /*  94 '^' */ {0x04,0x02,0x01,0x02,0x04},
    /*  95 '_' */ {0x40,0x40,0x40,0x40,0x40},
    /*  96 '`' */ {0x00,0x01,0x02,0x00,0x00},

    /*  97 'a' */ {0x20,0x54,0x54,0x54,0x78},
    /*  98 'b' */ {0x7F,0x48,0x44,0x44,0x38},
    /*  99 'c' */ {0x38,0x44,0x44,0x44,0x20},
    /* 100 'd' */ {0x38,0x44,0x44,0x48,0x7F},
    /* 101 'e' */ {0x38,0x54,0x54,0x54,0x18},
    /* 102 'f' */ {0x08,0x7E,0x09,0x01,0x02},
    /* 103 'g' */ {0x0C,0x52,0x52,0x52,0x3E},
    /* 104 'h' */ {0x7F,0x08,0x04,0x04,0x78},
    /* 105 'i' */ {0x00,0x44,0x7D,0x40,0x00},
    /* 106 'j' */ {0x20,0x40,0x44,0x3D,0x00},
    /* 107 'k' */ {0x7F,0x10,0x28,0x44,0x00},
    /* 108 'l' */ {0x00,0x41,0x7F,0x40,0x00},
    /* 109 'm' */ {0x7C,0x04,0x18,0x04,0x78},
    /* 110 'n' */ {0x7C,0x08,0x04,0x04,0x78},
    /* 111 'o' */ {0x38,0x44,0x44,0x44,0x38},
    /* 112 'p' */ {0x7C,0x14,0x14,0x14,0x08},
    /* 113 'q' */ {0x08,0x14,0x14,0x18,0x7C},
    /* 114 'r' */ {0x7C,0x08,0x04,0x04,0x08},
    /* 115 's' */ {0x48,0x54,0x54,0x54,0x20},
    /* 116 't' */ {0x04,0x3F,0x44,0x40,0x20},
    /* 117 'u' */ {0x3C,0x40,0x40,0x20,0x7C},
    /* 118 'v' */ {0x1C,0x20,0x40,0x20,0x1C},
    /* 119 'w' */ {0x3C,0x40,0x30,0x40,0x3C},
    /* 120 'x' */ {0x44,0x28,0x10,0x28,0x44},
    /* 121 'y' */ {0x0C,0x50,0x50,0x50,0x3C},
    /* 122 'z' */ {0x44,0x64,0x54,0x4C,0x44},

    /* 123 '{' */ {0x08,0x36,0x41,0x00,0x00},
    /* 124 '|' */ {0x00,0x00,0x7F,0x00,0x00},
    /* 125 '}' */ {0x00,0x41,0x36,0x08,0x00},
    /* 126 '~' */ {0x08,0x04,0x08,0x04,0x00},

    /* 127 DEL */ {0x00,0x00,0x00,0x00,0x00}
};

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

static const Graphics_Font *currentFont = 0;
static int glyphX, glyphY, glyphW, glyphH, glyphCol, glyphRow;
static uint16_t glyphColor;

void Graphics_SetFont(const Graphics_Font *font)
{
    currentFont = font;
}

static const uint8_t *Graphics_GlyphData(char character)
{
    uint8_t ascii = (uint8_t)character;

    if (ascii < 32 || ascii > 127) ascii = '.';
    return currentFont->data + currentFont->offset[ascii - 32];
}

static void Graphics_GlyphRun(int count, int on)
{
    int n;

    while (count > 0 && glyphRow < glyphH)
    {
        n = glyphW - glyphCol;
        if (n > count) n = count;
        if (on) Graphics_SpanH(glyphX + glyphCol, glyphX + glyphCol + n - 1, glyphY + glyphRow, glyphColor);
        glyphCol += n; count -= n;
        if (glyphCol >= glyphW) { glyphCol = 0; glyphRow++; }
    }
}

static int Graphics_GlyphBit(const uint8_t *data, int i)
{
    return (data[2 + i / 8] >> (7 - i % 8)) & 1;
}

static int Graphics_DrawGlyph(int x, int y, char character, uint16_t color)
{
    const uint8_t *data;
    uint8_t ascii = (uint8_t)character;
    int i, j, n, on;

    if (!currentFont)
    {
        if (ascii < 32 || ascii > 126) return 6;
        for (i = 0; i < 5; i++) for (j = 0; j < 7; j++) if (font5x7[ascii][i] & (1U << j)) Graphics_SpanH(x + i, x + i, y + j, color);
        return 6;
    }

    data = Graphics_GlyphData(character);
    glyphX = x; glyphY = y; glyphW = data[1]; glyphH = currentFont->height;
    glyphCol = glyphRow = 0; glyphColor = color;

    if (currentFont->format == FONT_FMT_PIXEL_RLE)
    {
        for (i = 2; i < data[0]; )
        {
            if (data[i]) { Graphics_GlyphRun(data[i] >> 4, 0); Graphics_GlyphRun(data[i] & 0x0F, 1); i++; }
            else { Graphics_GlyphRun((data[i + 1] & 0x7F) * 8, data[i + 1] >> 7); i += 2; }
        }
    }
    else
    {
        n = (data[0] - 2) * 8;
        for (i = 0; i < n; i = j)
        {
            on = Graphics_GlyphBit(data, i);
            for (j = i; j < n && Graphics_GlyphBit(data, j) == on; j++);
            Graphics_GlyphRun(j - i, on);
        }
    }

    return glyphW;
}

void Graphics_DrawChar(uint16_t x, uint16_t y, char character, uint16_t color)
{
    Graphics_DrawGlyph(x, y, character, color);
}

void Graphics_DrawString(uint16_t x, uint16_t y, const char *string, uint16_t color)
{
    int px = x;

    while (*string) px += Graphics_DrawGlyph(px, y, *string++, color);
}

void Graphics_DrawStringCentered(uint16_t x, uint16_t y, const char *string, uint16_t color)
{
    int px = (int)x - Graphics_GetStringWidth(string) / 2;
    int py = (int)y - (currentFont ? currentFont->baseline : 7) / 2;

    while (*string) px += Graphics_DrawGlyph(px, py, *string++, color);
}

uint16_t Graphics_GetStringWidth(const char *string)
{
    uint16_t width = 0;

    while (*string) width += currentFont ? Graphics_GlyphData(*string++)[1] : (string++, 6);
    return width;
}

uint8_t Graphics_GetFontHeight(void)
{
    return currentFont ? currentFont->height : 8;
}

static uint16_t imagePalette[256];

void Graphics_DrawImage(const Graphics_Image *image, uint16_t x, uint16_t y)
{
    const uint8_t *data = image->pPixel;
    int w = image->xSize, h = image->ySize, bpp = image->bPP & 0x0F, rle = image->bPP >> 4;
    int x2, y2, row, col, run, stride, i, n = image->numColors > 256 ? 256 : image->numColors;
    uint32_t c;

    if (x >= 128 || y >= 128 || w == 0 || h == 0) return;
    x2 = x + w - 1; if (x2 > 127) x2 = 127;
    y2 = y + h - 1; if (y2 > 127) y2 = 127;

    for (i = 0; i < n; i++)
    {
        c = image->pPalette[i];
        imagePalette[i] = ((c >> 8) & 0xF800) | ((c >> 5) & 0x07E0) | ((c >> 3) & 0x001F);
    }

    LCD_SetAddressWindow(x, y, x2, y2);
    LCD_StartWrite();

    if (!rle)
    {
        stride = (w * bpp + 7) / 8;
        for (row = 0; row <= y2 - y; row++, data += stride)
            for (col = 0; col <= x2 - x; col++)
                LCD_WritePixel(imagePalette[(data[col * bpp / 8] >> (8 - bpp - col * bpp % 8)) & ((1 << bpp) - 1)]);
    }
    else
    {
        row = col = 0;
        while (row <= y2 - y)
        {
            if (rle == 8) { run = data[0] + 1; c = data[1]; data += 2; }
            else if (rle == 7) { run = (data[0] >> 1) + 1; c = data[0] & 0x01; data++; }
            else { run = (data[0] >> 4) + 1; c = data[0] & 0x0F; data++; }
            for (; run && row <= y2 - y; run--)
            {
                if (col <= x2 - x) LCD_WritePixel(imagePalette[c]);
                if (++col == w) { col = 0; row++; }
            }
        }
    }

    LCD_EndWrite();
}