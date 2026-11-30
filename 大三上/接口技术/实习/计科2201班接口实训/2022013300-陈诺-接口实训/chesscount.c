#define	u8	unsigned char
#define u16 unsigned int

#define TA_8255 0x270					//8255A口
#define TB_8255 0x271       			//8255B口
#define TC_8255 0x272					//8255C口
#define TCon_8255 0x273					//8255控制字

#define	IO8259_0	0x250				//8259_A0
#define IO8259_1	0x251				//8259_A1

#define Con_8253	0x263				//8253控制口
#define T0_8253		0x260				//8253计数器0

#define X 			0xB8				//起始显示行基址
#define Y			0x40				//起始显示列基址
#define FirstLine	0xC0		

#define WR_COM_AD_L		0x244			//写左半屏指令地址
#define WR_COM_AD_R		0x240			//写右半屏指令地址
#define WR_DATA_AD_L 	0x246			//写左半屏数据地址	
#define WR_DATA_AD_R	0x242			//写右半屏数据地址
#define RD_BUSY_AD 		0x241			//查忙地址
#define RD_DATA_AD 		0x243			//读数据地址

u8 halfsec;			//0.5秒计数
u8 secA;			//A秒
u8 secB;			//B秒
u8 bNeedDisplay;	//需要刷新显示
u8 bFlash;			//设置时是否需要刷新
int aFlag;		//A标志位
int bFlag;		//B标志位
int aCnt;		//A的超时次数
int bCnt;		//B的超时次数
int soundOn;	//响

