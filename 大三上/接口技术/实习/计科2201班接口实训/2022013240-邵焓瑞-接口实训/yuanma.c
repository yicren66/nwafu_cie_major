extern void outportb( unsigned int, char);	//向特定的 I/O 端口写入一个字节的数据 
extern char inportb( unsigned int );			//从指定的 I/O 端口读取一个字节的数据
extern void enable( void );				//开中断，让系统能够响应中断请求
extern void disable( void );			    //关中断
extern void setvect( int, void interrupt(*isr)( void ) );		  //设置中断向量
extern void interrupt( far * getvect( int __interruptno ))( );	  //读中断向量
extern void cInitKeyDisplay();    //对键盘、数码管管理器初始化
extern void cDisplay8(u8* pBuffer);  //将pBuffer指向的8字节缓冲区内容显示于F5区数码管上
extern u8 cGetKeyA();   //接收一个16进制键值，如果没有按键，返回0xff

#define u8 unsigned char
#define u16 unsigned int

#define IO8259_0 0x250
#define IO8259_1 0x251
#define Con_8253 0x263
#define T0_8253 0x260
#define IO8255_Con 0x273
#define IO8255_PC 0x272	
#define X 0xB8							//起始显示行基址
#define Y	 0x40							//起始显示列基址
#define FirstLine 0xC0		
#define WR_COM_AD_L 0x244				//写左半屏指令地址
#define WR_COM_AD_R 0x240				//写右半屏指令地址
#define WR_DATA_AD_L 0x246				//写左半屏数据地址	
#define WR_DATA_AD_R 0x242				//写右半屏数据地址
#define RD_BUSY_AD 0x241				//查忙地址,用于去检查设备忙碌与否的
#define RD_DATA_AD 0x243				//读数据地址
 
u8 StepControl;			//下一次送给步进电机的值
u8 buffer[8];			//显示缓冲区，8个字节
u8 StepDelay;			//转动一步后，延时常数
u8 StartStepDelay;		
u8 StartStepDelay1;		//StartStepDelay
u16 StepCount;			//转动步数
u8 bClockwise;			// =1 顺时针方向  =0 逆时针方向转动
u8 bNeedDisplay;		//已转动一步，需要显示新步数
u8 Flag;                //为0开始转 ;
u8 weight=50;
u16 i;
 
