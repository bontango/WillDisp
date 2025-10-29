/* 
 * File:   def.h
 * Author: th
 * part of LISY80NG - Displays
 * Version 200
 * 24.12.2015
 */

#ifndef DEF_H
#define	DEF_H

// PIC18F67K40 Configuration Bit Settings

// 'C' source line config statements

// CONFIG1L
#pragma config FEXTOSC = OFF    // External Oscillator mode Selection bits (Oscillator not enabled)
#pragma config RSTOSC = HFINTOSC_64MHZ// Power-up default value for COSC bits (HFINTOSC with HFFRQ = 64 MHz and CDIV = 1:1)

// CONFIG1H
#pragma config CLKOUTEN = OFF   // Clock Out Enable bit (CLKOUT function is disabled)
#pragma config CSWEN = ON       // Clock Switch Enable bit (Writing to NOSC and NDIV is allowed)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enable bit (Fail-Safe Clock Monitor enabled)

// CONFIG2L
#pragma config MCLRE = EXTMCLR  // Master Clear Enable bit (If LVP = 0, MCLR pin is MCLR; If LVP = 1, RG5 pin function is MCLR )
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (Power up timer disabled)
#pragma config LPBOREN = OFF    // Low-power BOR enable bit (ULPBOR disabled)
#pragma config BOREN = SBORDIS  // Brown-out Reset Enable bits (Brown-out Reset enabled , SBOREN bit is ignored)

// CONFIG2H
#pragma config BORV = VBOR_2P45 // Brown Out Reset Voltage selection bits (Brown-out Reset Voltage (VBOR) set to 2.45V)
#pragma config ZCD = OFF        // ZCD Disable bit (ZCD disabled. ZCD can be enabled by setting the ZCDSEN bit of ZCDCON)
#pragma config PPS1WAY = ON     // PPSLOCK bit One-Way Set Enable bit (PPSLOCK bit can be cleared and set only once; PPS registers remain locked after one clear/set cycle)
#pragma config STVREN = ON      // Stack Full/Underflow Reset Enable bit (Stack full/underflow will cause Reset)
#pragma config DEBUG = OFF      // Debugger Enable bit (Background debugger disabled)
#pragma config XINST = OFF      // Extended Instruction Set Enable bit (Extended Instruction Set and Indexed Addressing Mode disabled)

// CONFIG3L
#pragma config WDTCPS = WDTCPS_31// WDT Period Select bits (Divider ratio 1:65536; software control of WDTPS)
#pragma config WDTE = OFF       // WDT operating mode (WDT Disabled; SWDTEN is ignored)

// CONFIG3H
#pragma config WDTCWS = WDTCWS_7// WDT Window Select bits (window always open (100%); software control; keyed access not required)
#pragma config WDTCCS = SC      // WDT input clock selector (Software Control)

// CONFIG4L
#pragma config WRT0 = OFF       // Write Protection Block 0 (Block 0 (000800-003FFFh) not write-protected)
#pragma config WRT1 = OFF       // Write Protection Block 1 (Block 1 (004000-007FFFh) not write-protected)
#pragma config WRT2 = OFF       // Write Protection Block 2 (Block 2 (008000-00BFFFh) not write-protected)
#pragma config WRT3 = OFF       // Write Protection Block 3 (Block 3 (00C000-00FFFFh) not write-protected)
#pragma config WRT4 = OFF       // Write Protection Block 3 (Block 4 (010000-013FFFh) not write-protected)
#pragma config WRT5 = OFF       // Write Protection Block 3 (Block 5 (014000-017FFFh) not write-protected)
#pragma config WRT6 = OFF       // Write Protection Block 3 (Block 6 (018000-01BFFFh) not write-protected)
#pragma config WRT7 = OFF       // Write Protection Block 3 (Block 7 (01C000-01FFFFh) not write-protected)

// CONFIG4H
#pragma config WRTC = OFF       // Configuration Register Write Protection bit (Configuration registers (300000-30000Bh) not write-protected)
#pragma config WRTB = OFF       // Boot Block Write Protection bit (Boot Block (000000-0007FFh) not write-protected)
#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM not write-protected)
#pragma config SCANE = ON       // Scanner Enable bit (Scanner module is available for use, SCANMD bit can control the module)
#pragma config LVP = ON         // Low Voltage Programming Enable bit (Low voltage programming enabled. MCLR/VPP pin function is MCLR. MCLRE configuration bit is ignored)

