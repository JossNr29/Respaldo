#include <16F877A.h>
#fuses HS,NOWDT,NOPROTECT,NOLVP
#use delay(clock=20000000)
#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7)
#include <lcd.c>

void main() {
    float voltaje, temperatura;
    int adc_val;

    lcd_init();
    lcd_putc("\fMonitor Temp");
    delay_ms(1000);

    setup_adc_ports(ALL_ANALOG);
    setup_adc(ADC_CLOCK_INTERNAL);
    set_adc_channel(0);

    while(TRUE) {
        delay_ms(100);
        adc_val = read_adc(ADC_8_BITS);
        voltaje = adc_val * 5.0 / 255.0;
        temperatura = voltaje * 100.0;

        printf("Temp = %.2fC\n", temperatura);
        lcd_putc("\fTemp Motor:");
        printf(lcd_putc, "\n%.2f C", temperatura);

        delay_ms(1000);
    }
}

