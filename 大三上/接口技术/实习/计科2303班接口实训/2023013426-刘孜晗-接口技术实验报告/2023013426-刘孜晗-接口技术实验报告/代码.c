
#define u8 unsigned char
#define u16 unsigned int

extern void outportb( unsigned int, char);	// 写I/O
extern char inportb( unsigned int );		// 读I/O
extern void enable( void );			//开中断
extern void disable( void );			//关中断
extern void setvect( int, void interrupt(*isr)( void ) );		//写中断向量
extern void interrupt( far *  getvect( int __interruptno ))( );	//读中断向量
extern void outportw( unsigned int, int);

//对键盘、数码管管理器初始化
extern void cInitKeyDisplay();
//将pBuffer指向的8字节缓冲区内容显示于G5区数码管上
extern void cDisplay8(u8* pBuffer);
//接收一个16 进制键值，如果没有按键，返回0xff
extern u8 cGetKeyA();
extern u8 cGetKeyB();
//extern InitialKeydisplay();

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
u8	tempmin;	//定时分钟
u8	temphour;	//定时小时
u8 tempsec;      //定时秒
u8	bNeedDisplay;	//需要刷新显示
u8	bFlash;			//设置时是否需要刷新
u8	bAlarm = 0; 	//设置定时标志位
u8	bBELL;			//定时响铃标志位

u8 Number0[] = {
	0x00,0xE0,0x10,0x08,0x08,0x10,0xE0,0x00,0x00,0x0F,0x10,0x20,0x20,0x10,0x0F,0x00}; //"0"

u8 Number1[] = {
	0x00,0x10,0x10,0xF8,0x00,0x00,0x00,0x00,0x00,0x20,0x20,0x3F,0x20,0x20,0x00,0x00}; //"1"

u8 Number2[] = {
	0x00,0x70,0x08,0x08,0x08,0x88,0x70,0x00,0x00,0x30,0x28,0x24,0x22,0x21,0x30,0x00}; //"2"

u8 Number3[] = {
	0x00,0x30,0x08,0x88,0x88,0x48,0x30,0x00,0x00,0x18,0x20,0x20,0x20,0x11,0x0E,0x00}; //"3"

u8 Number4[] = {
	0x00,0x00,0xC0,0x20,0x10,0xF8,0x00,0x00,0x00,0x07,0x04,0x24,0x24,0x3F,0x24,0x00}; //"4"

u8 Number5[] = {
	0x00,0xF8,0x08,0x88,0x88,0x08,0x08,0x00,0x00,0x19,0x21,0x20,0x20,0x11,0x0E,0x00}; //"5"

u8 Number6[] = {
	0x00,0xE0,0x10,0x88,0x88,0x18,0x00,0x00,0x00,0x0F,0x11,0x20,0x20,0x11,0x0E,0x00}; //"6"

u8 Number7[] = {
	0x00,0x38,0x08,0x08,0xC8,0x38,0x08,0x00,0x00,0x00,0x00,0x3F,0x00,0x00,0x00,0x00}; //"7"

u8 Number8[] = {
	0x00,0x70,0x88,0x08,0x08,0x88,0x70,0x00,0x00,0x1C,0x22,0x21,0x21,0x22,0x1C,0x00}; //"8"

u8 Number9[] = {
	0x00,0xE0,0x10,0x08,0x08,0x10,0xE0,0x00,0x00,0x00,0x31,0x22,0x22,0x11,0x0F,0x00}; //"9"

u8 NumberM[] = {
	0x00,0x00,0x00,0xC0,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x30,0x30,0x00,0x00,0x00}; //":"
u8 shu[] = {
	0x90,0x52,0x34,0x10,0xFF,0x10,0x34,0x52,0x80,0x70,0x8F,0x08,0x08,0xF8,0x08,0x00,
0x82,0x9A,0x56,0x63,0x22,0x52,0x8E,0x00,0x80,0x40,0x33,0x0C,0x33,0x40,0x80,0x00,}; //"数"

u8 zi[] = {
0x10,0x0C,0x04,0x24,0x24,0x24,0x25,0x26,0xA4,0x64,0x24,0x04,0x04,0x14,0x0C,0x00,
0x02,0x02,0x02,0x02,0x02,0x42,0x82,0x7F,0x02,0x02,0x02,0x02,0x02,0x02,0x02,0x00,}; //"字"

