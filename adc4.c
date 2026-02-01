#include <16F877A.h>
#device adc=8
#fuses XT, NOWDT, NOPROTECT, NOLVP
#use delay(clock=4M)
#include <lcd.c>
#include <math.h>  // Se requiere para log()

#define R_SERIE 10000.0  // Resistencia en serie en ohmios
#define BETA 3950.0      // Coeficiente Beta del termistor
#define R0 10000.0       // Resistencia del termistor a 25°C
#define T0 298.15        // Temperatura en Kelvin (25°C en Kelvin)

void main() {
    int8 q;       // Lectura del ADC (0-255)
    float voltaje, resistencia, temperatura;

    setup_adc_ports(AN0);
    setup_adc(ADC_CLOCK_INTERNAL);
    lcd_init();

    while (TRUE) {
        set_adc_channel(0);
        delay_ms(10);
        q = read_adc();

        // Evita divisiones por cero
        if (q == 0) q = 1;

        // Conversión de ADC a voltaje
        voltaje = (q * 5.0) / 255.0;

        // Cálculo de la resistencia del termistor (invertida si la lectura es incorrecta)
        resistencia = R_SERIE * (voltaje / (5.0 - voltaje));

        // Cálculo de la temperatura en Kelvin usando la ecuación de Beta
        temperatura = 1.0 / ((log(resistencia / R0) / BETA) + (1.0 / T0));

        // Convertimos de Kelvin a Celsius
        temperatura -= 273.15;

        // Mostrar valores en LCD
        printf(lcd_putc, "\fADC = %3u", q);
        printf(lcd_putc, "\nTemp = %01.2fC", temperatura);

        delay_ms(500);
    }
}

