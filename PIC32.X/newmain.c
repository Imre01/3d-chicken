
#include <xc.h>
#include <stdint.h>

#include "CONFIG.h"
#include "DELAY.h"
#include "SPI.h"
#include "ILI9341.h"
#include "FONT.h"
#include "BROWSER_UI.h"
#include "CHICKEN_TEXTURED_DEMO.h"

int main(void)
{
    InitPorts();
    Init_Spi();

    INTCONbits.MVEC = 1u;
    __builtin_enable_interrupts();

    TFT_init();
    ChickenDemo_Run();

    while(1) {}
}
