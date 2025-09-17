//ADC Transmit and Receive-UART

//HEADER FILES
#include<reg51.h>
#include"LCD_4bit.h"

#define ADC_PORT P1 //ADC=PORT 1

//RD,WR AND INTR declartion for ADC 0804
sbit RD1 = P0^3;//RD
sbit WR1 = P0^4; //WR
sbit INTR = P0^5;//INTR

//FUNCTION FOR INITIALIZATION OF UART
void UART_init()
{
	SCON = 0X50 ; //SM0-0 ,SM1=1 AND REN=1
	TMOD = 0X20; //TIMER 1 MODE 1
	TH1 = 0XFD; //FOR BAUD RATE = 9600
	TR1 = 1; //To start the timer
}

//FUNCTION FOR UART TRANSMIT
void Tx_UART(unsigned char Tx_data)
{
	SBUF = Tx_data;
	while(TI == 0); //Monitor till Transmission is not completed
	TI=0; //Clear TI after Transmission is completed
}

void main()
{
	unsigned char adc_read = 0; //Variable to read value of adc
	
	UART_init(); //Initialization of UART
	LCD_Initialization(); //Initialization of LCD
	LCD_Cmd(0X80); //1ST ROW
	LCD_String("Transmit LCD");
	while(1)
	{
		//START THE CONVERSION - LOW TO HIGH
		WR1 = 0;
		delay(5);
		WR1 = 1;
		
		//MONITOR THE FLAG - CONVERSION IS IN PROGRESS
		while(INTR == 1);
		
		RD1 = 0; //READ THE VALUE BY GIVING LOW  TO HIGH VALUES
		delay(5);
		adc_read = ADC_PORT ;
		RD1 = 1;
		LCD_Cmd(0XC0);
		LCD_Data((adc_read/100)+'0');//D2 PLACE DIGIT
		LCD_Data(((adc_read/10)%10)+'0'); //D1 PLACE DIGIT
		LCD_Data((adc_read%10)+'0'); //D0 place digit
		
		Tx_UART(adc_read); 
		
		//Tx_UART(((adc_read/10)%10)+'0'); //D1 PLACE DIGIT
		//Tx_UART((adc_read%10)+'0'); //D0 place digit
		
	}
}

