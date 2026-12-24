#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

#define LCD_PORT    GPIO_PORTB_BASE
#define LCD_RS      GPIO_PIN_0
#define LCD_E       GPIO_PIN_1
#define LCD_DATA    (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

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

int main(void)
{
    int i;

    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN); // 40 MHz
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    LCD_Baslat();
    LCD_Git(1, 2); LCD_Yazi("MERT YILMAZ");
    LCD_Git(2, 3); LCD_Yazi("B220100010"); // ogrenci numarasi

    LCD_Komut(0x0E); // imlec acik
    bekle_ms(300);
    LCD_Komut(0x0C); // imlec kapali
    bekle_ms(2700);

    while (1) {
        LCD_Temizle();
        LCD_Git(2, 15);
        LCD_Yazi("MIKROISLEMCI");

        for (i = 0; i < 27; i++) {
            bekle_ms(250);
            LCD_Komut(0x18); // ekrani sola kaydir
        }

        LCD_Komut(0x1C); // ekrani saga kaydir
        bekle_ms(250);
        LCD_Komut(0x18);
        bekle_ms(500);
    }
}
