/* 
 * File:   eeprom.h
 * Author: th
 *
 * version for PIC18F67K40
 * 
 * v0.2 restores NVMREG
 */

#ifndef EEPROM_H
#define	EEPROM_H


uint8_t readEEPROM(uint8_t address)
{  
  //uint8_t nvm_restore;
  
  //nvm_restore = NVMCON1bits.NVMREG; //save
  NVMCON1bits.NVMREG = 0;//Access Data EEPROM Memory Locations  
  NVMADRL = address; //Address to be read
  NVMCON1bits.RD = 1; //Initialise read cycle
  NVMCON1bits.NVMREG = 1;
  return NVMDAT; //Returning data
}


void writeEEPROM(uint8_t address, uint8_t datas)
{  
  //uint8_t nvm_restore;
  
  //nvm_restore = NVMCON1bits.NVMREG; //save

  while(NVMCON1bits.WR) //Checking for complition of (last) write operation
  {
    asm ("nop"); //do nothing
  }    
  
  NVMCON1bits.NVMREG = 0;//Access Data EEPROM Memory Locations  
  NVMADRL = address; //Address to write
  NVMDAT = datas; //Data to write
  NVMCON1bits.WREN = 1; //enable writes
  
  di(); //Disables interrupts  
  
  // Required unlock sequence  
  NVMCON2 = 0x55; //Required sequence for write to internal EEPROM  
  NVMCON2 = 0x0AA; //Required sequence for write to internal EEPROM
  NVMCON1bits.WR = 1; //Initialise write cycle    
  // required sequence end
  ei();  //Enables Interrupts  
     
  NVMCON1bits.WREN = 0; //To disable write
  
  NVMCON1bits.NVMREG = 1;
}



#endif	/* EEPROM_H */

