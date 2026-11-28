#include <ti/driverlib/driverlib.h>
#include "GraphicsLib/display.h"
#include "GraphicsLib/graphics.h"

int main(void)
{
    Graphics_Init();

    // Fonts are defined as g_sFont[name][size][b if bold][i if italic]
    // Cm       - Computer Modern (serif)        sizes 12-48, b, i
    // Cmss     - Computer Modern Sans Serif     sizes 12-48, b, i
    // Cmsc     - Computer Modern Small Caps     sizes 12-48
    // Cmtt     - Computer Modern Typewriter     sizes 12-48 (monospaced)
    // Fixed6x8 - fixed 6x8 pixel font           (no additions)

    //Graphics_SetFont(&g_sFontCm14);
    Graphics_DrawString(0, 0, "longest-text-possible", GRAPHICS_WHITE);

    Graphics_SetFont(&g_sFontCm12); // Switch to font size 12 to fit more
    Graphics_DrawString(0, 14, "small font to fit more!", GRAPHICS_WHITE);

    const char example_text[] = "Go Hokies";

    Graphics_SetFont(&g_sFontCmss14);
    Graphics_DrawString(0, 40, example_text, GRAPHICS_WHITE);
    Graphics_SetFont(&g_sFontCmss20b); // Same font, but now size 20 and bold
    Graphics_DrawString(0, 54, example_text, GRAPHICS_WHITE);

    Graphics_SetFont(&g_sFontCmtt30);
    Graphics_DrawString(0, 80, example_text, GRAPHICS_WHITE);
    /* Draw background color over font to clear it.
     * Debug the project to see this better */
    Graphics_DrawString(0, 80, example_text, GRAPHICS_BLACK);
}
