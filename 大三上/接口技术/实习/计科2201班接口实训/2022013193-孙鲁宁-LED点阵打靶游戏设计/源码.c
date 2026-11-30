#define WR_COM_AD_L		0x264				//写左半屏指令地址
#define WR_COM_AD_R		0x260				//写右半屏指令地址
#define WR_DATA_AD_L 	0x266				//写左半屏数据地址	
#define WR_DATA_AD_R	0x262				//写右半屏数据地址
#define RD_BUSY_AD 		0x261				//查忙地址
#define RD_DATA_AD 		0x263				//读数据地址

#define PA_Addr		0x270
#define PB_Addr		0x271
#define PC_Addr		0x272
#define	CON_Addr	0x273

#define	IO8259_0	0x250
#define IO8259_1	0x251
#define Con_8253	0x243				//8253控制口
#define T0_8253		0x240
#define T1_8253		0x241

#define u8	unsigned char 
#define u16	unsigned int 

#define X 			0xB8							//起始显示行基址
#define Y			0x40							//起始显示列基址
#define FirstLine	0xC0							//起始显示行

//#include<cmath>


extern void outportb(unsigned int, char);
extern char inportb(unsigned int);
extern void cInitKeyDisplay();//对键盘、数码管管理器初始化
extern u8 cGetKeyA();//接收一个16 进制键值，如果没有按键，返回0xff
extern u8 cGetKeyB();
extern void enable(void);										//开中断
extern void disable(void);									//关中断
extern void setvect(int, void interrupt(*isr)(void));		//写中断向量
extern void interrupt(far* getvect(int __interruptno))();	//读中断向量

u8 halfsec = 0;			//0.5秒计数
u8 high = 0;
//u8 bNeedDisplay;	//需要刷新显示



unsigned char ran[] = { 48,32,24,16,8,24,40,48,72 };
unsigned char test[] = {
		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
		0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00 };


u8 count = 0;
u8 pos = 0;
u8 r = 0;//随机数
u8 speed = 1;
u8 away = 0;



void Init8253()
{
	outportb(Con_8253, 0x34);				//计数器T0设置在模式2状态,HEX计数
	outportb(T0_8253, 0x12);					//CLK0=62.5kHz
	outportb(T0_8253, 0x7a);


}

void Init8259()
{
	outportb(IO8259_0, 0x13);
	outportb(IO8259_1, 0x8);
	outportb(IO8259_1, 0x9);
	outportb(IO8259_1, 0x7e);
}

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
	DisplayR(pt + 2, 8);		//显示下半行数据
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
//延时程序
void DelayTime2()
{
	unsigned char i;
	unsigned int j;
	for (i = 0; i < 3; i++)
	{
		for (j = 0; j < 0x3fff; j++)
		{
			;
		}
	}
}

//最底行
void DisLine1()
{
	if (pos > 63) WordDisR(6, pos - 64, test);
	else WordDisL(6, pos, test);
}

//掉落物
void DisLine2()
{

	outportb(PC_Addr, 0xff);
	if (high == 7) {
		if (r - 8 < pos && pos < r + 8) {
			outportb(PC_Addr, 0xbf);
		}
		else {
			outportb(PC_Addr, 0x7f);
		}
		count++;
		r = ran[count % 10];
		high = 0;
	}

	if (high < 7) {
		if (r > 63) WordDisR(high, r - 64, test);
		else WordDisL(high, r, test);
	}
}
//中断执行函数
void interrupt Timer0Int(void)
{
	enable();

	halfsec++;
	DelayTime2();
	if (halfsec == speed)
	{

		halfsec = 0;
		high += 1;

		LCDClear();				//清屏
		DisLine1();
		DisLine2();
		DelayTime();

	}
	outportb(IO8259_0, 0x20);
}



void interrupt Timer1Int(void)
{


	u8 keyResult = 0xf;
	if (away == 1) {
		away = 0;
		outportb(IO8259_0, 0x20);
		return;
	}
	//enable();
	keyResult = cGetKeyB();


	switch (keyResult) {
	case 0x1:
		if (pos < 128) pos += 8;
		away++;
		break;
	case 0x0:
		if (pos > 0) pos -= 8;
		away++;
		break;
	case 0x2:
		if (speed < 10) speed += 1;
		halfsec = 0;
		away++;
		break;
	case 0x3:
		if (speed > 1) speed -= 1;
		halfsec = 0;
		away++;
		break;
	}


	LCDClear();				//清屏
	DisLine1();
	DisLine2();
	//DelayTime();

	//enable();

	outportb(IO8259_0, 0x20);
}

int main()
{
	disable();					//关中断

	cInitKeyDisplay();				//键盘、数码管管理器初始化
	outportb(CON_Addr, 0x81);	//PA输出、PB输入、PC输出/入
	Init8253();
	Init8259();
	setvect(0x8, Timer1Int);		//设置中断向量
	setvect(0xf, Timer0Int);		//设置中断向量



	//outportb(PA_Addr, 0x00);


	LCD_INIT();					//液晶初始化
	DelayTime();				//延时


	enable();						//开中断
	while (1)
	{
		//disable();


		LCDClear();				//清屏
		DisLine1();
		DisLine2();
		DelayTime();

		//enable();
	}


}
