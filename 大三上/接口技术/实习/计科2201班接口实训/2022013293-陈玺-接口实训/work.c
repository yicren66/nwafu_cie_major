#define u8 unsigned char
#define u16 unsigned int

extern void outportb( unsigned int, char);// 写I/O
extern char inportb( unsigned int );// 读I/O
extern void enable( void );//开中断
extern void disable( void );//关中断
extern void setvect( int, void interrupt(*isr)( void ) );//写中断向量
extern void interrupt( far *  getvect( int __interruptno ))( );//读中断向量
extern void outportw( unsigned int, int);
extern void cInitKeyDisplay();
extern void cDisplay8(u8* pBuffer);
extern u8 cGetKeyA();

#define IO8259_0	0x250
#define IO8259_1	0x251
#define Con_8253	0x263	//8253控制口
#define T0_8253 	0x260
#define A8255_PA 	0x270
#define A8255_PB 	0x271
#define A8255_PC  	0x272
#define A8255_CTL 	0x273

#define A273	 0x230
    
#define LINE 	 A273		//列线
#define ROW1 	 A8255_PA	//行线1
#define ROW2	 A8255_PB	//行线2

#define WR_COM_AD_L		0x244		//写左半屏指令地址
#define WR_COM_AD_R		0x240		//写右半屏指令地址
#define WR_DATA_AD_L 	0x246		//写左半屏数据地址	
#define WR_DATA_AD_R	0x242		//写右半屏数据地址
#define RD_BUSY_AD 		0x241		//查忙地址
#define RD_DATA_AD 		0x243		//读数据地址

#define X 			0xB8		//起始显示行基址
#define Y			0x40		//起始显示列基址
#define FirstLine	0xC0		

u8	halfsec;	//0.5秒计数
u8	sec;		//秒
u8	min;		//分
u8	hour;		//时
u8	tempMin;	//闹钟分钟
u8	tempHour;	//闹钟小时
u8	day;		//日
u8	month;		//月
u16	year;		//年
u8	bNeedDisplay;	//需要刷新显示
u8	bFlash;			//设置时是否需要刷新
u8	bAlarm = 0; 	//设置闹钟标志位
u8	bBELL;			//闹钟响铃标志位

