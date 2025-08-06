
#ifndef __I2C_BASICS_H
#define	__I2C_BASICS_H

/********************************************************************/
//Verifica se a comunicação está livre
char com_FREE  (void);
//Inicio da comunicação
void com_START (void); 
//Reinicia a comunicação
void com_RESTART  (void);
//Transmite os dados
void com_TRANSMIT  (unsigned char DATA);
//Checar o bit de acknowledge
char check_ACK  (void);
//Checar o bit de stop
void com_STOP  (void);
//Envia os dados para um dispositivo escravo
char com_WRITE  (unsigned char ADDR, unsigned addr, unsigned char DATA);
//Recebe os dados
unsigned char com_RECEIVE  (void);
//Envia o bit de acknowledge
void com_ACK  (void);
//Envia o bit de notacknowledge
void com_NACK  (void);
//Lê os dados vindo de um dispositivo escravo
unsigned char com_READ (unsigned char ADDR, unsigned char addr);
//********************************************************************

#endif