u8 dian[] = {
0x00,0x00,0xF8,0x88,0x88,0x88,0x88,0xFF,0x88,0x88,0x88,0x88,0xF8,0x00,0x00,0x00,
0x00,0x00,0x1F,0x08,0x08,0x08,0x08,0x7F,0x88,0x88,0x88,0x88,0x9F,0x80,0xF0,0x00,}; //"电"

u8 zii[] = {
0x80,0x82,0x82,0x82,0x82,0x82,0x82,0xE2,0xA2,0x92,0x8A,0x86,0x82,0x80,0x80,0x00,
0x00,0x00,0x00,0x00,0x00,0x40,0x80,0x7F,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,}; //"子"

u8 zhong[] = {
0x20,0x10,0x2C,0xE7,0x24,0x24,0x00,0xF0,0x10,0x10,0xFF,0x10,0x10,0xF0,0x00,0x00,
0x01,0x01,0x01,0x7F,0x21,0x11,0x00,0x07,0x02,0x02,0xFF,0x02,0x02,0x07,0x00,0x00,}; //"钟"


u8 ALARM1[] = {
0x10,0x0C,0x44,0x44,0x44,0x44,0x45,0xC6,0x44,0x44,0x44,0x44,0x44,0x14,0x0C,0x00,
0x80,0x40,0x20,0x1E,0x20,0x40,0x40,0x7F,0x44,0x44,0x44,0x44,0x44,0x40,0x40,0x00,
};//"定"

u8 ALARM2[] = {
	0x00,0xFC,0x84,0x84,0x84,0xFC,0x00,0x10,0x10,0x10,0x10,0x10,0xFF,0x10,0x10,0x00,
0x00,0x3F,0x10,0x10,0x10,0x3F,0x00,0x00,0x01,0x06,0x40,0x80,0x7F,0x00,0x00,0x00,
};//"时"

u8 ALARM3[] = {
0x00,0xF8,0x01,0x06,0x00,0xF0,0x12,0x12,0x12,0xF2,0x02,0x02,0x02,0xFE,0x00,0x00,
0x00,0xFF,0x00,0x00,0x00,0x1F,0x11,0x11,0x11,0x1F,0x00,0x40,0x80,0x7F,0x00,0x00,
};//"间"

	
void Init8253()
{
	outportb(Con_8253,0x34);				//计数器T0设置在模式2状态,HEX计数
	outportb(T0_8253,0x12);					//CLK0=62.5kHz,0.5s定时
	outportb(T0_8253,0x7a);
}
void Init8255()
{
	outportb(A8255_CTL,0x81);
	outportb(A8255_PA , 0x00);
	outportb(A8255_PB , 0x00);
	outportb(A8255_PC , 0x80);

}
void Init8259()
{
	outportb(IO8259_0,0x13);
	outportb(IO8259_1,0x8);
	outportb(IO8259_1,0x9);
	outportb(IO8259_1,0xfe);
}

//写左半屏控制指令
void L1(unsigned char _data)
{
	outportb(WR_COM_AD_L, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}
}

//写右半屏控制指令
void R1(unsigned char _data)
{
	outportb(WR_COM_AD_R, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}
}

//写左半屏数据
void L2(unsigned char _data)
{
	outportb(WR_DATA_AD_L, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}
}

