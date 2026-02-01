#include <16F877A.h>
#device adc=8
#fuses XT, NOWDT, NOPROTECT, NOLVP
#use delay(clock=4000000)
#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7) 

#include <lcd.c>
#include <math.h>  // Para log()

// Parámetros del Termistor
#define R_SERIE 10000.0  // Resistencia en serie
#define BETA 3950.0      // Coeficiente Beta del termistor
#define R0 10000.0       // Resistencia del termistor a 25°C
#define T0 298.15        // Temperatura en Kelvin (25°C en Kelvin)

void main() {
    int8 q_temp, q_frec; // Lecturas del ADC (0-255)
    float v_temp, temp_C;
    float p_frec, h_frec;

    // Configuración del ADC
    setup_adc_ports(ALL_ANALOG); // Habilita AN0 y AN1
    setup_adc(ADC_CLOCK_INTERNAL);

    lcd_init(); // Inicializa el LCD

    while (TRUE) {
        // Leer sensor de frecuencia (AN0)
        set_adc_channel(0);
        delay_us(20);
        q_frec = read_adc();
        p_frec = 5.0 * q_frec / 255.0; 
        h_frec = p_frec * 50 * 1 / 0.00001 / 1000;

        // Leer sensor de temperatura (AN1 - Termistor)
        set_adc_channel(1);
        delay_us(20);
        q_temp = read_adc();
        v_temp = (q_temp * 5.0) / 255.0; 

        // Evitar error por división por 0
        if (v_temp == 5.0) v_temp = 4.99; 

        // Calcular la resistencia del termistor
        float resistencia = R_SERIE * (v_temp / (5.0 - v_temp));
        
        // Calcular temperatura en Kelvin y luego a Celsius
        temp_C = 1.0 / ((log(resistencia / R0) / BETA) + (1.0 / T0)) - 273.15;

        // Mostrar en LCD
        lcd_putc("\f");
        printf(lcd_putc, "Frec: %3u %.1f Hz\n", q_frec, h_frec);
        printf(lcd_putc, "Temp: %3u %.1fC", q_temp, temp_C);

        // Enviar datos a MATLAB en formato CSV: "Frec=XXX, Temp=YYY"
        printf("Frec=%d,Temp=%.1f\n", (int)h_frec, temp_C);

        delay_ms(100);
    }
}

