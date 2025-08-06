#include <xc.h>
#include "I2C_Basics.h"
#include "DS1307_Driver.h"

#pragma config MCLRE = ON, WDT = OFF, OSC = INTIO67

#define _XTAL_FREQ 1600000

unsigned char binary_pattern[]={0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,0xFF};

#define P1      PORTAbits.RA0
#define P2      PORTAbits.RA1
#define UP      PORTAbits.RA2
#define DOWN    PORTAbits.RA3
#define LEFT    PORTAbits.RA4
#define RIGHT   PORTAbits.RA5
#define SELECT  PORTAbits.RA6
#define RESET   PORTAbits.RA7

#define D1 PORTBbits.RB0
#define D2 PORTBbits.RB1
#define D3 PORTBbits.RB2
#define D4 PORTBbits.RB3
#define D5 PORTBbits.RB4
#define D6 PORTBbits.RB5
#define D7 PORTBbits.RB6
#define D8 PORTBbits.RB7

#define buzzer PORTEbits.RE0

void config(){
    ADCON1 = 0x0f;  // todas as portas como digitais
    CMCON  = 0x07;  // Desativa os comparadores
    TRISA = 0xff;   // Configura os pinos como entrada
    TRISB = 0x00;   // Configura os pinos como saida
    TRISC = 0xff;	  // configura pinos SDA e SCL como entrada
    TRISD = 0x00;   // Configura os pinos como saida
    TRISE = 0x00;   // Configura os pinos como saida
    PORTD = 0x00;     // Inicia os valores do registrador PORTD como 0

  //Configuracao para poder usar o I2C
	SSPCON1 = 0b00101000;				//configura dispositivo como mestre
	SSPADD = 39;
	SSPSTAT = 0b10000000;
}

void display_data(int tempo[]){
  PORTD = binary_pattern[tempo[0]];
  D1 = 1;
  __delay_ms(1);
  D1 = 0;
  PORTD = binary_pattern[tempo[1]];
  D2 = 1;
  __delay_ms(1);
  D2 = 0;
  PORTD = binary_pattern[tempo[2]];
  D3 = 1;
  __delay_ms(1);
  D3 = 0;
  PORTD=binary_pattern[tempo[3]];
  D4 = 1;
  __delay_ms(1);
  D4 = 0;
  PORTD=binary_pattern[tempo[4]];
  D5 = 1;
  __delay_ms(1);
  D5 = 0;
    PORTD=binary_pattern[tempo[5]];
  D6 = 1;
  __delay_ms(1);
  D6 = 0;
  PORTD=binary_pattern[tempo[6]];
  D7 = 1;
  __delay_ms(1);
  D7 = 0;
  PORTD=binary_pattern[tempo[7]];
  D8 = 1;
  __delay_ms(1);
  D8 = 0;
   }

void display_data_refresh(int tempo[], int digito){
  if(digito!=0){
    PORTD = binary_pattern[tempo[0]];
    D1 = 1;
    __delay_ms(1);
    D1 = 0;
  }

  if(digito!=1){
    PORTD = binary_pattern[tempo[1]];
    D2 = 1;
    __delay_ms(1);
    D2 = 0;
  }

  if(digito!=2){
    PORTD = binary_pattern[tempo[2]];
    D3 = 1;
    __delay_ms(1);
    D3 = 0;
  }

  if(digito!=3){
    PORTD=binary_pattern[tempo[3]];
    D4 = 1;
    __delay_ms(1);
    D4 = 0;
  }

  if(digito!=4){
    PORTD=binary_pattern[tempo[4]];
    D5 = 1;
    __delay_ms(1);
    D5 = 0;
  }

  if(digito!=5){
    PORTD=binary_pattern[tempo[5]];
    D6 = 1;
    __delay_ms(1);
    D6 = 0;
  }

  if(digito!=6){
    PORTD=binary_pattern[tempo[6]];
    D7 = 1;
    __delay_ms(1);
    D7 = 0;
  }

  if(digito!=7){
    PORTD=binary_pattern[tempo[7]];
    D8 = 1;
    __delay_ms(1);
    D8 = 0;
  }
}

