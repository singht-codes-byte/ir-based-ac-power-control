/******************************************************
Program to test RC5 remote control

bit is transmitted on serial port
with error detection and discarding incorrect data

Two appliance are variable output-through zero crossing-dimmer control
other appliances are simple on-off
Single control through POWER ON OFF

******************************************************/
#include"main.h"
//#include"//eeprom.h"

unsigned char code seg_arr[10]={SEG0,SEG1,SEG2,SEG3,SEG4,SEG5,SEG6,SEG7,SEG8,SEG9};

bit F_REC;
bit F_NEW_DATA;
unsigned char rc5_state;
unsigned char bit_state;
unsigned int rc5_data,rc5_data_buf;
bit F_PREV_TOG;
bit F_TOG;
unsigned char width_cnt;
unsigned char width_ac_app1,width_ac_app2;
bit F_AC_APP1,F_AC_APP2,F_AC_APP3,F_AC_APP4,F_POWER;

void isr_extInt0() interrupt 0
{
	LED=0;
	EX0=0;//disable further interrupts
	TH0=EHB(ONE4TH_BT);
	TL0=ELB(ONE4TH_BT);
	F_REC=1;
	rc5_state=0;
	rc5_data_buf=0;
}

void isr_extInt1() interrupt 2
{
	width_cnt=0;
	TH2=EHB(HALF_MS);//sync timer 2
	TL2=ELB(HALF_MS);
}

void isr_timer2() interrupt 5
{
	TF2=0;
	AC_APP1=OFF;
	AC_APP2=OFF;
	if(width_cnt==width_ac_app1)
	{
		if((F_AC_APP1)&&(F_POWER))
			AC_APP1=ON;
	}
	if(width_cnt==width_ac_app2)
	{
		if((F_AC_APP2)&&(F_POWER))
			AC_APP2=ON;
	}
	if(width_cnt<MAX_WIDTH+1)
		width_cnt++;
}

void isr_timer0() interrupt 1
{
	TF0=0;
	if(F_REC==1)
	{
		if(rc5_state==0)//detect valid first start bit
		{
			TH0=EHB(ONE4TH_BT);
			TL0=ELB(ONE4TH_BT);
			
			//if(INT0_PIN==0)	//if bit is still zero
			{//then it is a valid start bit
				bit_state=0;
				rc5_state++;//synchronize with start bit success
			}
		//	else//other wise stop receiving
			{
			//	F_REC=0;//else invalid

			}
		}
		else if(rc5_state<27)//detect other 27 half bits
		{
			TH0=EHB(HALF_BT);
			TL0=ELB(HALF_BT);

			if(bit_state==0)//get first bit state
			{
				if(INT0_PIN==1)//detect the edges for 1 and 0 bit
					bit_state=1;
				else
					bit_state=2;					
			}
			else
			{
				rc5_data_buf<<=1;
				if(bit_state==1)//if bit was one previosly
				{
					if(INT0_PIN==0)//if it is zero now
						rc5_data_buf|=0x01;//then it is a valid one bit
					else
					{
						F_REC=0;//else invalid
					}
				}
				else//if bit was zero previosly
				{
					if(INT0_PIN==0)//if it is still zero
					{
						F_REC=0;//invalid detection
					}
				}
				bit_state=0;//reset bit state
			}
			rc5_state++;
		}
		else//if all bits are taken successfully
		{
			TH0=EHB(ONE_MS);
			TL0=ELB(ONE_MS);

			F_REC=0;//stop further receiving
			F_NEW_DATA=1;
			rc5_data=rc5_data_buf;
		}
	}
 	else
	{
		TH0=EHB(ONE_MS);
		TL0=ELB(ONE_MS);
		if(rc5_state<40)//wait few milliseconds depend upon any error if occur
			rc5_state++;//max 40ms and min 12ms
		else
		{
			EX0=1;//after that enable interrupt	 again
			LED=1;
		}
	}
}
void rs232_init()
{
	TMOD|=0x21;//timer 1 mode 2
	SCON=0x50;
	TH1=-3;
	TR1=1;
}
void rs232_send_byte(unsigned char ch)
{
	SBUF=ch;
	while(TI==0);
	TI=0;
}
void rs232_send_dec(unsigned char ch)
{
	rs232_send_byte(ch+0x30);
}

