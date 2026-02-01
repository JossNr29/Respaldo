#include <16f877a.h>
#device adc=8 // Configura ADC a 8 bits

#FUSES XT, NOWDT
#use delay(clock=4M)
#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7) // Configuración UART

#include <LCD.C>

void main() {
    int8 q; // ADC de 8 bits
    
    float p;      
    float h;

    // Configuración del ADC
    setup_adc_ports(AN0); // Configura solo AN0 como entrada analógica
    setup_adc(ADC_CLOCK_INTERNAL);

    lcd_init(); // Inicializa el LCD

    for (;;) {
        set_adc_channel(0); // Selecciona el canal AN0
        delay_us(20); // Tiempo de estabilización del canal ADC

        q = read_adc(); // Lee el valor del ADC (8 bits)
        p = 5.0 * q / 255.0; 
        h = p*50*1/0.00001/1000;
        
        

        // Imprime en el LCD
        lcd_putc("\f"); // Limpia el LCD
        printf(lcd_putc, "ADC Bits = %3u", q); // Muestra los bits del AD
        printf(lcd_putc, "\nHZ = %01.2fV", h);  //imprimi


        // Envía solo los bits del ADC a MATLAB por UART
        printf("%3u\n", q); // Solo se envían los bits del ADC
        
        delay_ms(100); // Retardo de 100 ms
    }
}