void menu(int tempo[], int tempoinc[]){
    int datual=0;                                                 // digito atual do display

    while(SELECT==1 && RESET==1){                                 // enquanto o select nem o reset form pressionados
        if(UP==0){
            if(tempo[datual]<9)
              tempo[datual]+=1;
            if(tempo[datual]==6 && (datual==2 || datual==6))
              tempo[datual]-=1;
            while(UP==0)
              display_data(tempo);
        }
        if(DOWN==0){
            if(tempo[datual]>0)
              tempo[datual]-=1;
            while(DOWN==0)
              display_data(tempo);
        }
         if(RIGHT==0){
            if(datual<7)
              datual+=1;
            while(RIGHT==0)
              display_data(tempo);
        }
         if(LEFT==0){
            if(datual>0)
              datual-=1;
            while(LEFT==0)
              display_data(tempo);
        }


        for(int i=0; i<=75; i++){                                     // laço para ficar piscando o display
          if(UP==0 || DOWN==0 || RIGHT==0 || LEFT==0 || SELECT ==0)   // caso seja pressionado algum botao
              break;
          if(i<=40)                                                   // imprime os tempos novamente
            display_data(tempo);
          else
            display_data_refresh(tempo,datual);                       // imprime indicando o digito que está sendo alterado
        }
    }



    while(SELECT==0){}                                                // garante que o SELECT so é pressionado uma vez


    datual=2;                                                         // posiciona o digito atual na dezena de segundos
    int tempoaux[]={10,10,0,0,10,10,10,10};

    while(SELECT==1 && RESET==1){                                     // enquanto o select nem o reset sejam pressionados
        if(UP==0){
            if(tempoinc[datual-2]<9)
              tempoinc[datual-2]+=1;

            tempoaux[datual]=tempoinc[datual-2];
            while(UP==0)
              display_data(tempoaux);
        }
        if(DOWN==0){
            if(tempoinc[datual-2]>0)
              tempoinc[datual-2]-=1;

            tempoaux[datual]=tempoinc[datual-2];
            while(DOWN==0)
              display_data(tempoaux);
        }
         if(RIGHT==0){
            if(datual==2)
              datual=3;
            while(RIGHT==0)
              display_data(tempoaux);
        }
         if(LEFT==0 ){
            if(datual==3)
              datual=2;
            while(LEFT==0)
              display_data(tempoaux);
        }

        for(int i=0; i<=75; i++){                                                    // laço para ficar piscando o display
          if(UP==0 || DOWN==0 || RIGHT==0 || LEFT==0 || SELECT ==0 || RESET == 0)    // caso seja pressionado algum botao
            break;
          if(i<=40)
            display_data(tempoaux);                                                  // imprime os tempos novamente
          else
            display_data_refresh(tempoaux,datual);                                   // imprime indicando o digito que está sendo alterado
        }
    }
}

void incremento (int tempo[], int player, int tempo_inc[]){
  if(player==2){
    tempo[3]+=tempo_inc[1];
    if(tempo[3]>=10){
      tempo[3]-=10;
      tempo[2]+=1;
    }
    tempo[2]+=tempo_inc[0];
    if(tempo[2]>=6){
      tempo[2]-=6;
      tempo[1] += 1;
      if(tempo[1]>=10){
        tempo[1]-=10;
        tempo[0]+=1;
      }
    }
  }
  if(player==1){
    tempo[7]+=tempo_inc[1];
    if(tempo[7]>=10){
      tempo[7]-=10;
      tempo[6]+=1;
    }
    tempo[6]+=tempo_inc[0];
    if(tempo[6]>=6){
      tempo[6]-=6;
      tempo[5]+=1;
      if(tempo[5]>=10){
        tempo[5]-=10;
        tempo[4]+=1;
      }
    }
  }
}

void decremento(int *lastseg, int hour[], int tempo[], int player){
  if (*lastseg!=hour[3]){
    if(player==2){
      tempo[3]-=1;
      if(tempo[3]==-1){
        tempo[3]=9;
        tempo[2]-=1;
        if(tempo[2]==-1){
          tempo[2]=5;
          tempo[1]-=1;
          if(tempo[1]==-1){
            tempo[1]=9;
            tempo[0]-=1;
          }
        }
      }
    }
    if(player==1){
      tempo[7]-=1;
      if(tempo[7]==-1){
        tempo[7]=9;
        tempo[6]-=1;
        if(tempo[6]==-1){
          tempo[6]=5;
          tempo[5]-=1;
          if(tempo[5]==-1){
            tempo[5]=9;
            tempo[4]-=1;
          }
        }
      }
    }
   *lastseg=hour[3];
  }
}

int win(int tempo[]){
  int aux=0, i=0;
  while(i<=3){
    if(tempo[i]!=0){
        aux=1;
    }
    i++;
  }

  if(aux==0){
    return 1;
  }

  else if (aux==1){
    aux=0;
    while(i<=7){
      if(tempo[i]!=0){
          aux=1;
      }
      i++;
    }

    if(aux==0){
        return 1;
    }
  }

  return 0;
}

void main(void) {

  config();
  init_DS(0x68);

  while(1){

    int tempo[]={0,0,0,0,0,0,0,0};        // variavl que armazena os digitos dos relogios
    int hour[6];                          // armazena a hora atual
    int player=0;                         // armazena o player atual
    int tempoinc[]={0,0};                 // armazena o tempo de incremento
    write_Hour(0,0,0);                    // escreve hora 0 no DS
    read_Hour(hour);                      // le hora atual
    int lastseg= hour[3];                 // armazena o digito do segundo
    PORTB=0xff;                           // escreve tudo em 1

    menu(tempo,tempoinc);                 // funcionamento do menu

    while(!win(tempo) && RESET==1)
    {
        read_Hour(hour);

        if(P1==0 && player!=2){
            incremento(tempo, player, tempoinc);
            player=2;
            while(P1==0){
                display_data(tempo);
            }
        }
        if(P2==0 && player!=1){
            incremento(tempo, player, tempoinc);
            player=1;
            while(P2==0){
                display_data(tempo);
            }
        }

        decremento(&lastseg, hour, tempo, player);
        display_data(tempo);

    }
    if(RESET==1){
      for(int i=0; i<=10; i++){
        buzzer=1;
        display_data(tempo);
        __delay_ms(50);
      }

      buzzer=0;
    }

    while(RESET==1){
      display_data(tempo);
    }

    while(RESET==0){}

  }
  return;
}