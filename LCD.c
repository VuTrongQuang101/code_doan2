/*
 * CFile1.c
 *
 * Created: 12/22/2025 8:15:43 PM
 *  Author: ASUS
 */ 
#include "LCD.h"

void LCD_Command (char cmd)
{
	LCD_Data_Port = cmd;
	LCD_Command_Port &= ~((1<<RS)|(1<<RW));
	LCD_Command_Port |= (1<<EN);
	_delay_us(1);
	LCD_Command_Port &= ~(1<<EN);
	_delay_ms(2);
}

void LCD_Char (char data)
{
	LCD_Data_Port = data;
	LCD_Command_Port &= ~(1<<RW);
	LCD_Command_Port |= (1<<RS)|(1<<EN);
	_delay_us(1);
	LCD_Command_Port &= ~(1<<EN);
	_delay_ms(1);
}

void LCD_Init (void)
{
	LCD_Data_Dir = 0xFF;
	LCD_Command_Dir |= (1<<RS)|(1<<RW)|(1<<EN);

	_delay_ms(20);
	LCD_Command(0x38);   // 8-bit, 2 line
	LCD_Command(0x0C);   // Display ON, Cursor OFF
	LCD_Command(0x06);   // Auto increment
	LCD_Command(0x01);   // Clear
}

void LCD_String (char *str)
{
	while(*str)
	{
		LCD_Char(*str++);
	}
}

void LCD_String_xy (char row, char pos, char *str)
{
	if(row == 0)
	LCD_Command((pos & 0x0F) | 0x80);
	else
	LCD_Command((pos & 0x0F) | 0xC0);

	LCD_String(str);
}

void LCD_Clear (void)
{
	LCD_Command(0x01);
}
