/*
 * OpenField Spray Subsystem - Team 101
 * Motor test firmware for PIC18F57Q43 Curiosity Nano (MPLAB X + XC8)
 *
 *   RB3 = SPRAY_GPIO -> JP1 -> R4 -> gate Q1 (low-side MOSFET, motor on J5)
 *   RD5 = BTN_N      -> SW1, active low, hardware debounce (R7/C6/R9)
 *   RD6 = DBG_LED    -> R8 -> D3 (green)
 *
 * Software PWM ~1 kHz (1N4007/1N4001 flyback diode is too slow for 20 kHz).
 * Press SW1 to toggle the motor on/off. Soft start ~0.3 s.
 * Duty is capped so the 3-6 V motor sees ~5-6 V average.
 */

#pragma config FEXTOSC = OFF
#pragma config RSTOSC = HFINTOSC_64MHZ
#pragma config CLKOUTEN = OFF
#pragma config MCLRE = EXTMCLR
#pragma config WDTE = OFF
#pragma config LVP = ON
#pragma config XINST = OFF

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

#define _XTAL_FREQ 64000000UL

/* Set to the supply voltage on J1: 9 V -> 60 %, 12 V -> 45 % */
#define VIN_IS_12V   0
#if VIN_IS_12V
#define DUTY_MAX     45
#else
#define DUTY_MAX     60
#endif

#define RAMP_PERIODS 5      /* +1 % duty every 5 ms -> 0..60 % in ~0.3 s */

#define MOTOR_LAT    LATBbits.LATB3
#define LED_LAT      LATDbits.LATD6
#define BTN_PORT     PORTDbits.RD5

/* One PWM period: 100 steps x 10 us = ~1 ms (~1 kHz) */
static void pwm_period(uint8_t duty)
{
    for (uint8_t i = 0; i < 100; i++) {
        MOTOR_LAT = (i < duty) ? 1 : 0;
        __delay_us(10);
    }
}

void main(void)
{
    /* Digital I/O on ports B and D */
    ANSELB = 0x00;
    ANSELD = 0x00;

    TRISBbits.TRISB3 = 0;   /* motor gate: output */
    MOTOR_LAT = 0;

    TRISDbits.TRISD6 = 0;   /* debug LED: output */
    LED_LAT = 0;

    TRISDbits.TRISD5 = 1;   /* button: input (external pull-up R7) */

    bool    motorOn = false;
    bool    lastBtn = true;
    uint8_t duty    = 0;
    uint8_t rampCnt = 0;

    while (1) {
        /* Toggle on button press (falling edge) */
        bool btn = BTN_PORT;
        if (lastBtn && !btn) {
            motorOn = !motorOn;
        }
        lastBtn = btn;

        /* Soft start up, faster ramp down */
        uint8_t target = motorOn ? DUTY_MAX : 0;
        if (++rampCnt >= RAMP_PERIODS) {
            rampCnt = 0;
            if (duty < target) {
                duty++;
            } else if (duty > target) {
                duty = (duty >= 5) ? (uint8_t)(duty - 5) : 0;
            }
        }

        LED_LAT = motorOn ? 1 : 0;
        pwm_period(duty);
    }
}