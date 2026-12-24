/* TM4C123GH6PM, TivaWare, HD44780 16x2 LCD.
 * UART0: PA0 RX, PA1 TX; 9600 baud, 8N1.
 * LCD: RS PB0, E PB1, D4..D7 PB4..PB7, RW GND.
 * Saat mesaji: #HH:MM:SS\n (ornegin #14:35:08\n).
 * Metin mesaji: Merhaba (satir sonu zorunlu degil).
 * 150 ms veri gelmeyince mesaj tamamlanir. CR/LF de desteklenir.
 * Ust satir: saat. Alt satir: son metnin ilk 16 karakteri.
 */

#include <stdbool.h>
#include <stdint.h>
#include "inc/hw_memmap.h"
#include "inc/hw_nvic.h"
#include "inc/hw_types.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/timer.h"
#include "driverlib/uart.h"

#define SISTEM_SAATI_HZ 16000000U
#define LCD_RS GPIO_PIN_0
#define LCD_E GPIO_PIN_1
#define LCD_VERI (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)
#define LCD_SUTUN 16U
#define MESAJ_BOSLUK_MS 150U

static uint8_t saat = 0;
static uint8_t dakika = 0;
static uint8_t saniye = 0;
static bool saat_alindi = false;

/* Gelen satirin ilk 16 karakterini sakla, kalanini tuket. */
static char gelen_satir[LCD_SUTUN + 1U];
static uint8_t gelen_uzunluk = 0;
static bool satir_tasti = false;
static bool onceki_cr = false;

static void bekle_us(uint32_t us)
{
    uint32_t cevrim = (SISTEM_SAATI_HZ / 1000000U) * us;
    SysCtlDelay((cevrim + 2U) / 3U);
}

static void lcdyarimgonder(uint8_t veri)
{
    GPIOPinWrite(GPIO_PORTB_BASE, LCD_VERI, veri & LCD_VERI);
    bekle_us(1);
    GPIOPinWrite(GPIO_PORTB_BASE, LCD_E, LCD_E);
    bekle_us(1);
    GPIOPinWrite(GPIO_PORTB_BASE, LCD_E, 0);
    bekle_us(1);
}

static void lcdbaytgonder(uint8_t veri, uint8_t rs)
{
    GPIOPinWrite(GPIO_PORTB_BASE, LCD_RS, rs);
    lcdyarimgonder(veri);
    lcdyarimgonder((uint8_t)(veri << 4));
    bekle_us(60);
}

static void lcdkomut(uint8_t komut)
{
    lcdbaytgonder(komut, 0);
}

static void lcdkarakteryaz(char karakter)
{
    lcdbaytgonder((uint8_t)karakter, LCD_RS);
}

static void lcdilkayarlar(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB))
    {
    }

    GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE, LCD_RS | LCD_E | LCD_VERI);
    GPIOPinWrite(GPIO_PORTB_BASE, LCD_RS | LCD_E | LCD_VERI, 0);
    bekle_us(50000);

    lcdyarimgonder(0x30);
    bekle_us(5000);
    lcdyarimgonder(0x30);
    bekle_us(5000);
    lcdyarimgonder(0x30);
    bekle_us(5000);
    lcdyarimgonder(0x20);
    bekle_us(100);

    lcdkomut(0x28);
    lcdkomut(0x08);
    lcdkomut(0x01);
    bekle_us(2000);
    lcdkomut(0x06);
    lcdkomut(0x0C);
}

static void lcdgit(uint8_t satir, uint8_t sutun)
{
    uint8_t satir_adresi = (satir == 2U) ? 0xC0 : 0x80;
    lcdkomut((uint8_t)(satir_adresi + sutun - 1U));
}

static void lcdmetinyaz(const char *metin)
{
    while (*metin != '\0')
    {
        lcdkarakteryaz(*metin++);
    }
}

/* Kisa metin geldiginde eski metnin kalanini boslukla sil. */
static void lcd_alt_satir_yaz(const char *metin)
{
    uint8_t i;
    lcdgit(2, 1);
    for (i = 0; i < LCD_SUTUN; i++)
    {
        if (*metin != '\0')
        {
            lcdkarakteryaz(*metin++);
        }
        else
        {
            lcdkarakteryaz(' ');
        }
    }
}

static void lcd_iki_basamak_yaz(uint8_t sayi)
{
    lcdkarakteryaz((char)('0' + sayi / 10U));
    lcdkarakteryaz((char)('0' + sayi % 10U));
}

static void lcd_saat_yaz(void)
{
    lcdgit(1, 5);
    lcd_iki_basamak_yaz(saat);
    lcdkarakteryaz(':');
    lcd_iki_basamak_yaz(dakika);
    lcdkarakteryaz(':');
    lcd_iki_basamak_yaz(saniye);
}

static void sayaci_ilerlet(void)
{
    saniye++;
    if (saniye == 60U)
    {
        saniye = 0;
        dakika++;
    }
    if (dakika == 60U)
    {
        dakika = 0;
        saat++;
    }
    if (saat == 24U)
    {
        saat = 0;
    }
}

