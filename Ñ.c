#include <16F877A.h>
#fuses XT,NOWDT,NOPROTECT,NOLVP
#use delay(clock=4000000)

void main() {

   set_tris_b(0x00);   // Puerto B como salida

   while(TRUE){
      output_high(PIN_C2);
      output_low(PIN_E2);
      delay_ms(1000);

      output_low(PIN_C2);
      output_high(PIN_E2);
      delay_ms(1000);
   }
}

