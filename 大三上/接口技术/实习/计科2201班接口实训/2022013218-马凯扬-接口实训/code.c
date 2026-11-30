#define	u8	unsigned char
#define u16 unsigned int


#define WR_COM_AD_L		0x264				//写左半屏指令地址
#define WR_COM_AD_R		0x260				//写右半屏指令地址
#define WR_DATA_AD_L 	0x266				//写左半屏数据地址	
#define WR_DATA_AD_R	0x262				//写右半屏数据地址
#define RD_BUSY_AD 		0x261				//查忙地址
#define RD_DATA_AD 		0x263				//读数据地址

#define X 			0xB8							//起始显示行基址
#define Y			0x40							//起始显示列基址
#define FirstLine	0xC0							//起始显示行


//--  文字:  欢  --
unsigned char Line1_1[] = {
		0x14,0x24,0x44,0x84,0x64,0x1C,0x20,0x18,0x0F,0xE8,0x08,0x08,0x28,0x18,0x08,0x00,
		0x20,0x10,0x4C,0x43,0x43,0x2C,0x20,0x10,0x0C,0x03,0x06,0x18,0x30,0x60,0x20,0x00};
//--  文字:  迎  --
unsigned char Line1_2[] = {
		0x40,0x41,0xCE,0x04,0x00,0xFC,0x04,0x02,0x02,0xFC,0x04,0x04,0x04,0xFC,0x00,0x00,
		0x40,0x20,0x1F,0x20,0x40,0x47,0x42,0x41,0x40,0x5F,0x40,0x42,0x44,0x43,0x40,0x00};
//--  文字:  使  --
unsigned char Line1_3[] = {
		0x40,0x20,0xF0,0x1C,0x07,0xF2,0x94,0x94,0x94,0xFF,0x94,0x94,0x94,0xF4,0x04,0x00,
		0x00,0x00,0x7F,0x00,0x40,0x41,0x22,0x14,0x0C,0x13,0x10,0x30,0x20,0x61,0x20,0x00};
//--  文字:  用  --
unsigned char Line1_4[] = {
		0x00,0x00,0x00,0xFE,0x22,0x22,0x22,0x22,0xFE,0x22,0x22,0x22,0x22,0xFE,0x00,0x00,
		0x80,0x40,0x30,0x0F,0x02,0x02,0x02,0x02,0xFF,0x02,0x02,0x42,0x82,0x7F,0x00,0x00};

//--  文字: 0  --
unsigned char zero[] = { 0x00,0x00,0x00,0x00,0xf0,0xf8,0x0c,0x04,0x04,0x04,0x0c,0xf8,0xf0,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x0f,0x1f,0x30,0x20,0x20,0x20,0x30,0x1f,0x0f,0x00,0x00,0x00};

//--  文字: 1  --
unsigned char one[] = { 0x00,0x00,0x00,0x00,0x00,0x00,0x08,0xf8,0xfc,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x20,0x3f,0x3f,0x20,0x00,0x00,0x00,0x00,0x00,0x00};

//--  文字: 2  --
unsigned char two[] = { 0x00,0x00,0x00,0x00,0x30,0x38,0x0c,0x04,0x04,0x0c,0xf8,0xf0,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x20,0x30,0x38,0x2c,0x26,0x23,0x21,0x38,0x00,0x00,0x00,0x00};

//--  文字: 3  --
unsigned char three[] = { 0x00,0x00,0x00,0x00,0x10,0x18,0x0c,0x84,0x84,0xcc,0x78,0x30,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x08,0x18,0x30,0x20,0x20,0x31,0x1f,0x0e,0x00,0x00,0x00,0x00};

//--  文字: 4  --
unsigned char four[] = { 0x00,0x00,0x00,0x00,0x80,0xc0,0x70,0x18,0xfc,0xfe,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x06,0x07,0x05,0x04,0x24,0x3f,0x3f,0x24,0x04,0x00,0x00,0x00,0x00};

