# İleri Mikroişlemciler Ödevleri

**Mert YILMAZ – B220100010**

Kart: TI Tiva C LaunchPad EK-TM4C123GXL (TM4C123GH6PM)
Derleyici ve kütüphane: Code Composer Studio 12.8.1, TivaWare 2.2.0.295

| Ödev | Konu | Kod |
|---|---|---|
| 1 | RGB LED yakma | [main.c](Odev1-RGB-LED/main.c) |
| 2 | LCD'ye isim ve numara yazma, kayan yazı | [main.c](Odev2-LCD-ve-Buton/1-LCD/main.c) |
| 2 | Butonla LED süresi ayarlama | [main.c](Odev2-LCD-ve-Buton/2-Buton-LED/main.c) |
| 2 (bonus) | LED süresini LCD'de gösterme | [main.c](Odev2-LCD-ve-Buton/3-Bonus/main.c) |
| 3 | Timer kesmesi ile saat | [main.c](Odev3-Timer-Saat/main.c) |
| 4 | UART ile saat ve veri alma | [main.c](Odev4-UART-Saat-Veri/main.c), [SharpDevelop](Odev4-UART-Saat-Veri/SharpDevelop) |
| 5 | ADC değerini LCD'ye ve UART'a gönderme | [main.c](Odev5-ADC-UART/main.c), [SharpDevelop](Odev5-ADC-UART/SharpDevelop) |

## Bağlantılar

LCD (16x2, 4 bit) kullanan bütün ödevlerde bağlantı aynıdır.

| LCD | Tiva |
|---|---|
| RS | PB0 |
| E | PB1 |
| D4, D5, D6, D7 | PB4, PB5, PB6, PB7 |
| RW | GND |
| V0 | Potansiyometrenin orta ucu |

Kart üzerindekiler: kırmızı LED PF1, mavi LED PF2, yeşil LED PF3, SW1 PF4, SW2 PF0.
UART0: PA0 (RX), PA1 (TX), 9600 baud, 8N1.

## Ödev 1: RGB LED

Kart üzerindeki RGB LED, yazılımsal PWM ile renkler arasında yumuşak geçiş yapar.

| Kırmızı | Sarı | Camgöbeği | Mavi | Mor |
|---|---|---|---|---|
| ![Kırmızı](Odev1-RGB-LED/1-kirmizi.jpg) | ![Sarı](Odev1-RGB-LED/2-sari.jpg) | ![Camgöbeği](Odev1-RGB-LED/3-camgobegi.jpg) | ![Mavi](Odev1-RGB-LED/4-mavi.jpg) | ![Mor](Odev1-RGB-LED/5-mor.jpg) |

## Ödev 2: LCD ve butonla LED süresi

### LCD

Birinci satıra isim, ikinci satıra okul numarası yazılır. 3 saniye sonra ekran temizlenir ve "MIKROISLEMCI" yazısı sağdan sola kayar.

![İsim ve numara](Odev2-LCD-ve-Buton/1-LCD/1-isim-numara.jpg)

| Yazı giriyor | Yazı ortada | Yazı çıkıyor |
|---|---|---|
| ![Giriş](Odev2-LCD-ve-Buton/1-LCD/2-kayan-yazi-giris.jpg) | ![Orta](Odev2-LCD-ve-Buton/1-LCD/3-kayan-yazi-orta.jpg) | ![Çıkış](Odev2-LCD-ve-Buton/1-LCD/4-kayan-yazi-cikis.jpg) |

### Butonla LED süresi ve bonus

Kırmızı LED 500 ms aralıkla yanıp söner. SW1 süreyi 100 ms artırır, SW2 100 ms azaltır (en az 100 ms, en fazla 2000 ms). Bonus kodu aynı işi yapar ve süreyi LCD'de gösterir. Fotoğraflar bonus koduyla çekildi, ikisini birden gösterir.

| 400 ms | 500 ms | 600 ms |
|---|---|---|
| ![400 ms](Odev2-LCD-ve-Buton/3-Bonus/1-400ms.jpg) | ![500 ms](Odev2-LCD-ve-Buton/3-Bonus/2-500ms.jpg) | ![600 ms](Odev2-LCD-ve-Buton/3-Bonus/3-600ms.jpg) |

## Ödev 3: Timer kesmesi ile saat

SysTick zamanlayıcısı her saniye kesme üretir ve saat bir saniye ilerler. Saat birinci satırda, isim ikinci satırda görünür. Başlangıç saati, kodun derlendiği andaki bilgisayar saatidir.

![Saat](Odev3-Timer-Saat/saat.jpg)

## Ödev 4: UART ile saat ve veri alma

Bilgisayardan `#HH:MM:SS` gelirse saat ayarlanır ve birinci satırda çalışmaya başlar. Başka bir metin gelirse ikinci satıra yazılır.

Bilgisayar tarafında SharpDevelop (C#) programı kullanıldı: [MainForm.cs](Odev4-UART-Saat-Veri/SharpDevelop/MainForm.cs).

![UART ile saat ve metin](Odev4-UART-Saat-Veri/uart-saat-metin.jpg)

## Ödev 5: ADC değerini LCD'ye ve UART'a gönderme

İşlemcinin içindeki sıcaklık sensörü ADC0 ile okunur. Ham ADC değeri (0–4095) LCD'nin ikinci satırına yazılır ve UART ile bilgisayara gönderilir. Saat ve metin alma Ödev 4'teki gibi çalışır.

Bilgisayardaki SharpDevelop (C#) programı saati ve metni gönderir, gelen saati, metni ve ADC değerini gösterir: [MainForm.cs](Odev5-ADC-UART/SharpDevelop/MainForm.cs).

| Bilgisayara giden mesaj | Anlamı |
|---|---|
| `#HH:MM:SS` | Saat |
| `@0359` | ADC değeri |
| `$metin` | LCD'deki metin |

![ADC ve UART](Odev5-ADC-UART/adc-uart.jpg)
