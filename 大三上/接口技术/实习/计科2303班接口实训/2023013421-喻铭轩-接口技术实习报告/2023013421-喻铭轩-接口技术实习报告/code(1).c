//<========================== 项目首选项配置 ===========================>//

// 实验箱片选地址(A3区)
// CS1(8位) -> 0x270 -> 8255，LED
// CS2(8位) -> 0x260 -> 液晶显示屏
// CS3(8位) -> 0x250 -> 0809
// CS4(8位) -> 0x240 -> 空闲
// CS5(16位) -> 0x230 -> 数码管

// typedef unsigned char u8;
// typedef unsigned int u16;
#define u8 unsigned char
#define u16 unsigned int

extern void		outportb			(unsigned int, char);
extern char		inportb				(unsigned int);
extern void		cInitKeyDisplay		();
extern void		cDisplay8A			(u8* pBuffer);

// 通用时延函数
void DelayTime(u16 ms) {
	u16 i;
	while (ms--) {
		i = 100;
		do {;} while (--i);
	}
}

//<========================== 要求一，AD模拟光线配置 ===========================>//
// 连线
// C2:CS     --    A3:CS3
//    ADDA   --       A0
//    ADDB   --       A1
//    ADDC   --       A2
// C2:CLK    --    B2:500k (Hz)
// C2:IN0    --    F6:0-5V 可调电压信号，模拟光敏电阻检测光线强度

//<========================== 要求二三，LED灯泡与开关 ===========================>//
// 连线
// D3:CS     --    A3:CS1
//    A0     --       A0
//    A1     --       A1
// D3:JP23   --    F4:JP18	8255A口8位输出至LED灯
//    JP24   --       JP27  8255C口8位输入，检测开关状态
// 8255应设置为方式0，A输出(B任意，这里为输入)C输入, 0x89

//<========================== 要求四，图形化显示配置 ===========================>//
// 连线
// A1:CS     --    A3:CS2
//    RW     --       A0
//    RS     --       A1
//    CS1/2   --      A2

// 12864J显示屏地址，128X64，可显示8X4个16X16点阵汉字
#define WR_COM_AD_R		0x260			// 写右半屏指令地址
#define RD_BUSY_AD 		0x261			// 查忙地址
#define WR_DATA_AD_R	0x262			// 写右半屏数据地址
#define RD_DATA_AD 		0x263			// 读数据地址
#define WR_COM_AD_L		0x264			// 写左半屏指令地址
#define WR_DATA_AD_L 	0x266			// 写左半屏数据地址	
#define LCD_X 			0xB8			// 起始显示行基址
#define LCD_Y			0x40			// 起始显示列基址
#define BEGIN_LINE		0xC0			// 起始显示行