//--  文字: 5  --
unsigned char five[] = { 0x00,0x00,0x00,0x00,0xfc,0xfc,0xc4,0x44,0x44,0xc4,0x84,0x04,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x08,0x18,0x30,0x20,0x20,0x30,0x1f,0x0f,0x00,0x00,0x00,0x00};

//--  文字: 6  --
unsigned char six[] = { 0x00,0x00,0x00,0x00,0xf0,0xf8,0x8c,0x44,0x44,0xcc,0x98,0x10,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x0f,0x1f,0x30,0x20,0x20,0x30,0x1f,0x0f,0x00,0x00,0x00,0x00};

//--  文字: 7  --
unsigned char seven[] = { 0x00,0x00,0x00,0x00,0x1c,0x0c,0x0c,0x0c,0xcc,0xec,0x3c,0x1c,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x3c,0x3f,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00};

//--  文字: 8  --
unsigned char eight[] = { 0x00,0x00,0x00,0x00,0x30,0x78,0xcc,0x84,0x84,0xcc,0x78,0x30,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x0e,0x1f,0x31,0x20,0x20,0x31,0x1f,0x0e,0x00,0x00,0x00,0x00};

//--  文字: 9  --
unsigned char nine[] = { 0x00,0x00,0x00,0x00,0xf0,0xf8,0x0c,0x04,0x04,0x0c,0xf8,0xf0,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x08,0x19,0x33,0x22,0x22,0x33,0x1f,0x0f,0x00,0x00,0x00,0x00};


extern void outportb( unsigned int, char);						//写I/O
extern char inportb( unsigned int );							//读I/O
extern void enable( void );										//开中断
extern void disable( void );									//关中断
extern void setvect( int, void interrupt(*isr)( void ) );		//写中断向量
extern void interrupt( far *  getvect( int __interruptno ))( );	//读中断向量

//对键盘、数码管管理器初始化
extern void cInitKeyDisplay();
//将pBuffer指向的8字节缓冲区内容显示于G5区数码管上
extern void cDisplay8(u8* pBuffer);
//接收一个16 进制键值，如果没有按键，返回0xff
extern u8 cGetKeyA();

#define	IO8259_0	0x250
#define IO8259_1	0x251
#define Con_8253	0x263				//8253控制口
#define T0_8253		0x260

u8 halfsec;			//0.5秒计数
u8 sec;				//秒
u8 min;				//分
u8 hour;			//时
u8 halfsec1;			//0.5秒计数
u8 sec1;			//秒—闹钟
u8 min1;			//分—闹钟
u8 hour1;			//时—闹钟

u16 year;           //年
u16 month;          //月
u16 day;            //日

