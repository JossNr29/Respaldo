#include <16F877A.h>
#device adc=8
#fuses XT, NOWDT, NOPROTECT, NOLVP
#use delay(clock=4000000)
#include <lcd.c>
#use rs232(parity=N, baud=9600, bits=8, xmit=pin_c6, rcv=pin_c7)

void main() {
    int8 q;  // Valor del ADC (0-255)

    setup_adc_ports(AN0);                
    setup_adc(ADC_CLOCK_INTERNAL);        

    lcd_init();                           

    while (TRUE) {
        set_adc_channel(0);               
        delay_ms(1);                     
        q = read_adc();                   
        
        // Mostrar en la LCD
        printf(lcd_putc, "\fADC = %3u", q);     

        // Enviar el dato del ADC en formato ASCII con un salto de línea
        printf("%u\n", q);    

        delay_ms(100);  
    }
}