void rs232_send_int(unsigned char ch)
{
	rs232_send_dec(ch/10);
	rs232_send_dec(ch%10);
}
void init_main()
{
	AC_APP1=OFF;AC_APP2=OFF;AC_APP3=OFF;AC_APP4=OFF;

	rs232_init();

	//init_timer0
	TMOD|=0x01;
	TR0=1;
	ET0=1;

	//init external interrupt 0
	EX0=1;
	IT0=1;//edge trigger interrupt 0

	//init external interrupt 1
	EX1=1;
	IT1=1;//edge trigger interrupt 1
	PX1=1;//external interrupt1 has highest priority

	//init timer 2
	T2CON=0;
	TH2=EHB(HALF_MS);
	TL2=ELB(HALF_MS);
	RCAP2H=EHB(HALF_MS);
	RCAP2L=ELB(HALF_MS);
	TR2=1;
	ET2=1;

	EA=1;

	F_AC_APP1=0;F_AC_APP2=0;F_AC_APP3=0;F_AC_APP4=0;
	width_ac_app1=MAX_WIDTH;
	width_ac_app2=MAX_WIDTH;

	rs232_send_int(9);

	SEG_PORT=SEG_DASH;

}

void main()
{
	unsigned char key;
	unsigned char addr;
	unsigned char speed_no;
	init_main();
	key=0;
	
	//width_ac_app1=MAX_WIDTH;
	//width_ac_app2=MAX_WIDTH;
	while(1)
	{
		if(F_POWER)
		{
			if(F_AC_APP3)
				AC_APP3=ON;
			else
				AC_APP3=OFF;
	
			if(F_AC_APP4)
				AC_APP4=ON;
			else
				AC_APP4=OFF;
			//set speed no.(1 to 9) according to width 
			speed_no=MAX_WIDTH - width_ac_app1 + 1;
			speed_no=((speed_no*9)/MAX_WIDTH);
			SEG_PORT=seg_arr[speed_no];
		}
		else
		{
			AC_APP1=OFF;
			AC_APP2=OFF;
			AC_APP3=OFF;
			AC_APP4=OFF;
			SEG_PORT=SEG_DASH;
		}

		//check keys
		if(key==RM_CH_UP)
		{
			if(width_ac_app1>MIN_WIDTH)
				width_ac_app1--;
			F_AC_APP1=1;
			key=0;
			//F_NEW_DATA=0;
		}
		if(key==RM_CH_DN)
		{
			if(width_ac_app1<MAX_WIDTH)
				width_ac_app1++;
			if(width_ac_app1>=MAX_WIDTH)
				F_AC_APP1=0;
			key=0;
			//F_NEW_DATA=0;
		}


		if(key==RM_VOL_UP)
		{
			if(width_ac_app2>MIN_WIDTH)
				width_ac_app2--;
			F_AC_APP2=1;
			key=0;
			//F_NEW_DATA=0;
		}
		if(key==RM_VOL_DN)
		{
			if(width_ac_app2<MAX_WIDTH)
				width_ac_app2++;
			if(width_ac_app2>=MAX_WIDTH)
				F_AC_APP2=0;
			key=0;
			//F_NEW_DATA=0;
		}

		if(key==RM_THREE)
		{
			if(F_AC_APP3)
				F_AC_APP3=0;
			else
				F_AC_APP3=1;

			key=0;
			//F_NEW_DATA=0;
		}
		if(key==RM_FOUR)
		{
			if(F_AC_APP4)
				F_AC_APP4=0;
			else
				F_AC_APP4=1;
			key=0;
			//F_NEW_DATA=0;
		}
		if(key==RM_POWER)
		{
			//AC_APP1=OFF;AC_APP2=OFF;AC_APP3=OFF;AC_APP4=OFF;
			//F_AC_APP1=0;F_AC_APP2=0;F_AC_APP3=0;F_AC_APP4=0;
			if(F_POWER)
				F_POWER=0;
			else
				F_POWER=1;
			key=0;
		}

		//get if new remote is present in the buffer
		if(F_NEW_DATA)
		{
			//preventing same key repetition
			if(rc5_data&0x0800)
				F_TOG=1;
			else
				F_TOG=0;
			if(F_TOG==F_PREV_TOG)
			{
				F_NEW_DATA=0;
				continue;
			}
			else
				F_PREV_TOG=F_TOG;

			key=rc5_data&0x3F;
			addr=(rc5_data>>6)&0x1F;

			rs232_send_int(addr);//extract address
			rs232_send_int(key);//extract data
			rs232_send_byte('-');
			F_NEW_DATA=0;
		}
	}
}