unsigned char Line2_1[] = {0x00,0x00,0x00,0x40,0x42,0x5C,0x48,0x40,0x40,0x7F,0x40,0x50,0x4E,0x44,0xC0,0x00,0x00,0x00,0x00,0x20,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x7F,0x00};/*"当",0*/
unsigned char Line2_2[] = {0x08,0x08,0xE8,0xA8,0xA9,0xAE,0xEA,0x08,0x08,0xC8,0x0C,0x0B,0xEA,0x08,0x08,0x00,0x00,0x00,0x7F,0x04,0x24,0x44,0x3F,0x00,0x00,0x1F,0x40,0x80,0x7F,0x00,0x00,0x00};/*"前",1*/
unsigned char Line2_3[] = {0x08,0x88,0x68,0xFF,0x28,0x48,0x00,0x48,0x2A,0x9C,0x7F,0x18,0x2C,0x4A,0x48,0x00,0x02,0x01,0x00,0xFF,0x00,0x42,0x42,0x4A,0x2E,0x33,0x12,0x2E,0x22,0x42,0xC2,0x00};/*"楼",2*/
unsigned char Line2_4[] = {0x00,0x00,0xFE,0x12,0x12,0x52,0x52,0x52,0x52,0x52,0x52,0x52,0x52,0x1E,0x00,0x00,0x80,0x60,0x1F,0x02,0x22,0x32,0x2E,0x22,0x22,0x22,0x22,0x2A,0x72,0x22,0x02,0x00};/*"层",3*/
unsigned char Line4_1[] = {0x00,0x00,0x00,0x00,0xFE,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0xFE,0x00,0x00,0x00,0x00,0x00,0x00,0x7F,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x7F,0x00,0x00};/*"目",0*/
unsigned char Line4_2[] = {0x00,0xF8,0x8C,0x8B,0x88,0xF8,0x40,0x30,0x8F,0x08,0x08,0x08,0x08,0xF8,0x00,0x00,0x00,0x7F,0x10,0x10,0x10,0x3F,0x00,0x00,0x00,0x03,0x26,0x40,0x20,0x1F,0x00,0x00};/*"前",1*/
unsigned char n_0[] = {0x00,0x00,0xE0,0x10,0x08,0x08,0x10,0xE0,0x00,0x00,0x0F,0x10,0x20,0x20,0x10,0x0F};/*"0",0*/
unsigned char n_1[] = {0x00,0x10,0x10,0xF8,0x00,0x00,0x00,0x00,0x00,0x20,0x20,0x3F,0x20,0x20,0x00,0x00};/*"1",1*/
unsigned char n_2[] = {0x00,0x70,0x08,0x08,0x08,0x88,0x70,0x00,0x00,0x30,0x28,0x24,0x22,0x21,0x30,0x00};/*"2",2*/
unsigned char n_3[] = {0x00,0x30,0x08,0x88,0x88,0x48,0x30,0x00,0x00,0x18,0x20,0x20,0x20,0x11,0x0E,0x00};/*"3",3*/
unsigned char n_4[] = {0x00,0x00,0xC0,0x20,0x10,0xF8,0x00,0x00,0x00,0x07,0x04,0x24,0x24,0x3F,0x24,0x00};/*"4",4*/
unsigned char n_5[] = {0x00,0xF8,0x08,0x88,0x88,0x08,0x08,0x00,0x00,0x19,0x21,0x20,0x20,0x11,0x0E,0x00};/*"5",5*/
unsigned char n_6[] = {0x00,0xE0,0x10,0x88,0x88,0x18,0x00,0x00,0x00,0x0F,0x11,0x20,0x20,0x11,0x0E,0x00};/*"6",6*/
unsigned char n_7[] = {0x00,0x38,0x08,0x08,0xC8,0x38,0x08,0x00,0x00,0x00,0x00,0x3F,0x00,0x00,0x00,0x00};/*"7",7*/
unsigned char n_8[] = {0x00,0x70,0x88,0x08,0x08,0x88,0x70,0x00,0x00,0x1C,0x22,0x21,0x21,0x22,0x1C,0x00};/*"8",8*/
unsigned char n_9[] = {0x00,0xE0,0x10,0x08,0x08,0x10,0xE0,0x00,0x00,0x00,0x31,0x22,0x22,0x11,0x0F,0x00};/*"9",9*/
 		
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
	unsigned char x,y;
	char j;
//清左半屏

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
 
void DisLine2()  //当前楼层
{
	WordDisL(0,32,Line2_1);
	WordDisL(0,48,Line2_2);
	WordDisR(0,0,Line2_3);
	WordDisR(0,16,Line2_4);			
}
 
void DisLine1()  //当前楼层数
{
	ByteDisL(2,56,n_1);
	ByteDisR(2,0,n_2);
}
 
void DisLine4()  //目的楼层
{
	WordDisL(4,32,Line4_1);
	WordDisL(4,48,Line4_2);
	WordDisR(4,0,Line2_3);
	WordDisR(4,16,Line2_4);			
}
 
void DisLine3()  //目的楼层数
{
	ByteDisL(6,56,n_1);
	ByteDisR(6,0,n_2);
}
 
//返回转动步数
void TakeStepCount()
{
	StepCount = buffer[1]*10 + buffer[0];
}
 
//转动方向
void Direction()
{
	if (bClockwise )
	{
		bClockwise = 0;
		buffer[7] = 1;
		StepControl = (StepControl >> 3) | (StepControl << 6);
	}
	else
	{
		bClockwise = 1;
		buffer[7] = 0;
		StepControl = (StepControl << 3) | (StepControl >> 6);
	}
}
 