u8 Number0[] = {
	0x00,0xE0,0x10,0x08,0x08,0x10,0xE0,0x00,0x00,0x0F,0x10,0x20,0x20,0x10,0x0F,0x00
}; //"0"
u8 Number1[] = {
	0x00,0x10,0x10,0xF8,0x00,0x00,0x00,0x00,0x00,0x20,0x20,0x3F,0x20,0x20,0x00,0x00
}; //"1"
u8 Number2[] = {
	0x00,0x70,0x08,0x08,0x08,0x88,0x70,0x00,0x00,0x30,0x28,0x24,0x22,0x21,0x30,0x00
}; //"2"
u8 Number3[] = {
	0x00,0x30,0x08,0x88,0x88,0x48,0x30,0x00,0x00,0x18,0x20,0x20,0x20,0x11,0x0E,0x00
}; //"3"
u8 Number4[] = {
	0x00,0x00,0xC0,0x20,0x10,0xF8,0x00,0x00,0x00,0x07,0x04,0x24,0x24,0x3F,0x24,0x00
}; //"4"
u8 Number5[] = {
	0x00,0xF8,0x08,0x88,0x88,0x08,0x08,0x00,0x00,0x19,0x21,0x20,0x20,0x11,0x0E,0x00
}; //"5"
u8 Number6[] = {
	0x00,0xE0,0x10,0x88,0x88,0x18,0x00,0x00,0x00,0x0F,0x11,0x20,0x20,0x11,0x0E,0x00
}; //"6"
u8 Number7[] = {
	0x00,0x38,0x08,0x08,0xC8,0x38,0x08,0x00,0x00,0x00,0x00,0x3F,0x00,0x00,0x00,0x00
}; //"7"
u8 Number8[] = {
	0x00,0x70,0x88,0x08,0x08,0x88,0x70,0x00,0x00,0x1C,0x22,0x21,0x21,0x22,0x1C,0x00
}; //"8"
u8 Number9[] = {
	0x00,0xE0,0x10,0x08,0x08,0x10,0xE0,0x00,0x00,0x00,0x31,0x22,0x22,0x11,0x0F,0x00
}; //"9"
u8 NumberM[] = {
	0x00,0x00,0x00,0xC0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x30,0x30,0x00,0x00,0x00
}; //":"
u8 NumberN[] = {
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x01,0x01,0x01,0x01,0x01,0x00
}; //"-"
u8 Nian[] = {
	0x40,0x20,0x10,0x0C,0xE3,0x22,0x22,0x22,0xFE,0x22,0x22,0x22,0x22,0x02,0x00,0x00,
	0x04,0x04,0x04,0x04,0x07,0x04,0x04,0x04,0xFF,0x04,0x04,0x04,0x04,0x04,0x04,0x00
}; //"年"
u8 Yue[] = {
	0x00,0x00,0x00,0x00,0x00,0xFF,0x11,0x11,0x11,0x11,0x11,0xFF,0x00,0x00,0x00,0x00,
	0x00,0x40,0x20,0x10,0x0C,0x03,0x01,0x01,0x01,0x21,0x41,0x3F,0x00,0x00,0x00,0x00
}; //"月"
u8 Ri[] = {
	0x00,0x00,0x00,0xFE,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0xFE,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x3F,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x3F,0x00,0x00,0x00,0x00
}; //"日"
u8 DIAN[] = {
	0xF0,0x08,0x08,0x08,0x48,0x4C,0x02,0x02,0x02,0x4C,0x48,0x08,0x08,0x08,0xF0,0x00,
	0x0F,0x10,0x10,0x10,0x11,0xF1,0x80,0x80,0x80,0x91,0x91,0x98,0x94,0x94,0x8F,0xF8
}; //"电"
u8 ZI[] = {
	0x80,0xBC,0xA4,0xA4,0xA4,0xA4,0xE4,0xE4,0x84,0x04,0x84,0x84,0xC4,0xA4,0x98,0x80,
	0x07,0x04,0x04,0x7C,0x4C,0x4C,0x4C,0x40,0x40,0x41,0x3D,0x04,0x04,0x04,0x04,0x07
}; //"子"
u8 SHI[] = {
	0xFC,0x04,0x04,0x04,0x64,0x04,0x74,0x98,0x90,0x90,0x9C,0x02,0x02,0x02,0x8E,0x70,
	0x3F,0x20,0x20,0x20,0x26,0x20,0x21,0x3E,0xF8,0x90,0x99,0x8E,0x80,0x80,0x7F,0x00
}; //"时"
u8 ZHONG[] = {
	0x98,0xE6,0x22,0x22,0x22,0x24,0xE4,0xF8,0x08,0xCE,0x02,0x02,0x02,0xCE,0x08,0xF8,
	0x07,0x05,0x79,0x80,0x80,0xC9,0x29,0x3F,0x08,0x79,0x80,0x80,0x80,0x79,0x08,0x0F
}; //"钟"
u8 ALARM1[] = {
	0x00,0xF8,0x01,0x22,0x20,0x22,0x2A,0xF2,0x22,0x22,0x22,0x22,0x02,0xFE,0x00,0x00,
	0x00,0xFF,0x00,0x00,0x1F,0x01,0x01,0x7F,0x09,0x11,0x0F,0x40,0x80,0x7F,0x00,0x00
};//"闹"
u8 ALARM2[] = {
	0x20,0x10,0x2C,0xE7,0x24,0x24,0x00,0xF0,0x10,0x10,0xFF,0x10,0x10,0xF0,0x00,0x00,
	0x01,0x01,0x01,0x7F,0x21,0x11,0x00,0x07,0x02,0x02,0xFF,0x02,0x02,0x07,0x00,0x00
};//"钟"
u8 YI[] = {
	0x00,0x00,0xE2,0x82,0x82,0x82,0x82,0x82,0x82,0x82,0x82,0xFE,0x00,0x00,0x00,0x00,
	0x00,0x00,0x3F,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x78,0x00,0x00
}; //"已"
u8 KAI[] = {
	0x80,0x82,0x82,0x82,0xFE,0x82,0x82,0x82,0x82,0x82,0xFE,0x82,0x82,0x82,0x80,0x00,
	0x00,0x80,0x40,0x30,0x0F,0x00,0x00,0x00,0x00,0x00,0xFF,0x00,0x00,0x00,0x00,0x00
}; //"开"
u8 QI[] = {
	0x00,0x00,0x00,0xFC,0x44,0x44,0x44,0x45,0x46,0x44,0x44,0x44,0x44,0x7C,0x00,0x00,
	0x40,0x20,0x18,0x07,0x00,0xFC,0x44,0x44,0x44,0x44,0x44,0x44,0x44,0xFC,0x00,0x00
}; //"启"
u8 GUAN[] = {
	0x00,0x00,0x10,0x11,0x16,0x10,0x10,0xF0,0x10,0x10,0x14,0x13,0x10,0x00,0x00,0x00,
	0x81,0x81,0x41,0x41,0x21,0x11,0x0D,0x03,0x0D,0x11,0x21,0x41,0x41,0x81,0x81,0x00
}; //"关"
u8 BI[] = {
	0x00,0xF8,0x01,0x22,0x20,0x22,0x22,0xA2,0xFA,0x22,0x22,0x22,0x02,0xFE,0x00,0x00,
	0x00,0xFF,0x00,0x08,0x04,0x02,0x11,0x20,0x1F,0x00,0x00,0x40,0x80,0x7F,0x00,0x00
}; //"闭"