// CONFIG5L
#pragma config CP = OFF         // UserNVM Program Memory Code Protection bit (UserNVM code protection disabled)
#pragma config CPD = OFF        // DataNVM Memory Code Protection bit (DataNVM code protection disabled)

// CONFIG5H

// CONFIG6L
#pragma config EBTR0 = OFF      // Table Read Protection Block 0 (Block 0 (000800-003FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR1 = OFF      // Table Read Protection Block 1 (Block 1 (004000-007FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR2 = OFF      // Table Read Protection Block 2 (Block 2 (008000-00BFFFh) not protected from table reads executed in other blocks)
#pragma config EBTR3 = OFF      // Table Read Protection Block 3 (Block 3 (00C000-00FFFFh) not protected from table reads executed in other blocks)
#pragma config EBTR4 = OFF      // Table Read Protection Block 4 (Block 4 (010000-013FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR5 = OFF      // Table Read Protection Block 5 (Block 5 (014000-017FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR6 = OFF      // Table Read Protection Block 6 (Block 6 (018000-01BFFFh) not protected from table reads executed in other blocks)
#pragma config EBTR7 = OFF      // Table Read Protection Block 7 (Block 7 (01C000-01FFFFh) not protected from table reads executed in other blocks)

// CONFIG6H
#pragma config EBTRB = OFF      // Boot Block Table Read Protection bit (Boot Block (000000-0007FFh) not protected from table reads executed in other blocks)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>





//functions

#define _XTAL_FREQ 64000000      // 16 MHz internal Clock // Fosc  frequency for _delay()  library
//#define _XTAL_FREQ 16000000 

//Port Definitions
//PORTA 
#define B_ PORTAbits.RA0
#define A_ PORTAbits.RA1
#define COMMA12 PORTAbits.RA2
#define COMMA34 PORTAbits.RA3
#define F_ PORTAbits.RA4
#define E_ PORTAbits.RA5
#define DIP1 PORTAbits.RA6
#define DIP2 PORTAbits.RA7
//PortB
#define C PORTBbits.RB0
#define D PORTBbits.RB1
#define E PORTBbits.RB2
#define F PORTBbits.RB3
#define G PORTBbits.RB4
#define COM PORTBbits.RB5
#define SW_TEST PORTBbits.RB6
#define SW_CONF PORTBbits.RB7
//PortC
#define COM_ PORTCbits.RC0
#define G_ PORTCbits.RC1
#define STR0 PORTCbits.RC2
#define STR3 PORTCbits.RC3
#define LED LATCbits.LATC4
#define SW_STEP PORTCbits.RC5
#define STR2 PORTCbits.RC6
#define STR1 PORTCbits.RC7
//PortD
#define H PORTDbits.RD0
#define M PORTDbits.RD1
#define N PORTDbits.RD2
#define P PORTDbits.RD3
#define R PORTDbits.RD4
#define DOT PORTDbits.RD5
#define A PORTDbits.RD6
#define B PORTDbits.RD7
//PortE
#define H_ PORTEbits.RE0
#define I_ PORTEbits.RE1
#define K_ PORTEbits.RE2
#define M_ PORTEbits.RE3
#define N_ PORTEbits.RE4
#define P_ PORTEbits.RE5
#define R_ PORTEbits.RE6
#define DOT_ PORTEbits.RE7
//PortF
#define B0 LATFbits.LATF0
#define LCD_RS LATFbits.LATF1
#define R1 LATFbits.LATF1
#define LCD_RW LATFbits.LATF2
#define G1 LATFbits.LATF2
#define LCD_E LATFbits.LATF3
#define B1 LATFbits.LATF3
#define LCD_D4 LATFbits.LATF4
#define LED_E LATFbits.LATF4
#define LCD_D5 LATFbits.LATF5
#define LED_A LATFbits.LATF5
#define LCD_D6 LATFbits.LATF6
#define LED_B LATFbits.LATF6
#define LCD_D7 LATFbits.LATF7
#define LED_C LATFbits.LATF7
//PortG
#define BLANKING PORTGbits.RG0
#define BLANK LATGbits.LATG1
#define LATCH LATGbits.LATG2
#define CLOCK LATGbits.LATG3
#define LED_D LATGbits.LATG4
//MCLR LATGbits.LATG5
#define R0 LATGbits.LATG6
#define G0 LATGbits.LATG7
//PortH
#define D_ PORTFbits.RF0
#define C_ PORTFbits.RF1
#define I PORTFbits.RF2
#define K PORTFbits.RF3

#endif	/* DEF_H */

