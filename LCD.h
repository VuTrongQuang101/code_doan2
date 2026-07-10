/*
 * IncFile2.h
 *
 * Created: 12/22/2025 8:15:33 PM
 *  Author: ASUS
 */ 


#ifndef LCD_16X2_H_
#define LCD_16X2_H_

#define F_CPU 8000000UL

#include <avr/io.h>
#include <util/delay.h>

/* LCD DATA: PC0 -> PC7 */
#define LCD_Data_Dir   DDRC
#define LCD_Data_Port  PORTC

/* LCD CONTROL: PORTD */
#define LCD_Command_Dir   DDRD
#define LCD_Command_Port  PORTD

#define RS PD6
#define RW PD5
#define EN PD7

void LCD_Command (char);
void LCD_Char (char);
void LCD_Init (void);
void LCD_String (char*);
void LCD_String_xy (char,char,char*);
void LCD_Clear (void);

#endif