//液晶屏显示实现：

//写左半屏控制指令
void WRComL(unsigned char _data)
{
	outportb(WR_COM_AD_L, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}
}
//写右半屏控制指令
void WRComR(unsigned char _data)
{
	outportb(WR_COM_AD_R, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}
}
//写左半屏数据
void WRDataL(unsigned char _data)
{
	outportb(WR_DATA_AD_L, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}
}
//写右半屏数据
void WRDataR(unsigned char _data)
{
	outportb(WR_DATA_AD_R, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}
}
//显示左半屏数据
void DisplayL(unsigned char *pt, char count)
{
	while (count--)
	{
		WRDataL(*pt++);			//写左半屏数据
	}
}
//显示右半屏数据
void DisplayR(unsigned char * pt, char count)
{
	while (count--)
	{
		WRDataR(*pt++);			//写右半屏数据
	}
}
//设置左半屏起始显示行列地址
void SETXYL(unsigned char x, unsigned char y)
{
	WRComL(x+X);				//行地址=行序数+行基址
	WRComL(y+Y);				//列地址=列序数+列基址
}
//设置右半屏起始显示行列地址
void SETXYR(unsigned char x, unsigned char y)
{
	WRComR(x+X);				//行地址=行序数+行基址
	WRComR(y+Y);				//列地址=列序数+列基址
}
//显示左半屏一行图形
void LineDisL(unsigned char x, unsigned char y, unsigned char * pt)
{
	SETXYL(x,y);				//设置起始显示行列
	DisplayL(pt, 64);			//显示数据
}
//显示右半屏一行图形
void LineDisR(unsigned char x, unsigned char y, unsigned char * pt)
{
	SETXYR(x,y);				//设置起始显示行列
	DisplayR(pt, 64);			//显示数据
}
//右半屏显示一个字节/字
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
//左半屏显示一个字节/字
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

void isNumL(u8 num, u8 x, u8 y)
{
	if(num == 0)
		ByteDisL(x, y, Number0);
	if(num == 1)
		ByteDisL(x, y, Number1);
	if(num == 2)
		ByteDisL(x, y, Number2);
	if(num == 3)
		ByteDisL(x, y, Number3);
	if(num == 4)
		ByteDisL(x, y, Number4);
	if(num == 5)
		ByteDisL(x, y, Number5);
	if(num == 6)
		ByteDisL(x, y, Number6);
	if(num == 7)
		ByteDisL(x, y, Number7);
	if(num == 8)
		ByteDisL(x, y, Number8);
	if(num == 9)
		ByteDisL(x, y, Number9);
}

void isNumR(u8 num, u8 x, u8 y)
{
	if(num == 0)
		ByteDisR(x, y, Number0);
	if(num == 1)
		ByteDisR(x, y, Number1);
	if(num == 2)
		ByteDisR(x, y, Number2);
	if(num == 3)
		ByteDisR(x, y, Number3);
	if(num == 4)
		ByteDisR(x, y, Number4);
	if(num == 5)
		ByteDisR(x, y, Number5);
	if(num == 6)
		ByteDisR(x, y, Number6);
	if(num == 7)
		ByteDisR(x, y, Number7);
	if(num == 8)
		ByteDisR(x, y, Number8);
	if(num == 9)
		ByteDisR(x, y, Number9);
}

