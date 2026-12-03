#include <iom128v.h>
#include "my128.h"
#include "lcd.h"

#define INT0 0
#define INT1 1
#define ISC00 0
#define ISC01 1
#define ISC10 2
#define ISC11 3

#pragma interrupt_handler int0_isr:iv_EXT_INT0
#pragma interrupt_handler int1_isr:iv_EXT_INT1
#pragma interrupt_handler timer2_ovf_isr:iv_TIM2_OVF

unsigned long int freq=0;
volatile unsigned int time=0;
volatile unsigned char btn0=0,btn1=0;

unsigned char body=0;
unsigned char target=5;
unsigned char senddata=0;
unsigned char rxdata=0;
unsigned char exercise_done=0;

unsigned char selectmode=0;
unsigned char body_selected=0;
unsigned char goal_selected=0;

Byte str0[]="BODY:";
Byte str1[]="GOAL:";

void Init_USART0(void){
    UBRR0H=0x00;
    UBRR0L=103;
    UCSR0A=0x00;
    UCSR0B=(1<<RXEN0)|(1<<TXEN0);
    UCSR0C=(1<<UPM01)|(1<<UCSZ01)|(1<<UCSZ00);
}

void putch_USART0(unsigned char data){
    while(!(UCSR0A&(1<<UDRE0)));
    UDR0=data;
}

/* Receive one status byte from Board 1 without blocking. */
unsigned char getch_USART0(unsigned char *data){
    unsigned char status;

    if(!(UCSR0A & (1<<RXC0)))
        return 0;

    status = UCSR0A;

    /* Discard bytes with parity, framing, or overrun errors. */
    if(status & ((1<<FE0) | (1<<DOR0) | (1<<UPE0))){
        (void)UDR0;
        return 0;
    }

    *data = UDR0;
    return 1;
}


void timer2_ovf_isr(void){
    freq++;

    if(freq==62500){
        time++;
        freq=0;
    }
}

void timer_init2(void){
    TCCR2=(1<<CS20);
    TCNT2=0;
    TIMSK|=(1<<TOIE2);
}

void int0_isr(void){
    btn0=1;
}

void int1_isr(void){
    btn1=1;
}

void Init_INT(void){
    EICRA &= ~((1<<ISC00)|(1<<ISC01)|(1<<ISC10)|(1<<ISC11));
    EICRA |= (1<<ISC01)|(1<<ISC11);
    EIMSK |= (1<<INT0)|(1<<INT1);
    SREG |= 0x80;
}

void Send_Data(void){
    senddata=(body<<4)|(target==10?1:0);
    putch_USART0(senddata);
}

void LCD_ClearLine(unsigned char line){
    unsigned char i;
    LCD_pos(line,0);
    for(i=0;i<16;i++)
        LCD_STR((Byte *)" ");
}

void LCD_Display_Status(void){
    LCD_ClearLine(0);
    LCD_ClearLine(1);
    LCD_pos(0,0);
    LCD_STR((Byte *)"EXERCISE DONE");
    LCD_pos(1,0);
    LCD_STR((Byte *)"TARGET REACHED");
}


void LCD_Display(void){
    LCD_ClearLine(0);
    LCD_ClearLine(1);
    LCD_pos(0,0);
    if(selectmode==1)
        LCD_STR((Byte *)"ARM");
    else if(selectmode==3)
        LCD_STR((Byte *)"5 TIMES");
    else{
        LCD_STR(str0);
        if(body_selected==1){
            LCD_pos(0,6);
            LCD_STR((Byte *)(body==0?"ARM":"LEG"));
        }
    }
    LCD_pos(1,0);
    if(selectmode==1)
        LCD_STR((Byte *)"LEG");
    else if(selectmode==3)
        LCD_STR((Byte *)"10 TIMES");
    else{
        LCD_STR(str1);
        if(goal_selected==1){
            LCD_pos(1,6);
            LCD_STR((Byte *)(target==5?"5 TIMES":"10 TIMES"));
        }
    }
}

void main(void){
    PortInit();
    LCD_Init();
    Init_USART0();
    Init_INT();
    timer_init2();
    LCD_Display();
    while(1){
        /* Receive exercise status from Board 1. */
        if(getch_USART0(&rxdata)){
            if(rxdata == 0xF1){
                exercise_done=1;
                LCD_Display_Status();
            }
            else if(rxdata == 0xF0){
                exercise_done=0;
                LCD_Display();
            }
        }

        if(btn0==1 || btn1==1){
            /* A new user interaction dismisses the completion screen. */
            if(exercise_done==1)
                exercise_done=0;
            if(btn0==1){
                btn0=0;
                if(selectmode==0)
                    selectmode=1;
                else if(selectmode==1){
                    body=0;
                    body_selected=1;
                    selectmode=2;
                }
                else if(selectmode==3){
                    target=5;
                    goal_selected=1;
                    selectmode=0;
                }
            }
            else if(btn1==1){
                btn1=0;
                if(selectmode==0)
                    selectmode=3;
                else if(selectmode==1){
                    body=1;
                    body_selected=1;
                    selectmode=2;
                }
                else if(selectmode==2)
                    selectmode=3;
                else if(selectmode==3){
                    target=10;
                    goal_selected=1;
                    selectmode=0;
                }
            }
            if(body_selected==1 && goal_selected==1)
                Send_Data();
            LCD_Display();
        }
    }
}
