#include <16F877A.h>
#fuses HS, NOWDT, NOPROTECT, NOLVP
#use delay(crystal=4MHz)

#include <lcd.c>

// Configuración de pines como E/S estándar
#use standard_io(B)
#use standard_io(C)
#use standard_io(D)

// Definición de constantes
#define LIMITE_VEHICULOS 9999  // Límite máximo de vehículos permitidos

// Variables de conteo
unsigned int16 vehiculos_dentro = 0;
unsigned int16 entradas = 0;
unsigned int16 salidas = 0;

// Función para actualizar el LCD con los valores actuales
void actualizar_lcd() {
   lcd_gotoxy(1, 1);
   printf(lcd_putc, "Ent:%4lu Sal:%4lu", entradas, salidas);

   lcd_gotoxy(1, 2);
   printf(lcd_putc, "Dentro:%4lu     ", vehiculos_dentro);
}

// Función para simular la apertura de la pluma de entrada
void activar_pluma_entrada() {
   if (vehiculos_dentro < LIMITE_VEHICULOS) {
      output_high(PIN_C0);       // Activa motor de entrada
      delay_ms(1000);            // Simula tiempo de apertura
      output_low(PIN_C0);        // Desactiva motor

      entradas++;
      vehiculos_dentro++;
      actualizar_lcd();
   } else {
      lcd_gotoxy(1, 2);
      lcd_putc("Estac. lleno    ");
      delay_ms(1500);
      actualizar_lcd();
   }
}

// Función para simular la apertura de la pluma de salida
void activar_pluma_salida() {
   if (vehiculos_dentro > 0) {
      output_high(PIN_C1);       // Activa motor de salida
      delay_ms(1000);            // Simula tiempo de apertura
      output_low(PIN_C1);        // Desactiva motor

      salidas++;
      vehiculos_dentro--;
      actualizar_lcd();
   } else {
      lcd_gotoxy(1, 2);
      lcd_putc("Estac. vacio    ");
      delay_ms(1500);
      actualizar_lcd();
   }
}

void main() {
   // Inicialización del sistema
   lcd_init();
   output_low(PIN_C0);
   output_low(PIN_C1);

   lcd_gotoxy(1, 1);
   lcd_putc("Sistema Estacion.");
   lcd_gotoxy(1, 2);
   lcd_putc("Inicializando...");
   delay_ms(2000);

   actualizar_lcd();

   // Bucle principal
   while(TRUE) {
      // Si se presiona el botón de entrada (B0)
      if (input(PIN_B0)) {
         while (input(PIN_B0));  // Espera a que se suelte (anti-rebote)
         activar_pluma_entrada();
      }

      // Si se presiona el botón de salida (B1)
      if (input(PIN_B1)) {
         while (input(PIN_B1));  // Espera a que se suelte (anti-rebote)
         activar_pluma_salida();
      }

      delay_ms(100); // Anti-rebote adicional y estabilidad
   }
}

