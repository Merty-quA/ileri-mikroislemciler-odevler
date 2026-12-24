/**
 * TI Tiva C Series LaunchPad (TM4C123GH6PM - EK-TM4C123GXL)
 * Dahili RGB LED Renk Döngüsü (Gökkuşağı Geçişi ve 7 Ana/Ara Renk Modu)
 *
 * Pin Bağlantıları (Port F):
 *   PF1 -> Kırmızı LED (0x02)
 *   PF2 -> Mavi LED    (0x04)
 *   PF3 -> Yeşil LED   (0x08)
 */

#include <stdint.h>

/* Port F ve Sistem Kontrol (SYSCTL) Register Tanımları */
#define SYSCTL_RCGCGPIO_R       (*((volatile uint32_t *)0x400FE608))
#define SYSCTL_PRGPIO_R         (*((volatile uint32_t *)0x400FEA08))
#define GPIO_PORTF_DATA_R       (*((volatile uint32_t *)0x400253FC))
#define GPIO_PORTF_DIR_R        (*((volatile uint32_t *)0x40025400))
#define GPIO_PORTF_DEN_R        (*((volatile uint32_t *)0x4002551C))

/* RGB LED Pin Maskeleri */
#define LED_RED                 0x02U  /* PF1 */
#define LED_BLUE                0x04U  /* PF2 */
#define LED_GREEN               0x08U  /* PF3 */
#define LED_ALL                 (LED_RED | LED_BLUE | LED_GREEN)

/*
 * Mod Seçimi:
 * 1 -> Yumuşak Gökkuşağı Geçişi (Yazılımsal PWM ile ara tonları tarar)
 * 0 -> Adım Adım 7 Renk Döngüsü (Kırmızı -> Sarı -> Yeşil -> Camgöbeği -> Mavi -> Mor -> Beyaz)
 */
#define SMOOTH_RAINBOW_MODE     1

/* Basit gecikme fonksiyonu */
static void delay_cycles(volatile uint32_t count) {
    while (count--) {
        __asm("nop");
    }
}

/* Port F (PF1, PF2, PF3) Başlatma Fonksiyonu */
static void PortF_Init(void) {
    SYSCTL_RCGCGPIO_R |= 0x20U;               /* Port F saat sinyalini aktif et (Bit 5) */
    while ((SYSCTL_PRGPIO_R & 0x20U) == 0U) { /* Port F hazır olana kadar bekle */
    }

    GPIO_PORTF_DIR_R |= LED_ALL;              /* PF1, PF2, PF3 pinlerini çıkış yap */
    GPIO_PORTF_DEN_R |= LED_ALL;              /* PF1, PF2, PF3 dijital fonksiyonunu aç */
    GPIO_PORTF_DATA_R &= ~LED_ALL;            /* Başlangıçta tüm LED'leri söndür */
}

/*
 * Yazılımsal PWM ile RGB parlaklık kontrolü (0 - 255 arası)
 * Yumuşak renk geçişleri için kullanılır.
 */
static void RGB_SetPWM(uint8_t r, uint8_t g, uint8_t b, uint32_t hold_cycles) {
    uint32_t cycle;
    uint16_t step;

    for (cycle = 0; cycle < hold_cycles; cycle++) {
        uint32_t out = 0U;
        if (r > 0U) out |= LED_RED;
        if (g > 0U) out |= LED_GREEN;
        if (b > 0U) out |= LED_BLUE;

        for (step = 0; step < 255U; step++) {
            if (step == r) out &= ~LED_RED;
            if (step == g) out &= ~LED_GREEN;
            if (step == b) out &= ~LED_BLUE;
            GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~LED_ALL) | out;
        }
    }
}

int main(void) {
    PortF_Init();

#if SMOOTH_RAINBOW_MODE
    /* Yumuşak Gökkuşağı (Rainbow) RGB Döngüsü */
    uint16_t i;
    const uint32_t speed = 10U; /* Küçüldükçe renk geçişi hızlanır */

    while (1) {
        /* Kırmızıdan Yeşile geçiş (Sarı üzerinden) */
        for (i = 0; i < 255U; i++) {
            RGB_SetPWM((uint8_t)(255U - i), (uint8_t)i, 0U, speed);
        }
        /* Yeşilden Maviye geçiş (Camgöbeği üzerinden) */
        for (i = 0; i < 255U; i++) {
            RGB_SetPWM(0U, (uint8_t)(255U - i), (uint8_t)i, speed);
        }
        /* Maviden Kırmızıya geçiş (Mor üzerinden) */
        for (i = 0; i < 255U; i++) {
            RGB_SetPWM((uint8_t)i, 0U, (uint8_t)(255U - i), speed);
        }
    }
#else
    /* Adım Adım 7 Renk Döngüsü */
    const uint8_t color_table[7] = {
        LED_RED,                            /* 1. Kırmızı */
        LED_RED | LED_GREEN,                /* 2. Sarı */
        LED_GREEN,                          /* 3. Yeşil */
        LED_GREEN | LED_BLUE,               /* 4. Camgöbeği (Cyan) */
        LED_BLUE,                           /* 5. Mavi */
        LED_RED | LED_BLUE,                 /* 6. Mor (Magenta) */
        LED_RED | LED_GREEN | LED_BLUE      /* 7. Beyaz */
    };
    uint8_t idx = 0U;

    while (1) {
        GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~LED_ALL) | color_table[idx];
        delay_cycles(800000U); /* Yaklaşık 0.5 saniye bekleme (16 MHz'de) */

        idx++;
        if (idx >= 7U) {
            idx = 0U;
        }
    }
#endif
}