void Display_Time()
{
	// 屏幕显示日期
	isNumL(year/1000, 2, 8);
	isNumL(year/100 - (year/1000)*10, 2, 16);
	isNumL(year/10 - (year/100)*10, 2, 24);
	isNumL(year%10, 2, 32);
	WordDisL(2, 40, Nian);
	isNumL(month/10, 2, 56);
	isNumR(month%10, 2, 0);
	WordDisR(2, 8, Yue);
	isNumR(day/10, 2, 24);
	isNumR(day%10, 2, 32);
	WordDisR(2, 40, Ri);

	// 屏幕显示时间
	isNumL(hour/10, 4, 32);
	isNumL(hour%10, 4, 40);
	ByteDisL(4, 48, NumberM);
	isNumL(min/10, 4, 56);
	isNumR(min%10, 4, 0);
	ByteDisR(4, 8, NumberM);
	isNumR(sec/10, 4, 16);
	isNumR(sec%10, 4, 24);
	
	// 屏幕显示闹钟
	WordDisL(6, 0, ALARM1);
	WordDisL(6, 16, ALARM2);
	isNumL(tempHour/10, 6, 32);
	isNumL(tempHour%10, 6, 40);
	ByteDisL(6, 48, NumberM);
	isNumL(tempMin/10, 6, 56);
	isNumR(tempMin%10, 6, 0);
	ByteDisR(6, 8, NumberN);
	WordDisR(6, 16, YI);
	if(bAlarm == 1){
		WordDisR(6, 32, KAI);
		WordDisR(6, 48, QI);
	}else{
		WordDisR(6, 32, GUAN);
		WordDisR(6, 48, BI);
	}

}

void showTitle()
{
	WordDisL(0, 32, DIAN);
	WordDisL(0, 48, ZI);
	WordDisR(0, 0, SHI);
	WordDisR(0, 16, ZHONG);
}

//hour min sec转化成可显示格式
void TimeToBuffer(u8* pBuffer)
{
	*pBuffer++ = sec % 10;
	*pBuffer++ = sec / 10;	//秒
	*pBuffer++ = 0x10;		//这位不显示
	*pBuffer++ = min % 10;
	*pBuffer++ = min / 10;	//分
	*pBuffer++ = 0x10;
	*pBuffer++ = hour % 10;
	*pBuffer++ = hour / 10; //小时
}

void SetTime()
{
	u8 i;
	u8 number;			//设置哪一位时间
	u8 buffer[8];       //用于存储显示的缓冲区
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
		if (i == 0xe)		//放弃
			bContinue = 0;
		else if (i < 10)	//无按键
		{
			bFlash = 1;
			switch(number)
			{
			case 0:	//小时十位数
				if (i <= 2)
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
				number = 0;
				break;
			}
		}
		if (i == 0xa)	//该位置不变,向前设置
		{
			bFlash = 1;
			switch(number)
			{
			case 0:	//小时十位数
				number = 7;
				break;
			case 1:	//小时个位数
				number--;
				break;
			case 3:	//分钟十位数
				number = 1;
				break;
			case 4:	//个位数
				number--;
				break;
			case 6:	//秒十位数
				number = 4;
				break;
			case 7:
				number--;
				break;
			}
		}
		if (i == 0xb)	//该位置不变,向后设置
		{
			bFlash = 1;
			switch(number)
			{
			case 0:	//小时十位数
				number++;
				break;
			case 1:	//小时个位数
				number = 3;
				break;
			case 3:	//分钟十位数
				number++;
				break;
			case 4:	//个位数
				number = 6;
				break;
			case 6:	//秒十位数
				number++;
				break;
			case 7:
				number = 0;
				break;
			}
		}
		if (i == 0xd)		//设置完毕
		{
			bContinue = 0;
			sec = buffer1[1] * 10 + buffer1[0];
			min = buffer1[4] * 10 + buffer1[3];
			hour = buffer1[7] * 10 + buffer1[6];
		}		
	}
}

//显示时分秒
void Display_LED()
{
	u8 buffer[8];
	TimeToBuffer(buffer);
	cDisplay8(buffer);
}

//转化成可显示格式
void TimeToAlarmBuffer(u8* pBuffer)
{
	*pBuffer++ = 0x10;
	*pBuffer++ = 0x10;
	*pBuffer++ = 0x10;		//这位不显示
	*pBuffer++ = tempMin % 10;
	*pBuffer++ = tempMin / 10;	//分
	*pBuffer++ = 0x10;
	*pBuffer++ = tempHour % 10;
	*pBuffer++ = tempHour / 10; //小时
}