void Exec()
{
	disable();
	TakeStepCount();
	if (buffer[1]*10+buffer[0] < buffer[3]*10+buffer[2])
	{
		//让电机和显示屏停下来的代码 
		bClockwise = 0; //逆时针上楼 
		buffer[7]=1;
	}
	else if(buffer[1]*10+buffer[0] > buffer[3]*10+buffer[2]) 
	{
		bClockwise = 1;
		buffer[7]=0;
	}
	else
	{
		return;	
	} 
	outportb(IO8259_1,0xfe);      //把电机停下来 	
	enable();						//开中断，启动步进电机
}
 
//转动步数-1
void Step_SUB_1()
{
	u8 count = 2;
	u8* pBuffer = buffer;
	while(count--)
	{
		if (*pBuffer != 0)
		{
			*pBuffer -= 1;
			break;
		}
		else
			*pBuffer = 9;
		pBuffer++;
	}
}
 
//转动步数+1
void Step_ADD_1()
{
	u8 count = 2;
	u8* pBuffer = buffer;
	while(count--)
	{
		if (*pBuffer != 9)
		{
			*pBuffer += 1;
			break;
		}
		else
			*pBuffer = 0;
		pBuffer++;
	}
}

void interrupt TIMER0(void)
{
    --StartStepDelay;
	if (StartStepDelay)
		goto exit;
	if (StepDelay != StartStepDelay1)
		StartStepDelay1--;
	StartStepDelay = StartStepDelay1;
	outportb(IO8255_PC, StepControl);
 
	if (bClockwise)
		StepControl = (StepControl << 1) | (StepControl >>7);
	else
		StepControl = (StepControl >> 1) | (StepControl <<7);
	
	if (StepCount > buffer[3]*10+buffer[2] && bClockwise==1)//bClockwise取值1=逆，0=顺
	{
		bNeedDisplay = 1;
		StepCount--;
		Step_SUB_1();			
	}	
	else if(StepCount < buffer[3]*10+buffer[2] &&bClockwise==0) //bClockwise取值1=逆，0=顺
	{
		bNeedDisplay = 1;
		StepCount++;
		Step_ADD_1();			
	}
	else
	{
		asm mov dx, IO8255_Con       // 将C8255地址加载到dx寄存器
        asm mov al, 0x80             // 设置控制字，配置端口方向
        asm out dx, al               // 输出控制字到C8255
        asm mov dx, IO8255_PC        // 指向C8255的第一个数据端口
        asm mov al, 0xFB             // 设置数据为0xFB，清除PC其余引脚保持不变
        asm out dx, al               // 输出数据到C8255的第一个端口
        i = 6600;                    // 蜂鸣器响的持续时间
        while (--i) { ; }
        outportb(IO8255_Con, 0x80);
        outportb(IO8255_PC, 0xff);
        cInitKeyDisplay();
        
		outportb(IO8259_1,0xff);
	}  
exit:outportb(IO8259_0,0x20);
}
 
void Init8255()
{
	outportb(IO8255_Con,0x80);		//8255 PC输出
	outportb(IO8255_PC, 0xff);		//0FFH->8255 PC
}
 