//写右半屏数据
void R2(unsigned char _data)
{
	outportb(WR_DATA_AD_R, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{;}
}

//显示左半屏数据，count-显示数据个数
void DL(unsigned char *pt, char count)
{
	while (count--)
	{
		L2(*pt++);			//写左半屏数据
	}
}

//显示右半屏数据，count-显示数据个数
void DR(unsigned char * pt, char count)
{
	while (count--)
	{
		R2(*pt++);			//写右半屏数据
	}
}

//设置左半屏起始显示行列地址,x-X起始行序数(0-7)，y-Y起始列序数(0-63)
void SETXYL(unsigned char x, unsigned char y)
{
	L1(x+X);				//行地址=行序数+行基址
	L1(y+Y);				//列地址=列序数+列基址
}

//设置右半屏起始显示行列地址,x:X起始行序数(0-7)，y:Y起始列序数(0-63)
void SETXYR(unsigned char x, unsigned char y)
{
	R1(x+X);				//行地址=行序数+行基址
	R1(y+Y);				//列地址=列序数+列基址
}

//右半屏显示一个字节/字：x-起始显示行序数X(0-7)；y-起始显示列序数Y(0-63)；pt-显示字数据首地址
void BDR(unsigned char x, unsigned char y,unsigned char * pt)
{
	SETXYR(x,y);			//设置起始显示行列地址
	DR(pt, 8);			//显示上半行数据
	SETXYR(x+1,y);			//设置起始显示行列地址
	DR(pt+8, 8);		//显示下半行数据
}

void WDR(unsigned char x, unsigned char y,unsigned char * pt)
{
	SETXYR(x,y);			//设置起始显示行列地址
	DR(pt, 16);		//显示上半行数据
	SETXYR(x+1,y);			//设置起始显示行列地址
	DR(pt+16, 16);	//显示下半行数据
}

//左半屏显示一个字节/字：x-起始显示行序数X(0-7)；y-起始显示列序数Y(0-63)；pt-显示字数据首地址
void BDL(unsigned char x, unsigned char y,unsigned char * pt)
{
	SETXYL(x,y);			//设置起始显示行列地址
	DL(pt, 8);		//显示上半行数据
	SETXYL(x+1,y);			//设置起始显示行列地址
	DL(pt+8, 8);		//显示下半行数据
}

void WDL(unsigned char x, unsigned char y,unsigned char * pt)
{
	SETXYL(x,y);			//设置起始显示行列地址
	DL(pt, 16);		//显示上半行数据
	SETXYL(x+1,y);			//设置起始显示行列地址
	DL(pt+16, 16);	//显示下半行数据
}

//清屏
void Clear()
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
			L2(0);
	}
	//清右半屏
	x = 0;						//起始行，第0行
	y = 0;						//起始列，第0列
	for (x = 0; x < 8; x++)		//共8行
	{
		SETXYR(x,y);			//设置起始显示行列地址
		j = 64;
		while (j--)
			R2(0);
	}
}

//液晶初始化	
void INIT()
{
	L1(0x3e);			//初始化左半屏，关显示
	L1(FirstLine);		//设置起始显示行，第0行
	R1(0x3e);			//初始化右半屏，关显示
	R1(FirstLine);		//设置起始显示行，第0行
	Clear();				//清屏
	L1(0x3f);			//开显示
	R1(0x3f);			//开显示
}

void INL(u8 num, u8 x, u8 y)
{
	if(num == 0)
		BDL(x, y, Number0);
	if(num == 1)
		BDL(x, y, Number1);
	if(num == 2)
		BDL(x, y, Number2);
	if(num == 3)
		BDL(x, y, Number3);
	if(num == 4)
		BDL(x, y, Number4);
	if(num == 5)
		BDL(x, y, Number5);
	if(num == 6)
		BDL(x, y, Number6);
	if(num == 7)
		BDL(x, y, Number7);
	if(num == 8)
		BDL(x, y, Number8);
	if(num == 9)
		BDL(x, y, Number9);
}

void INR(u8 num, u8 x, u8 y)
{
	if(num == 0)
		BDR(x, y, Number0);
	if(num == 1)
		BDR(x, y, Number1);
	if(num == 2)
		BDR(x, y, Number2);
	if(num == 3)
		BDR(x, y, Number3);
	if(num == 4)
		BDR(x, y, Number4);
	if(num == 5)
		BDR(x, y, Number5);
	if(num == 6)
		BDR(x, y, Number6);
	if(num == 7)
		BDR(x, y, Number7);
	if(num == 8)
		BDR(x, y, Number8);
	if(num == 9)
		BDR(x, y, Number9);
}
	
void Display_Time()
{

WDL(0, 16, shu);
WDL(0, 32, zi);
WDL(0, 48, dian);
WDR(0, 0, zii);
WDR(0, 16, zhong);

    
	// 屏幕显示时间
    WDL(2, 0, ALARM2);
	WDL(2, 16, ALARM3);
	BDL(2, 32, NumberM);
	INL(hour/10, 2, 48);
	INL(hour%10, 2, 56);
	BDR(2, 0, NumberM);
	INR(min/10,2, 8);
	INR(min%10,2, 16);
	BDR(2, 24, NumberM);
	INR(sec/10,2, 32);
	INR(sec%10,2, 40);

}

