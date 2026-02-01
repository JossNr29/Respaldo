#include <16F877A.h>
#device adc=8
#fuses XT, NOWDT, NOPROTECT, NOLVP
#use delay(clock=4000000)
#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7) 

#include <lcd.c>

void main() {
    int8 q;  
    float voltaje, temperatura;

    setup_adc_ports(AN0);
    setup_adc(ADC_CLOCK_INTERNAL);
    lcd_init();

    while (TRUE) {
        set_adc_channel(0);
        delay_ms(10);
        q = read_adc();

        // Conversión del ADC a temperatura (LM35 entrega 10mV/°C)
        voltaje = (q * 5.0) / 255.0;
        temperatura = voltaje * 100.0; 

        // Mostrar en LCD
        printf(lcd_putc, "\fTemp = %01.2fC", temperatura);

        // Enviar temperatura por el puerto serial para MATLAB
        printf("Temp = %01.2fC\n", temperatura);

        delay_ms(500);
    }
}

