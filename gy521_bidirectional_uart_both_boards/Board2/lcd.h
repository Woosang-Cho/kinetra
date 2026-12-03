#ifndef __lcd_h
#define __lcd_h

#include <iom128v.h>
#include "my128.h"

#define LCD_WDATA PORTA
#define LCD_WINST PORTA
#define LCD_CTRL PORTG
#define LCD_EN 0
#define LCD_RW 1
#define LCD_RS 2

#define On 1
#define Off 0

#define RIGHT 1
#define LEFT 0

#define sbi(x,y) (x |= (1<<y))
#define cbi(x,y) (x &= ~(1<<y))

void LCD_delay(Byte me);
void PortInit(void);
void LCD_Data(Byte ch);
void LCD_Comm(Byte ch);
void LCD_Shift(char p);
void LCD_CHAR(Byte c);
void LCD_STR(Byte *str);
void LCD_pos(unsigned char row, unsigned char col);
void LCD_Clear(void);
void LCD_Init(void);
void Cursor_Home(void);
void Interrupt_init(void);
#endif
