#include "lcd.h"
#include "stm32f103xb.h"
#include "delay.h"

#define RS 8
#define RW 9
#define DB0 0 //pin de datos

int pines[10] = {0,1,2,3,4,5,6,7,8,9}; // 0-7 datos 8=rs 9=rw
int i = 0;

void lcd_init() {
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    for (i = 0; i < 10; i++) {
        if (i < 8) {
            GPIOA->CRL &= ~(0xF << (pines[i] * 4));
            GPIOA->CRL |= (0x1 << (pines[i] * 4));
        } else {
            GPIOA->CRH &= ~(0xF << ((pines[i] % 8) * 4));
            GPIOA->CRH |= (0x1 << ((pines[i] % 8) * 4));
        }
    }
    delay_ms(1);//el delay para q prenda la pantalla
    lcd_sendCmd(0x38); //8 bits 2 líneas 5x8 
    lcd_sendCmd(0x0C); //display on, cursor off
    lcd_sendCmd(0x01); //limpiar pantalla
    delay_ms(2);//el delay para q limpie
    lcd_sendCmd(0x06); //modo entrada
}

void lcd_send(char datos, int rs_state) {
    //rs-> 1 caracter, rs->0 comando
    if (rs_state)
        GPIOA->BSRR|=(1 << RS);
    else
        GPIOA->BSRR|= (1 << (RS + 16));
    GPIOA->BSRR|=(0xFF << (DB0 + 16)); //limpiar datos
    GPIOA->BSRR|=(datos << DB0);//mandar datos
    //habilitar el coso
    GPIOA->BSRR|=(1 << RW);
    delay_us(1);
    GPIOA->BSRR|=(1 << (RW + 16));
    delay_us(50);
}

void lcd_sendCmd(char cmd) {
    lcd_send(cmd, 0);
}

void lcd_sendChar(char c) {
    lcd_send(c, 1);
}

void lcd_print(char *str) {
    while (*str) {
        lcd_sendChar(*str++);
    }
}

void lcd_setCursor(int row, int col) {
    int files[4] ={0x80, 0xC0, 0x94, 0xD4};
    int posicion = files[row] + col;
    lcd_sendCmd(posicion);
}

void lcd_clear() {
    lcd_sendCmd(0x01);
    delay_ms(2);
}

void lcd_scrollDisplayLeft() {
    lcd_sendCmd(0x18);
}

void lcd_scrollDisplayRight() {
    lcd_sendCmd(0x1C);
}

void lcd_backlight() {
     for(i=0; i<10; i++){
        GPIOA->BSRR |=(1<<pines[i]+16);
}
}

void lcd_noBacklight(){
     for(i=0; i<10; i++){
        GPIOA->BSRR |=(1<<pines[i]+16);
    }
    GPIOA->BSRR |=(1<<pines[3]);
}

void lcd_createChar(int num, uint8_t datos[8]) {
    lcd_sendCmd(0x40+ (num* 8));
for (int i=0; i<8; i++) {
    lcd_sendChar(datos[i]);
}
    }
