#include<lpc21xx.h>
#include<string.h>
#include<stdio.h>
#define sw1 ((IOPIN0>>14)&1)
#define sw2 ((IOPIN0>>15)&1)
#define sw3 ((IOPIN0>>16)&1)
#define sw4     ((IOPIN0>>17)&1)
#define clr  IOCLR0
#define set  IOSET0
#define dir  IODIR0
#define clr1  IOCLR1
#define set1  IOSET1
#define dir1  IODIR1
extern void eint0_init(void);
extern void uart0_int_init(void);
extern void config_uart0_int(void);
extern void config_inter_eint0(void);
extern void eint0_handler(void)__irq;
extern void uart0_handler(void)__irq;
typedef int seedless;
extern void delay_sec(unsigned int);
extern void delay_msec(unsigned int);
extern void lcd_data(unsigned char);
extern void lcd_cmd(unsigned char);
extern void lcd_init(void);

extern void lcd_4data(unsigned char);
extern void lcd_4cmd(unsigned char);
extern void lcd_4init(void);
extern void highernibble(unsigned char);
extern void lowernibble(unsigned char);
extern void lcd_4string(unsigned char *);
extern void uart0_init(unsigned int );
extern void uart0_tx(unsigned char);
extern unsigned char uart0_rx(void);
extern unsigned short int adc_read(unsigned char ch_num);
extern void adc_init(void);
extern void uart0_integer(unsigned int data);
extern void uart0_float(float data);
extern void uart0_string(unsigned char *str);
