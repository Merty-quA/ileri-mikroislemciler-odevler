#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "inc/hw_memmap.h"
#include "inc/hw_nvic.h"
#include "inc/hw_ints.h"
#include "inc/hw_types.h"
#include "driverlib/adc.h"
#include "driverlib/gpio.h"
#include "driverlib/interrupt.h"
#include "driverlib/pin_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/timer.h"
#include "driverlib/uart.h"

#define SISTEM_SAATI_HZ 16000000U
#define LCD_RS GPIO_PIN_0
#define LCD_E GPIO_PIN_1
#define LCD_VERI (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)
#define METIN_SUTUN 11U
#define MESAJ_BOSLUK_MS 150U
#define ADC_ORNEK_MS 50U
#define ADC_GONDER_MS 200U
#define RX_KAPASITE 64U
#define TX_KAPASITE 256U

static uint8_t saat = 0, dakika = 0, saniye = 0;
static bool saat_alindi = false;
uint32_t dizi[4];
static volatile uint32_t adc_ortalama = 0;
static volatile bool adc_yeni = false;
static volatile bool adc_mesgul = false;
static uint16_t adc_deger = 0;
static bool adc_alindi = false;
static char lcd_metni[METIN_SUTUN + 1U] = "";
static char rx[RX_KAPASITE];
static uint32_t rx_uzunluk = 0, rx_son_ms = 0;
static bool rx_tasti = false, rx_bozuk = false;
static char tx[TX_KAPASITE];
static uint32_t tx_yaz = 0, tx_oku = 0;
static bool saat_istek = true, adc_istek = false, metin_istek = true;
static const char *hata_istek = 0;
static uint32_t simdi_ms = 0, onceki_darbe = 0, kalan_darbe = 0;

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

/* Alt satirin ilk 11 hanesi metin; 12. hane bosluk; 13..16 ADC. */
static void lcd_alt_satir_yaz(const char *metin)
{
    uint8_t i;
    lcdgit(2, 1);
    for (i = 0; i < METIN_SUTUN; i++)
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


static void dort_hane(uint16_t deger, char *sonuc)
{
    sonuc[0] = (char)('0' + deger / 1000U);
    sonuc[1] = (char)('0' + (deger / 100U) % 10U);
    sonuc[2] = (char)('0' + (deger / 10U) % 10U);
    sonuc[3] = (char)('0' + deger % 10U);
    sonuc[4] = '\0';
}

static void lcd_adc_yaz(void)
{
    char metin[5];
    dort_hane(adc_deger, metin);
    lcdgit(2, 13);
    lcdmetinyaz(metin);
}

/* UART gonderimi ana donguyu bekletmez. Bir cerceve tam olarak kuyruklanir. */
static bool uart_kuyruga_yaz(const char *metin)
{
    uint32_t n = (uint32_t)strlen(metin);
    uint32_t bos = (tx_oku + TX_KAPASITE - tx_yaz - 1U) % TX_KAPASITE;
    if (n > bos)
    {
        return false;
    }
    while (*metin != '\0')
    {
        tx[tx_yaz] = *metin++;
        tx_yaz = (tx_yaz + 1U) % TX_KAPASITE;
    }
    return true;
}

static void uart_gonderimi_ilerlet(void)
{
    while (tx_oku != tx_yaz && UARTSpaceAvail(UART0_BASE))
    {
        if (!UARTCharPutNonBlocking(UART0_BASE, tx[tx_oku]))
        {
            break;
        }
        tx_oku = (tx_oku + 1U) % TX_KAPASITE;
    }
}

static void raporlari_kuyruga_al(void)
{
    char mesaj[16];
    uint32_t i;
    if (saat_istek)
    {
        memcpy(mesaj, "#--:--:--\n", 11U);
        if (saat_alindi)
        {
            mesaj[1] = (char)('0' + saat / 10U);
            mesaj[2] = (char)('0' + saat % 10U);
            mesaj[4] = (char)('0' + dakika / 10U);
            mesaj[5] = (char)('0' + dakika % 10U);
            mesaj[7] = (char)('0' + saniye / 10U);
            mesaj[8] = (char)('0' + saniye % 10U);
        }
        if (uart_kuyruga_yaz(mesaj)) { saat_istek = false; }
    }
    if (adc_istek && adc_alindi)
    {
        mesaj[0] = '@';
        dort_hane(adc_deger, &mesaj[1]);
        mesaj[5] = '\n';
        mesaj[6] = '\0';
        if (uart_kuyruga_yaz(mesaj)) { adc_istek = false; }
    }
    if (metin_istek)
    {
        mesaj[0] = '$';
        for (i = 0; lcd_metni[i] != '\0'; i++)
        {
            mesaj[i + 1U] = lcd_metni[i];
        }
        mesaj[i + 1U] = '\n';
        mesaj[i + 2U] = '\0';
        if (uart_kuyruga_yaz(mesaj)) { metin_istek = false; }
    }
    if (hata_istek != 0 && uart_kuyruga_yaz(hata_istek))
    {
        hata_istek = 0;
    }
}

static void uartilkayarlar(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA) ||
           !SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) { }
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

