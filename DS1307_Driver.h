
#ifndef __DS1307_DRIVER_H
#define __DS1307_DRIVER_H

#include <xc.h> // include processor files - each processor file is guarded.  

//Escreve a data no formato: dd/mm/aa
void write_Date(char day, char date, char month, char year);
//Escreve a hora no formato: hh:mm:ss
void write_Hour(char hour, char minute, char second);
//Devolve o horário armazenado formatado em hh:mm:ss
void read_Hour(int *hour);
//Devolve a data armazenada formatada em dd/mm/aa
void read_Date(char *hour);
//Inicia o "Driver"
void init_DS(char ADDR);
//Devolve os dados que estão armazenados no endereço dado
char read_Register(char ADDR);
#endif