//模拟电子钟功能实现：

// 设置闹钟
void SetAlarmClock()
{
	u8 i;
	u8 number;			//设置哪一位时间
	u8 buffer[8];
	u8 buffer2[8];
	u8 bContinue = 1;
	TimeToAlarmBuffer(buffer2);

	number = 0;	
	while (bContinue)
	{
		if (bFlash)
		{
			for (i = 0; i < 8; i++)
				buffer[i] = buffer2[i];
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
			switch(number)
			{
			case 0:	//小时十位数
				if (i < 3)
				{
					buffer2[7] = i;
					number++;
				}
				break;
			case 1:	//小时个位数
				if (buffer2[7] < 2 || i < 4)
				{
					buffer2[6] = i;
					number = 3;
				}
				break;
			case 3:	//分钟十位数
				if (i <= 5)
				{
					buffer2[4] = i;
					number++;
				}
				break;
			case 4:	//个位数
				buffer2[3] = i;	
				number = 0;
				break;
			}
		}
		if (i == 0xa)	//该位置不变,向前设置
		{
			bFlash = 1;
			switch(number)
			{
			case 0:	//小时十位数
				number = 4;
				break;
			case 1:	//小时个位数
				number--;
				break;
			case 3:	//分钟十位数
				number = 1;
				break;
			case 4:	//个位数
				number--;
				break;
			}
		}
		if (i == 0xb)	//该位置不变,向后设置
		{
			bFlash = 1;
			switch(number)
			{
			case 0:	//小时十位数
				number++;
				break;
			case 1:	//小时个位数
				number = 3;
				break;
			case 3:	//分钟十位数
				number++;
				break;
			case 4:	//个位数
				number = 0;
				break;
			}
		}

		if (i == 0xd)		//设置完毕
		{
			bContinue = 0;
			bAlarm = 1;
			tempMin = buffer2[4] * 10 + buffer2[3];
			tempHour = buffer2[7] * 10 + buffer2[6];
		}			
	}
}

//转化成可显示格式
void DateToBuffer(u8* pBuffer)
{
	*pBuffer++ = day % 10;
	*pBuffer++ = day / 10;
	*pBuffer++ = month % 10;
	*pBuffer++ = month / 10;
	*pBuffer++ = year % 10;
	*pBuffer++ = year / 10 - (year / 100) * 10;
	*pBuffer++ = year / 100 - (year / 1000) * 10;
	*pBuffer++ = year / 1000;
}

//设置日期
void SetDate()
{
	u8 i;
	u8 number;			//设置哪一位时间
	u8 buffer[8];
	u8 buffer3[8];
	u8 bContinue = 1;
	DateToBuffer(buffer3);

	number = 0;	
	while (bContinue)
	{
		if (bFlash)
		{
			for (i = 0; i < 8; i++)
				buffer[i] = buffer3[i];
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
			case 0:	//年千位数
				buffer3[7] = i;
				number++;
				break;
			case 1:	//年百位数
				buffer3[6] = i;
				number++;
				break;
			case 2:	//年十位数
				buffer3[5] = i;
				number++;
				break;
			case 3:	//年个位数
				buffer3[4] = i;
				number++;
				break;
			case 4:	//月十位数
				if (i <= 1)
				{
					buffer3[3] = i;
					number++;
				}
				break;
			case 5:	//月个位数
				if (buffer3[3] < 1 || i <= 2)
				{
					buffer3[2] = i;
					number++;
				}
				break;
			case 6:	//日十位数
				if(i <= 3)
				{
					buffer3[1] = i;
					number++;
				}
				break;
			case 7:	//日个位数
				if(buffer3[1] < 3 || i <= 1)
				{
					buffer3[0] = i;
					number = 0;
				}
				break;
			}
		}
		if (i == 0xa)	//该位置不变,向前设置
		{
			bFlash = 1;
			switch(number)
			{
			case 0:
				number = 7;
				break;
			case 1:
				number--;
				break;
			case 2:
				number--;
				break;
			case 3:
				number--;
				break;
			case 4:
				number--;
				break;
			case 5:
				number--;
				break;
			case 6:
				number--;
				break;
			case 7:
				number--;
				break;
			}
		}
		if (i == 0xb)	//该位置不变,向后设置
		{
			bFlash = 1;
			switch(number)
			{
			case 0:
				number++;
				break;
			case 1:
				number++;
				break;
			case 2:
				number++;
				break;
			case 3:
				number++;
				break;
			case 4:
				number++;
				break;
			case 5:
				number++;
				break;
			case 6:
				number++;
				break;
			case 7:
				number = 0;
				break;
			}
		}
		if (i == 0xd)		//设置完毕
		{
			bContinue = 0;
			day = buffer3[1] * 10 + buffer3[0];
			month = buffer3[3] * 10 + buffer3[2];
			year = buffer3[7] * 1000 + buffer3[6] * 100 + buffer3[5] * 10 + buffer3[4];
		}			
	}
}
//年月日进位
void ChangeYMD()
{
	if(month==1 || month==3 || month==5 || month==7 || month==8 || month==10 || month==12)
	{
		if(day >= 32){
			day = 1;
			month++;
			if(month >= 13){
				month = 1;
				year++;
			}
		}
	}
	else if(month==2){
		if((year % 4==0 && year % 100!=0) || year%400==0){
			if(day > 29){
				day = 1;
				month++;
				if(month >= 13){
					month = 1;
					year++;
				}
			}
		}
		else {
			if(day >= 29){
				day = 1;
				month++;
				if(month >= 13){
					month = 1;
					year++;
				}
			}
		}
	}
	else
	{
		if(day >= 31){
			day = 1;
			month++;
			if(month >= 13){
				month = 1;
				year++;
			}
		}
	}
}

