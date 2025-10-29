/* 
 * File:   main.c
 * Author: th
 * WillFA11 Display LED & LCD
 *  for 4 line 20 chars LCD display
 *  LED Module
 * PIC18F67K40
 * READ Port / Write LAT
 *  */

//no warnings about 
/*
#pragma warning push
#pragma warning disable 359 //illegal conversion between pointer types
#pragma warning disable 373 //'implicite signed to unsigned conversion'
*/

#include "def.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "lcd_hd44780.h"
#include "eeprom.h"

#define VERSION "0.14" //with optional additional serial output via EUSART2
//TODO
//comma

//typedefs
typedef union typed {
    uint8_t byte;
    struct {    
    unsigned a2:1, b2:1, c2:1, d2:1, a1:1, b1:1, c1:1, d1:1;
        } bcdv;    
    struct {    
    unsigned b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1;    
        } bitv;            
    } bcdv_t;
    
typedef union wtyped {
    uint16_t word;
    struct {    
    unsigned b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, a0:1, a1:1, a2:1, a3:1, a4:1, a5:1, a6:1, a7:1 ;
        } wordv;        
    struct {    
        uint8_t byte_b;        
        uint8_t byte_a;        
        } bytev;        
    } wordv_t;
    
/* global definitions */         
    
    
volatile uint8_t display_data[32];
volatile uint8_t display_data_[32];
volatile uint8_t irq_counter;
volatile uint16_t display_data_segment[32];
volatile uint16_t display_data_segment_[32];

char line1[21], line2[21], line3[21], line4[21];
char oldline1[21], oldline2[21], oldline3[21], oldline4[21];

uint8_t player1[7];
uint8_t player2[7];
uint8_t player3[7];
uint8_t player4[7];
uint8_t status[4]; 

//IRQ
volatile bcdv_t strobes, bcd, dataA, dataB, dataC, dataD, dataE, dataH;
volatile uint8_t bcd1, bcd2, digit, modus;
volatile bcdv_t digit_calc;
volatile wordv_t segment, segment_;
  

#define SYS3    1
#define SYS7    2
#define S11NUMERIC    3
#define S11ALPHA    4
#define DIAG    5

#define MODS    5  //number of mods for check_sw


//big delay val * 10mS
void my_delay( int val) {
    int i;
        
    for( i=0; i<=val; i++) __delay_ms(10);  
    
}    

//check switch and set modus
void check_sw(void)
{
    static uint8_t old_sw_status = 1;
    uint8_t sw_status;
    
    //read switch
    sw_status = SW_STEP;
    
    if ( sw_status == 0) //switch pressed
    {
        if (old_sw_status == 1) //change 1 -> 0
        {
            modus = modus +1;
            if (modus > MODS -1) modus = 0;
            //store current modus
            writeEEPROM( 7, modus );
            // clear Display, set indicator            
        }
    }
    
    old_sw_status = sw_status;
}

//gets a (7digit) segment value and give back char value
char
my_seg7_2char(uint8_t segvalue) {
    
    char retchar;

    //handle comma
    if (segvalue >= 0x80) {
        segvalue = segvalue - 0x80;        
    }

    switch (segvalue) {
        case 0x3f:
            retchar = '0';
            break;
        case 0x06:
            retchar = '1';
            break;
        case 0x5b:
            retchar = '2';
            break;
        case 0x4f:
            retchar = '3';
            break;
        case 0x66:
            retchar = '4';
            break;
        case 0x6d:
            retchar = '5';
            break;
        case 0x7d:
            retchar = '6';
            break;
        case 0x07:
            retchar = '7';
            break;
        case 0x7f:
            retchar = '8';
            break;
        case 0x6f:
            retchar = '9';
            break;
        case 0:
            retchar = ' ';
            break;
        default:
            retchar = '?';
    }

    return (retchar);
    ;
}

