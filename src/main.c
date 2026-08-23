#include <mega16.h>
#include <delay.h>
#include <lcd.h>
#include <stdio.h>
#asm
.equ __lcd_port = 0x1B;
#endasm            
char num[100];
int i,j,sh;
void main(void)
{
lcd_init(16);
DDRB=0xFF; 
while (1)
    {    
    for(i=1; i <= 100; i++){
    sh=0;
    for (j=1;j<=i;j++){
        if (i%j ==0)
            sh++;}
    sprintf(num,"%d ",i);   
    lcd_puts(num);
    if (sh==2){
        PORTB.1=1;
        delay_ms(1000);
        PORTB.1=0;
        }
    delay_ms(1000);
    lcd_clear();
        } 
    }
}
