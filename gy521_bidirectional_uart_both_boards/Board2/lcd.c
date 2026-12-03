#include "lcd.h"

void LCD_delay(Byte ms){
    delay_ms(ms);
}

void PortInit(void){
    DDRA = 0xFF;
    DDRG = 0x0F;
}

void LCD_Data(Byte ch){
    LCD_CTRL |= (1<<LCD_RS);
    LCD_CTRL &= ~(1<<LCD_RW);
    LCD_CTRL |= (1<<LCD_EN);
    //101
    delay_us(50);
    LCD_WDATA = ch;//데이터 쓰기
    delay_us(50);
    LCD_CTRL &= ~(1<<LCD_EN);
}

void LCD_Comm(Byte ch){
    LCD_CTRL &= ~(1<<LCD_RS);
    LCD_CTRL &= ~(1<<LCD_RW);
    LCD_CTRL |= (1<<LCD_EN);
    //001
    delay_us(50);
    LCD_WINST = ch;//명렁어 쓰기
    delay_us(50);
    LCD_CTRL &= ~(1<<LCD_EN);
}

void LCD_CHAR(Byte c){
    LCD_Data(c);
    delay_ms(1);
}

void LCD_STR(Byte *str){
    while(*str != 0){
        LCD_CHAR(*str);
        str++;
    }
}

void LCD_pos(unsigned char col, unsigned char row){
    LCD_Comm(0x80 | (row+col*0x40));
}

void LCD_Clear(void){
    LCD_Comm(0x01);
    LCD_delay(2);
}

void LCD_Init(void){
    LCD_Comm(0x38);
    LCD_delay(2);
    LCD_Comm(0x38);
    LCD_delay(2);
    LCD_Comm(0x38);
    LCD_delay(2);
    LCD_Comm(0x0e);
    LCD_delay(2);
    LCD_Comm(0x06);
    LCD_delay(2);
    LCD_Clear();
}

void LCD_Shift(char p){
    if(p == RIGHT){
        LCD_Comm(0x1C);
        LCD_delay(1);
    }

    else if(p == LEFT){
        LCD_Comm(0x18);
        LCD_delay(1);
    }
}

void cursor_home(void){
    LCD_Comm(0x02);
    LCD_delay(2);
}

void Interrupt_init(void){
    EIMSK= 1<<INT0;
    EICRA=1<<ISC01;
    SREG |= 0x80;
}
