#include <16F877A.h>
#fuses XT, NOWDT
#USE DELAY(CLOCK=4M)
#use rs232(parity=N, baud=9600, bits=8, xmit=pin_c6, rcv=pin_c7)

// Definición de pines
#define LED1 PIN_C3   
#define LED2 PIN_C5
#define LED3 PIN_C4
#define LED4 PIN_D3
#define LED5 PIN_D2
#define IN1 PIN_A0  
#define IN2 PIN_A1  
#define IN3 PIN_A2

void secuencia1() {
   output_high(LED1);
   delay_ms(600);
   output_low(LED1);  
 
   output_high(LED3);
   delay_ms(600);
   output_low(LED3);
     
   output_high(LED5);
   delay_ms(600);
   output_low(LED5);
}

void secuencia2() {
   output_high(LED1);
   output_high(LED5);
   delay_ms(600);
   output_low(LED1);
   output_low(LED5);
   
   output_high(LED2);
   output_high(LED3);
   output_high(LED4);
   delay_ms(600);
   output_low(LED2);
   output_low(LED3);
   output_low(LED4);
}

void secuencia3() {
   output_high(LED2);
   output_high(LED4);
   delay_ms(600);
   output_low(LED2);
   output_low(LED4);
   
   output_high(LED1);
   output_high(LED3);
   output_high(LED5);
   delay_ms(600);
   output_low(LED1);
   output_low(LED3);
   output_low(LED5);
}

void main() {
   int direccion;
   while (TRUE) {
      direccion = getc();
      switch (direccion) {
         case '0':  // Avanzar
            secuencia1();
            break;
            
         case '1':  // Retroceder
            secuencia2();
            break;
            
         case '2':  // Derecha
            secuencia3();
            break;
            
         default:
            break;
      }
   }
}
