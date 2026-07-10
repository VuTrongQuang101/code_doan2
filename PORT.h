/*
 * PORT.h
 *
 * Created: 12/22/2025 8:15:25 PM
 * Author: ASUS
 */ 

#ifndef PORT_H_
#define PORT_H_

#include <avr/io.h>

/* ================= DHT11 ================= */
#define DHT11_DDR   DDRA
#define DHT11_PORT  PORTA
#define DHT11_PINR  PINA
#define DHT11_DATA  PA0

/* ================= LED D3-D10 ================= */
/*
    Theo sơ đồ:
    D3  -> PD7
    D4  -> PD6
    D5  -> PD5
    D6  -> PD4
    D7  -> PD3
    D8  -> PD2
    D9  -> PD1 / TXD
    D10 -> PD0 / RXD
*/

#define LED_DDR     DDRD
#define LED_PORT    PORTD

#define LED_D3      PD7
#define LED_D4      PD6
#define LED_D5      PD5
#define LED_D6      PD4
#define LED_D7      PD3
#define LED_D8      PD2
#define LED_D9      PD1
#define LED_D10     PD0

#define LED_MASK    0xFF

#endif