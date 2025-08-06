
#include <xc.h>					//diretiva de compilação
#include "I2C_Basics.h"			//diretiva de compilação
#define _XTAL_FREQ 16000000

/********************************************************************/
char com_FREE  (void)				//função I2C_LIVRE
{
	if(SSPSTATbits.R_W) return 0;		//retorna 0 se existe transmissão em andamento
		if(SSPCON2 & 0x1F) return 0;	//retorna 0 se existe algum evento de transmissão em andamento
			else return 1;  			//retorna 1 se barramento está livre
}//*********************************************************************
void com_START (void) 					//função I2C_START
{
	SSPCON2bits.SEN = 1;				//inicia a condição START	
	while (SSPCON2bits.SEN);			//aguarda terminar a condição START	
}//*********************************************************************
void com_RESTART  (void)				//função I2C_RESTART
{
	SSPCON2bits.RSEN = 1;				//inicia a condição RE-START
	while (SSPCON2bits.RSEN);			//aguarda terminar a condição RE-START	
}//*********************************************************************
void com_STOP  (void)					//função I2C_STOP
{
	SSPCON2bits.PEN = 1;				//inicia a condição STOP
	while (SSPCON2bits.PEN);			//aguarda terminar condição STOP
}//*********************************************************************
void com_TRANSMIT  (unsigned char DATA)	//função I2C_TRANSMITE
{
	SSPBUF = DATA;					//carrega dado a ser transmitido no registrador SSPBUF
	while (SSPSTATbits.BF);				//aguarda buffer esvaziar
	while (SSPSTATbits.R_W);			//aguarda transmissão terminar
}//*********************************************************************
char check_ACK  (void)				//função I2C_TESTA_ACK
{
	if (!SSPCON2bits.ACKSTAT) return 1;	//escravo recebeu dado com sucesso
		else return 0;					//erro na transmissão
}//*********************************************************************

//esta função transmite um byte via I2C com endereçamento de 7 bits 
char com_WRITE (unsigned char ADDR,unsigned adrr, unsigned char DATA)	//função I2C_ESCRITA
{
char x;								//declaração de variável local 
	x = com_FREE ();				//chamada à função com retorno de valor. Verifica se barramento está livre
	if (x == 0)						//se barramento ocupado, aborta transmissão e retorna
	{
		com_STOP();					//gera bit STOP
		return -1;					//erro na transmissão
	}
	else 							//barramento livre
	{
		com_START();				//barramento livre, gera condição START
		ADDR <<= 1;					//rotaciona END_I2C para a esquerda (insere bit R_W para escrita) 
		com_TRANSMIT(ADDR);			//transmite endereço
		if (!check_ACK())	 		//se erro na transmissão, aborta transmissão
		{
			com_STOP();				//gera bit STOP
			return -1;				//erro na transmissão
 		}       				 		
        com_TRANSMIT(adrr);		        //transmite endereço + bit de escrita
        if (!check_ACK())	 		    //se erro na transmissão, aborta transmissão
        {
            com_STOP();
            return -1;   			
        }    
		com_TRANSMIT(DATA);         //transmite dado
		if (!check_ACK())			//se erro na transmissão, aborta transmissão
		{
			com_STOP();				//gera bit STOP
			return -1;				//erro na transmissão
		}
		com_STOP();					//gera bit STOP
		return 0;					//transmissão feita com sucesso
	}
}
//*********************************************************************
unsigned char com_RECEIVE  (void)		//função I2C_RECEBE
{
unsigned char x;
	SSPCON2bits.RCEN = 1;				//ativa mestre-receptor
	while (SSPCON2bits.RCEN);			//aguarda chegada do dado
	while (!SSPSTATbits.BF);			//aguarda chegada do dado
    

	x = SSPBUF;
	return x;							//retorna dado		
}
//*********************************************************************
void com_ACK  (void)					//função I2C_ACK
{
	SSPCON2bits.ACKDT = 0;				//carrega bit ACK
	SSPCON2bits.ACKEN = 1;				//inicia seqüência ACK		
	while (SSPCON2bits.ACKEN);			//aguarda terminar seqüência ACK	
}//*********************************************************************
void com_NACK  (void)					//função I2C_NACK
{
	SSPCON2bits.ACKDT = 1;				//carrega bit NACK
	SSPCON2bits.ACKEN = 1;				//inicia seqüência ACK		
	while (SSPCON2bits.ACKEN);			//aguarda terminar seqüência ACK	
}//*********************************************************************
//Esta função efetua a leitura de um byte via barramento I2C com endereçamento de 7 bits. 
unsigned char com_READ (unsigned char ADRR, unsigned char addr)	//função I2C_LEITURA
{
	char x;								//declaração de variável local 
	unsigned char DADO_I2C;				//declaração de variável local 
	x = com_FREE();					//chamada à função com retorno de valor. Verifica se barramento está livre
	if (x == 0)							//se barramento ocupado, aborta transmissão e retorna
	{
		com_STOP();						//gera bit STOP
		return -1;						//erro na transmissão
	}
	else 								//barramento livre
	{
		com_START();					//barramento livre, gera condição START
		ADRR <<= 1;					//rotaciona END_I2C para a esquerda 			
		com_TRANSMIT(ADRR);			//transmite endereço
		if (!check_ACK()) 			//se erro na transmissão, aborta transmissão
		{
			com_STOP();					//gera bit STOP
			return -1;					//erro na transmissão
 		}
        com_TRANSMIT(addr);			//transmite endereço
		if (!check_ACK()) 			//se erro na transmissão, aborta transmissão
		{
			com_STOP();					//gera bit STOP
			return -1;					//erro na transmissão
 		}
        //com_STOP();
        com_RESTART();
        //com_START();
        com_TRANSMIT(ADRR | 0x01);	//transmite endereço
		if (!check_ACK())                   //se erro na transmissão, aborta transmissão
		{
			com_STOP();					//gera bit STOP
			return -1;					//erro na transmissão
 		}
        
		DADO_I2C = com_RECEIVE();		//recebe dado
		com_NACK();						//gera bit NACK
		com_STOP();						//gera bit STOP
		return DADO_I2C;				//transmissão feita com sucesso
	}
}//*********************************************************************