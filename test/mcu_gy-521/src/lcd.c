#include "lcd.h"

// LCD에 명령어 전달
void LCD_cmd(unsigned char cmd)
{
    LCD_CTRL_PORT &= ~(1 << RS); // RS = 0 (명령어)
    LCD_CTRL_PORT &= ~(1 << RW); // RW = 0 (쓰기)
    LCD_CTRL_PORT |= (1 << E);   // Enable High
    LCD_DATA_PORT = cmd;
    _delay_us(1);
    LCD_CTRL_PORT &= ~(1 << E);  // Enable Low
    _delay_ms(2);
}

// LCD에 문자 전달
void LCD_char(unsigned char data)
{
    LCD_CTRL_PORT |= (1 << RS);  // RS = 1 (데이터)
    LCD_CTRL_PORT &= ~(1 << RW); // RW = 0 (쓰기)
    LCD_CTRL_PORT |= (1 << E);   // Enable High
    LCD_DATA_PORT = data;
    _delay_us(1);
    LCD_CTRL_PORT &= ~(1 << E);  // Enable Low
    _delay_us(50);
}

// LCD에 문자열 출력
void LCD_string(char *str)
{
    while (*str)
    {
        LCD_char(*str++);
    }
}

// LCD 커서 위치 이동
void LCD_gotoxy(unsigned char row, unsigned char col)
{
    if (row == 0) LCD_cmd(0x80 + col);
    else if (row == 1) LCD_cmd(0xC0 + col);
}

// LCD 초기화
void LCD_init(void)
{
    LCD_DATA_DDR = 0xFF;
    LCD_CTRL_DDR |= (1 << RS) | (1 << RW) | (1 << E);
    _delay_ms(20);

    LCD_cmd(0x38); // 8비트, 2라인, 5x8 폰트
    LCD_cmd(0x0C); // Display ON, Cursor OFF
    LCD_cmd(0x06); // 커서 오른쪽 이동
    LCD_cmd(0x01); // Display Clear
    _delay_ms(2);
}

// 2번째 줄 "State : " 출력 함수
void display_state(char *state_str)
{
    LCD_gotoxy(1, 0);
    LCD_string("State : ");
    LCD_string(state_str);
    LCD_string("        "); // 잔상 지우기용 공백
}