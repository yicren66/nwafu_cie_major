#define u8 unsigned char
#define u16 unsigned int
#define addr0809 0x250 //0809地址

extern void cInitKeyDisplay();
extern void cDisplay8(u8* pBuffer);
extern void outportb(unsigned int, char);
extern char inportb(unsigned int);
#define ISD1420_AD1	0x00			//0、4号键录放音起始地址,每次录、放音5s
#define ISD1420_AD2	0x28			//1、5号键录放音起始地址
#define ISD1420_AD3	0x50			//2、6号键录放音起始地址
#define ISD1420_AD4	0x78			//3、7号键录放音起始地址

#define I8255_Ctr	0x273			//8255控制端口地址
#define ISDCOMM	0x270			//键盘数据输入口
#define I8255_PA		0x271	  		//录放音地址/操作模式输入地址,0F000H接CS1 
#define I8255_PC	0x272			//ISD1420控制输出口

#define WR_COM_AD_L		0x264				//写左半屏指令地址
#define WR_COM_AD_R		0x260				//写右半屏指令地址
#define WR_DATA_AD_L 	0x266				//写左半屏数据地址	
#define WR_DATA_AD_R	0x262				//写右半屏数据地址
#define RD_BUSY_AD 		0x261				//查忙地址
#define RD_DATA_AD 		0x263				//读数据地址

#define X 			0xB8							//起始显示行基址
#define Y			0x40							//起始显示列基址
#define FirstLine	0xC0							//起始显示行

u8 KeepMode;						//保存REC、PLAYE、PLAYL当前值

//--  文字:  低  --
unsigned char Line1_1[] = {
		0x40,0x20,0xf8,0x07,0x00,0xfc,0x84,0x84,0x84,0xfc,0x82,0x82,0x83,0xc2,0x80,0x00,
0x00,0x00,0xff,0x00,0x00,0x7f,0x20,0x10,0x08,0x20,0x47,0x18,0x60,0x80,0x70,0x00 };

//--  文字:  压  --
unsigned char Line1_2[] = {
		0x00,0x00,0xfe,0x02,0x82,0x82,0x82,0x82,0xfe,0x82,0x82,0x82,0xc3,0x82,0x00,0x00,
0x40,0x30,0x0f,0x40,0x40,0x40,0x40,0x40,0x7f,0x40,0x42,0x44,0x4c,0x60,0x40,0x00 };

//--  文字:  警  --
unsigned char Line1_3[] = {
		0x80,0x92,0x8a,0xbf,0xaa,0xbb,0xca,0xfa,0x84,0xa7,0xaa,0x92,0xae,0xe2,0xa0,0x00,
0x00,0x00,0x00,0xea,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xea,0x00,0x00,0x00,0x00 };

//--  文字:  告  --
unsigned char Line1_4[] = {
		0x80,0x80,0xa0,0x9e,0x88,0x88,0x88,0xff,0x88,0x88,0x88,0x8c,0x88,0xc0,0x80,0x00,
0x00,0x00,0x00,0xfe,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0xff,0x02,0x00,0x00,0x00 };

//--  文字:  高  --
unsigned char Line3_1[] = {
		0x04,0x04,0x04,0xf4,0x94,0x94,0x95,0x96,0x94,0x94,0x94,0xf4,0x04,0x06,0x04,0x00,
0x00,0xfe,0x02,0x02,0x7a,0x4a,0x4a,0x4a,0x4a,0x4a,0x7a,0x02,0x82,0xff,0x02,0x00 };
//--  文字:  压  --
unsigned char Line3_2[] = {
		0x00,0x00,0xfe,0x02,0x82,0x82,0x82,0x82,0xfe,0x82,0x82,0x82,0xc3,0x82,0x00,0x00,
0x40,0x30,0x0f,0x40,0x40,0x40,0x40,0x40,0x7f,0x40,0x42,0x44,0x4c,0x60,0x40,0x00 };
//--  文字:  警  --
unsigned char Line3_3[] = {
		0x80,0x92,0x8a,0xbf,0xaa,0xbb,0xca,0xfa,0x84,0xa7,0xaa,0x92,0xae,0xe2,0xa0,0x00,
0x00,0x00,0x00,0xea,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xea,0x00,0x00,0x00,0x00 };
//--  文字:  告  --
unsigned char Line3_4[] = {
		0x80,0x80,0xa0,0x9e,0x88,0x88,0x88,0xff,0x88,0x88,0x88,0x8c,0x88,0xc0,0x80,0x00,
0x00,0x00,0x00,0xfe,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0xff,0x02,0x00,0x00,0x00 };