// 0.5s产生一次中断
void interrupt TOUT(void)
{
    bFlash = 1;
    halfsec++;
    if (halfsec == 2)
    {
        bNeedDisplay = 1;
        halfsec = 0;
        outportb(A8255_PC, 0xFF); // 关闭蜂鸣器
        sec++;
        if (sec >= 60)
        {
            sec = 0;
            min++;
            if (min >= 60)
            {
                min = 0;
                hour++;
                if (hour >= 24)
                {
                    hour = 0;
                }
                // 检查是否需要开启或关闭蜂鸣器
                if (hour == 0)
                {
                    if (bBELL < 1) {
                        bBELL++;
                        outportb(A8255_PC, 0x00);  // 开启蜂鸣器
                    } else {
                        bBELL = 0;
                        outportb(A8255_PC, 0xFF);  // 关闭蜂鸣器
                    }
                }
            }
        }
        // 定时功能
        if (bAlarm != 0 && hour == temphour && min == tempmin && sec == tempsec && bBELL < 5)
        {
            bBELL++;
            outportb(A8255_PC, 0x00); // 开启蜂鸣器
        }
        else if (bAlarm != 0 && hour == temphour && min == tempmin && sec == tempsec && bBELL >= 5)
        {
            bBELL = 0;
            bAlarm = 0; // 关闭
        }
    }
    outportb(IO8259_0, 0x20); // 发送EOI信号
}	

