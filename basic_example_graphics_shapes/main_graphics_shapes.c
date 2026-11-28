#include <ti/driverlib/driverlib.h>
#include "GraphicsLib/graphics.h"
#include "GraphicsLib/display.h"

#define FOREGROUND_COLOR GRAPHICS_YELLOW

int main(void) {
    Graphics_Init();

    Graphics_DrawRectangle(0, 0, 63, 127, FOREGROUND_COLOR);
    Graphics_DrawLine(0, 0, 127, 127, FOREGROUND_COLOR);
    Graphics_FillCircle(63, 63, 30, FOREGROUND_COLOR);
}