#define u8	unsigned char
#define u16	unsigned int
#define PC_8255 	0x272
#define Con_8255 	0x273
extern void outportb( unsigned int, char);
extern char inportb( unsigned int );
//将pBuffer指向的8字节缓冲区内容显示于F5区数码管上
extern void cDisplay8A(u8* pBuffer);
u8 buffer[8] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10};		//显示缓冲区 

//写 0	
void W_L()
{
	outportb(Con_8255, 0x80);
}

//写 1	
void W_H()
{
	outportb(Con_8255, 0x1);
}

//DS18B20复位初始化子程序
int init_18b20()
{
	u16 i;
	W_L();						//主机发出501us复位低脉冲
	i = 68;//58;
	while (--i) {;}
	outportb(Con_8255, 0x89);	//PC输入状态

	i = 15;
	while (i--)
	{
		if ((inportb(PC_8255) & 0x1) == 0)
		{
			i = 68;//58;
			while (--i) {;}		//表示DS18B20存在
			return 1;
		}
	}
	return 0;					//表示DS18B20不存在
}

//写操作
void write_18b20(u8 data)
{
	u16 j;
	u8 i = 0x1;
	u8 count = 8;				//一共8位数据
	while (count--)
	{
//		W_L();					//0->PC0
		asm mov	dx,Con_8255
		asm mov al,0x80
		asm out dx,al
		asm nop
		asm nop
		if (data & i)
		{
//			W_H();
			asm mov	dx,Con_8255
			asm mov al,0x01
			asm out dx,al
		}
		else
		{
//			W_L();
			asm mov	dx,Con_8255
			asm mov al,0x80
			asm out dx,al
		}
		i <<= 1;
		W_H();
	}
}

//读操作
u8 read_18b20()
{
	u8 count = 8;					//数据一共有8位
	while (count--)
	{
Read:	asm	MOV	DX,Con_8255
		asm	MOV	AL,80H
		asm	OUT	DX,AL				//;0->PC0
		asm	MOV	AL,89H
		asm	OUT	DX,AL				//;输入状态
		asm	NOP
		asm	NOP
		asm	NOP
		asm	NOP
		asm	NOP
		asm	MOV	DX,PC_8255
		asm	IN	AL,DX
		asm	ROR	AL,1
		asm	RCR	BL,1
		asm	MOV	DX,Con_8255
		asm	MOV	AL,80H
		asm	OUT	DX,AL
		asm	MOV	AL,01H
		asm	OUT	DX,AL				//;1->PC0
	}
	asm	MOV	AL,BL
}

// 判断DS18B20是否存在，启动DS18B20
int START_Temperature()
{
	if (init_18b20())				//先复位DS18B20
	{
		write_18b20(0xcc);			//跳过ROM匹配
		write_18b20(0x44);			//发出温度转换命令
		return 1;					//成功
	}
	return 0;						//失败
}

// 读出转换后的温度值，存在AX
u16 read_temperature()
{
	u16 temp;
	init_18b20();					//准备读温度前先复位
	write_18b20(0xcc);				//跳过ROM匹配
	write_18b20(0xbe);				//发出读温度命令
	temp = read_18b20();			//读出温度
	temp += (read_18b20() << 8);
	return temp;
}

void Init8255()
{
	outportb(Con_8255, 0x80);
	outportb(PC_8255, 0xff);
}

//延时程序
void DelayTime()
{
	u16 i = 50;
	do
	{
		cDisplay8A(buffer);		//显示温度
	}while(--i);
}

//温度转换/显示
void dis_bcd(int temp)
{
	u8 i, j;
	u8 temp1[16] = {0x0, 0x1, 0x1, 0x2, 0x2, 0x3, 0x4, 0x4, 0x5, 0x5, 0x6, 0x7, 0x7, 0x8, 0x9, 0x9}; 

	for (i = 0; i < 8; i++)
		buffer[i] = 0x10;					//10H表示不需要显示
	temp <<= 4;
	if (temp < 0)
	{
		buffer[3] = 0x11;					//负号
		temp = -temp;
	}
	i = (temp >> 8);						//温度整数部分
	j = i / 10;								//十位
	i = i % 10;								//个位
	if (j != 0)
		buffer[2] = j;
	else
	{
		buffer[2] = buffer[3];
		buffer[3] = 0x10;
	}
	buffer[1] = (i | 0x80);
	buffer[0] = temp1[(temp & 0xff) >> 4];	//小数位
}


extern void outportb( unsigned int, char);						//写I/O
extern char inportb( unsigned int );							//读I/O
extern void enable( void );										//开中断
extern void disable( void );									//关中断
extern void setvect( int, void interrupt(*isr)( void ) );		//写中断向量
extern void interrupt( far *  getvect( int __interruptno ))( );	//读中断向量


//对键盘、数码管管理器初始化
extern void cInitKeyDisplay();
//接收一个16 进制键值，如果没有按键，返回0xff
extern u8 cGetKeyA();

#define	IO8259_0	0x250
#define IO8259_1	0x251
#define Con_8253	0x263
#define T0_8253		0x260
#define IO8255_Con	0x273
#define IO8255_PC	0x272	

