/* TM4C123GH6PM ve HD44780 uyumlu 16x2 LCD. CCS / TivaWare. */

#include <stdbool.h>
#include <stdint.h>
#include "inc/hw_memmap.h"
#include "inc/hw_nvic.h"
#include "inc/hw_types.h"
#include "driverlib/gpio.h"
#include "driverlib/interrupt.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"

#define SISTEM_SAATI_HZ 16000000U
#define LCD_RS GPIO_PIN_0
#define LCD_E GPIO_PIN_1
#define LCD_VERI (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

/* Kesme icinde degistikleri icin volatile. */
static volatile uint8_t saat = 0;
static volatile uint8_t dakika = 0;
static volatile uint8_t saniye = 0;
static volatile bool ekran_yenile = false;

/* Derleme anindaki bilgisayar saatini al. */
static void baslangic_saati_ayarla(void)
{
    saat = (__TIME__[0] - '0') * 10
         + (__TIME__[1] - '0');

    dakika = (__TIME__[3] - '0') * 10
           + (__TIME__[4] - '0');

    saniye = (__TIME__[6] - '0') * 10
           + (__TIME__[7] - '0');
}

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

    GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE,
                         LCD_RS | LCD_E | LCD_VERI);

    GPIOPinWrite(GPIO_PORTB_BASE,
                 LCD_RS | LCD_E | LCD_VERI, 0);

    bekle_us(50000);

    /* LCD'yi 4 bit moduna al. */
    lcdyarimgonder(0x30);
    bekle_us(5000);

    lcdyarimgonder(0x30);
    bekle_us(5000);

    lcdyarimgonder(0x30);
    bekle_us(5000);

    lcdyarimgonder(0x20);
    bekle_us(100);

    lcdkomut(0x28);  /* 4 bit, iki satir. */
    lcdkomut(0x08);  /* Ekrani kapat. */
    lcdkomut(0x01);  /* Ekrani temizle. */

    bekle_us(2000);

    lcdkomut(0x06);  /* Imlec saga ilerler. */
    lcdkomut(0x0C);  /* Ekran acik, imlec gizli. */
}

static void lcdgit(uint8_t satir, uint8_t sutun)
{
    uint8_t satir_adresi = 0x80;

    if (satir == 2)
    {
        satir_adresi = 0xC0;
    }

    lcdkomut((uint8_t)(satir_adresi + sutun - 1U));
}

/* LCD'ye metin yazdirma fonksiyonu. */
static void lcdmetinyaz(const char *metin)
{
    while (*metin != '\0')
    {
        lcdkarakteryaz(*metin);
        metin++;
    }
}

/* Ikinci satira isim yazdir. */
static void lcd_isim_yaz(void)
{
    lcdgit(2, 4);
    lcdmetinyaz("MERT YILMAZ");
}

/* Sayilari iki basamakli yazdir. */
static void lcd_iki_basamak_yaz(uint8_t sayi)
{
    lcdkarakteryaz((char)('0' + sayi / 10U));
    lcdkarakteryaz((char)('0' + sayi % 10U));
}

/* Birinci satira saat yazdir. */
static void lcd_saat_yaz(void)
{
    lcdgit(1, 5);

    lcd_iki_basamak_yaz(saat);
    lcdkarakteryaz(':');

    lcd_iki_basamak_yaz(dakika);
    lcdkarakteryaz(':');

    lcd_iki_basamak_yaz(saniye);
}

/* Saat sayacini bir saniye ilerlet. */
static void sayaci_ilerlet(void)
{
    saniye++;

    if (saniye == 60)
    {
        saniye = 0;
        dakika++;
    }

    if (dakika == 60)
    {
        dakika = 0;
        saat++;
    }

    if (saat == 24)
    {
        saat = 0;
    }
}

/* SysTick kesmesi: her saniye kendiliginden calisir. */
static void systick_kesmesi(void)
{
    sayaci_ilerlet();
    ekran_yenile = true;
}

int main(void)
{
    /* LaunchPad'in 16 MHz kristalini PLL kullanmadan sec. */
    SysCtlClockSet(SYSCTL_SYSDIV_1 | SYSCTL_USE_OSC |
                   SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);

    lcdilkayarlar();

    /* Derleme anindaki bilgisayar saatini al. */
    baslangic_saati_ayarla();

    /* Birinci satira saati yazdir. */
    lcd_saat_yaz();

    /* Ikinci satira ismi yazdir. */
    lcd_isim_yaz();

    /* 16 milyon sistem saat darbesi = 1 saniye. */
    SysTickPeriodSet(SISTEM_SAATI_HZ);
    HWREG(NVIC_ST_CURRENT) = 0;

    /* Kesme fonksiyonunu tanit, kesmeyi ac ve sayaci baslat. */
    SysTickIntRegister(systick_kesmesi);
    SysTickIntEnable();
    IntMasterEnable();
    SysTickEnable();

    while (1)
    {
        /* LCD yavas oldugu icin yazma isi kesmede degil burada. */
        if (ekran_yenile)
        {
            ekran_yenile = false;
            lcd_saat_yaz();
        }
    }
}
