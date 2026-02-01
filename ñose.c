#include <16F877A.h>
#fuses XT, NOWDT
#USE DELAY(CLOCK=4M)

#define PB1 PIN_A0
#define PB2 PIN_A1
#define PB3 PIN_A2
#define Led1 PIN_C3
#define Led2 PIN_C5
#define Led3 PIN_C4
#define Led4 PIN_D3
#define Led5 PIN_D2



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

void main()
{
while (True)
{
if(input(PB1)==1)
{
SECUENCIA1();
}
if(input(PB2)==1)
{
SECUENCIA2();
}

if(input(PB3)==1)
{
SECUENCIA3();
}

}
}
