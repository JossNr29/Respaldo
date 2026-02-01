#include <16f877a.h>
#device adc=8 // ADC de 8 bits (0-255)

#FUSES XT, NOWDT
#use delay(clock=4000000)
#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7) // UART: TX = RC6, RX = RC7

#include <LCD.C>

#define LED1 PIN_A0

void main() {
    char comando;
    int8 adc_val;
    float voltaje, temperatura;

    // Configurar ADC
    setup_adc_ports(ALL_ANALOG);
    setup_adc(ADC_CLOCK_INTERNAL);

    lcd_init(); // Inicializa el LCD

    while (TRUE) {
        // Leer sensor KY-028 en canal AN1 (PIN_A1)
        set_adc_channel(1);
        delay_us(20);
        adc_val = read_adc();
        voltaje = (adc_val * 5.0) / 255.0;

        // Aproximación de temperatura para sensor KY-028
        // (ajusta según pruebas reales si lo necesitas)
        temperatura = (voltaje - 0.5) * 100.0;

        // Mostrar en LCD
        lcd_putc("\f");
        lcd_gotoxy(1, 1);
        printf(lcd_putc, "Temp Motor:");
        lcd_gotoxy(1, 2);
        printf(lcd_putc, "%.2f C", temperatura);

        // Enviar datos a C# por UART
        printf("<0,0,%.2f>\n", temperatura);

        // Control de LED por comando serial
        if (kbhit()) {
            comando = getc();
            if (comando == '1') {
                output_high(LED1); // Enciende LED
            }
            else if (comando == '0') {
                output_low(LED1); // Apaga LED
            }
        }

        delay_ms(100);
    }
}

