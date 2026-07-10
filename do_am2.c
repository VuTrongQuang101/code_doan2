/*
 * dht11.c
 *
 * Created: 12/22/2025 8:13:17 PM
 * Author: ASUS
 * Updated by: Gemini (2026)
 */

#define F_CPU 8000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include <stdint.h>

#include "LCD.h"
#include "PORT.h"

/* ================= LED D3-D10 ================= */
/*
    Theo s? ??:
    D3  -> PD7
    D4  -> PD6
    D5  -> PD5
    D6  -> PD4
    D7  -> PD3
    D8  -> PD2
    D9  -> PD1 / TXD
    D10 -> PD0 / RXD

    M?ch s? d?ng LED Active LOW:
    0 = S�ng
    1 = T?t
*/

#define LED_DDR     DDRD
#define LED_PORT    PORTD

/* ================= DHT11 DATA ================= */
uint8_t I_RH, D_RH, I_Temp, D_Temp, Checksum;

/* ================= LED FUNCTIONS ================= */
void LED_Init(void)
{
    LED_DDR = 0xFF;      // C?u h�nh PORTD l� Output
    LED_PORT = 0xFF;     // T?t to�n b? LED ban ??u (M?c HIGH)
}

void LED_All_On(void)
{
    LED_PORT = 0x00;     // S�ng h?t c? 8 LED D3-D10
}

void LED_All_Off(void)
{
    LED_PORT = 0xFF;     // T?t h?t c? 8 LED D3-D10
}

/* ================= DHT11 FUNCTIONS ================= */
void DHT11_Request(void)
{
    DHT11_DDR  |= (1 << DHT11_DATA);   // Output
    DHT11_PORT |= (1 << DHT11_DATA);   // Pull-up ON

    DHT11_PORT &= ~(1 << DHT11_DATA);  // K�o LOW xu?ng
    _delay_ms(20);

    DHT11_PORT |= (1 << DHT11_DATA);   // K�o HIGH l�n l?i
}

void DHT11_Response(void)
{
    DHT11_DDR &= ~(1 << DHT11_DATA);   // Chuy?n th�nh Input

    while (DHT11_PINR & (1 << DHT11_DATA));       // Ch? xu?ng m?c LOW
    while (!(DHT11_PINR & (1 << DHT11_DATA)));    // Ch? l�n m?c HIGH
    while (DHT11_PINR & (1 << DHT11_DATA));       // Ch? v? m?c LOW l?i
}

uint8_t DHT11_Read(void)
{
    uint8_t data = 0;

    for (uint8_t i = 0; i < 8; i++)
    {
        while (!(DHT11_PINR & (1 << DHT11_DATA))); // Ch? l�n m?c HIGH

        _delay_us(30);

        if (DHT11_PINR & (1 << DHT11_DATA))
        {
            data = (data << 1) | 1;
        }
        else
        {
            data = (data << 1);
        }

        while (DHT11_PINR & (1 << DHT11_DATA));    // Ch? xu?ng m?c LOW
    }

    return data;
}

/* ================= MAIN PROGRAM ================= */
int main(void)
{
    char buffer[6];

    // Kh?i t?o c�c ngo?i vi
    LED_Init();

    // Nh�y test LED l�c v?a c?p ngu?n kh?i ??ng
    LED_All_On();
    _delay_ms(1000);
    LED_All_Off();
    _delay_ms(500);

    LCD_Init();
    LCD_Clear();

    // Hi?n th? khung ch? c? ??nh tr�n LCD
    LCD_String_xy(0, 0, "Humidity:");
    LCD_String_xy(1, 0, "Temp:");

    while (1)
    {
        // G?i t�n hi?u v� ??c d? li?u t? c?m bi?n DHT11
        DHT11_Request();
        DHT11_Response();

        I_RH     = DHT11_Read();
        D_RH     = DHT11_Read();
        I_Temp   = DHT11_Read();
        D_Temp   = DHT11_Read();
        Checksum = DHT11_Read();

        // Ki?m tra t�nh to�n v?n c?a d? li?u (Checksum)
        if ((I_RH + D_RH + I_Temp + D_Temp) == Checksum)
        {
            // ---- 1. Hi?n th? ?? ?m ----
            itoa(I_RH, buffer, 10);
            LCD_String_xy(0, 10, "   ");
            LCD_String_xy(0, 10, buffer);
            LCD_String_xy(0, 13, "%");

            // ---- 2. Hi?n th? nhi?t ?? ----
            itoa(I_Temp, buffer, 10);
            LCD_String_xy(1, 6, "   ");
            LCD_String_xy(1, 6, buffer);

            itoa(D_Temp, buffer, 10);
            LCD_String_xy(1, 8, ",");
            LCD_String_xy(1, 9, buffer);
            LCD_String_xy(1, 11, "C");

        
            if (I_Temp > 40)
            {
               
                LED_PORT = 0x00; 
            }
            else if (I_Temp > 35)
            {
                LED_PORT = 0x03; 
            }
            else if (I_Temp > 30)
            {
  
                LED_PORT = 0x0F; 
            }
            else if (I_Temp > 25)
            {
                
                LED_PORT = 0x3F; 
            }
            else
            {
                
                LED_PORT = 0xFF; 
            }
        }
        else
        {
            LCD_String_xy(0, 10, "ERR");
        }

        _delay_ms(500);
    }
}