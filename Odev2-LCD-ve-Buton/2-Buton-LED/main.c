#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

#define KIRMIZI_LED    GPIO_PIN_1
#define SW1            GPIO_PIN_4
#define SW2            GPIO_PIN_0

#define ADIM_MS        100
#define MIN_MS         100
#define MAX_MS         2000

volatile uint32_t sure_ms = 500;

void bekle_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); }

void Butonlari_Kontrol_Et(void)  // SW1: sure_ms += ADIM_MS, SW2: sure_ms -= ADIM_MS
{
    static uint8_t sw1_sayac = 0, sw2_sayac = 0;
    static bool sw1_basildi = false, sw2_basildi = false;

    // 10 ms arayla iki okuma = yaklasik 20 ms debounce
    if (GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0) {
        if (sw1_sayac < 2) sw1_sayac++;
        if (sw1_sayac == 2 && !sw1_basildi) {
            sw1_basildi = true;
            if (sure_ms < MAX_MS) sure_ms += ADIM_MS;
        }
    } else {
        if (sw1_sayac > 0) sw1_sayac--;
        if (sw1_sayac == 0) sw1_basildi = false;
    }

    if (GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0) {
        if (sw2_sayac < 2) sw2_sayac++;
        if (sw2_sayac == 2 && !sw2_basildi) {
            sw2_basildi = true;
            if (sure_ms > MIN_MS) sure_ms -= ADIM_MS;
        }
    } else {
        if (sw2_sayac > 0) sw2_sayac--;
        if (sw2_sayac == 0) sw2_basildi = false;
    }
}

void Bekle_ve_Dinle(uint32_t ms) // beklerken her 10 ms'de butonlari kontrol eder
{
    uint32_t i;
    for (i = 0; i < ms; i += 10) {
        bekle_ms(10);
        Butonlari_Kontrol_Et();
    }
}

int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN); // 40 MHz
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}

    // PF0 kilidini ac
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= SW2;
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0;

    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, KIRMIZI_LED);
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, SW1 | SW2);
    GPIOPadConfigSet(GPIO_PORTF_BASE, SW1 | SW2, GPIO_STRENGTH_2MA,
                     GPIO_PIN_TYPE_STD_WPU);

    while (1) {
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED);
        Bekle_ve_Dinle(sure_ms);
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, 0);
        Bekle_ve_Dinle(sure_ms);
    }
}