//gets a segment value and give back char value
char
seg14_2char(uint16_t segvalue) {

    char retchar;

    switch (segvalue) {
        case 0x0877:
            retchar = 'A';
            break;
        case 0x2a0f:
            retchar = 'B';
            break;
        case 0x0039:
            retchar = 'C';
            break;
        case 0x220f:
            retchar = 'D';
            break;
        case 0x0079:
            retchar = 'E';
            break;
        case 0x0071:
            retchar = 'F';
            break;
        case 0x083d:
            retchar = 'G';
            break;
        case 0x0876:
            retchar = 'H';
            break;
        case 0x2209:
            retchar = 'I';
            break;
        //case : retchar = 'J'; break;
        //case : retchar = 'K'; break;
        case 0x001E:
            retchar = 'J';
            break; 
        case 0x1470:
            retchar = 'K';
            break;                        
        case 0x0038:
            retchar = 'L';
            break;
        case 0x0536:
            retchar = 'M';
            break;
        case 0x1136:
            retchar = 'N';
            break;
        //case 0x003f: retchar = 'O'; break; same as '0'
        case 0x0873:
            retchar = 'P';
            break;
        //case : retchar = 'Q'; break;
        case 0x1873:
            retchar = 'R';
            break;
        //case 0x086d: retchar = 'S'; break; same as '5'
        case 0x2201:
            retchar = 'T';
            break;
        case 0x003e:
            retchar = 'U';
            break;
        case 0xc430:            
            retchar = 'V';
            break;
        case 0x4430:            
            retchar = 'V';
            break;
        case 0x5036:
            retchar = 'W';
            break;
        case 0x5500:
            retchar = 'X';
            break;
        case 0x2500:
            retchar = 'Y';
            break;
        case 0x4409:
			retchar = 'Z';
			break;
        case 0x003f:
            retchar = '0';
            break;
        case 0x0006:
            retchar = '1';
            break;
        case 0x085b:
            retchar = '2';
            break;                        
        case 0x084f:
            retchar = '3';
            break;
        case 0x0866:
            retchar = '4';
            break;
        case 0x086d:
            retchar = '5';
            break;
        case 0x087d:
            retchar = '6';
            break;
        case 0x0007:
            retchar = '7';
            break;
        case 0x087f:
            retchar = '8';
            break;
        case 0x086f:
            retchar = '9';
            break;
        case 0x4100:
            retchar = '>';
            break;
        case 0:
            retchar = ' ';
            break;
        default:
            retchar = '?';
    }

    return (retchar);
    
}

//gets a segment value and give back char value
char
my_seg14_2char(uint16_t segvalue) {
    
    char retchar;
    
    //we ignore comma
    //TODO
    retchar = seg14_2char(segvalue);
           
    return (retchar);
    
}
/*
 * get the char for Williams BCD data
 */
char get_char( unsigned char seg_val)
{
    char ret_char;
    
    switch(seg_val)
    {        
        case 0 :  ret_char = '0';  break;
        case 1 :  ret_char = '1';  break;
        case 2 :  ret_char = '2';  break;
        case 3 :  ret_char = '3';  break;
        case 4 :  ret_char = '4';  break;
        case 5 :  ret_char = '5';  break;
        case 6 :  ret_char = '6';  break;        
        case 7 :  ret_char = '7';  break;
        case 8 :  ret_char = '8';  break;
        case 9 :  ret_char = '9';  break;        
        //case 10 :  ret_char = 'A';  break;        
        //case 11 :  ret_char = 'B';  break;        
        //case 12 :  ret_char = 'C';  break;        
        //case 13 :  ret_char = 'D';  break;        
        //case 14 :  ret_char = 'E';  break;        
        default: ret_char = ' ';
    }
    
return(ret_char);
    
}

//EUSART2
void EUSART2_Write(uint8_t txData)
{
    while(0 == PIR3bits.TX2IF)
    {
    }

    TX2REG = txData;    // Write the data byte to the USART.
}

     
/* interrupt service routine */
/*
void __interrupt(irq(default)) DEFAULT_ISR(void)
{
// Unhandled interrupts go here
	
}     
  */   
  
  // Interrupt on change RC
  //which is strobes via demultiplexer
