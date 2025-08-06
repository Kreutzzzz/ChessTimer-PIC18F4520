#include <xc.h>
#include "I2C_Basics.h"
#include "DS1307_Driver.h"
#define _XTAL_FREQ 16000000

//Variavel global que ira armazenar o endereço do dispositivo escravo
char Addr;

//Escreve a data no formato: dd/mm/aa
/*
 *endereço dia semana : 03h
 *endereço dia : 04h 
 *endereço mes : 05h
 *endereço ano : 06h 
 */
void write_Date(char day, char date, char month, char year){ 		
    com_WRITE(Addr,0x03,day);
    com_WRITE(Addr,0x04,date);
    com_WRITE(Addr,0x05,month);
    com_WRITE(Addr,0x06,year);    
}

//Escreve a hora no formato: hh:mm:ss
/*
 *endereço segundo : 00h
 *endereço minuto : 01h
 *endereço hora : 02h 
 * 
 * BIT 0:3 -> unidade
 * BIT 4:6 -> dezena
 * 
 */
void write_Hour(char hour, char minute, char second){
    com_WRITE(Addr,0x00,hour);
    com_WRITE(Addr,0x01,minute);
    com_WRITE(Addr,0x02,second);
}

 /*
 *endereço segundo : 00h
 *endereço minuto : 01h
 *endereço hora : 02h
 *endereço dia semana : 03h
 *endereço dia : 04h 
 *endereço mes : 05h
 *endereço ano : 06h
 */
char read_Register(char ADDR){
    return com_READ(Addr,ADDR);
}

//Recebe um vetor de char de tamanho 9 e modifica ele com o horário formatado em "hh:mm:ss"
void read_Hour(int *hour)
{
    
    int j = 0;
    for(int i = 1;i >= 0; i--)
    {
        hour[j] = read_Register(i)>>4;
        j++;
        hour[j] = read_Register(i)&0x0F;
        j++;
    }
}

//Recebe um vetor de char de tamanho 9 e modifica ele com a data formatada em "dd/mm/aa"
void read_Date(char *date){
    char vet[] = {'0','1','2','3','4','5','6','7','8','9'};
    
    int j = 0;
    for(int i = 4;i <= 6; i++)
    {
        date[j] = vet[read_Register(i)>>4];
        j++;
        date[j] = vet[read_Register(i)&0x0F];
        j++;
        if(i < 6)
            date[j] = '/';
        j++;
    }
}

   
//Atribui o endereço do dispositivo escravo na variavel global    
void init_DS(char ADRR){
    Addr = ADRR; 
}    
      