/* Timer1 serbest sayar. Tasma fark hesabinda dogru ele alinir. */
static void zaman_tabanini_ayarla(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER1);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER1)) { }
    TimerDisable(TIMER1_BASE, TIMER_A);
    TimerConfigure(TIMER1_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER1_BASE, TIMER_A, 0xFFFFFFFFU);
    TimerIntDisable(TIMER1_BASE, TIMER_TIMA_TIMEOUT);
    TimerEnable(TIMER1_BASE, TIMER_A);
    onceki_darbe = 0xFFFFFFFFU - TimerValueGet(TIMER1_BASE, TIMER_A);
}

static void zamani_guncelle(void)
{
    uint32_t darbe = 0xFFFFFFFFU - TimerValueGet(TIMER1_BASE, TIMER_A);
    uint32_t fark = darbe - onceki_darbe;
    onceki_darbe = darbe;
    kalan_darbe += fark;
    simdi_ms += kalan_darbe / (SISTEM_SAATI_HZ / 1000U);
    kalan_darbe %= (SISTEM_SAATI_HZ / 1000U);
}

/* ADC0 SS1 kesmesi: 4 ornegin ortalamasini alir.
 * Olcum ana donguden 50 ms araliklarla baslatilir.
 */
void adckesmefonk(void)
{
    int32_t adet;
    ADCIntClear(ADC0_BASE, 1);
    adet = ADCSequenceDataGet(ADC0_BASE, 1, dizi);
    if (adet == 4)
    {
        adc_ortalama = (dizi[0] + dizi[1] + dizi[2] + dizi[3]) / 4U;
        adc_yeni = true;
    }
    adc_mesgul = false;
}

static void adcilkayarlar(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE) ||
           !SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) { }
    GPIOPinTypeADC(GPIO_PORTE_BASE, GPIO_PIN_3);
    ADCSequenceDisable(ADC0_BASE, 1);
    ADCSequenceConfigure(ADC0_BASE, 1, ADC_TRIGGER_PROCESSOR, 0);
    /* ADC_CTL_TS: islemcinin icindeki sicaklik sensoru. */
    ADCSequenceStepConfigure(ADC0_BASE, 1, 0, ADC_CTL_TS);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 1, ADC_CTL_TS);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 2, ADC_CTL_TS);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 3,
                             ADC_CTL_TS | ADC_CTL_IE | ADC_CTL_END);
    ADCIntClear(ADC0_BASE, 1);
    ADCIntRegister(ADC0_BASE, 1, adckesmefonk);
    ADCIntEnable(ADC0_BASE, 1);
    IntEnable(INT_ADC0SS1);
    ADCSequenceEnable(ADC0_BASE, 1);
    IntMasterEnable();
}

