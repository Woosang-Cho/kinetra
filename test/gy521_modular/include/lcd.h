#ifndef LCD_H_
#define LCD_H_

#include <avr/io.h>
#include <util/delay.h>

// 회로도 기준 포트 및 핀 정의
#define LCD_DATA_PORT PORTA
#define LCD_DATA_DDR  DDRA

#define LCD_CTRL_PORT PORTG
#define LCD_CTRL_DDR  DDRG
#define RS PG2 // PG2 (43번 핀)
#define RW PG1 // PG1 (34번 핀)
#define E  PG0 // PG0 (33번 핀)

// 함수 선언
void LCD_cmd(unsigned char cmd);
void LCD_char(unsigned char data);
void LCD_string(char *str);
void LCD_gotoxy(unsigned char row, unsigned char col);
void LCD_init(void);
void display_state(char *state_str);

#endif /* LCD_H_ */