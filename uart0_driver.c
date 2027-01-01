#include"header.h"
void uart0_init(unsigned int baud){
unsigned int pclk,result=0;
if(VPBDIV==0)
pclk=15000000;
else if(VPBDIV==1)
pclk=60000000;
else if(VPBDIV==2)
pclk=30000000;
result=pclk/(16*baud);
PINSEL0|=0x5;
U0LCR=0x83;
U0DLL=(result&0xff);
U0DLM=((result>>8)&0xff);
U0LCR=0x3;
}
#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data){
U0THR=data;
while(THRE==0);
}
#define RDR (U0LSR&1)
unsigned char uart0_rx(void){
while(RDR==0);
return U0RBR;
}
void uart0_string(unsigned char *str){
while(*str){
uart0_tx(*str);
str++;
}
}
void uart0_integer(unsigned int data){
unsigned char buf[9];
sprintf((char *)buf,"%u",data);
uart0_string(buf);
}
void uart0_float(float data){
unsigned char buf[9];
sprintf((char *)buf,"%.2f",data);
uart0_string(buf);
}