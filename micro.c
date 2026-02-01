#include <16F877A.h>
#fuses XT, NOWDT
#USE DELAY(CLOCK=12M)
#USE RS232(BAUD=9600, XMIT=PIN_C6, RCV=PIN_C7)  

#define Led1 PIN_B4
#define Led2 PIN_B2
#define Led3 PIN_B7
#define Led4 PIN_B6
#define Led5 PIN_B5

void SECUENCIA1() {
    output_high(Led1);
    output_high(Led5);
    delay_ms(600);
    output_low(Led1);
    output_low(Led5);
    delay_ms(600);

    output_high(Led2);
    output_high(Led4);
    delay_ms(600);
    output_low(Led2);
    output_low(Led4);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led2);
    output_high(Led4);
    delay_ms(600);
    output_low(Led2);
    output_low(Led4);
    delay_ms(600);

    output_high(Led1);
    output_high(Led5);
    delay_ms(600);
    output_low(Led1);
    output_low(Led5);
    delay_ms(600);
}

void SECUENCIA2() {
    output_high(Led5);
    delay_ms(600);
    output_low(Led5);
    delay_ms(600);

    output_high(Led4);
    delay_ms(600);
    output_low(Led4);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led2);
    delay_ms(600);
    output_low(Led2);
    delay_ms(600);

    output_high(Led1);
    delay_ms(600);
    output_low(Led1);
    delay_ms(600);

    output_high(Led2);
    delay_ms(600);
    output_low(Led2);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led4);
    delay_ms(600);
    output_low(Led4);
    delay_ms(600);

    output_high(Led5);
    delay_ms(600);
    output_low(Led5);
    delay_ms(600);
}

void SECUENCIA3() {
    output_high(Led1);
    delay_ms(600);
    output_low(Led1);
    delay_ms(600);

    output_high(Led2);
    delay_ms(600);
    output_low(Led2);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led4);
    delay_ms(600);
    output_low(Led4);
    delay_ms(600);

    output_high(Led5);
    delay_ms(600);
    output_low(Led5);
    delay_ms(600);

    output_high(Led4);
    delay_ms(600);
    output_low(Led4);
    delay_ms(600);

    output_high(Led3);
    delay_ms(600);
    output_low(Led3);
    delay_ms(600);

    output_high(Led2);
    delay_ms(600);
    output_low(Led2);
    delay_ms(600);

    output_high(Led1);
    delay_ms(600);
    output_low(Led1);
    delay_ms(600);
}

void main() {
    char c;
    while (True) {
        if (kbhit()) {  
            c = getc();  

            if (c == '1') {
                SECUENCIA1();
            } if (c == '2') {
                SECUENCIA2();
            } if (c == '3') {
                SECUENCIA3();
            }
        }
    }
}

