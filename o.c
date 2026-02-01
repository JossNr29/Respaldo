#include <16F877A.h>
#fuses XT, NOWDT, NOPROTECT, NOLVP
#use delay(clock=4000000)
#include <lcd.c>
#use rs232(parity=N, baud=9600, bits=8, xmit=pin_c6, rcv=pin_c7)

int sumar(int a, int b) {
    return a + b;
}

int restar(int a, int b) {
    return a - b;
}

void main() {
    char operacion;
    int dato1, dato2, resultado;

    lcd_init();
    lcd_putc("\fSistema Listo\nEsperando datos");

    while (TRUE) {
        lcd_putc("\fOperacion\n(S o R):");
        operacion = getc();
        

        if (operacion == 'S' || operacion == 'R') {
            lcd_putc("\fOperacion recibida:");
            delay_ms(500);
            lcd_putc("\n");
            lcd_putc(operacion);
            delay_ms(500);

            lcd_putc("\fIngrese 1er num:");
            dato1 = getc();

            lcd_putc("\fIngrese 2do num:");
            dato2 = getc();

            if (operacion == 'S') {
                resultado = sumar(dato1, dato2);
                resultado = resultado - 96;
               // resultado = dato1 + dato2 - 96;
                lcd_putc("\fResultado:\nSuma = ");
            } else if (operacion == 'R') {
                resultado = restar(dato1, dato2);
                lcd_putc("\fResultado:\nResta = ");
            }

            printf(lcd_putc, "%d", resultado);
            delay_ms(3000);
        } else {
            lcd_putc("\fOperacion no valida");
            delay_ms(2000);
        }

        lcd_putc("\fEsperando datos...");
    }
}