static void uartilkayarlar(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA) ||
           !SysCtlPeripheralReady(SYSCTL_PERIPH_UART0))
    {
    }

    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTClockSourceSet(UART0_BASE, UART_CLOCK_SYSTEM);
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
                       UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE |
                       UART_CONFIG_PAR_NONE);
    UARTFIFOEnable(UART0_BASE);
    UARTEnable(UART0_BASE);
}

/* Metin mesajlarini aralarindaki sessizlikten ayir. Kesme kullanilmaz. */
static void mesaj_zamanlayici_ayar(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0))
    {
    }
    TimerDisable(TIMER0_BASE, TIMER_A);
    TimerConfigure(TIMER0_BASE, TIMER_CFG_ONE_SHOT);
    TimerIntDisable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
}

static void mesaj_suresini_yenile(void)
{
    TimerDisable(TIMER0_BASE, TIMER_A);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerLoadSet(TIMER0_BASE, TIMER_A,
                 (SISTEM_SAATI_HZ / 1000U) * MESAJ_BOSLUK_MS - 1U);
    TimerEnable(TIMER0_BASE, TIMER_A);
}

/* Tam olarak HH:MM:SS bicimini ve saat araliklarini denetle. */
static bool saati_ayarla(const char *veri)
{
    uint8_t i;
    uint8_t yeni_saat, yeni_dakika, yeni_saniye;

    if (veri[2] != ':' || veri[5] != ':')
    {
        return false;
    }
    for (i = 0; i < 8U; i++)
    {
        if (i != 2U && i != 5U &&
            (veri[i] < '0' || veri[i] > '9'))
        {
            return false;
        }
    }

    yeni_saat = (uint8_t)((veri[0] - '0') * 10 + veri[1] - '0');
    yeni_dakika = (uint8_t)((veri[3] - '0') * 10 + veri[4] - '0');
    yeni_saniye = (uint8_t)((veri[6] - '0') * 10 + veri[7] - '0');
    if (yeni_saat > 23U || yeni_dakika > 59U || yeni_saniye > 59U)
    {
        return false;
    }

    saat = yeni_saat;
    dakika = yeni_dakika;
    saniye = yeni_saniye;
    return true;
}

/* Yalniz # ile baslayan, 9 karakterli satirlar saat mesajidir. */
static void satiri_isle(void)
{
    gelen_satir[gelen_uzunluk] = '\0';

    if (gelen_satir[0] == '#')
    {
        if (!satir_tasti && gelen_uzunluk == 9U &&
            saati_ayarla(&gelen_satir[1]))
        {
            SysTickDisable();
            HWREG(NVIC_ST_CURRENT) = 0;
            SysTickEnable();
            saat_alindi = true;
            lcd_saat_yaz();
        }
        /* Hatali saat mesajinda mevcut saat ve metin korunur. */
    }
    else
    {
        lcd_alt_satir_yaz(gelen_satir);
    }
}

/* Karakterleri bloklamadan topla; CR, LF veya CRLF mesaji bitirir. */
static void uart_karakter_isle(char karakter)
{
    if (karakter == '\n' && onceki_cr)
    {
        onceki_cr = false;
        return;
    }

    if (karakter == '\r' || karakter == '\n')
    {
        onceki_cr = (karakter == '\r');
        satiri_isle();
        gelen_uzunluk = 0;
        satir_tasti = false;
        return;
    }

    onceki_cr = false;
    if (gelen_uzunluk < LCD_SUTUN)
    {
        /* LCD icin yazdirilamayan karakterleri bosluga cevir. */
        if ((uint8_t)karakter < 32U || (uint8_t)karakter > 126U)
        {
            karakter = ' ';
        }
        gelen_satir[gelen_uzunluk++] = karakter;
    }
    else
    {
        satir_tasti = true;
    }
}

int main(void)
{
    int32_t gelen;

    /* 16 MHz kristal, PLL kullanilmaz. */
    SysCtlClockSet(SYSCTL_SYSDIV_1 | SYSCTL_USE_OSC |
                   SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);

    lcdilkayarlar();
    mesaj_zamanlayici_ayar();
    uartilkayarlar();
    lcdgit(1, 5);
    lcdmetinyaz("--:--:--");
    lcd_alt_satir_yaz("");

    SysTickDisable();
    SysTickIntDisable();
    SysTickPeriodSet(SISTEM_SAATI_HZ);
    HWREG(NVIC_ST_CURRENT) = 0;

    while (1)
    {
        /* Satir sonu gonderilmeyen metinleri 150 ms sonra goster. */
        if (TimerIntStatus(TIMER0_BASE, false) & TIMER_TIMA_TIMEOUT)
        {
            TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
            if (gelen_uzunluk != 0U || satir_tasti)
            {
                satiri_isle();
            }
            gelen_uzunluk = 0;
            satir_tasti = false;
            onceki_cr = false;
        }

        gelen = UARTCharGetNonBlocking(UART0_BASE);
        if (gelen >= 0)
        {
            mesaj_suresini_yenile();
            uart_karakter_isle((char)(gelen & 0xFF));
        }

        if (saat_alindi && (HWREG(NVIC_ST_CTRL) & NVIC_ST_CTRL_COUNT))
        {
            sayaci_ilerlet();
            lcd_saat_yaz();
        }
    }
}
