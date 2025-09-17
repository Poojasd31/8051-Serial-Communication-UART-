//ADC TRANSMIT AND RECEIVE - UART - RECEIVE

//HEADER FILES 
#include<reg51.h>
#include"LCD_4bit.h"

//FUNCTION FOR INITIALIZATION OF UART
void UART_init()
{
	SCON = 0X50 ; //SM0-0 ,SM1=1 AND REN=1
	TMOD = 0X20; //TIMER 1 MODE 1
	TH1 = 0XFD; //FOR BAUD RATE = 9600
	TR1 = 1; //To start the timer
}

//FUNCTION FOR UART RECEIVE
unsigned char UART_Rx()
{
	while(RI == 0); //MONITOR THIS FLAG TILL RECEPTION IS COMPLETING
	RI = 0;   //CLEAR THIS FLAG AFTER COMPLETION
	return SBUF; //RETURN THE VALUE WHICH HAS IN SBUF TO CALLING FUNCTION
}

void main()
{
	unsigned char rx_data;
	UART_init();//Initialize the UART
	LCD_Initialization();//Initialize the LCD
	LCD_Cmd(0X80);//LCD 1ST ROW
	LCD_String("Receiver LCD");
	
	while(1)
	{
		rx_data = UART_Rx(); //Store the value which is coming from Rx_UART to rx_data
		LCD_Cmd(0XC0);
		LCD_Data((rx_data/100)+'0');
		LCD_Data(((rx_data/10)%10)+'0');
		LCD_Data((rx_data%10)+'0');
	}
	
}