u8 StepControl;			//下一次送给步进电机的值
u8 buffer[8];			//显示缓冲区，8个字节
u8 SpeedNo;				//选择哪一级速度
u8 StepDelay;			//转动一步后，延时常数
u8 StartStepDelay;		//如果选择的速度快于启动速度，延时由长到短，最终使用对应的延时常数
u8 StartStepDelay1;		//StartStepDelay
u16 StepCount;			//转动步数

u8 bClockwise;			// =1 顺时针方向  =0 逆时针方向转动
u8 bNeedDisplay;		//已转动一步，需要显示新步数

//返回转动步数StepCount
void TakeStepCount()
{
	StepCount = ((buffer[3] * 10 + buffer[2])*10 + buffer[1])*10 + buffer[0];
}
//转动方向
void Direction()
{
	if (bClockwise )
	{
		bClockwise = 0;
		buffer[7] = 1;
		StepControl = (StepControl >> 2) | (StepControl << 6);
	}
	else
	{
		bClockwise = 1;
		buffer[7] = 0;
		StepControl = (StepControl << 2) | (StepControl >> 6);
	}
}
//速度加快
void Speed_up()
{
	if (SpeedNo != 11)
	{
		SpeedNo++;
		buffer[5] = SpeedNo;
	}
}
//速度减慢
void Speed_Down()
{
	if (SpeedNo)
	{
		SpeedNo--;
		buffer[5] = SpeedNo;
	}
}
void InitMotor()
{
	StepCount=1000;
	/*
	TakeStepCount();
	
	u8 StepDelayTab[] = {250,125,83,62,50,42,36,32,28,25,22,21};
	StepDelay = StepDelayTab[SpeedNo];
	if (StepDelay < 50)
		StartStepDelay = 50;
	else
		StartStepDelay = StepDelay;
	*/
		
	StartStepDelay = 50;
	enable();						//开中断，启动步进电机
}

//转动步数-1
void Step_SUB_1()
{
	u8 count = 4;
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
	};
}


int doStepMotorWorking =0;
void interrupt TIMER0(void)
{
	if(!doStepMotorWorking)
		return;
//	--StartStepDelay;

	if (--StartStepDelay)
		goto exit;
	if (StepDelay != StartStepDelay1)
		StartStepDelay1--;
	StartStepDelay = StartStepDelay1;

	outportb(IO8255_PC, StepControl);//将更新后的控制信号输出到8255的PC口，以驱动步进电机进行一步动作
//	P1 = ~StepControl;
	if (bClockwise)
		StepControl = (StepControl << 1) | (StepControl >>7);
	else
		StepControl = (StepControl >> 1) | (StepControl <<7);
	
	if (StepCount)
	{
		bNeedDisplay = 1;
		StepCount--;
		//Step_SUB_1();
		if (StepCount == 0)
			disable();
	}
exit:
//向8259中断控制器发送结束中断信号（EOI），以清除中断请求，结束当前的中断处理
	outportb(IO8259_0,0x20);
	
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

void stepmotor_main()
{
	u8 KeyResult;			//存放键值

	bClockwise = 1;
	StepControl = 0x33;		//下一次送给步进电机的值
	bNeedDisplay = 0;
	SpeedNo = 5;
	Init8255();
	Init8253();
	Init8259();
	setvect(8, TIMER0);		//初始化中断向量, 8:第8号中断向量,TIMER0:中断处理程序
	
	 buffer[0] = 0;
	 buffer[1] = 0;
	 buffer[2] = 0;
	 buffer[3] = 0;
	 buffer[4] = 0x10;		//0x10不需要显示
	 buffer[5] = SpeedNo;
	 buffer[6] = 0x10;
	 buffer[7] = 0;
	cInitKeyDisplay();
	while (1)
	{
		cDisplay8(buffer);		//刷新显示	
		while (1)
		{
			KeyResult = cGetKeyA();
			
			if (KeyResult != 0xff)
			{
				disable();			//关闭中断, 终止步进电机转动
				if (KeyResult >= 10)
				{
					if (KeyResult >= 14)
						continue;
					switch (KeyResult)
					{
					case 10:		//转动方向
						Direction();
						break;
					case 11:		//提高转速
						Speed_up();
						break;
					case 12:		//降低转速
						Speed_Down();
						break;
					case 13:		//步进电机根据方向、转速、步数开始转动
						InitMotor();
						break;
					}
					break;
				}
				else
				{
					buffer[3] = buffer[2];
					buffer[2] = buffer[1];
					buffer[1] = buffer[0];
					buffer[0] = KeyResult;
					break;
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

void main()
{
	u8 erflag = 0;//蜂鸣器默认关
	bClockwise = 1;
	StepControl = 0x33;		//下一次送给步进电机的值
	bNeedDisplay = 0;
	SpeedNo = 5;
	Init8255();
	Init8253();
	Init8259();
	setvect(8, TIMER0);
	u16 temp;
	init8255();
	InitMotor();
	while (1)
	{
		if (START_Temperature())			//向DS18B20发送读温度指令
		{
			DelayTime();
			temp = read_temperature();		//读出温度值,并转换为BCD码
			dis_bcd(temp);					//提取温度数据，转换为非压缩型BCD码,并显示
		}
		if(temp>20){
			doStepMotorWorking=1;
			outportb(pc_8255, 0x00);//关闭蜂鸣器
			erflag = 1;
		}else{
			doStepMotorWorking = 0;
			//compressor off
			// step motor stop
		}
	}
}