//中断，检测
void interrupt Timer0Int(void)
{
	bFlash = 1;
	halfsec++;
	if (halfsec == 2)
	{
		bNeedDisplay = 1;
		halfsec = 0;
		outportb(A8255_PC,0xFF);
		sec++;
		if (sec >= 60)
		{
			sec = 0;
			min++;
			
			if (min >= 60)
			{
				min = 0;
				outportb(A8255_PC,0x00);
				hour++;
				if (hour >= 24)
				{
					hour = 0;
					day++;
					changeYMD();
				}
			}
		}
		if(bAlarm != 0 && hour == tempHour && min == tempMin && bBELL < 3)
		{	
			bBELL++;
			outportb(A8255_PC,0x00);
		}else if(bAlarm != 0 && hour == tempHour && min == tempMin && bBELL >= 3){
			bBELL = 0;
			bAlarm = 0;
		}
	}
	outportb(IO8259_0,0x20);
}

void Init8253()
{
	outportb(Con_8253,0x34);				//计数器T0设置在模式2状态,HEX计数
	outportb(T0_8253,0x12);					//CLK0=62.5kHz,0.5s定时
	outportb(T0_8253,0x7a);
}
void Init8259()
{
	outportb(IO8259_0,0x13);
	outportb(IO8259_1,0x8);
	outportb(IO8259_1,0x9);
	outportb(IO8259_1,0xfe);
}

void main()
{
	u8 keyResult;
	sec = 0;						//时分秒赋初值00:00:00
	min = 0;
	hour = 0;
	day = 20;						//年月日赋初值
	month = 12;
	year = 2024;
	bNeedDisplay = 1;				//显示初始值标志
	cInitKeyDisplay();				//键盘、数码管管理器初始化
	Init8253();
	Init8259();
	setvect(0x8, Timer0Int);		//设置中断向量
	enable();						//开中断
	LCD_INIT();
	showTitle();
	while (1)
	{
		keyResult = cGetKeyA();	// 按键扫描
		if (keyResult == 0xf)
			SetTime();	// 设置时间
		else if (keyResult == 0xd)
		{
			if(bAlarm == 0){
				bAlarm = 1;
				bBELL = 0;
			}
			else
				bAlarm = 0;
				bBELL = 0;
		}
		else if (keyResult == 0xc)	//设置闹钟
		{
			SetAlarmClock();
		}
		else if(keyResult == 0xb)  	//设置日期
		{
			SetDate();
		}
		else if (keyResult == 0xa)	//清零
		{
			sec = 0;					
			min = 0;
			hour = 0;	
			Display_LED();
		}
		if (bNeedDisplay)
		{
			bNeedDisplay = 0;
			Display_LED();		//显示时分
			Display_Time();		//实现在显示屏
		}
	}
}