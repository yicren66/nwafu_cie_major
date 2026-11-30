
#define u8	unsigned char
#define u16	unsigned int

#define PC_8255 	0x272
#define Con_8255 	0x273
#define COM_ADDR	0x263
#define T0_ADDR		0x260
#define T1_ADDR		0x261

extern void outportb( unsigned int, char);
extern char inportb( unsigned int );
//将pBuffer指向的8字节缓冲区内容显示于F5区数码管上
extern void cDisplay8A(u8* pBuffer);

u8 buffer[8] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10};		//显示缓冲区 
u16 thredhold=0x118;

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
	u8 temp2;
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
	asm MOV temp2,AL;
	return temp2;
	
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
u16 RD_Temperature()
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


void delay()
{
	u16 ms=1000;
	u16 i;
	while(ms--)
	{
		i = 100;
		do
		{;}while(--i);
	}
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

void main()
{
	u16 temp;
	init8255();
	outportb( COM_ADDR, 0x32);	//方式1，0口，2进制
	outportb( T0_ADDR, 0x84);
	outportb( T0_ADDR, 0x1E);
	
			
	while (1)
	{
		if (START_Temperature())			//向DS18B20发送读温度指令
		{
			DelayTime();
			temp = RD_Temperature();		//读出温度值,并转换为BCD码
			dis_bcd(temp);					//提取温度数据，转换为非压缩型BCD码,并显示
		}
		
		if(temp>thredhold)
		{
			outportb(Con_8255,0x0B);
			outportb(Con_8255,0x0D);
			delay();
		}
		
	}
}