//void __interrupt(irq(IOC),high_priority) Int_IOC_Isr(void)    {
void __interrupt(high_priority) Int_IOC_Isr(void)    {
          
  //all vars global for the moment
    
  if ( IOCCFbits.IOCCF2 )    IOCCFbits.IOCCF2 = 0;  // clear this interrupt condition       
  
    //count first two rounds
    if ( irq_counter < 31) irq_counter++;
                
    //read all display data
    __delay_us(20);
    strobes.byte = PORTC;    
    //wait a bit before reading ports why?
    __delay_us(180);
    dataE.byte = PORTE;
    dataA.byte = PORTA;
    dataB.byte = PORTB;
    dataC.byte = PORTC;
    dataD.byte = PORTD;
    
    dataH.byte = PORTH;
    
    
    //calculate digit from strobes
    digit_calc.bitv.b0 = strobes.bitv.b2;
    digit_calc.bitv.b1 = strobes.bitv.b7;
    digit_calc.bitv.b2 = strobes.bitv.b6;
    digit_calc.bitv.b3 = strobes.bitv.b3;
    digit = digit_calc.byte;
    
                
        //segments
        segment.wordv.a0 = dataD.bitv.b0; //h
        segment.wordv.a1 = dataH.bitv.b2; //i
        segment.wordv.a2 = dataH.bitv.b3; //k
        segment.wordv.a3 = dataD.bitv.b1; //m
        segment.wordv.a4 = dataD.bitv.b2; //n
        segment.wordv.a5 = dataD.bitv.b3; //p
        segment.wordv.a6 = dataD.bitv.b4; //r
        segment.wordv.a7 = dataD.bitv.b5; //dot
        segment.wordv.b0 = dataD.bitv.b6; //a
        segment.wordv.b1 = dataD.bitv.b7; //b
        segment.wordv.b2 = dataB.bitv.b0; //c
        segment.wordv.b3 = dataB.bitv.b1; //d
        segment.wordv.b4 = dataB.bitv.b2; //e
        segment.wordv.b5 = dataB.bitv.b3; //f
        segment.wordv.b6 = dataB.bitv.b4; //g 
        segment.wordv.b7 = dataB.bitv.b5; //com    
        //segments_
        segment_.wordv.a0 = dataE.bitv.b0; //h_
        segment_.wordv.a1 = dataE.bitv.b1; //i_
        segment_.wordv.a2 = dataE.bitv.b2; //k_
        segment_.wordv.a3 = dataE.bitv.b3; //m_
        segment_.wordv.a4 = dataE.bitv.b4; //n_
        segment_.wordv.a5 = dataE.bitv.b5; //p_
        segment_.wordv.a6 = dataE.bitv.b6; //r_
        segment_.wordv.a7 = dataE.bitv.b7; //dot_
        segment_.wordv.b0 = dataA.bitv.b1; //a_
        segment_.wordv.b1 = dataA.bitv.b0; //b_
        segment_.wordv.b2 = dataH.bitv.b1; //c_
        segment_.wordv.b3 = dataH.bitv.b0; //d_
        segment_.wordv.b4 = dataA.bitv.b5; //e_
        segment_.wordv.b5 = dataA.bitv.b4; //f_
        segment_.wordv.b6 = dataC.bitv.b1; //g_
        segment_.wordv.b7 = dataC.bitv.b0; //com_
        
    if (modus == S11NUMERIC) {
          //assign to internal display segment struct 
        //14 segment no comma on LCD
        display_data_segment[digit] = 0x7F7F & segment.word;
        //7segment
        //display_data[digit] = bcd.byte;
        display_data[digit] = segment.bytev.byte_b;
        display_data_[digit] = segment_.bytev.byte_b;
        }
    else if (modus == S11ALPHA)
        {
        //Alpha use inverted
        
        //assign to internal display segment struct 
        //14 segment no comma on LCD
        display_data_segment[digit] = 0x7F7F & ~segment.word;
        display_data_segment_[digit] = 0x7F7F &  ~segment_.word; 
        }
//   else if (modus == S11B)
//        {
//        //11B use inverted
//        
//        //assign to internal display segment struct 
//        //14 segment
//        display_data_segment[digit] = ~segment.word;-
//        //7segment
//        //display_data[digit] = ~bcd.byte;
//        }        
    else
    {
        //bcd
        bcd.bcdv.a1 = dataA.bitv.b5; //e_
        bcd.bcdv.b1 = dataA.bitv.b4; //f_
        bcd.bcdv.c1 = dataC.bitv.b1; //g_
        bcd.bcdv.d1 = dataC.bitv.b0; //com_
        bcd.bcdv.a2 = dataA.bitv.b1; //a_
        bcd.bcdv.b2 = dataA.bitv.b0; //b_
        bcd.bcdv.c2 = dataH.bitv.b1; //c_
        bcd.bcdv.d2 = dataH.bitv.b0; //d_
        
        bcd2 = (bcd.byte  >> 4)& 0x7F;
        bcd1 = (bcd.byte  & 15)& 0x7F;        
    
        //assign to internal display struct (from pinmame))
        display_data[digit] = bcd2;
        display_data[16 + digit] = bcd1;        
    }
  }


