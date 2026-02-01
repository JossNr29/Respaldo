#include <16F877A.h>
#fuses XT,NOWDT,NOPROTECT,NOLVP
#use delay(clock=4000000)

#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7, bits=8, parity=N)

void main() {

char dato;   // ?? char, no int

// ?? Configurar puertos
set_tris_c(0b00000000);   // Todo PORTC como salida
set_tris_b(0b00000000);   // (por si usas B después)

// ?? Inicializar salidas
output_low(PIN_C0);
output_low(PIN_C1);

while(TRUE){
   if(kbhit()){
      dato = getc();

      if(dato == 'A'){
         output_high(PIN_C0);
         output_low(PIN_C1);
      }
      else if(dato == 'B'){
         output_high(PIN_C1);
         output_low(PIN_C0);
      }
      else if(dato == 'C'){
         output_low(PIN_C0);
         output_low(PIN_C1);
      }
   }
}
}

