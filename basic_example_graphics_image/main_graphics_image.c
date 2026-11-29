#include <ti/driverlib/driverlib.h>
#include "GraphicsLib/graphics.h"
#include "GraphicsLib/display.h"

extern const Graphics_Image max8BPP_UNCOMP;

int main(void)
{
    Graphics_Init();
    Graphics_DrawImage(&max8BPP_UNCOMP, 0, 0);
    while (1);
}