u8 A[]={0x00,0x00,0x00,0x00,0x00,0x80,0x60,0x18,0x0C,0x78,0xE0,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x20,0x3C,0x27,0x02,0x02,0x02,0x02,0x27,0x3F,0x3C,0x20,0x00,0x00};
u8 B[]={0x00,0x00,0x00,0x04,0xFC,0xFC,0x84,0x84,0x84,0x84,0xCC,0xF8,0x38,0x00,0x00,0x00,0x00,0x00,0x00,0x20,0x3F,0x3F,0x20,0x20,0x20,0x20,0x30,0x11,0x1F,0x0E,0x00,0x00};
u8 chao[]={0x40,0x48,0x48,0xFF,0x48,0x48,0x82,0x42,0x3E,0x02,0x22,0x42,0x3F,0x02,0x00,0x00,0x40,0x3F,0x10,0x1F,0x22,0x42,0x40,0x5F,0x51,0x51,0x51,0x51,0x5F,0x60,0x20,0x00};
u8 shi[]={0x00,0xFC,0x84,0x84,0x84,0xFE,0x14,0x10,0x90,0x10,0x10,0x10,0xFF,0x10,0x10,0x00,0x00,0x3F,0x10,0x10,0x10,0x3F,0x00,0x00,0x00,0x23,0x40,0x80,0x7F,0x00,0x00,0x00};
u8 ci[]={0x00,0x02,0x04,0x8C,0x40,0x00,0x20,0x18,0x17,0xD0,0x10,0x50,0x38,0x10,0x00,0x00,0x02,0x02,0xFF,0x00,0x80,0x40,0x20,0x10,0x0C,0x03,0x0C,0x10,0x60,0xC0,0x40,0x00};
u8 shu[]={0x10,0x92,0x54,0x30,0xFF,0x50,0x94,0x32,0xD8,0x17,0x10,0x10,0xF0,0x18,0x10,0x00,0x02,0x82,0x4E,0x33,0x22,0x52,0x8E,0x40,0x23,0x14,0x08,0x16,0x61,0xC0,0x40,0x00};
u8 mao[]={0x00,0x00,0x00,0x00,0x80,0xC0,0xC0,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x31,0x7B,0x7B,0x31,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
u8 num[3][32]={{0x00,0x00,0x00,0x00,0xF0,0xF8,0x0C,0x04,0x04,0x04,0x0C,0xF8,0xF0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0x1F,0x30,0x20,0x20,0x20,0x30,0x1F,0x0F,0x00,0x00,0x00},
{0x00,0x00,0x00,0x00,0x00,0x00,0x08,0xF8,0xFC,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x20,0x3F,0x3F,0x20,0x00,0x00,0x00,0x00,0x00,0x00},
{0x00,0x00,0x00,0x00,0x30,0x38,0x0C,0x04,0x04,0x0C,0xF8,0xF0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x20,0x30,0x38,0x2C,0x26,0x23,0x21,0x38,0x00,0x00,0x00,0x00}};
u8 huo[]={0x04,0x04,0x94,0x64,0xA4,0x1F,0x84,0x84,0x84,0x8F,0xF4,0x84,0x94,0xA6,0x84,0x00,0x10,0x11,0x48,0x84,0x7F,0x00,0x80,0x40,0x20,0x18,0x07,0x18,0x20,0xC0,0x40,0x00};
u8 shen[]={0x00,0xFE,0x22,0x22,0xFF,0x82,0x40,0x3C,0x20,0x20,0xFF,0x20,0x30,0x20,0x00,0x00,0x80,0x7F,0x02,0x82,0xFF,0x00,0x40,0x42,0x42,0x42,0x7F,0x42,0x43,0x62,0x40,0x00};
u8 gan[]={0x00,0x00,0x00,0x00,0x00,0x00,0x7C,0xFE,0xFE,0x7C,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x10,0x3B,0x3B,0x10,0x00,0x00,0x00,0x00,0x00,0x00};

/**
 * @brief 等价于 OUT DX, AL
 * 向指定地址端口，写入8位数据
 * 
 * @param unsignedint 端口地址
 * @param char 送入的8位数据
 */
extern void outportb( unsigned int, char);						//写I/O

/**
 * @brief 等价于 IN AL, DX
 * 从指定端口读出8位数据
 * @param unsignedint 端口地址
 * @return char 读出的8位数据
 */
extern char inportb( unsigned int );							//读I/O

/**
 * @brief 开中断
 * 
 */
extern void enable( void );										//开中断

/**
 * @brief 关中断
 * 
 */
extern void disable( void );									//关中断

/**
 * @brief 向中断向量表写入指定中断处理程序的地址
 * 
 * @param isr 中断处理程序的指针
 */
extern void setvect( int, void interrupt(*isr)( void ) );		//写中断向量

/**
 * @brief 中断处理程序
 * 
 * @param __interruptno 
 */
extern void interrupt( far *  getvect( int __interruptno ))( );	//读中断向量

/**
 * @brief 对键盘、数码管管理器初始化
 * 
 */
extern void cInitKeyDisplay();


/**
 * @brief 将pBuffer指向的8字节缓冲区内容显示于G5区数码管上
 * 
 * @param pBuffer 指定缓冲区的指针
 */
extern void cDisplay8(u8* pBuffer);

/**
 * @brief 接收一个16 进制键值，如果没有按键，返回0xff
 * 
 * @return u8 返回16进制的按键值；未按键则默认返回 0xff
 */
extern u8 cGetKeyA();

void InitSound();

void WRComL(u8 _data)
{					//写左半屏控制指令
	outportb(WR_COM_AD_L, _data);
	while(inportb(RD_BUSY_AD)&0x80);	//检查液晶显示是否处于忙状态
}

void WRComR(u8 _data)
{					//写右半屏控制指令
	outportb(WR_COM_AD_R, _data);
	while(inportb(RD_BUSY_AD)&0x80);	//检查液晶显示是否处于忙状态
}

void WRDataL(u8 _data)
{					//写左半屏数据
	outportb(WR_DATA_AD_L, _data);
	while(inportb(RD_BUSY_AD)&0x80);	//检查液晶显示是否处于忙状态
}

void WRDataR(u8 _data)
{					//写右半屏数据
	outportb(WR_DATA_AD_R, _data);
	while(inportb(RD_BUSY_AD)&0x80);	//检查液晶显示是否处于忙状态
}

void SETXYL(u8 x, u8 y)
{				//设置左半屏起始显示行列地址,x-X起始行序数(0-7)，y-Y起始列序数(0-63)
	WRComL(x+X);						//行地址=行序数+行基址
	WRComL(y+Y);						//列地址=列序数+列基址
}

void SETXYR(u8 x, u8 y)
{				//设置右半屏起始显示行列地址,x:X起始行序数(0-7)，y:Y起始列序数(0-63)
	WRComR(x+X);						//行地址=行序数+行基址
	WRComR(y+Y);						//列地址=列序数+列基址
}

void DisplayL(u8 *pt,char count)
{		//显示左半屏数据，count-显示数据个数
	while(count--) WRDataL(*pt++);		//写左半屏数据 
}

void DisplayR(u8 * pt, char count)
{		//显示右半屏数据，count-显示数据个数
	while(count--) WRDataR(*pt++);		//写右半屏数据
}

void ByteDisR(u8 x, u8 y,u8 * pt)
{		//右半屏显示一个字节/字：x-起始显示行序数X(0-7)；y-起始显示列序数Y(0-63)；pt-显示字数据首地址
	SETXYR(x,y);						//设置起始显示行列地址
	DisplayR(pt, 8);					//显示上半行数据
	SETXYR(x+1,y);						//设置起始显示行列地址
	DisplayR(pt+8, 8);					//显示下半行数据
}

void WordDisR(u8 x, u8 y,u8 * pt)
{
	SETXYR(x,y);						//设置起始显示行列地址
	DisplayR(pt, 16);					//显示上半行数据
	SETXYR(x+1,y);						//设置起始显示行列地址
	DisplayR(pt+16, 16);				//显示下半行数据
}

void ByteDisL(u8 x, u8 y,u8 * pt)
{		//左半屏显示一个字节/字：x-起始显示行序数X(0-7)；y-起始显示列序数Y(0-63)；pt-显示字数据首地址
	SETXYL(x,y);						//设置起始显示行列地址
	DisplayL(pt, 8);					//显示上半行数据
	SETXYL(x+1,y);						//设置起始显示行列地址
	DisplayL(pt+8, 8);					//显示下半行数据
}

void WordDisL(u8 x, u8 y,u8 * pt)
{
	SETXYL(x,y);						//设置起始显示行列地址
	DisplayL(pt, 16);					//显示上半行数据
	SETXYL(x+1,y);						//设置起始显示行列地址
	DisplayL(pt+16, 16);				//显示下半行数据
}

void LCDClear()
{ 						//清左半屏
	u8 x,y;
	char j;
	x = 0;								//起始行，第0行
	y = 0;								//起始列，第0列
	for (x = 0; x < 8; x++){			//共8行 
		SETXYL(x,y);					//设置起始显示行列地址
		j = 64;
		while (j--) WRDataL(0);
	}
	//清右半屏
	x = 0;						//起始行，第0行
	y = 0;						//起始列，第0列
	for (x = 0; x < 8; x++){		//共8行
		SETXYR(x,y);			//设置起始显示行列地址
		j = 64;
		while (j--) WRDataR(0);
	}
}


void LCD_INIT()
{			//液晶初始化	
	//Init8253();
	//Init8255();
	//Init8259();
	WRComL(0x3e);			//初始化左半屏，关显示
	WRComL(FirstLine);		//设置起始显示行，第0行
	WRComR(0x3e);			//初始化右半屏，关显示
	WRComR(FirstLine);		//设置起始显示行，第0行
	LCDClear();				//清屏
	WRComL(0x3f);			//开显示
	WRComR(0x3f);			//开显示 
}

void screenDis()
{
	WordDisL(1,0,A); WordDisL(1,16,chao);WordDisL(1,32,shi);WordDisL(1,48,ci);
	WordDisR(1,0,shu); WordDisR(1,16,mao);WordDisR(1,48,ci);
	WordDisL(4,0,B); WordDisL(4,16,chao);WordDisL(4,32,shi);WordDisL(4,48,ci);
	WordDisR(4,0,shu); WordDisR(4,16,mao);WordDisR(4,32,num[0]);WordDisR(4,48,ci);
}

void screenUp(int aCnt,int bCnt)
{
		WordDisR(1,32,num[aCnt]);
		WordDisR(4,32,num[bCnt]);
}

void success(u8 buf[])
{
		LCDClear();
		WordDisL(2,32,buf);
		WordDisL(2,48,huo);
		WordDisR(2,0,shen);
		WordDisR(2,16,gan);
}

//转化成可显示格式
void TimeToBuffer(u8* pBuffer)
{
	*pBuffer++ = 0x10;
	*pBuffer++ = secB % 10;	//
	*pBuffer++ = secB / 10;	//
	*pBuffer++ = 0x10;
	*pBuffer++ = 0x10;
	*pBuffer++ = secA % 10;	//
	*pBuffer++ = secA / 10;
	*pBuffer++ = 0x10;
}

/**
 * @brief 状态改变调用，用于修改计时对象、记录超时次数
 * 
 */
void change(){
	if(aCnt < 3 && bCnt < 3){
		int i = cGetKeyA();
		if(i == 7){
			secB = 0;
			bCnt = 3;
			aFlag = 0;
			i = 2;
			}
			if(i == 4){
			secA = 0;
			aCnt = 3;
			bFlag = 0;
			i = 0;
			}
		if(i == 0 && bFlag == 0){
			aFlag = 1;	
		}else if(i == 1){
			aFlag = 0;
			secA = 30;
			bFlag = 1;	
		}else if(i == 2 && aFlag == 0){
			bFlag = 1;
		}else if(i == 3){
			bFlag = 0;
			secB = 30;
			aFlag = 1;
		}else if(i == 5 || i == 6){
			secA = 30;
			secB = 30;
			bFlag = 0;
			aFlag = 0;
			}				
	}
}

/**
 * @brief 根据倒计时刷新7段数码管的显示
 * 
 */
void Display_LED()
{
	u8 buffer[8];
	TimeToBuffer(buffer);
	cDisplay8(buffer);
}

void interrupt Timer0Int(void)
{
	bFlash = 1;
	halfsec++;
	if (halfsec == 2)
	{
		bNeedDisplay = 1;
		halfsec = 0;
		if(aFlag){
			secA--;
			if (secA == 255){
				aCnt++;
				if(aCnt < 3){
					secA = 30;
					screenUp(aCnt, bCnt);
				}
				else{
					secA = 0;
					secB = 0;
					InitSound();
					success(B);
					exit(0);	
				}
				aFlag = 0;
				bFlag = 1;
			}
		}
		else if(bFlag){
			secB--;
			if (secB == 255){
				bCnt++;
				if(bCnt < 3){
					secB = 30;
					screenUp(aCnt, bCnt);
				}
				else{
					secA = 0;
					secB = 0;
					InitSound();
					success(A);
					exit(0);
				}
				aFlag = 1;
				bFlag = 0;
			}
		}
	}
	if(soundOn == 1){
		char in = inportb(TC_8255);
		outportb(TC_8255, in|128);
		soundOn = 0;
	}else if((secA <= 5 || secB <= 5) && aCnt < 3 && bCnt < 3){
		char i = inportb(TC_8255);
		outportb(TC_8255, i&127); // 蜂鸣器响
		soundOn = 1;	
	}
	outportb(IO8259_0, 0x20); // 主动EOI 中断结束
}

/**
 * @brief 8253初始化，计数器0输出0.5s的方波
 * 计数器0，方式2，输入62.5MHz时钟，计数初值0x7A12H(31250)
 * 
 * @return * void 
 */
void Init8253()
{
	outportb(Con_8253, 0x34);				//计数器T0 模式2 二进制计数
	outportb(T0_8253, 0x12);				//CLK0=62.5kHz,0.5s定时
	outportb(T0_8253, 0x7a);
}

/**
 * @brief 8259初始化，设置中断
 * 中断向量码 0x8
 * 非AEOI方式，即完成中断处理程序后，主动调用EOI结束中断
 */
void Init8259()
{
	outportb(IO8259_0,0x13);			// ICW1 单片，上升沿触发，写ICW4
	outportb(IO8259_1,0x8);				// ICW2 中断向量码 
	outportb(IO8259_1,0x9);				// ICW3 非自动EOI
	outportb(IO8259_1,0xfe);			// OCW1 中断屏蔽 仅允许IR0输入中断
}

/**
 * @brief 通过8255-PC7输出信号控制蜂鸣器
 * 	即高电平静音，低电平，响
 *  此处为保持静音
 */
void InitSound()						//控制蜂鸣器（输入低电平时，响），静音
{
	char i = inportb(TC_8255);
	i = i | 0x80;						//使8255-PC7保持高电平，即保持静音
	outportb(TC_8255, i );
}
			
void main()
{
	u8 keyResult;
	secA = 30;						//双方倒计时赋初值30s
	secB = 30;
	bNeedDisplay = 1;				//需要刷新显示7段数码管

	cInitKeyDisplay();				//键盘、数码管管理器初始化

	Init8253();
	Init8259();
	InitSound();

	aFlag = 0;
	bFlag = 0;
	aCnt = 0;
	bCnt = 0;
	soundOn = 0;

	LCD_INIT();
	screenDis();

	screenUp(aCnt, bCnt);

	setvect(0x8, Timer0Int);		//设置中断向量和中断处理程序

	enable();						//开中断

	while (1)
	{
		change();
		if (bNeedDisplay)
		{
			Display_LED();			//刷新7段数码管的倒计时显示
		}
	}
}