unsigned char charset[][32] = {
	{	/*-- ID:0,字符:"路",ASCII编码:C2B7,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0xfe, 0x42, 0xc2, 0x42, 0x7f, 0x12, 0x08, 0x8c, 0x57, 0x24, 0x54, 0x8c, 0x84, 0x80, 0x00,
		0x40, 0x7e, 0x40, 0x3f, 0x22, 0x22, 0x01, 0xff, 0x42, 0x42, 0x42, 0x42, 0x42, 0xff, 0x02, 0x00,
	},
	{	/*-- ID:1,字符:"灯",ASCII编码:B5C6,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x80, 0x70, 0x00, 0xff, 0x20, 0x14, 0x04, 0x04, 0x04, 0x04, 0xfc, 0x04, 0x04, 0x06, 0x04, 0x00,
		0x40, 0x20, 0x18, 0x07, 0x08, 0x30, 0x00, 0x00, 0x40, 0x80, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00,
	},
	{	/*-- ID:2,字符:"关",ASCII编码:B9D8,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x10, 0x10, 0x11, 0x12, 0x1c, 0x10, 0xf0, 0x10, 0x18, 0x14, 0x13, 0x1a, 0x90, 0x00, 0x00,
		0x81, 0x81, 0x41, 0x41, 0x21, 0x11, 0x0d, 0x03, 0x0d, 0x11, 0x21, 0x21, 0x41, 0xc1, 0x41, 0x00,
	},
	{	/*-- ID:3,字符:"闭",ASCII编码:B1D5,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0xf8, 0x01, 0x22, 0x26, 0x20, 0x22, 0xa2, 0xfa, 0x22, 0x32, 0x22, 0x02, 0xff, 0x02, 0x00,
		0x00, 0xff, 0x00, 0x08, 0x04, 0x02, 0x21, 0x40, 0x3f, 0x00, 0x00, 0x40, 0x80, 0x7f, 0x00, 0x00,
	},
	{	/*-- ID:4,字符:"开",ASCII编码:BFAA,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x80, 0x82, 0x82, 0x82, 0xfe, 0x82, 0x82, 0x82, 0x82, 0x82, 0xfe, 0x82, 0x83, 0xc2, 0x80, 0x00,
		0x00, 0x80, 0x40, 0x30, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00,
	},
	{	/*-- ID:5,字符:"启",ASCII编码:C6F4,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0xfc, 0x44, 0x44, 0x44, 0x45, 0x46, 0x44, 0x44, 0x44, 0x44, 0x7e, 0x04, 0x00,
		0x40, 0x20, 0x18, 0x07, 0xfe, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0xff, 0x02, 0x00,
	},
	{	/*-- ID:6,字符:"盏",ASCII编码:D5B5,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x28, 0x28, 0x28, 0x28, 0x28, 0x3f, 0xd4, 0x94, 0x55, 0x36, 0x14, 0x14, 0x10, 0x80, 0x00,
		0x40, 0x42, 0x7e, 0x46, 0x45, 0x7d, 0x45, 0x44, 0x44, 0x7d, 0x45, 0x46, 0x7e, 0x42, 0x43, 0x00
	},
	{	/*-- ID:7,字符:"１",ASCII编码:A3B1,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0xf8, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x3f, 0x3f, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	},
	{	/*-- ID:8,字符:"２",ASCII编码:A3B2,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0x00, 0x30, 0x38, 0x0c, 0x04, 0x04, 0x0c, 0xf8, 0xf0, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x20, 0x30, 0x38, 0x2c, 0x26, 0x23, 0x21, 0x38, 0x00, 0x00, 0x00, 0x00,
	},
	{	/*-- ID:9,字符:"３",ASCII编码:A3B3,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0x00, 0x10, 0x18, 0x0c, 0x84, 0x84, 0xcc, 0x78, 0x30, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x08, 0x18, 0x30, 0x20, 0x20, 0x31, 0x1f, 0x0e, 0x00, 0x00, 0x00, 0x00,
	},
	{	/*-- ID:10,字符:"４",ASCII编码:A3B4,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0x00, 0x80, 0xc0, 0x70, 0x18, 0xfc, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x06, 0x07, 0x05, 0x04, 0x24, 0x3f, 0x3f, 0x24, 0x04, 0x00, 0x00, 0x00, 0x00,
	},
	{	/*-- ID:11,字符:"５",ASCII编码:A3B5,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0x00, 0xfc, 0xfc, 0xc4, 0x44, 0x44, 0xc4, 0x84, 0x04, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x08, 0x18, 0x30, 0x20, 0x20, 0x30, 0x1f, 0x0f, 0x00, 0x00, 0x00, 0x00,
	},
	{	/*-- ID:12,字符:"６",ASCII编码:A3B6,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0x00, 0xf0, 0xf8, 0x8c, 0x44, 0x44, 0xcc, 0x98, 0x10, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x0f, 0x1f, 0x30, 0x20, 0x20, 0x30, 0x1f, 0x0f, 0x00, 0x00, 0x00, 0x00,
	},

	{	/*-- ID:13,字符:"７",ASCII编码:A3B7,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0x00, 0x1c, 0x0c, 0x0c, 0x0c, 0xcc, 0xec, 0x3c, 0x1c, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3c, 0x3f, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	},

	{	/*-- ID:14,字符:"８",ASCII编码:A3B8,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0x00, 0x30, 0x78, 0xcc, 0x84, 0x84, 0xcc, 0x78, 0x30, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x0e, 0x1f, 0x31, 0x20, 0x20, 0x31, 0x1f, 0x0e, 0x00, 0x00, 0x00, 0x00,
	},

	{	/*-- ID:15,字符:"９",ASCII编码:A3B9,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0x00, 0xf0, 0xf8, 0x0c, 0x04, 0x04, 0x0c, 0xf8, 0xf0, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x08, 0x19, 0x33, 0x22, 0x22, 0x33, 0x1f, 0x0f, 0x00, 0x00, 0x00, 0x00,
	},
	{	/*-- ID:16,字符:"０",ASCII编码:A3B0,对应字:宽x高=16x16,画布:宽W=16 高H=16,共32字节*/
		0x00, 0x00, 0x00, 0x00, 0xf0, 0xf8, 0x0c, 0x04, 0x04, 0x04, 0x0c, 0xf8, 0xf0, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x0f, 0x1f, 0x30, 0x20, 0x20, 0x20, 0x30, 0x1f, 0x0f, 0x00, 0x00, 0x00
	},
};