u16 monDays[] = {31, 0, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

u16 isDate;         // 判断当前是否要显示日期

u16 times;  //蜂鸣时间
u16 isFeng; // 是否蜂鸣
u16 isAlarm;//是否显示闹钟


u8 bNeedDisplay;	//需要刷新显示
u8 bFlash;			//设置时是否需要刷新



//***************************************
//基本控制		
//***************************************					
//写左半屏控制指令
void WRComL(unsigned char _data)
{
	outportb(WR_COM_AD_L, _data);
	/*while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}*/
}

//写右半屏控制指令
void WRComR(unsigned char _data)
{
	outportb(WR_COM_AD_R, _data);
	/*while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}*/
}

//写左半屏数据
void WRDataL(unsigned char _data)
{
	outportb(WR_DATA_AD_L, _data);
	/*while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}*/
}

//写右半屏数据
void WRDataR(unsigned char _data)
{
	outportb(WR_DATA_AD_R, _data);
	/*while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}*/
}

//显示左半屏数据，count-显示数据个数
void DisplayL(unsigned char *pt, char count)
{
	while (count--)
	{
		WRDataL(*pt++);			//写左半屏数据
	}
}

//显示右半屏数据，count-显示数据个数
void DisplayR(unsigned char * pt, char count)
{
	while (count--)
	{
		WRDataR(*pt++);			//写右半屏数据
	}
}

//设置左半屏起始显示行列地址,x-X起始行序数(0-7)，y-Y起始列序数(0-63)
void SETXYL(unsigned char x, unsigned char y)
{
	WRComL(x+X);				//行地址=行序数+行基址
	WRComL(y+Y);				//列地址=列序数+列基址
}

//设置右半屏起始显示行列地址,x:X起始行序数(0-7)，y:Y起始列序数(0-63)
void SETXYR(unsigned char x, unsigned char y)
{
	WRComR(x+X);				//行地址=行序数+行基址
	WRComR(y+Y);				//列地址=列序数+列基址
}

//***************************************
//显示图形		
//***************************************
//显示左半屏一行图形,A-X起始行序数(0-7)，B-Y起始列地址序数(0-63)
void LineDisL(unsigned char x, unsigned char y, unsigned char * pt)
{
	SETXYL(x,y);				//设置起始显示行列
	DisplayL(pt, 64);			//显示数据
}

//显示右半屏一行图形,A-X起始行地址序数(0-7)，B-Y起始列地址序数(0-63)
void LineDisR(unsigned char x, unsigned char y, unsigned char * pt)
{
	SETXYR(x,y);				//设置起始显示行列
	DisplayR(pt, 64);			//显示数据
}

//***************************************
//显示字体，显示一个数据要占用X行两行位置
//***************************************
//右半屏显示一个字节/字：x-起始显示行序数X(0-7)；y-起始显示列序数Y(0-63)；pt-显示字数据首地址
void ByteDisR(unsigned char x, unsigned char y,unsigned char * pt)
{
	SETXYR(x,y);			//设置起始显示行列地址
	DisplayR(pt, 8);			//显示上半行数据
	SETXYR(x+1,y);			//设置起始显示行列地址
	DisplayR(pt+8, 8);		//显示下半行数据
}

void WordDisR(unsigned char x, unsigned char y,unsigned char * pt)
{
	SETXYR(x,y);			//设置起始显示行列地址
	DisplayR(pt, 16);		//显示上半行数据
	SETXYR(x+1,y);			//设置起始显示行列地址
	DisplayR(pt+16, 16);	//显示下半行数据
}

//左半屏显示一个字节/字：x-起始显示行序数X(0-7)；y-起始显示列序数Y(0-63)；pt-显示字数据首地址
void ByteDisL(unsigned char x, unsigned char y,unsigned char * pt)
{
	SETXYL(x,y);			//设置起始显示行列地址
	DisplayL(pt, 8);		//显示上半行数据
	SETXYL(x+1,y);			//设置起始显示行列地址
	DisplayL(pt+8, 8);		//显示下半行数据
}

void WordDisL(unsigned char x, unsigned char y,unsigned char * pt)
{
	SETXYL(x,y);			//设置起始显示行列地址
	DisplayL(pt, 16);		//显示上半行数据
	SETXYL(x+1,y);			//设置起始显示行列地址
	DisplayL(pt+16, 16);	//显示下半行数据
}
//清屏
void LCDClear()
{
//清左半屏
	unsigned char x,y;
	char j;
	x = 0;						//起始行，第0行
	y = 0;						//起始列，第0列
	for (x = 0; x < 8; x++)		//共8行
	{
		SETXYL(x,y);			//设置起始显示行列地址
		j = 64;
		while (j--)
			WRDataL(0);
	}
//清右半屏
	x = 0;						//起始行，第0行
	y = 0;						//起始列，第0列
	for (x = 0; x < 8; x++)		//共8行
	{
		SETXYR(x,y);			//设置起始显示行列地址
		j = 64;
		while (j--)
			WRDataR(0);
	}
}

//液晶初始化	
void LCD_INIT()
{
	WRComL(0x3e);			//初始化左半屏，关显示
	WRComL(FirstLine);		//设置起始显示行，第0行
	WRComR(0x3e);			//初始化右半屏，关显示
	WRComR(FirstLine);		//设置起始显示行，第0行
	LCDClear();				//清屏
	WRComL(0x3f);			//开显示
	WRComR(0x3f);			//开显示
}


/*
第4行显示
	欢迎使用
*/
void DisLineWelcome()
{
	WordDisL(2,32,Line1_1);		//第2行, 第32列，左半屏，显示一个字子程序
	WordDisL(2,48,Line1_2);		//第2行, 第48列
	WordDisR(2,0,Line1_3);		//右半屏，显示一个字子程序
	WordDisR(2,16,Line1_4);
}

//显示LCD
void DisplayLCD(){
	LCD_INIT();					//液晶初始化
	DisLineWelcome();					//第4行显示"欢迎使用"		
}

//时间转化成可显示格式
void TimeToBuffer(u8* pBuffer)
{
	*pBuffer++ = sec % 10;
	*pBuffer++ = sec / 10;	//秒
	*pBuffer++ = 0x11;		//这位不显示
	*pBuffer++ = min % 10;
	*pBuffer++ = min / 10;	//分
	*pBuffer++ = 0x11;
	*pBuffer++ = hour % 10;
	*pBuffer++ = hour / 10; //小时
}

//闹钟转化成可显示格式
void AlarmToBuffer(u8* pBuffer)
{
	*pBuffer++ = sec1 % 10;
	*pBuffer++ = sec1 / 10;	//秒
	*pBuffer++ = 0x11;		//这位不显示
	*pBuffer++ = min1 % 10;
	*pBuffer++ = min1 / 10;	//分
	*pBuffer++ = 0x11;
	*pBuffer++ = hour1 % 10;
	*pBuffer++ = hour1 / 10; //小时
}

//日期转化成可显示格式
void DateToBuffer(u8* pBuffer)
{
	u16 temp;
	*pBuffer++ = day%10;
	*pBuffer++ = day/10; //日
	*pBuffer++ = month%10+0x80;
	*pBuffer++ = month/10; //月
	*pBuffer++ = year%10+0x80;
	temp = year/10;
	*pBuffer++ = temp%10;
	temp = temp/10;
	*pBuffer++ = temp%10;
	*pBuffer++ =temp/10;
}

//是否为闰年
u16 isRUN(u16 y){
	u16 i = 0;
	if((y%4==0&&y%100!=0)||(y%400==0)){
		i = 1;
	}
	return i;
}

//设置日期
void setDate()
{
	u16 maxDay;         //二月的天数
	u8 i;
	u8 number;			//设置哪一位日期
	u8 buffer[8];
	u8 buffer1[8];
	u8 bContinue = 1;
	u16 tyear;
	u16 tmonth;
	tyear = year;
	tmonth = month;

	DateToBuffer(buffer1);
	
	
	number = 0;	
	while (bContinue)
	{
		if(isRUN(tyear)){
			maxDay = 29;
		}else{
			maxDay = 28;
		}
		if (bFlash)
		{
			for (i = 0; i < 8; i++)
				buffer[i] = buffer1[i];
			if (halfsec == 0)
				buffer[~number & 0x7] = 0x10;		//当前设置位置产生闪烁效果
			cDisplay8(buffer);
		}
		i = cGetKeyA();
		if ( i == 0xe)			//放弃
			bContinue = 0;
		else if ( i < 10)		//无效按键或没有
		{
			bFlash = 1;
			switch(number)
			{
			case 0:	//年的千位位数
				buffer1[7] = i;
				number++;
				break;
			case 1:	//年的百位数
				buffer1[6] = i;
				number++;
				break;
			case 2:	//年的十位数
				buffer1[5] = i;
				number++;
				break;
			case 3:	//年的个位数
				buffer1[4] = i;
				number++;
				break;
			case 4:	//月的十位数
				if(i==0||i==1){
					buffer1[3] = i;
					number++;
				}
				break;
			case 5:	//月的个位数
				if(buffer1[3]==0&&i>0){
					buffer1[2] = i;
					number++;
				}
				else if(buffer1[3]==1&&(i==0||i==1||i==2)){
					buffer1[2] = i;
					number++;
				}
				break;
			case 6:	//天的十位数
				if(tmonth == 2&&i<3){
					buffer1[1] = i;
				    number++;
				}else if(tmonth != 2&&i<=3){
					buffer1[1] = i;
				    number++;
				}
				break;
			case 7: //天的个位数
				if(buffer1[1] ==1 ){
					buffer1[0] = i;
				    number++;
				    i = 0xf;
				}else if (buffer1[1] == 2){
                    if(monDays[tmonth-1] == 0 && i <= maxDay%10){
                        buffer1[0] = i;
                        number++;
                        i = 0xf;
                    }else if(monDays[tmonth-1] != 0){
                    	buffer1[0] = i;
                        number++;
                        i = 0xf;
                    }
                }else if(buffer1[1] == 3 && i <= monDays[tmonth-1]%10){
                    buffer1[0] = i;
                    number++;
                    i = 0xf;
				}else if(buffer1[1] == 0 && i>0){
					buffer1[0] = i;
				    number++;
					i = 0xf;
				}
				break;
			}
		}
		if (i == 0xf)		//设置完毕
		{
			bContinue = 0;
			day = buffer1[1] * 10 + buffer1[0];
			if (number>3)
			{
				year = buffer1[7] * 1000 + buffer1[6]*100 + buffer1[5]*10 + buffer1[4];
			}
			else
			{
				year = buffer1[7] * 1000 + buffer1[6]*100 + buffer1[5]*10 + buffer1[4]-0x80;

			}

			if (number > 5)
			{
				month = buffer1[3] * 10 + buffer1[2];
			}
			else
			{
				month = buffer1[3] * 10 + buffer1[2]-0x80;
			}
			break;
		}
		if(number > 3){
			tyear = buffer1[7] * 1000 + buffer1[6]*100 + buffer1[5]*10 + buffer1[4];	
		}
		if(number > 5){
	        tmonth = buffer1[3] * 10 + buffer1[2];
		}
			
	}
}

void SetTime()
{
	u8 i;
	u8 number;			//设置哪一位时间
	u8 buffer[8];
	u8 buffer1[8];
	u8 bContinue = 1;
	TimeToBuffer(buffer1);

	number = 0;	
	while (bContinue)
	{
		if (bFlash)
		{
			for (i = 0; i < 8; i++)
				buffer[i] = buffer1[i];
			if (halfsec == 0)
				buffer[~number & 0x7] = 0x10;		//当前设置位置产生闪烁效果
			cDisplay8(buffer);
		}
		i = cGetKeyA();
		if ( i == 0xe)			//放弃
			bContinue = 0;
		else if ( i < 10)		//无效按键或没有
		{
			bFlash = 1;
			switch(number)
			{
			case 0:	//小时十位数
				if (i < 3)
				{
					buffer1[7] = i;
					number++;
				}
				break;
			case 1:	//小时个位数
				if (buffer1[7] < 2 || i < 4)
				{
					buffer1[6] = i;
					number = 3;
				}
				break;
			case 3:	//分钟十位数
				if (i <= 5)
				{
					buffer1[4] = i;
					number++;
				}
				break;
			case 4:	//个位数
				buffer1[3] = i;
				number = 6;
				break;
			case 6:	//秒十位数
				if (i <= 5)
				{
					buffer1[1] = i;
					number++;
				}
				break;
			case 7:
				buffer1[0] = i;
				i = 0xf;
				break;
			}
		}
		if (i == 0xf)		//设置完毕
		{
			bContinue = 0;
			sec = buffer1[1] * 10 + buffer1[0];
			min = buffer1[4] * 10 + buffer1[3];
			hour = buffer1[7] * 10 + buffer1[6];
		}		
	}
}

void setalarm()
{
	u8 i;
	u8 number;			//设置哪一位时间
	u8 buffer[8];
	u8 buffer1[8];
	u8 bContinue = 1;
	TimeToBuffer(buffer1);

	number = 0;
	while (bContinue)
	{
		if (bFlash)
		{
			for (i = 0; i < 8; i++)
				buffer[i] = buffer1[i];
			if (halfsec == 0)
				buffer[~number & 0x7] = 0x10;		//当前设置位置产生闪烁效果
			cDisplay8(buffer);
		}
		i = cGetKeyA();
		if (i == 0xe)			//放弃
			bContinue = 0;
		else if (i < 10)		//无效按键或没有
		{
			bFlash = 1;
			switch (number)
			{
			case 0:	//小时十位数
				if (i < 3)
				{
					buffer1[7] = i;
					number++;
				}
				break;
			case 1:	//小时个位数
				if (buffer1[7] < 2 || i < 4)
				{
					buffer1[6] = i;
					number = 3;
				}
				break;
			case 3:	//分钟十位数
				if (i <= 5)
				{
					buffer1[4] = i;
					number++;
				}
				break;
			case 4:	//个位数
				buffer1[3] = i;
				number = 6;
				break;
			case 6:	//秒十位数
				if (i <= 5)
				{
					buffer1[1] = i;
					number++;
				}
				break;
			case 7:
				buffer1[0] = i;
				i = 0xf;
				break;
			}
		}
		if (i == 0xf)		//设置完毕
		{
			bContinue = 0;
			sec1 = buffer1[1] * 10 + buffer1[0];
			min1 = buffer1[4] * 10 + buffer1[3];
			hour1 = buffer1[7] * 10 + buffer1[6];
		}
	}
}


void Display(int a)
{
	u8 buffer0[8];
	u8 buffer[8];
	u8 buffer1[8];

	// 数字对应的显示数组
	unsigned char* digitDisplays[] = { zero, one, two, three, four, five, six, seven, eight, nine };

	if (a == 0)//时间
	{
		TimeToBuffer(buffer0);

		// 显示数字到屏幕上
		WordDisR(4, 0, digitDisplays[buffer0[3]]);
		WordDisR(4, 16, digitDisplays[buffer0[1]]);
		WordDisR(4, 32, digitDisplays[buffer0[0]]);
		WordDisL(4, 16, digitDisplays[buffer0[7]]);
		WordDisL(4, 32, digitDisplays[buffer0[6]]);
		WordDisL(4, 48, digitDisplays[buffer0[4]]);
	}
	if (a == 1)//日期
	{
		DateToBuffer(buffer);
		cDisplay8(buffer);
	}
	if (a == 2)//闹钟
	{
		AlarmToBuffer(buffer1);
		cDisplay8(buffer1);
	}
	/*if (a == 3)//交换
	{
		DateToBuffer(buffer);

		WordDisR(4, 0, digitDisplays[buffer[3]]);
		WordDisR(4, 16, digitDisplays[buffer[2]]);
		WordDisR(4, 32, digitDisplays[buffer[1]]);
		WordDisR(4, 48, digitDisplays[buffer[4]]);
		WordDisL(4, 0, digitDisplays[buffer[7]]);
		WordDisL(4, 16, digitDisplays[buffer[6]]);
		WordDisL(4, 32, digitDisplays[buffer[5]]);
		WordDisL(4, 48, digitDisplays[buffer[4]]);


		TimeToBuffer(buffer0);
		cDisplay8(buffer0);

	}*/
}

//8253每隔0.5s触发一次中断
void interrupt Timer0Int(void)
{
	bFlash = 1;
	halfsec++;
	if (halfsec == 2)
	{
		bNeedDisplay = 1;
		halfsec = 0;
		sec++;
		if (sec == 60)
		{
			sec = 0;
			min++;
			if (min == 60)
			{
				min = 0;
				hour++;
				if (hour == 24){
					hour = 0;
					day++;
					if (month == 2)
					{
						if (isRUN(year)==1 && day>29)
						{
							day = 1;
							month++;
						}else if (isRUN(year)==0 && day>28)
						{
							day = 1;
							month++;
						}
					}else if (day > monDays[month-1])
					{
						day = 1;
						month++;
					}

					if (month>12)
					{
						month = 1;
						year++;
					}
				}                       
			}
		}
	}
	// 蜂鸣
	if ((sec==0&&min==0) || (sec==sec1&&min==min1&&hour==hour1)) //整点报时和闹钟
	{
		outportb(0x272, 0x0);
		times=0;
		isFeng = 1;
	}
	// 停止蜂鸣
	if (times>2)
	{
		outportb(0x272, 0x80);
		times = 0;
		isFeng = 0;
	}
	if (isFeng==1)
	{
		times++;	
	}

	outportb(IO8259_0,0x20); // 中断结束
}
			
void Init8253()
{
	outportb(Con_8253,0x34);				//计数器T0设置在模式2状态,HEX计数
	outportb(T0_8253,0x12);					//CLK0=62.5kHz,0.5s定时 先写低八位，再写高八位，T0置为31.25k
	outportb(T0_8253,0x7a);
}

void Init8259()
{
	outportb(IO8259_0,0x13);  //设置ICW1
	outportb(IO8259_1,0x8);  //设置ICW2 IR0
 	outportb(IO8259_1,0x9); //设置ICW4 
	outportb(IO8259_1,0xfe);  //设置OCW1 允许IR0中断，屏蔽IR1-IR7
}
			
void main()
{
	u8 keyResult;
	sec = 30;						//时分秒赋初值23:58:30
	min = 57;
	hour = 15;
	year = 2023;
	month = 12;
	day = 22;
	sec = 30;						//时分秒赋初值23:58:30
	min = 57;
	hour = 16;

	isDate = 0;   // 是否显示日期
	isAlarm = 0;
	isFeng = 0;
 
	bNeedDisplay = 1;				//显示初始值
	DisplayLCD();
	cInitKeyDisplay();				//键盘、数码管管理器初始化
	Init8253();
	Init8259();
	outportb(0x272, 0x80);
	setvect(0x8, Timer0Int);		//设置中断向量
	enable();						//开中断	

	while (1)
	{
		keyResult = cGetKeyA();	//按键扫描
		if ((isDate == 1) && (isAlarm == 0)) {
			if (keyResult == 0xa)
				isAlarm=1;
			if (keyResult == 0xd)、 
				isDate = 0;
			if (keyResult == 0xf)
				setDate();			//设置日期
			if (bNeedDisplay)
			{
				bNeedDisplay = 0;
				Display(1);		//显示日期
			}
		}

		else if((isDate == 0) && (isAlarm == 0)){
			if (keyResult == 0xa)
				isAlarm=1;
			if (keyResult == 0xd)
				isDate = 1;
			if (keyResult == 0xf)
				SetTime();			//设置时间
			if (bNeedDisplay)
			{
				bNeedDisplay = 0;
				Display(0);		//显示时分秒
			}
		}
		else if (isAlarm == 1)
		{
			if (keyResult == 0xa)
				isAlarm = 0;
			if (keyResult == 0xf)
				Setalarm();			//设置时间
			if (bNeedDisplay)
			{
				bNeedDisplay = 0;
				Display(2);		//显示闹钟
			}
		}

	}
}