void Init8253()
{
	outportb(Con_8253,0x35);		//计数器T0设置在模式2状态,BCD码计数
	outportb(T0_8253,0x10);			//CLK0/210
	outportb(T0_8253,0x02);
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
	u8 KeyResult;			//存放键值
	bClockwise = 1;
	StepControl = 0x33;		//下一次送给步进电机的值
	bNeedDisplay = 0;
	Flag=1;
	Init8255();
	Init8253();
	Init8259();
	LCD_INIT();
	DisLine2();
	DisLine4();
	setvect(8, TIMER0);		//初始化中断向量, 8:第8号中断向量,TIMER0:中断处理程序
	buffer[0] = buffer[1] = buffer[2] = buffer[3] = buffer[4] = buffer[5] = buffer[6] = buffer[7] = 0;
	cInitKeyDisplay();
	
	while (1)
	{ 
		cDisplay8(buffer);		//刷新显示	
		switch(buffer[0])
		{
			case 0:ByteDisR(2,0,n_0);break;
			case 1:ByteDisR(2,0,n_1);break;
			case 2:ByteDisR(2,0,n_2);break;
			case 3:ByteDisR(2,0,n_3);break;			
			case 4:ByteDisR(2,0,n_4);break;
			case 5:ByteDisR(2,0,n_5);break;			
			case 6:ByteDisR(2,0,n_6);break;
			case 7:ByteDisR(2,0,n_7);break;
			case 8:ByteDisR(2,0,n_8);break;
			case 9:ByteDisR(2,0,n_9);break;
		}
		switch(buffer[1])
		{
			case 0:ByteDisL(2,56,n_0);break;
			case 1:ByteDisL(2,56,n_1);break;
			case 2:ByteDisL(2,56,n_2);break;
			case 3:ByteDisL(2,56,n_3);break;			
			case 4:ByteDisL(2,56,n_4);break;
			case 5:ByteDisL(2,56,n_5);break;			
			case 6:ByteDisL(2,56,n_6);break;
			case 7:ByteDisL(2,56,n_7);break;
			case 8:ByteDisL(2,56,n_8);break;
			case 9:ByteDisL(2,56,n_9);break;
		}
		switch(buffer[2])
		{
			case 0:ByteDisR(6,0,n_0);break;
			case 1:ByteDisR(6,0,n_1)break;
			case 2:ByteDisR(6,0,n_2);break;
			case 3:ByteDisR(6,0,n_3);break;			
			case 4:ByteDisR(6,0,n_4);break;
			case 5:ByteDisR(6,0,n_5);break;			
			case 6:ByteDisR(6,0,n_6);break;
			case 7:ByteDisR(6,0,n_7);break;
			case 8:ByteDisR(6,0,n_8);break;
			case 9:ByteDisR(6,0,n_9);break;
		}
		switch(buffer[3])
		{
			case 0:ByteDisL(6,56,n_0);break;
			case 1:ByteDisL(6,56,n_1);break;
			case 2:ByteDisL(6,56,n_2);break;
			case 3:ByteDisL(6,56,n_3);break;			
			case 4:ByteDisL(6,56,n_4);break;
			case 5:ByteDisL(6,56,n_5);break;			
			case 6:ByteDisL(6,56,n_6);break;
			case 7:ByteDisL(6,56,n_7);break;
			case 8:ByteDisL(6,56,n_8);break;
			case 9:ByteDisL(6,56,n_9);break;
		}
		while (1)
		{
			KeyResult = cGetKeyA();
			if (KeyResult != 0xff)
			{
				disable();			//关闭中断, 终止步进电机转动
				if (KeyResult >= 10)
				{
					if (KeyResult >14&&KeyResult <12)  continue;
					switch (KeyResult)
					{
						case 12:buffer[0] = buffer[1] = buffer[2] = buffer[3] = buffer[4] = 0;
						buffer[5] = buffer[6] = buffer[7] = 0;   	//重新输入
						break;
						case 13:Exec();break;
					}
					break;
				}
				else
				{
				    if(Flag==1)
					{
						buffer[5] = buffer[4];
					    buffer[4] = buffer[3];
					    buffer[3] = buffer[2];
					    buffer[2] = buffer[1];
					    buffer[1] = buffer[0];
					    buffer[0] = KeyResult;
					    if ((buffer[5] * 10 + buffer[4]) > weight)
    					{ //蜂鸣器响，写0，8255.pc2=0
							asm mov dx, IO8255_Con       
// 将C8255地址加载到dx寄存器
    						asm mov al, 0x80       // 设置控制字，配置端口方向
    						asm out dx, al         // 输出控制字到C8255
 
    						asm mov dx, IO8255_PC    // 指向C8255的第一个数据端口
   				 			asm mov al, 0xFB       
// 设置数据为0xFB，清除PC2（PB2），其余引脚保持不变
   							asm out dx, al         // 输出数据到C8255的第一个端口
   							asm mov dx, IO8255_Con    // 将C8255地址加载到dx寄存器
        					i = 6600;                    // 蜂鸣器响的持续时间
       						while (--i) { ; }
        					cInitKeyDisplay();
    					}
					    break;
					}
					else
					{   
						buffer[3] = buffer[2];
					    buffer[2] = KeyResult;
					    break;
					}
				}
			}
			else
			{
				if (bNeedDisplay)
				{
					bNeedDisplay = 0;
					break;
				}
			}
		}
	}
}