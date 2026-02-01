#include <16F877.h>
#device adc=8
#fuses XT, NOWDT, NOPROTECT, NOLVP
#use delay(clock=4000000)
#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7)
#include <lcd.c>
#include <math.h>

#define R_SERIE 10000.0
#define BETA 3950.0
#define R0 10000.0
#define T0 298.15

#define Led1 PIN_B4
#define Led2 PIN_B2
#define Led3 PIN_B7
#define Led4 PIN_B6
#define Led5 PIN_B5

void SECUENCIA1() {
    output_high(Led1);
    output_high(Led5);
    delay_ms(600);
    output_low(Led1);
    output_low(Led5);
    delay_ms(600);

    output_high(Led2);
    output_high(Led4);
    delay_ms(600);
    output_low(Led2);
    output_low(Led4);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led2);
    output_high(Led4);
    delay_ms(600);
    output_low(Led2);
    output_low(Led4);
    delay_ms(600);

    output_high(Led1);
    output_high(Led5);
    delay_ms(600);
    output_low(Led1);
    output_low(Led5);
    delay_ms(600);
}

void SECUENCIA2() {
    output_high(Led5);
    delay_ms(600);
    output_low(Led5);
    delay_ms(600);

    output_high(Led4);
    delay_ms(600);
    output_low(Led4);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led2);
    delay_ms(600);
    output_low(Led2);
    delay_ms(600);

    output_high(Led1);
    delay_ms(600);
    output_low(Led1);
    delay_ms(600);

    output_high(Led2);
    delay_ms(600);
    output_low(Led2);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led4);
    delay_ms(600);
    output_low(Led4);
    delay_ms(600);

    output_high(Led5);
    delay_ms(600);
    output_low(Led5);
    delay_ms(600);
}

void SECUENCIA3() {
    output_high(Led1);
    delay_ms(600);
    output_low(Led1);
    delay_ms(600);

    output_high(Led2);
    delay_ms(600);
    output_low(Led2);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led4);
    delay_ms(600);
    output_low(Led4);
    delay_ms(600);

    output_high(Led5);
    delay_ms(600);
    output_low(Led5);
    delay_ms(600);

    output_high(Led4);
    delay_ms(600);
    output_low(Led4);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led2);
    delay_ms(600);
    output_low(Led2);
    delay_ms(600);

    output_high(Led1);
    delay_ms(600);
    output_low(Led1);
    delay_ms(600);
}

void main() {
    char c;
    int8 q;
    float voltaje, resistencia, temperatura;

    setup_adc_ports(AN0);
    setup_adc(ADC_CLOCK_INTERNAL);
    lcd_init();

    while (TRUE) {
        if (kbhit()) {
            c = getc();
            if (c == '1') {
                SECUENCIA1();
            } else if (c == '2') {
                SECUENCIA2();
            } else if (c == '3') {
                SECUENCIA3();
            }
        }

        set_adc_channel(0);
        delay_ms(10);
        q = read_adc();
        if (q == 0) q = 1;

        voltaje = (q * 5.0) / 255.0;
        resistencia = R_SERIE * (voltaje / (5.0 - voltaje));
        temperatura = 1.0 / ((log(resistencia / R0) / BETA) + (1.0 / T0)) - 273.15;

        printf(lcd_putc, "\fADC = %3u", q);
        printf(lcd_putc, "\nTemp = %01.2fC", temperatura);
        delay_ms(500);
    }
}

