#include<reg52.h>
//crystal reqd 11.0592Mhz with 12clock cycle mode
/***********************************************************/

#define ONE4TH_BT 0xFE67//+15
#define HALF_BT	0xFCCD+50
#define ONE_MS 0xFC67
#define HALF_MS 0xFE33
/***********************************************************/

#define EHB(x) (x>>8)
#define ELB(x) (x)

#define ON  0
#define OFF 1

#define MAX_WIDTH 15 //min brightness
#define MIN_WIDTH 1	//max brightness
/***********************************************************/
#define ADDR_WA1	0x00
#define ADDR_WA2	0x01
#define ADDR_F1		0x02
#define ADDR_F2		0x03
#define ADDR_F3		0x04
#define ADDR_F4		0x05
#define ADDR_P		0x06
/***********************************************************/
//RC5 remode codes
#define RM_POWER 	12
#define RM_MUTE	 	13  	
#define RM_ZERO	 	0 	
#define RM_ONE	 	1
#define RM_TWO	 	2
#define RM_THREE 	3
#define RM_FOUR	 	4
#define RM_FIVE	 	5
#define RM_SIX	 	6
#define RM_SEVEN 	7
#define RM_EIGHT 	8
#define RM_NINE	 	9
#define RM_CH_UP 	32
#define RM_CH_DN 	33
#define RM_VOL_UP	16
#define RM_VOL_DN	17
#define RM_MENU	  	59

/***********************************************************/
#define SEG_PORT P0

#define SEG0  0xC0
#define SEG1  0xF6
#define SEG2  0xA1
#define SEG3  0xA4
#define SEG4  0x96
#define SEG5  0x8C
#define SEG6  0x98
#define SEG7  0xE6
#define SEG8  0x80
#define SEG9  0x86
#define SEG_DASH 0xBF
#define SEG_BLANK 0xFF
/***********************************************************/
sbit LED=P3^4;
sbit INT0_PIN=P3^2;

sbit AC_APP1=P2^0;
sbit AC_APP2=P2^1;
sbit AC_APP3=P2^2;
sbit AC_APP4=P2^7;
/***********************************************************/

void rs232_init(void);
void rs232_send_dec(unsigned char ch);
void rs232_send_int(unsigned char ch);
/***********************************************************/
