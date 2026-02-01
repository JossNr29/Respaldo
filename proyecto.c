#include <16F877A.h>
#fuses XT, NOWDT              
#use delay(clock=4M)          
#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7)  

void main() {
    char c;

    while (TRUE) {
        if (kbhit()) {           
            c = getc();          
            
            switch (c) {
                case '1':        
                    output_high(PIN_A1);
                    delay_ms(500);
                    output_high(PIN_A2);
                    output_low(PIN_A3);
                    
                    break;

                case '2':        
                    output_low(PIN_A1);
                    delay_ms(500);
                    output_low(PIN_A2);
                    output_low(PIN_A3);
                    break;

                case '3':       
                    output_low(PIN_A0);
                    delay_ms(500);
                    output_high(PIN_A0);
                    break;

                case '4':       
                    output_low(PIN_A1);
                    delay_ms(1000);
                    output_high(PIN_A1);
                    break;

                default:         
                    break;
            }
        }
    }
}