//***************************************
//基本控制		
//***************************************					
//写左半屏控制指令
void WRComL(unsigned char _data)
{
	outportb(WR_COM_AD_L, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{
		;
	}
}

//写右半屏控制指令
void WRComR(unsigned char _data)
{
	outportb(WR_COM_AD_R, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{
		;
	}
}

//写左半屏数据
void WRDataL(unsigned char _data)
{
	outportb(WR_DATA_AD_L, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{
		;
	}
}

//写右半屏数据
void WRDataR(unsigned char _data)
{
	outportb(WR_DATA_AD_R, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{
		;
	}
}

//显示左半屏数据，count-显示数据个数
void DisplayL(unsigned char* pt, char count)
{
	while (count--)
	{
		WRDataL(*pt++);			//写左半屏数据
	}
}

//显示右半屏数据，count-显示数据个数
void DisplayR(unsigned char* pt, char count)
{
	while (count--)
	{
		WRDataR(*pt++);			//写右半屏数据
	}
}

//设置左半屏起始显示行列地址,x-X起始行序数(0-7)，y-Y起始列序数(0-63)
void SETXYL(unsigned char x, unsigned char y)
{
	WRComL(x + X);				//行地址=行序数+行基址
	WRComL(y + Y);				//列地址=列序数+列基址
}

//设置右半屏起始显示行列地址,x:X起始行序数(0-7)，y:Y起始列序数(0-63)
void SETXYR(unsigned char x, unsigned char y)
{
	WRComR(x + X);				//行地址=行序数+行基址
	WRComR(y + Y);				//列地址=列序数+列基址
}

//***************************************
//显示图形		
//***************************************
//显示左半屏一行图形,A-X起始行序数(0-7)，B-Y起始列地址序数(0-63)
void LineDisL(unsigned char x, unsigned char y, unsigned char* pt)
{
	SETXYL(x, y);				//设置起始显示行列
	DisplayL(pt, 64);			//显示数据
}

//显示右半屏一行图形,A-X起始行地址序数(0-7)，B-Y起始列地址序数(0-63)
void LineDisR(unsigned char x, unsigned char y, unsigned char* pt)
{
	SETXYR(x, y);				//设置起始显示行列
	DisplayR(pt, 64);			//显示数据
}

//***************************************
//显示字体，显示一个数据要占用X行两行位置
//***************************************
//右半屏显示一个字节/字：x-起始显示行序数X(0-7)；y-起始显示列序数Y(0-63)；pt-显示字数据首地址
void ByteDisR(unsigned char x, unsigned char y, unsigned char* pt)
{
	SETXYR(x, y);			//设置起始显示行列地址
	DisplayR(pt, 8);			//显示上半行数据
	SETXYR(x + 1, y);			//设置起始显示行列地址
	DisplayR(pt + 8, 8);		//显示下半行数据
}

void WordDisR(unsigned char x, unsigned char y, unsigned char* pt)
{
	SETXYR(x, y);			//设置起始显示行列地址
	DisplayR(pt, 16);		//显示上半行数据
	SETXYR(x + 1, y);			//设置起始显示行列地址
	DisplayR(pt + 16, 16);	//显示下半行数据
}

//左半屏显示一个字节/字：x-起始显示行序数X(0-7)；y-起始显示列序数Y(0-63)；pt-显示字数据首地址
void ByteDisL(unsigned char x, unsigned char y, unsigned char* pt)
{
	SETXYL(x, y);			//设置起始显示行列地址
	DisplayL(pt, 8);		//显示上半行数据
	SETXYL(x + 1, y);			//设置起始显示行列地址
	DisplayL(pt + 8, 8);		//显示下半行数据
}

void WordDisL(unsigned char x, unsigned char y, unsigned char* pt)
{
	SETXYL(x, y);			//设置起始显示行列地址
	DisplayL(pt, 16);		//显示上半行数据
	SETXYL(x + 1, y);			//设置起始显示行列地址
	DisplayL(pt + 16, 16);	//显示下半行数据
}
//清屏
void LCDClear()
{
	//清左半屏
	unsigned char x, y;
	char j;
	x = 0;						//起始行，第0行
	y = 0;						//起始列，第0列
	for (x = 0; x < 8; x++)		//共8行
	{
		SETXYL(x, y);			//设置起始显示行列地址
		j = 64;
		while (j--)
			WRDataL(0);
	}
	//清右半屏
	x = 0;						//起始行，第0行
	y = 0;						//起始列，第0列
	for (x = 0; x < 8; x++)		//共8行
	{
		SETXYR(x, y);			//设置起始显示行列地址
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

//第2行显示"低压警告"
void DisLine1()
{
	WordDisL(2, 32, Line1_1);		//第2行,第32列，左半屏，显示一个字子程序
	WordDisL(2, 48, Line1_2);
	WordDisR(2, 0, Line1_3);		//右半屏，显示一个字子程序
	WordDisR(2, 16, Line1_4);
}

//第4行显示"高压警告"
void DisLine3()
{
	WordDisL(4, 32, Line3_1);		//第6行, 第32列，左半屏，显示一个字子程序
	WordDisL(4, 48, Line3_2);		//第6行, 第48列
	WordDisR(4, 0, Line3_3);		//右半屏，显示一个字子程序
	WordDisR(4, 16, Line3_4);
}

//延时程序
void DelayTime()
{
	unsigned char i;
	unsigned int j;
	for (i = 0; i < 3; i++)
	{
		for (j = 0; j < 0xffff; j++)
		{
			;
		}
	}
}
//按下的键（1～8）转化为对应的键值（0～7），便于多分支程序处理
u8 ScanKey2()
{
	u8 keyResult;
	u8 i = inportb(I8255_PA);
	switch (i)
	{
	case 0xfe:
		keyResult = 0;
		break;
	case 0xfd:
		keyResult = 1;
		break;
	case 0xfb:
		keyResult = 2;
		break;
	case 0xf7:
		keyResult = 3;
		break;
	case 0xef:
		keyResult = 4;
		break;
	case 0xdf:
		keyResult = 5;
		break;
	case 0xbf:
		keyResult = 6;
		break;
	case 0x7f:
		keyResult = 7;
		break;
	default:
		keyResult = 0xff;
	}
	return keyResult;
}

//延时
void Delay20ms()
{
	u16 i = 1320;
	while (--i)
	{
		;
	}
}

//按键扫描
u8 ScanKey()
{
	u8 i;
	u8 KeyResult;
	while (1)
	{
		KeyResult = inportb(I8255_PA);			//检测按键输入
		if (KeyResult == 0xff)					// ==0xff, 无按键按下
			break;
		KeyResult = ScanKey2();
		if (KeyResult == 0xff)
			continue;							//按了不只一个键
		Delay20ms();						//有按键，取消抖动处理
		Delay20ms();
		if (KeyResult == ScanKey2())
		{
			do
			{
				i = inportb(I8255_PA);
			} while (i != 0xff);
			break;
		}
	}
	return KeyResult;
}

//延时0.25s（兼有键盘检测功能）
u8 Delay_025S()
{
	u8 keyResult;
	u16 i = 16000;
	while (i--) { ; }
	i = 16000;
	while (i--) { ; }
	keyResult = ScanKey();
	return keyResult;
}

//延时
void Delay50ms()
{
	u16 i = 6600;
	while (--i) { ; }
}

//初始化
void initISD()
{
	outportb(I8255_PC, 7);					//语音模块初始化，关闭录放音功能
	KeepMode = 7;
	outportb(ISDCOMM, 0);					//允许手动录放音,当A6,A7为高时，无法手动放音
}

//停止录放音
void stopISD()
{
	u8 i = (KeepMode & 0xfb);
	outportb(I8255_PC, i);					//PLAYL:一个负脉冲停止放音
	i |= 4;
	outportb(I8255_PC, i);
	i |= 3;
	outportb(I8255_PC, i);					//1->REC,PLAYE, 关闭所有操作指令
	KeepMode = i;
	outportb(ISDCOMM, 0);					//允许手动录放音,当A6,A7为高时，无法手动放音
	Delay50ms();
	Delay50ms();
	Delay50ms();
}

//操作模式
void modeISD(u8 mode)
{
	u8 i;
	stopISD();								//初始化,REC,PLAYE,PLAYL置位，设置操作模式
	outportb(ISDCOMM, mode);				//设置操作模式命令在mode中
	i = KeepMode & 0xfb;
	outportb(I8255_PC, i);					//给PLAYL一个上升沿,锁存命令
	i |= 4;
	outportb(I8255_PC, i);
	KeepMode = i;
}

//录音
void recISD(u8 startadr)
{
	u8 i;
	outportb(ISDCOMM, startadr);			//设置录音起始地址
	i = KeepMode & 0xfe;
	outportb(I8255_PC, i);					//REC变低，即开始录音
	KeepMode = i;
}

//放音
void playISD(u8 startadr)
{
	u8 i;
	stopISD();								//暂停之前的录放音操作
	outportb(ISDCOMM, startadr);			//设置放音起始地址
	i = KeepMode & 0xfd;
	outportb(I8255_PC, i);					//0->PLAYE 开始放音,边沿放音模式
	i |= 2;
	outportb(I8255_PC, i);
	KeepMode = i;
}

//主程序初始化	
void MainInit()
{
	outportb(I8255_Ctr, 0x80);			//8255初始化, PA为输入，PC的低四位为输出
	initISD();
}

//录音子程序	
u8 KEY_REC(u8 startadr)
{
	u8 keyResult;
	u16 count = 20;						//录音时间长度,5s
	recISD(startadr);					//调用录音子程序
	while (count--)
	{
		keyResult = Delay_025S();					//延时
		if (keyResult != 0xff)
			return keyResult;			//有键按下
	}
	stopISD();							//停止录音
	return 0xff;
}

//放音
u8 KEY_PLAY(u8 startadr)
{
	u8 keyResult;
	u16 count = 20;
	playISD(startadr);							//调用录音子程序
	while (count--)
	{
		keyResult = Delay_025S();					//延时
		if (keyResult != 0xff)
			return keyResult;			//有键按下
	}
	return 0xff;
}
void delay(u8* pBuffer)
{
	u16 count = 10;
	while (count--)
	{
		cDisplay8(pBuffer);
	}
}
u8 ad0809()
{
	u8 i = 100;
	outportb(addr0809, 0x0);
	while (i--)
	{
		;
	} // 延时等待AD转换完成
	return inportb(addr0809);
}
void display_data(u16 adResult, u8* pBuffer)
{
	pBuffer[4] = adResult & 0x0f;
	pBuffer[5] = (adResult >> 4);
	pBuffer[2] = adResult / 51 + 0x80;
	adResult = (adResult % 51) * 10;
	pBuffer[0] = adResult / 51;
	pBuffer[3] = 0x10;
	pBuffer[6] = 0x10;
	pBuffer[7] = 0x10;
}

void main()
{
	u8 buffer[8];
	u8 count;
	u16 adResult = 0;
	u16 lastResult = 0xff;
	cInitKeyDisplay();
	MainInit();
	LCD_INIT();					//液晶初始化
	DelayTime();				//延时
	while (1)
	{
		if (lastResult != adResult)
		{
			lastResult = adResult;
			display_data(adResult, buffer);
		}
		delay(buffer);
		count = 4;
		adResult = 0;
		while (count--)
			adResult += ad0809();
		adResult /= 4;
		display_data(adResult, buffer);
		if (adResult <= 0x33)
		{
			display_data(adResult, buffer);
			LCDClear();
			KEY_PLAY(ISD1420_AD1);
			DisLine1();
			DelayTime();
		}
		else if (adResult >= 0xcc)
		{
			display_data(adResult, buffer);
			LCDClear();
			KEY_PLAY(ISD1420_AD2);
			DisLine3();
			DelayTime();
		}
	}
}