//写左半屏控制指令
void WRComL(unsigned char _data) {
	outportb(WR_COM_AD_L, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{
		;
	}
}

//写右半屏控制指令
void WRComR(unsigned char _data) {
	outportb(WR_COM_AD_R, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{
		;
	}
}

//写左半屏数据
void WRDataL(unsigned char _data) {
	outportb(WR_DATA_AD_L, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{
		;
	}
}

//写右半屏数据
void WRDataR(unsigned char _data) {
	outportb(WR_DATA_AD_R, _data);
	while (inportb(RD_BUSY_AD) & 0x80)	//检查液晶显示是否处于忙状态
	{
		;
	}
}

//显示左半屏数据，count-显示数据个数
void DisplayL(unsigned char* pt, char count) {
	while (count--) {
		WRDataL(*pt++);		//写左半屏数据
	}
}

//显示右半屏数据，count-显示数据个数
void DisplayR(unsigned char* pt, char count) {
	while (count--) {
		WRDataR(*pt++);		//写右半屏数据
	}
}

//设置左半屏起始显示行列地址,x-LCD_X起始行序数(0-7)，y-LCD_Y起始列序数(0-63)
void SETXYL(unsigned char x, unsigned char y) {
	WRComL(x + LCD_X);		//行地址=行序数+行基址
	WRComL(y + LCD_Y);		//列地址=列序数+列基址
}

//设置右半屏起始显示行列地址,x:LCD_X起始行序数(0-7)，y:LCD_Y起始列序数(0-63)
void SETXYR(unsigned char x, unsigned char y) {
	WRComR(x + LCD_X);		//行地址=行序数+行基址
	WRComR(y + LCD_Y);		//列地址=列序数+列基址
}

//显示左半屏一行图形,A-LCD_X起始行序数(0-7)，B-LCD_Y起始列地址序数(0-63)
void LineDisL(unsigned char x, unsigned char y, unsigned char* pt) {
	SETXYL(x, y);			//设置起始显示行列
	DisplayL(pt, 64);		//显示数据
}

//显示右半屏一行图形,A-LCD_X起始行地址序数(0-7)，B-LCD_Y起始列地址序数(0-63)
void LineDisR(unsigned char x, unsigned char y, unsigned char* pt) {
	SETXYR(x, y);			//设置起始显示行列
	DisplayR(pt, 64);		//显示数据
}

//右半屏显示一个字节/字：x-起始显示行序数LCD_X(0-7)；y-起始显示列序数LCD_Y(0-63)；pt-显示字数据首地址
void ByteDisR(unsigned char x, unsigned char y, unsigned char* pt) {
	SETXYR(x, y);			//设置起始显示行列地址
	DisplayR(pt, 8);		//显示上半行数据
	SETXYR(x + 1, y);		//设置起始显示行列地址
	DisplayR(pt + 8, 8);	//显示下半行数据
}

void WordDisR(unsigned char x, unsigned char y, unsigned char* pt) {
	SETXYR(x, y);			//设置起始显示行列地址
	DisplayR(pt, 16);		//显示上半行数据
	SETXYR(x + 1, y);		//设置起始显示行列地址
	DisplayR(pt + 16, 16);	//显示下半行数据
}

//左半屏显示一个字节/字：x-起始显示行序数LCD_X(0-7)；y-起始显示列序数LCD_Y(0-63)；pt-显示字数据首地址
void ByteDisL(unsigned char x, unsigned char y, unsigned char* pt) {
	SETXYL(x, y);			//设置起始显示行列地址
	DisplayL(pt, 8);		//显示上半行数据
	SETXYL(x + 1, y);		//设置起始显示行列地址
	DisplayL(pt + 8, 8);	//显示下半行数据
}

void WordDisL(unsigned char x, unsigned char y, unsigned char* pt) {
	SETXYL(x, y);			//设置起始显示行列地址
	DisplayL(pt, 16);		//显示上半行数据
	SETXYL(x + 1, y);		//设置起始显示行列地址
	DisplayL(pt + 16, 16);	//显示下半行数据
}

//清屏
void LCDClear() {
	//清左半屏
	unsigned char x, y;
	char j;
	x = 0;						//起始行，第0行
	y = 0;						//起始列，第0列
	for (x = 0; x < 8; x++) {   //共8行
		SETXYL(x, y);			//设置起始显示行列地址
		j = 64;
		while (j--)
			WRDataL(0);
	}

	//清右半屏
	x = 0;						//起始行，第0行
	y = 0;						//起始列，第0列
	for (x = 0; x < 8; x++) {   //共8行
		SETXYR(x, y);			//设置起始显示行列地址
		j = 64;
		while (j--)
			WRDataR(0);
	}
}

//液晶初始化	
void LCD_INIT() {
	WRComL(0x3e);			//初始化左半屏，关显示
	WRComL(BEGIN_LINE);		//设置起始显示行，第0行
	WRComR(0x3e);			//初始化右半屏，关显示
	WRComR(BEGIN_LINE);		//设置起始显示行，第0行
	LCDClear();				//清屏
	WRComL(0x3f);			//开显示
	WRComR(0x3f);			//开显示
}


//<========================== 额外实现光强示数显示配置 ===========================>//
// 连线
// B4(I/O):
//    CS273  --    A3:CS5(16位)
//    BLE    --       BLE
//    BHE    --       BHE
//    RD     --       IOR
//    WR     --       IOW
// B4:JP56   --    A3:JP40
//    JP57   --       JP42
// B4(I/O): 因8255不能同时操作LED和数码管，所以使用另一个库函数CDisplay8A
//    JP51   --    F5:B
//    JP55   --       C
// 

#define ADDR_0809			0x250
#define ADDR_8255_PA		0x270
#define ADDR_8255_PB		0x271
#define ADDR_8255_PC		0x272
#define ADDR_8255_CON		0x273


u8 AD0809() {
	u8 i = 100;
	outportb(ADDR_0809, 0x0);
	while (i--) {
		;	//延时等待AD转换完成
	}
	return inportb(ADDR_0809);
}

//<========================== 主逻辑实现 =============================>//

void DisplayLuminance(u8* pBuffer) {
	u16 count = 10;
	while (count--) {
		cDisplay8A(pBuffer);
	}
}

void WriteLuminanceToBuff(u16 adResult, u8* pBuffer) {
	pBuffer[0]	= adResult % 10;
	adResult /= 10;
	pBuffer[1]	= adResult % 10;
	adResult /= 10;
	pBuffer[2]	= adResult % 10;
	pBuffer[3]	= 0x10;
	pBuffer[4]	= 0x10;
	pBuffer[5]	= 0x10;
	pBuffer[6]	= 0x10;
	pBuffer[7]	= 0x10;
}

u8 CountOnes(u8 num) {
	u8 count = 0;
	while (num) {
		count += num & 1; // 检查最低位是否为1
		num >>= 1;        // 右移一位
	}
	return 8 - count;
}

void LCD_show(u8 count) {
	if (count == 0) { // 显示“路灯关闭”
		WordDisL(2, 32, charset[0]);
		WordDisL(2, 48, charset[1]);
		WordDisR(2, 0, charset[2]);
		WordDisR(2, 16, charset[3]);
	}
	else { // 显示“路灯开启N盏”
		WordDisL(2, 16, charset[0]);
		WordDisL(2, 32, charset[1]);
		WordDisL(2, 48, charset[4]);
		WordDisR(2, 0, charset[5]);
		WordDisR(2, 16, charset[6 + count]);
		WordDisR(2, 32, charset[6]);
	}
}


void main() {
	u8 buffer[8];
	u8 count;
	u8 switch_port;
	u16 adResult = 0;
	u16 lastResult = 0xff;
	u8 last_count = -1; // 上一状态亮灯数量
	u8 curr_count = 1;  // 当前亮灯数量
	
	cInitKeyDisplay();
	LCD_INIT();
	outportb(ADDR_8255_CON, 0x89); // PAPB输出、PC输入
	outportb(ADDR_8255_PA, 0xff);  // 灯全熄灭

	while (1) {
		if (lastResult != adResult) {
			lastResult = adResult;
			WriteLuminanceToBuff(adResult, buffer);
		}

		DisplayLuminance(buffer);
		switch_port = inportb(ADDR_8255_PC);

		if(adResult >= 170) { // 8位 [0, 255]
			curr_count = CountOnes(switch_port);
			outportb(ADDR_8255_PA, 0x00 | switch_port);
		}
		else {
			curr_count = 0;
			outportb(ADDR_8255_PA, 0xff);
		}
		
		if(last_count != curr_count) { // 不采用中断的折中方案，只有变化时改变液晶屏，刷新次数较多会导致数码管闪烁
			last_count = curr_count;
			LCD_INIT();
			LCD_show(curr_count);
		}

		count = 4;	// 采样求均值
		adResult = 0;
		while(count--) {
			adResult += AD0809();
		}
		adResult /= 4;
		// DelayTime(10);
	}
}