void Display_Time2()
{
WDL(0, 16, shu);
WDL(0, 32, zi);
WDL(0, 48, dian);
WDR(0, 0, zii);
WDR(0, 16, zhong);



	// 屏幕显示时间
    WDL(2, 0, ALARM2);
	WDL(2, 16, ALARM3);
	BDL(2, 32, NumberM);
	INL(hour/10, 2, 48);
	INL(hour%10, 2, 56);
	BDR(2, 0, NumberM);
	INR(min/10,2, 8);
	INR(min%10,2, 16);
	BDR(2, 24, NumberM);
	INR(sec/10,2, 32);
	INR(sec%10,2, 40);
	// 屏幕显示定时
	WDL(4, 0, ALARM1);
	WDL(4, 16, ALARM2);
	BDL(4, 32, NumberM);
	INL(temphour/10,4, 48);
	INL(temphour%10,4, 56);
	BDR(4, 0, NumberM);
	INR(tempmin/10, 4,8);
	INR(tempmin%10,4,16);
	BDR(4, 24, NumberM);
	INR(tempsec/10,4, 32);
	INR(tempsec%10,4, 40);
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
    u8 number = 0; // 设置哪一位时间
    u8 buffer[8];
    u8 buffer1[8];
    u8 bContinue = 1;
    TimeToBuffer(buffer1);

    while (bContinue)
    {
        if (bFlash)
        {
            for (i = 0; i < 8; i++)
                buffer[i] = buffer1[i];
            if (halfsec == 0)
                buffer[~number & 0x7] = 0x10; // 当前设置位置产生闪烁效果
            cDisplay8(buffer);
        }
        i = cGetKeyA();
        if (i == 0xE) // 放弃
            bContinue = 0;
        else if (i < 10) // 数字按键
        {
            bFlash = 1;
            switch (number)
            {
                case 0: // 小时十位数
                    buffer1[7] = i;
                    number = 1;
                    break;
                case 1: // 小时个位数
                    buffer1[6] = i;
                    number = 3;
                    break;
                case 3: // 分钟十位数
                    buffer1[4] = i;
                    number = 4;
                    break;
                case 4: // 分钟个位数
                    buffer1[3] = i;
                    number = 6;
                    break;
                case 6: // 秒十位数
                    buffer1[1] = i;
                    number = 7;
                    break;
                case 7: // 秒个位数
                    buffer1[0] = i;
                    number = 0;
                    break;
            }
        }
        else if (i == 0xA) // 向前设置
        {
            bFlash = 1;
            number = (number == 0) ? 7 : number - 1;
        }
        else if (i == 0xF) // 向后设置
        {
            bFlash = 1;
            number = (number == 7) ? 0 : number + 1;
        }
        else if (i == 0xB) // 设置完毕
        {
            bContinue = 0;
            sec = buffer1[1] * 10 + buffer1[0];
            min = buffer1[4] * 10 + buffer1[3];
            hour = buffer1[7] * 10 + buffer1[6];
        }
        Display_Time(); // 显示时间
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
	*pBuffer++ = tempsec % 10;
	*pBuffer++ = tempsec / 10;	//秒
	*pBuffer++ = 0x10;		//这位不显示
	*pBuffer++ = tempmin % 10;
	*pBuffer++ = tempmin / 10;	//分
	*pBuffer++ = 0x10;
	*pBuffer++ = temphour % 10;
	*pBuffer++ = temphour / 10; //小时
}


// 设置定时
void SetTiming()
{
    u8 i;
    u8 number = 0; // 设置哪一位时间
    u8 buffer[8];
    u8 buffer2[8];
    u8 bContinue = 1;
    TimeToAlarmBuffer(buffer2);

    while (bContinue)
    {
        if (bFlash)
        {
            for (i = 0; i < 8; i++)
                buffer[i] = buffer2[i];
            if (halfsec == 0)
                buffer[~number & 0x7] = 0x10; // 当前设置位置产生闪烁效果
            cDisplay8(buffer);
        }
        i = cGetKeyA();
        if (i == 0xE) // 放弃
            bContinue = 0;
        else if (i < 10) // 数字按键
        {
            bFlash = 1;
            switch (number)
            {
                case 0: // 小时十位数
                    buffer2[7] = i;
                    number = 1;
                    break;
                case 1: // 小时个位数
                    buffer2[6] = i;
                    number = 3;
                    break;
                case 3: // 分钟十位数
                    buffer2[4] = i;
                    number = 4;
                    break;
                case 4: // 分钟个位数
                    buffer2[3] = i;
                    number = 6;
                    break;
                case 6: // 秒十位数
                    buffer2[1] = i;
                    number = 7;
                    break;
                case 7: // 秒个位数
                    buffer2[0] = i;
                    number = 0;
                    break;
            }
        }
        else if (i == 0xA) // 向前设置
        {
            bFlash = 1;
            number = (number == 0) ? 7 : number - 1;
        }
        else if (i == 0xF) // 向后设置
        {
            bFlash = 1;
            number = (number == 7) ? 0 : number + 1;
        }
        else if (i == 0xB) // 设置完毕
        {
            bContinue = 0;
            bAlarm = 1;
            tempsec = buffer2[1] * 10 + buffer2[0];
            tempmin = buffer2[4] * 10 + buffer2[3];
            temphour = buffer2[7] * 10 + buffer2[6];
        }
        Display_Time2(); // 显示时间
    }
}

			
void main()
{
    u8 keyResult = 0;
    u8 bShowTime = 1; // 用于控制是否显示时间
    sec = 0;                    
    min = 30;
    hour = 10;    
    bNeedDisplay = 1; // 显示初始值

    cInitKeyDisplay(); // 初始化键盘和数码管
    Init8253();        // 初始化8253定时器
    Init8259();        // 初始化8259中断控制器

    setvect(0x8, TOUT); // 设置中断向量
    INIT();              // 初始化液晶显示

    enable(); // 开中断

    while (1)
    {
        keyResult = cGetKeyA(); // 按键扫描
        switch (keyResult)
        {
            case 0xC:
                SetTime(); // C设置时间
                break;
            case 0xD:
                SetTiming(); // D键设置定时
                break;
            case 0xE:
                // E键回到初始值
                sec = 0;                    
                min = 30;
                hour = 10;    
                Display_LED(); // 更新显示
                bNeedDisplay = 1; // 标记需要更新显示
                break;
          
            default:
                // 其他按键或无按键操作，不执行任何操作
                break;
        }

        if (bNeedDisplay)
        {
            bNeedDisplay = 0; // 重置标志
            if (bShowTime) {
                Display_LED(); // 显示LED
            }
            Display_Time(); // 在显示屏上显示时间
        }
    }
}