static bool saati_ayarla(const char *veri)
{
    uint32_t i;
    uint8_t yeni_saat, yeni_dakika, yeni_saniye;
    if (veri[2] != ':' || veri[5] != ':') { return false; }
    for (i = 0; i < 8U; i++)
    {
        if (i != 2U && i != 5U && (veri[i] < '0' || veri[i] > '9'))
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
    saat_alindi = true;
    SysTickDisable();
    HWREG(NVIC_ST_CURRENT) = 0;
    SysTickEnable();
    lcd_saat_yaz();
    saat_istek = true;
    return true;
}

static void metni_ayarla(const char *metin)
{
    uint32_t i;
    for (i = 0; i < METIN_SUTUN && metin[i] != '\0'; i++)
    {
        lcd_metni[i] = metin[i];
    }
    lcd_metni[i] = '\0';
    lcd_alt_satir_yaz(lcd_metni);
    metin_istek = true;
}

static void mesaji_isle(void)
{
    if (rx_bozuk)
    {
        hata_istek = "!UART\n";
        return;
    }
    if (rx_uzunluk == 0U) { return; }
    rx[rx_uzunluk] = '\0';
    if (rx[0] == '#')
    {
        if (rx_tasti || rx_uzunluk != 9U || !saati_ayarla(&rx[1]))
        {
            hata_istek = "!SAAT\n";
        }
    }
    else if (rx[0] == '?')
    {
        if (!rx_tasti && strcmp(rx, "?S") == 0) { saat_istek = true; }
        else if (!rx_tasti && strcmp(rx, "?A") == 0) { adc_istek = true; }
        else if (!rx_tasti && strcmp(rx, "?ALL") == 0)
        {
            saat_istek = true;
            adc_istek = true;
            metin_istek = true;
        }
        else if (!rx_tasti && strcmp(rx, "?M0") == 0) { metni_ayarla(""); }
        else { hata_istek = "!KOMUT\n"; }
    }
    else { metni_ayarla(rx); }
}

static void alimi_bitir(void)
{
    mesaji_isle();
    rx_uzunluk = 0;
    rx_tasti = false;
    rx_bozuk = false;
}

static void karakter_al(int32_t gelen)
{
    char karakter = (char)(gelen & 0xFF);
    rx_son_ms = simdi_ms;
    if ((gelen & 0xF00) != 0)
    {
        rx_bozuk = true;
        UARTRxErrorClear(UART0_BASE);
        return;
    }
    if (karakter == '\r' || karakter == '\n')
    {
        alimi_bitir(); /* Bos CR/LF LCD'deki metni silmez. */
        return;
    }
    if ((uint8_t)karakter < 32U || (uint8_t)karakter > 126U)
    {
        karakter = ' ';
    }
    if (rx_uzunluk < RX_KAPASITE - 1U) { rx[rx_uzunluk++] = karakter; }
    else { rx_tasti = true; }
}

int main(void)
{
    uint32_t adc_son_ms = 0, rapor_son_ms = 0, i;
    bool ilk_olcum = true;
    int32_t gelen;
    SysCtlClockSet(SYSCTL_SYSDIV_1 | SYSCTL_USE_OSC |
                   SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);
    lcdilkayarlar();
    lcdgit(1, 5);
    lcdmetinyaz("--:--:--");
    lcdgit(2, 1);
    lcdmetinyaz("            ----");
    uartilkayarlar();
    zaman_tabanini_ayarla();
    adcilkayarlar();
    SysTickDisable();
    SysTickIntDisable();
    SysTickPeriodSet(SISTEM_SAATI_HZ);
    HWREG(NVIC_ST_CURRENT) = 0;
    SysTickEnable();

    while (1)
    {
        zamani_guncelle();
        if ((rx_uzunluk != 0U || rx_bozuk) &&
            (uint32_t)(simdi_ms - rx_son_ms) >= MESAJ_BOSLUK_MS)
        {
            alimi_bitir();
        }
        /* Sonsuz UART trafigi diger gorevleri engellemesin. */
        for (i = 0; i < 16U; i++)
        {
            gelen = UARTCharGetNonBlocking(UART0_BASE);
            if (gelen < 0) { break; }
            karakter_al(gelen);
        }
        if (adc_yeni)
        {
            adc_yeni = false;
            adc_deger = (uint16_t)adc_ortalama;
            if (!adc_alindi) { adc_istek = true; }
            adc_alindi = true;
            lcd_adc_yaz();
        }
        if (!adc_mesgul && (ilk_olcum ||
            (uint32_t)(simdi_ms - adc_son_ms) >= ADC_ORNEK_MS))
        {
            ilk_olcum = false;
            adc_son_ms = simdi_ms;
            adc_mesgul = true;
            ADCProcessorTrigger(ADC0_BASE, 1);
        }
        if ((uint32_t)(simdi_ms - rapor_son_ms) >= ADC_GONDER_MS)
        {
            rapor_son_ms = simdi_ms;
            adc_istek = true;
        }
        if (HWREG(NVIC_ST_CTRL) & NVIC_ST_CTRL_COUNT)
        {
            if (saat_alindi)
            {
                sayaci_ilerlet();
                lcd_saat_yaz();
            }
            saat_istek = true;
        }
        raporlari_kuyruga_al();
        uart_gonderimi_ilerlet();
    }
}