/*
 * Main
 */
void main(void) {
    
    int i;

//Oscillator init
   // NOSC HFINTOSC; NDIV 1; 
    OSCCON1 = 0x60;
    // CSWHOLD may proceed; SOSCPWR Low power; 
    OSCCON3 = 0x00;
    // MFOEN disabled; LFOEN disabled; ADOEN disabled; SOSCEN disabled; EXTOEN disabled; HFOEN disabled; 
    OSCEN = 0x00;
    // HFFRQ 64_MHz; 
    OSCFRQ = 0x08;
    // TUN 0; 
    OSCTUNE = 0x00;    
    
/* Port init */
// 0 is output; 1 is input
// Port A
ANSELA = 0;   //All I/O pins are configured as digital
LATA = 0;     //clear port
TRISA = 0b11111111;    //all input
WPUA = 0b11000000; //weak pull up on DIP1 & 2

//---------------------------------------------
// Port B
ANSELB = 0;   //All I/O pins are configured as digital
TRISB = 0b11111111;    //all input
WPUB = 0b11000000; //weak pull up on Test & config Switch


//---------------------------------------------
//Port C
//ANSELC = 0;   //All I/O pins are configured as digital
LATC = 0;     //clear port
TRISC = 0b11101111; //RC4 output (LED) all other input
WPUC = 0b00100000; //weak pull up on Step Switch

//---------------------------------------------
// Port D
ANSELD = 0;   //All I/O pins are configured as digital
TRISD = 0b11111111;    //all input

//---------------------------------------------
// Port E
ANSELE = 0;   //All I/O pins are configured as digital
TRISE = 0b11111111;    //all input
//TRISE = 0; //debug output

//---------------------------------------------
// Port F
ANSELF = 0;   //All I/O pins are configured as digital
TRISF = 0;    //all output

//---------------------------------------------
// Port G
ANSELG = 0;   //All I/O pins are configured as digital
TRISG = 0b00010001; //RG0 & MCLR RG5 input all other output

//---------------------------------------------
// Port H
//ANSELH = 0;   //All I/O pins are configured as digital
TRISG = 0b1111; //all input

// now enable Interrupts 
//    INTCON0bits.GIEH = 1; // Enable high priority interrupts
//    INTCON0bits.GIEL = 1; // Enable low priority interrupts
//    INTCON0bits.IPEN = 1; // Enable interrupt priority
	
/* init */
//read saved values
//color
modus = readEEPROM(7);
if (( modus == 0 ) | (modus > MODS)) modus = S11ALPHA; //default


LCD_INIT();
for(i=0; i<=31; i++) display_data[i] = 15; //spaces
oldline1[20] = oldline2[20] = oldline3[20] = oldline4[20] = '\0';
digit_calc.bitv.b4 = digit_calc.bitv.b5 = digit_calc.bitv.b6 = digit_calc.bitv.b7 = 0;

//enable IOC module
PIE0bits.IOCIE = 1;     
//int on change RC7,6,3,2
IOCCPbits.IOCCP2 = 1; //INTERRUPT-ON-CHANGE POSITIVE EDGE strobe_0
IOCCNbits.IOCCN2 = 1; //also negative edge 

//enable EUSART2
    RG7PPS = 0x0E;   //RG7->EUSART2:TX2;    
    //RX2PPS = 0x36;   //RG6->EUSART2:RX2;    not yet
	
//115200 Baud
    // ABDOVF no_overflow; SCKP Non-Inverted; BRG16 16bit_generator; WUE disabled; ABDEN disabled; 
    BAUD2CON = 0x08;

    // SPEN enabled; RX9 8-bit; CREN disabled; ADDEN disabled; SREN disabled; 
    RC2STA = 0x80;

    // TX9 8-bit; TX9D 0; SENDB sync_break_complete; TXEN enabled; SYNC asynchronous; BRGH hi_speed; CSRC slave; 
    TX2STA = 0x24;

    //115200
    // SP2BRGL 138; 
    SP2BRGL = 0x8A;
    // SP2BRGH 0; 
    SP2BRGH = 0x00;


//initial output
sprintf(line1,"WillFA11D V %s",VERSION);
LCD_GotoXY(0,0);
LCD_STRING(line1);
LCD_GotoXY(0,1);
LCD_STRING("                   ");
LCD_GotoXY(0,2);
LCD_STRING(" (c) bontango      ");
LCD_GotoXY(0,3);
LCD_STRING("   www.lisy.dev");


ei();

//wait max 3 seconds on intro
// break if we have 'some' strobes
irq_counter = 0;
/*
while(1)  {     
    LATE = PORTA;    
}
*/
for( i=0; i<=300; i++) 
{
    if ( irq_counter > 7) break;
    __delay_ms(10);      
}

LCD_CMD(LCD_CMD_CLR); // Display loeschen

while(1)  { 
     //set irq count to 0
     irq_counter = 0;
     
     //chech switch
     check_sw();
     
   if(modus == SYS3)  {    
     //reverse order
     for ( i=0; i<=5; i++)
     {
        player1[i] = display_data[5-i];
        player2[i] = display_data[13 -i];
        player3[i] = display_data[21 -i];
        player4[i] = display_data[29 -i];
     }     
     
     //reverse order
     status[3] = display_data[14];
     status[2] = display_data[15];
     status[1] = display_data[6];
     status[0] = display_data[7];     
     
     //line1 is player1 & player2
     line1[0] = ' '; line1[1] = ' ';
     line1[2] = get_char(player1[5]);
     line1[3] = get_char(player1[4]);
     line1[4] = get_char(player1[3]);
     line1[5] = get_char(player1[2]);
     line1[6] = get_char(player1[1]);
     line1[7] = get_char(player1[0]);
     line1[8] = ' '; line1[9] = ' ';

     line1[10] = ' '; line1[11] = ' ';
     line1[12] = get_char(player2[5]);
     line1[13] = get_char(player2[4]);
     line1[14] = get_char(player2[3]);
     line1[15] = get_char(player2[2]);
     line1[16] = get_char(player2[1]);
     line1[17] = get_char(player2[0]);
     line1[18] = ' '; line1[19] = ' ';
	 	                

     //line2 is player3 & player4
     line2[0] = ' '; line2[1] = ' ';
     line2[2] = get_char(player3[5]);
     line2[3] = get_char(player3[4]);
     line2[4] = get_char(player3[3]);
     line2[5] = get_char(player3[2]);
     line2[6] = get_char(player3[1]);
     line2[7] = get_char(player3[0]);
     line2[8] = ' '; line2[9] = ' ';

     line2[10] = ' '; line2[11] = ' ';
     line2[12] = get_char(player4[5]);
     line2[13] = get_char(player4[4]);
     line2[14] = get_char(player4[3]);
     line2[15] = get_char(player4[2]);
     line2[16] = get_char(player4[1]);
     line2[17] = get_char(player4[0]);
     line2[18] = ' '; line2[19] = ' ';

     //line3 is status
     strcpy(line3,"                    ");
     line3[0] = ' '; line3[1] = ' ';
     line3[2] = get_char(status[3]);
     line3[3] = get_char(status[2]);
     line3[4] = get_char(status[1]);
     line3[5] = get_char(status[0]);
     
     //line4 is status
     //sleep a bit to receive IRQs
     for ( i=10; i>=0; i--) { check_sw(); __delay_ms(10); }
     if ( irq_counter > 0)
        strcpy(line4,"  alive         SYS3");
     else
        strcpy(line4,"no strobes!!    SYS3");
   }     
     else if(modus == SYS7) { //SYS7 is 7digit   
     //reverse order
     for ( i=0; i<=6; i++)
     {
        player1[i] = display_data[7-i];
        player2[i] = display_data[15 -i];
        player3[i] = display_data[23 -i];
        player4[i] = display_data[31 -i];
     }     
     
     //reverse order
     status[3] = display_data[16];
     status[2] = display_data[24];
     status[1] = display_data[0];
     status[0] = display_data[8];     
     
     //line1 is player1 & player2
     line1[0] = ' '; 
     line1[1] = get_char(player1[6]);
     line1[2] = get_char(player1[5]);
     line1[3] = get_char(player1[4]);
     line1[4] = get_char(player1[3]);
     line1[5] = get_char(player1[2]);
     line1[6] = get_char(player1[1]);
     line1[7] = get_char(player1[0]);
     line1[8] = ' '; line1[9] = ' ';

     line1[10] = ' ';
     line1[11] = get_char(player2[6]);
     line1[12] = get_char(player2[5]);
     line1[13] = get_char(player2[4]);
     line1[14] = get_char(player2[3]);
     line1[15] = get_char(player2[2]);
     line1[16] = get_char(player2[1]);
     line1[17] = get_char(player2[0]);
     line1[18] = ' '; line1[19] = ' ';
	 	                

     //line2 is player3 & player4
     line2[0] = ' '; 
     line2[1] = get_char(player3[6]);
     line2[2] = get_char(player3[5]);
     line2[3] = get_char(player3[4]);
     line2[4] = get_char(player3[3]);
     line2[5] = get_char(player3[2]);
     line2[6] = get_char(player3[1]);
     line2[7] = get_char(player3[0]);
     line2[8] = ' '; line2[9] = ' ';

     line2[10] = ' '; 
     line2[11] = get_char(player4[6]);
     line2[12] = get_char(player4[5]);
     line2[13] = get_char(player4[4]);
     line2[14] = get_char(player4[3]);
     line2[15] = get_char(player4[2]);
     line2[16] = get_char(player4[1]);
     line2[17] = get_char(player4[0]);
     line2[18] = ' '; line2[19] = ' ';

     //line3 is status
     strcpy(line3,"                    ");
     line3[0] = ' '; line3[1] = ' ';
     line3[2] = get_char(status[3]);
     line3[3] = get_char(status[2]);
     line3[4] = get_char(status[1]);
     line3[5] = get_char(status[0]);
     
     //line4 is status
     //sleep a bit to receive IRQs
     for ( i=10; i>=0; i--) { check_sw(); __delay_ms(10); }
     if ( irq_counter > 0)
        strcpy(line4,"  alive         SYS7");
     else
        strcpy(line4,"no strobes!!    SYS7");
            
       
       
   }
   else if(modus == S11NUMERIC) { //2x7 alpha, 2x7 numeric, 1x4numeric
            
     //line1 is player1 & player2
     line1[0] = ' '; 
     line1[1] = my_seg14_2char(display_data_segment[1]);
     line1[2] = my_seg14_2char(display_data_segment[2]);
     line1[3] = my_seg14_2char(display_data_segment[3]);
     line1[4] = my_seg14_2char(display_data_segment[4]);
     line1[5] = my_seg14_2char(display_data_segment[5]);
     line1[6] = my_seg14_2char(display_data_segment[6]);
     line1[7] = my_seg14_2char(display_data_segment[7]);
     line1[8] = ' '; line1[9] = ' ';
     line1[10] = ' ';
     line1[11] = my_seg14_2char(display_data_segment[9]);
     line1[12] = my_seg14_2char(display_data_segment[10]);     
     line1[13] = my_seg14_2char(display_data_segment[11]);
     line1[14] = my_seg14_2char(display_data_segment[12]);
     line1[15] = my_seg14_2char(display_data_segment[13]);
     line1[16] = my_seg14_2char(display_data_segment[14]);
     line1[17] = my_seg14_2char(display_data_segment[15]);
     line1[18] = ' '; line1[19] = ' ';       
     
     //line2 is player3 & player4
     line2[0] = ' '; 
     for ( i=1; i<=7; i++) 
        line2[i] = my_seg7_2char(display_data_[i]);
     line2[8] = ' '; line2[9] = ' ';
     line2[10] = ' '; 
     for ( i=9; i<=15; i++) 
        line2[i+2] = my_seg7_2char(display_data_[i]);
     line2[18] = ' '; line2[19] = ' ';

     //line3 is credit/match
     line3[0] = ' '; 
     line3[1] = my_seg7_2char(display_data_[0]);
     line3[2] = my_seg7_2char(display_data_[8]);
     line3[3] = ' '; 
     line3[4] = my_seg7_2char(display_data[0]);
     line3[5] = my_seg7_2char(display_data[8]);
     for ( i=6; i<=19; i++) line3[i] = ' ';
               
     //line4 is status
     //sleep a bit to receive IRQs
     for ( i=10; i>=0; i--) { check_sw(); __delay_ms(10); }
     if ( irq_counter > 0)
        strcpy(line4,"  alive  S11 NUMERIC");
     else
        strcpy(line4,"no strobes!!        ");       
       
   }
   else if(modus == S11ALPHA) { //2x16 alpha and negated values (done in inerrupt)
     
       
     //line1 is player1 & player2
     line1[0] = ' ';   line1[1] = ' '; 
     for ( i=0; i<=15; i++) 
        line1[i+2] = my_seg14_2char(display_data_segment[i]);
     line1[18] = ' '; line1[19] = ' ';       
     
     //line2 is player3 & player4
     line2[0] = ' ';   line2[1] = ' '; 
     for ( i=0; i<=15; i++) 
        line2[i+2] = my_seg14_2char(display_data_segment_[i]);
     line2[18] = ' '; line2[19] = ' ';       

     //line3 not used here
     //sprintf(line3,"seg1: %04x ",display_data_segment[1]);
     strcpy(line3,"                    ");
     
     //line4 is status
     //sleep a bit to receive IRQs
     for ( i=10; i>=0; i--) { check_sw(); __delay_ms(10); }
     if ( irq_counter > 0)
        strcpy(line4,"  alive     S11ALPHA");
     else
        strcpy(line4,"no strobes!!        ");       
       
   }     
   else {  //diag debug mode
       
    //assign lines
    sprintf(line1," 3: %04x            ",display_data_segment[3]);
    sprintf(line2," 4: %04x            ",display_data_segment[4]);
    sprintf(line3," 5: %04x            ",display_data_segment[5]);
    strcpy(line4,"                DIAG");
       
   }
    //show lines when changed 
    if ( strcmp(line1,oldline1) != 0)
     {      
        strcpy(oldline1,line1);
        LCD_GotoXY(0,0);
        LCD_STRING(line1);
        //serial output via EUSART2
        if ( DIP2 == 0)
        {
            EUSART2_Write(0x01); //Line 1 identifier
            for (i=0; i<=19; i++)
                EUSART2_Write(line1[i]);            
        }
     }
     if ( strcmp(line2,oldline2) != 0)
     {           
        strcpy(oldline2,line2);
        LCD_GotoXY(0,1);        
        LCD_STRING(line2);     
        
        //serial output via EUSART2
        if ( DIP2 == 0)
        {
            EUSART2_Write(0x02); //Line 2 identifier
            for (i=0; i<=19; i++)
                EUSART2_Write(line2[i]);            
        } 
     }
     if ( strcmp(line3,oldline3) != 0)
     {  
        strcpy(oldline3,line3); 
        LCD_GotoXY(0,2);                  
        LCD_STRING(line3);
     }
     if ( strcmp(line4,oldline4) != 0)
     {      
        strcpy(oldline4,line4);
        LCD_GotoXY(0,3);        
        LCD_STRING(line4);                    
     }

  }//endless loop

}//main
   

