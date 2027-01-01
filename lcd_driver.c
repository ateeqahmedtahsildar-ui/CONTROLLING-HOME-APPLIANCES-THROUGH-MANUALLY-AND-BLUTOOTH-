#include"header.h"
void lcd_4data(unsigned char data){
clr=0x7f0;
highernibble(data);
set=1<<8;
clr=1<<9;
set=1<<10;
delay_msec(2);
clr=1<<10;
clr=0x7f0;
lowernibble(data);
set=1<<8;
clr=1<<9;
set=1<<10;
delay_msec(2);
clr=1<<10;
}


void lcd_4cmd(unsigned char cmd){
clr=0x7f0;
highernibble(cmd);
clr=1<<8;
clr=1<<9;
set=1<<10;
delay_msec(2);
clr=1<<10;
clr=0x7f0;
lowernibble(cmd);
clr=1<<8;
clr=1<<9;
set=1<<10;
delay_msec(2);
clr=1<<10;
}
void highernibble(unsigned char data){
unsigned char temp;
temp=(data&0xf0)<<0;
set=temp;
}
void lowernibble(unsigned char data){
unsigned char temp;
temp=(data&0x0f)<<4;
set=temp;
}
void lcd_4init(){
 dir|=0x7f0;
 lcd_4cmd(0x02);
 lcd_4cmd(0x28);
 lcd_4cmd(0x01);
}
void lcd_4string(unsigned char *ptr){
         while(*ptr){
                           lcd_4data(*ptr);
                           ptr++;
         }
}