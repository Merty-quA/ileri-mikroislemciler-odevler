#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

#define LCD_PORT       GPIO_PORTB_BASE
#define LCD_RS         GPIO_PIN_0
#define LCD_E          GPIO_PIN_1
#define LCD_DATA       (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

#define KIRMIZI_LED    GPIO_PIN_1
#define SW1            GPIO_PIN_4
#define SW2            GPIO_PIN_0

#define ADIM_MS        100
#define MIN_MS         100
#define MAX_MS         2000

volatile uint32_t sure_ms = 500;

void bekle_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); }

void LCD_Yarim(uint8_t veri)     // ust 4 biti PB4-PB7'ye yazar, E darbesi verir
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, veri & 0xF0);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);
    SysCtlDelay(200);
    GPIOPinWrite(LCD_PORT, LCD_E, 0);
    SysCtlDelay(200);
}

void LCD_Komut(uint8_t komut)   // RS = 0, once ust sonra alt 4 bit
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);
    LCD_Yarim(komut & 0xF0);
    LCD_Yarim((komut << 4) & 0xF0);
    bekle_ms(1);
}

void LCD_Karakter(char c)       // RS = 1, once ust sonra alt 4 bit
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);
    LCD_Yarim(c & 0xF0);
    LCD_Yarim((c << 4) & 0xF0);
    bekle_ms(1);
}

void LCD_Baslat(void)           // 3 x 0x30, 0x20, 0x28, 0x0C, 0x06, 0x01
{
    GPIOPinWrite(LCD_PORT, LCD_RS | LCD_E | LCD_DATA, 0);
    bekle_ms(20);
    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x30);
    bekle_ms(5);
    LCD_Yarim(0x20);
    bekle_ms(5);

    LCD_Komut(0x28);  // 4 bit, 2 satir
    LCD_Komut(0x0C);  // ekran acik, imlec kapali
    LCD_Komut(0x06);  // imlec saga ilerler
    LCD_Komut(0x01);  // ekrani temizle
    bekle_ms(2);
}

void LCD_Temizle(void)
{
    LCD_Komut(0x01);
    bekle_ms(2);
}

void LCD_Git(uint8_t satir, uint8_t sutun)
{
    if (satir == 1) LCD_Komut(0x80 + sutun);
    if (satir == 2) LCD_Komut(0xC0 + sutun);
}

void LCD_Yazi(const char *s)
{
    while (*s != '\0') {
        LCD_Karakter(*s);
        s++;
    }
}

void LCD_SureGoster(void)
{
    uint32_t sayi = sure_ms;

    LCD_Git(2, 0);
    if (sayi >= 1000) LCD_Karakter('0' + sayi / 1000);
    LCD_Karakter('0' + (sayi / 100) % 10);
    LCD_Karakter('0' + (sayi / 10) % 10);
    LCD_Karakter('0' + sayi % 10);
    LCD_Yazi(" ms  ");  // onceki sayidan kalan karakterleri sil
}

void Butonlari_Kontrol_Et(void)  // SW1: sure_ms += ADIM_MS, SW2: sure_ms -= ADIM_MS
{
    static uint8_t sw1_sayac = 0, sw2_sayac = 0;
    static bool sw1_basildi = false, sw2_basildi = false;
    bool degisti = false;

    // 10 ms arayla iki okuma = yaklasik 20 ms debounce
    if (GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0) {
        if (sw1_sayac < 2) sw1_sayac++;
        if (sw1_sayac == 2 && !sw1_basildi) {
            sw1_basildi = true;
            if (sure_ms < MAX_MS) {
                sure_ms += ADIM_MS;
                degisti = true;
            }
        }
    } else {
        if (sw1_sayac > 0) sw1_sayac--;
        if (sw1_sayac == 0) sw1_basildi = false;
    }

    if (GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0) {
        if (sw2_sayac < 2) sw2_sayac++;
        if (sw2_sayac == 2 && !sw2_basildi) {
            sw2_basildi = true;
            if (sure_ms > MIN_MS) {
                sure_ms -= ADIM_MS;
                degisti = true;
            }
        }
    } else {
        if (sw2_sayac > 0) sw2_sayac--;
        if (sw2_sayac == 0) sw2_basildi = false;
    }

    if (degisti) LCD_SureGoster();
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
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}

    // PF0 kilidini ac
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= SW2;
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0;

    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, KIRMIZI_LED);
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, SW1 | SW2);
    GPIOPadConfigSet(GPIO_PORTF_BASE, SW1 | SW2, GPIO_STRENGTH_2MA,
                     GPIO_PIN_TYPE_STD_WPU);

    LCD_Baslat();
    LCD_Git(1, 0); LCD_Yazi("SURE:");
    LCD_SureGoster();

    while (1) {
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED);
        Bekle_ve_Dinle(sure_ms);
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, 0);
        Bekle_ve_Dinle(sure_ms);
    }
}
