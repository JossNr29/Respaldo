#include <16f877a.h>
#device adc=8
#FUSES XT, NOWDT
#use delay(clock=4M)

#include <LCD.C>  // Asegúrate de tener la librería LCD adecuada

#define TRIG_PIN PIN_A0   // Pin para TRIG del sensor ultrasónico
#define ECHO_PIN PIN_A1   // Pin para ECHO del sensor ultrasónico

long tiempo;             // Variable para almacenar el tiempo
float distancia;         // Variable para almacenar la distancia calculada

// Función para inicializar los pines y el LCD
void setup() {
    lcd_init();               // Inicializa el LCD
    set_tris_a(0x03);         // Configura RA0 (TRIG) como salida y RA1 (ECHO) como entrada
    output_low(TRIG_PIN);     // Asegúrate de que TRIG esté bajo al inicio
    delay_ms(100);            // Pequeña espera al inicio
}

// Función para medir la distancia con el sensor ultrasónico
void medir() {
    // Enviar pulso de 10us al TRIG para iniciar medición
    output_low(TRIG_PIN); 
    delay_us(2);
    output_high(TRIG_PIN);  
    delay_us(10);             
    output_low(TRIG_PIN);  

    // Medir el tiempo que el ECHO permanece en alto
    tiempo = pulse_in(ECHO_PIN, HIGH);  

    // Calcular la distancia en cm: tiempo * velocidad del sonido (0.0343 cm/us) / 2 (porque es ida y vuelta)
    distancia = (float)(tiempo * 0.0343) / 2;
}

// Función principal
void main() {
    setup();  // Inicializar pines y LCD

    for (;;) {
        medir();  // Realizar la medición de distancia

        // Limpiar la pantalla LCD y mostrar la distancia medida
        lcd_putc("\f");  // Limpiar pantalla
        printf(lcd_putc, "Distancia: %.2f cm", distancia); // Mostrar distancia en cm

        delay_ms(200);  // Esperar antes de hacer otra medición
    }
}

