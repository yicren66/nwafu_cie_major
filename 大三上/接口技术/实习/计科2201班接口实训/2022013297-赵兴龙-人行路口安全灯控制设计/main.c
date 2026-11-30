#define u8 unsigned char
#define u16 unsigned int

extern void outportb(unsigned int, char); // 写I/O
extern char inportb(unsigned int);        // 读I/O
extern void cInitKeyDisplay();            // 对键盘、数码管管理器初始化
extern void cDisplay8(u8 *pBuffer);       // 将pBuffer指向的8字节缓冲区内容显示于G5区数码管上

// 接收一个16进制键值，如果没有按键，返回0xff
extern u8 cGetKeyA();

/********************************************************
 * 12864J液晶显示器
 * 1. 图形点阵液晶显示器，分辨率为128X64。可显示图形和8×4个(16×16点阵)汉字。
 * 2. 采用8位数据总线并行输入输出和8条控制线。
 * 3. 指令简单，7种指令
 ********************************************************/
#define WR_COM_AD_L 0x264  // 写左半屏指令地址
#define WR_COM_AD_R 0x260  // 写右半屏指令地址
#define WR_DATA_AD_L 0x266 // 写左半屏数据地址
#define WR_DATA_AD_R 0x262 // 写右半屏数据地址
#define RD_BUSY_AD 0x261   // 查忙地址
#define RD_DATA_AD 0x263   // 读数据地址
#define X 0xB8             // 起始显示行基址
#define Y 0x40             // 起始显示列基址
#define FirstLine 0xC0     // 起始显示行

/*** 8255 ***/
#define PA_Addr 0x270
#define PB_Addr 0x271
#define PC_Addr 0x272
#define CON_Addr 0x273

/************ LED **************/
// -- 文字: 道 --
unsigned char Line3_1[] = {
    0x40, 0x40, 0x42, 0xCC, 0x00, 0x08, 0xE9, 0xAA, 0xB8, 0xA8, 0xA8, 0xAA, 0xE9, 0x08, 0x00, 0x00,
    0x00, 0x40, 0x20, 0x1F, 0x20, 0x40, 0x5F, 0x4A, 0x4A, 0x4A, 0x4A, 0x4A, 0x5F, 0x40, 0x40, 0x00};
// -- 文字: 路 --
unsigned char Line3_2[] = {
    0x00, 0x3E, 0x22, 0xE2, 0x22, 0x3E, 0x00, 0x10, 0x88, 0x57, 0x24, 0x54, 0x8C, 0x00, 0x00, 0x00,
    0x40, 0x7E, 0x40, 0x3F, 0x22, 0x22, 0x00, 0x01, 0xFE, 0x42, 0x42, 0x42, 0xFE, 0x01, 0x01, 0x00};
// -- 文字: 故 --
unsigned char Line3_3[] = {
    0x10, 0x10, 0x10, 0xFF, 0x10, 0x10, 0x50, 0x20, 0xD8, 0x17, 0x10, 0x10, 0xF0, 0x10, 0x10, 0x00,
    0x00, 0x7F, 0x21, 0x21, 0x21, 0x7F, 0x80, 0x40, 0x21, 0x16, 0x08, 0x16, 0x21, 0x40, 0x80, 0x00};
// -- 文字: 障 --
unsigned char Line3_4[] = {
    0x00, 0xFE, 0x02, 0x22, 0xDA, 0x06, 0x10, 0xD2, 0x56, 0x5A, 0x52, 0x5A, 0x56, 0xD2, 0x10, 0x00,
    0x00, 0xFF, 0x08, 0x10, 0x08, 0x07, 0x10, 0x17, 0x15, 0x15, 0xFD, 0x15, 0x15, 0x17, 0x10, 0x00};

// -- 文字: 前 --
unsigned char Line4_1[] = {
    0x08, 0x08, 0xE8, 0x29, 0x2E, 0x28, 0xE8, 0x08, 0x08, 0xC8, 0x0C, 0x0B, 0xE8, 0x08, 0x08, 0x00,
    0x00, 0x00, 0xFF, 0x09, 0x49, 0x89, 0x7F, 0x00, 0x00, 0x0F, 0x40, 0x80, 0x7F, 0x00, 0x00, 0x00};
// -- 文字: 方 --
unsigned char Line4_2[] = {
    0x08, 0x08, 0x08, 0x08, 0x08, 0xF8, 0x89, 0x8E, 0x88, 0x88, 0x88, 0x88, 0x08, 0x08, 0x08, 0x00,
    0x00, 0x80, 0x40, 0x20, 0x18, 0x07, 0x00, 0x00, 0x40, 0x80, 0x40, 0x3F, 0x00, 0x00, 0x00, 0x00};
// -- 文字: 车 --
unsigned char Line4_3[] = {
    0x00, 0x08, 0x88, 0x48, 0x28, 0x18, 0x0F, 0xE8, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00,
    0x08, 0x08, 0x09, 0x09, 0x09, 0x09, 0x09, 0xFF, 0x09, 0x09, 0x09, 0x09, 0x09, 0x08, 0x08, 0x00};
// -- 文字: 祸 --
unsigned char Line4_4[] = {
    0x08, 0x08, 0x89, 0xEE, 0x58, 0x80, 0x00, 0x3E, 0x22, 0x22, 0xE2, 0x22, 0x22, 0x3E, 0x00, 0x00,
    0x02, 0x01, 0x00, 0xFF, 0x00, 0x00, 0xFF, 0x11, 0x09, 0x05, 0x02, 0x05, 0x59, 0x81, 0x7F, 0x00};

// 数据显示
// -- 文字: 0 --
unsigned char char_0[] = {
    0x00, 0xE0, 0x10, 0x08, 0x08, 0x10, 0xE0, 0x00, 0x00, 0x0F, 0x10, 0x20, 0x20, 0x10, 0x0F, 0x00};
// -- 文字: 1 --
unsigned char char_1[] = {
    0x00, 0x10, 0x10, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x20, 0x3F, 0x20, 0x20, 0x00, 0x00};
// -- 文字: 2 --
unsigned char char_2[] = {
    0x00, 0x70, 0x08, 0x08, 0x08, 0x88, 0x70, 0x00, 0x00, 0x30, 0x28, 0x24, 0x22, 0x21, 0x30, 0x00};
// -- 文字: 3 --
unsigned char char_3[] = {
    0x00, 0x30, 0x08, 0x88, 0x88, 0x48, 0x30, 0x00, 0x00, 0x18, 0x20, 0x20, 0x20, 0x11, 0x0E, 0x00};
// -- 文字: 4 --
unsigned char char_4[] = {
    0x00, 0x00, 0xC0, 0x20, 0x10, 0xF8, 0x00, 0x00, 0x00, 0x07, 0x04, 0x24, 0x24, 0x3F, 0x24, 0x00};
// -- 文字: 5 --
unsigned char char_5[] = {
    0x00, 0xF8, 0x08, 0x88, 0x88, 0x08, 0x08, 0x00, 0x00, 0x19, 0x21, 0x20, 0x20, 0x11, 0x0E, 0x00};
// -- 文字: 6 --
unsigned char char_6[] = {
    0x00, 0xE0, 0x10, 0x88, 0x88, 0x18, 0x00, 0x00, 0x00, 0x0F, 0x11, 0x20, 0x20, 0x11, 0x0E, 0x00};
// -- 文字: 7 --
unsigned char char_7[] = {
    0x00, 0x38, 0x08, 0x08, 0xC8, 0x38, 0x08, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x00, 0x00, 0x00, 0x00};
// -- 文字: 8 --
unsigned char char_8[] = {
    0x00, 0x70, 0x88, 0x08, 0x08, 0x88, 0x70, 0x00, 0x00, 0x1C, 0x22, 0x21, 0x21, 0x22, 0x1C, 0x00};
// -- 文字: 9 --
unsigned char char_9[] = {
    0x00, 0xE0, 0x10, 0x08, 0x08, 0x10, 0xE0, 0x00, 0x00, 0x00, 0x31, 0x22, 0x22, 0x11, 0x0F, 0x00};

// 基本控制
// 写左半屏控制指令
void WRComL(unsigned char _data)
{
    outportb(WR_COM_AD_L, _data);
    while (inportb(RD_BUSY_AD) & 0x80) // 检查液晶显示是否处于忙状态
    {
        ;
    }
}

// 写右半屏控制指令
void WRComR(unsigned char _data)
{
    outportb(WR_COM_AD_R, _data);
    while (inportb(RD_BUSY_AD) & 0x80) // 检查液晶显示是否处于忙状态
    {
        ;
    }
}

// 写左半屏数据
void WRDataL(unsigned char _data)
{
    outportb(WR_DATA_AD_L, _data);
    while (inportb(RD_BUSY_AD) & 0x80) // 检查液晶显示是否处于忙状态
    {
        ;
    }
}

// 写右半屏数据
void WRDataR(unsigned char _data)
{
    outportb(WR_DATA_AD_R, _data);
    while (inportb(RD_BUSY_AD) & 0x80) // 检查液晶显示是否处于忙状态
    {
        ;
    }
}

// 显示左半屏数据，count-显示数据个数
void DisplayL(unsigned char *pt, char count)
{
    while (count--)
    {
        WRDataL(*pt++); // 写左半屏数据
    }
}

// 显示右半屏数据，count-显示数据个数
void DisplayR(unsigned char *pt, char count)
{
    while (count--)
    {
        WRDataR(*pt++); // 写右半屏数据
    }
}

// 设置左半屏起始显示行列地址,x-X起始行序数(0-7)，y-Y起始列序数(0-63)
void SETXYL(unsigned char x, unsigned char y)
{
    WRComL(x + X); // 行地址=行序数+行基址
    WRComL(y + Y); // 列地址=列序数+列基址
}

// 设置右半屏起始显示行列地址,x:X起始行序数(0-7)，y:Y起始列序数(0-63)
void SETXYR(unsigned char x, unsigned char y)
{
    WRComR(x + X); // 行地址=行序数+行基址
    WRComR(y + Y); // 列地址=列序数+列基址
}

// 显示字体，显示一个数据要占用X行两行位置
// 右半屏显示一个字节/字：x-起始显示行序数X(0-7)；y-起始显示列序数Y(0-63)；pt-显示字数据首地址
void WordDisR(unsigned char x, unsigned char y, unsigned char *pt)
{
    SETXYR(x, y);          // 设置起始显示行列地址
    DisplayR(pt, 16);      // 显示上半行数据
    SETXYR(x + 1, y);      // 设置起始显示行列地址
    DisplayR(pt + 16, 16); // 显示下半行数据
}

void ByteDisR(unsigned char x, unsigned char y, unsigned char *pt)
{
    SETXYR(x, y);        // 设置起始显示行列地址
    DisplayR(pt, 8);     // 显示上半行数据
    SETXYR(x + 1, y);    // 设置起始显示行列地址
    DisplayR(pt + 8, 8); // 显示下半行数据
}

void WordDisL(unsigned char x, unsigned char y, unsigned char *pt)
{
    SETXYL(x, y);          // 设置起始显示行列地址
    DisplayL(pt, 16);      // 显示上半行数据
    SETXYL(x + 1, y);      // 设置起始显示行列地址
    DisplayL(pt + 16, 16); // 显示下半行数据
}

void ByteDisL(unsigned char x, unsigned char y, unsigned char *pt)
{
    SETXYL(x, y);        // 设置起始显示行列地址
    DisplayL(pt, 8);     // 显示上半行数据
    SETXYL(x + 1, y);    // 设置起始显示行列地址
    DisplayL(pt + 8, 8); // 显示下半行数据
}

// 清屏
void LCDClear()
{
    // 清左半屏
    unsigned char x, y;
    char j;
    x = 0;                  // 起始行，第0行
    y = 0;                  // 起始列，第0列
    for (x = 0; x < 8; x++) // 共8行
    {
        SETXYL(x, y); // 设置起始显示行列地址
        j = 64;
        while (j--)
            WRDataL(0);
    }
    // 清右半屏
    x = 0;                  // 起始行，第0行
    y = 0;                  // 起始列，第0列
    for (x = 0; x < 8; x++) // 共8行
    {
        SETXYR(x, y); // 设置起始显示行列地址
        j = 64;
        while (j--)
            WRDataR(0);
    }
}

// 液晶初始化
void LCD_INIT()
{
    WRComL(0x3e);      // 初始化左半屏，关显示
    WRComL(FirstLine); // 设置起始显示行，第0行
    WRComR(0x3e);      // 初始化右半屏，关显示
    WRComR(FirstLine); // 设置起始显示行，第0行
    LCDClear();        // 清屏
    WRComL(0x3f);      // 开显示
    WRComR(0x3f);      // 开显示
}

// 显示“道路故障”
void DisLineSpecial_1()
{
    WordDisL(2, 0, Line3_1);  // 第6行, 第32列，左半屏，显示一个字子程序
    WordDisL(2, 32, Line3_2); // 第6行, 第48列
    WordDisR(2, 0, Line3_3);  // 右半屏，显示一个字子程序
    WordDisR(2, 32, Line3_4);
}

// 显示"前方车祸"
void DisLineSpecial_2()
{
    WordDisL(2, 0, Line4_1);  // 第6行, 第32列，左半屏，显示一个字子程序
    WordDisL(2, 32, Line4_2); // 第6行, 第48列
    WordDisR(2, 0, Line4_3);  // 右半屏，显示一个字子程序
    WordDisR(2, 32, Line4_4);
}

void delay_1ms(u8 n)
{
    u8 a;
    u8 i, j, k;
    for (a = 0; a < n; a++)
    {
        for (i = 5; i > 0; i--)
        {
            for (j = 4; j > 0; j--)
            {
                for (k = 7; k > 0; k--)
                {
                }
            }
        }
    }
}

void Display_20s()
{
    LCDClear();
    ByteDisL(2, 32, char_2); // 第6行, 第48列
    ByteDisR(2, 0, char_0);  // 右半屏，显示一个字子程序

    outportb(PC_Addr, 0xfd);
    delay_1ms(500);
    delay_1ms(500);
    outportb(PC_Addr, 0xff); // 蜂鸣器响1000ms

    LCDClear();
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_9);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_8);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_7);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_6);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_5);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_4);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_3);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_2);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_1);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_0);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_9);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_8);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_7);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_6);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_5);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_4);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_3);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_2);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);

    LCDClear();
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_1);  // 右半屏，显示一个字子程序
    delay_1ms(500);
    delay_1ms(500);
    LCDClear();
}

void Display_10s()
{
    LCDClear();
    outportb(PA_Addr, 0xbe);
    delay_1ms(500);
    outportb(PA_Addr, 0xff); // 10
    ByteDisL(2, 32, char_1); // 第6行, 第48列
    ByteDisR(2, 0, char_0);  // 右半屏，显示一个字子程序
    delay_1ms(500);

    LCDClear();
    outportb(PA_Addr, 0xbe);
    delay_1ms(500);
    outportb(PA_Addr, 0xff); // 9
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_9);  // 右半屏，显示一个字子程序
    delay_1ms(500);

    LCDClear();
    outportb(PA_Addr, 0xbe);
    delay_1ms(500);
    outportb(PA_Addr, 0xff); // 8
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_8);  // 右半屏，显示一个字子程序
    delay_1ms(500);

    LCDClear();
    outportb(PA_Addr, 0xbe);
    delay_1ms(500);
    outportb(PA_Addr, 0xff); // 7
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_7);  // 右半屏，显示一个字子程序
    delay_1ms(500);

    LCDClear();
    outportb(PA_Addr, 0xbe);
    delay_1ms(500);
    outportb(PA_Addr, 0xff); // 6
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_6);  // 右半屏，显示一个字子程序
    delay_1ms(500);

    LCDClear();
    outportb(PA_Addr, 0xbe);
    delay_1ms(500);
    outportb(PA_Addr, 0xff); // 5
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_5);  // 右半屏，显示一个字子程序
    delay_1ms(500);

    LCDClear();
    outportb(PA_Addr, 0xbe);
    delay_1ms(500);
    outportb(PA_Addr, 0xff); // 4
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_4);  // 右半屏，显示一个字子程序
    delay_1ms(500);

    LCDClear();
    outportb(PA_Addr, 0xbe);
    delay_1ms(500);
    outportb(PA_Addr, 0xff); // 3
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_3);  // 右半屏，显示一个字子程序
    delay_1ms(500);

    LCDClear();
    outportb(PA_Addr, 0xbe);
    delay_1ms(500);
    outportb(PA_Addr, 0xff); // 2
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_2);  // 右半屏，显示一个字子程序
    delay_1ms(500);

    LCDClear();
    outportb(PA_Addr, 0xbe);
    delay_1ms(500);
    outportb(PA_Addr, 0xff); // 1
    ByteDisL(2, 32, char_0); // 第6行, 第48列
    ByteDisR(2, 0, char_1);
    delay_1ms(500);

    LCDClear();
    outportb(PA_Addr, 0xeb); // 倒计时结束行人优先
}

void Init8255()
{
    outportb(CON_Addr, 0x82);
    outportb(PA_Addr, 0xbe);
    outportb(PC_Addr, 0xff);
}

void main()
{
    u8 i, j, iter, temp, flag;
    flag = 0; // 0表示主干道优先状态 1表示行人优先状态
    // disable();
    Init8255();
    LCD_INIT(); // 液晶初始化
    // enable();//开中断
    temp = inportb(PB_Addr);
    while (1)
    {
        iter = inportb(PB_Addr);
        if (iter != temp)
        {
            LCD_INIT();
            temp = inportb(PB_Addr);

            if (flag == 0)
            { // 如果主干道优先

                if ((iter & 0x01) > 0)
                { // 有紧急车辆通过

                    if ((iter & 0x04) > 0)
                    {
                        DisLineSpecial_1();
                        continue;
                    }
                    else
                    {
                        DisLineSpecial_2();
                        continue;
                    }
                }
                else
                { // 没有紧急车辆通过
                    if ((iter & 0x02) > 0)
                    { // 行人发送请求
                        Display_10s();
                        flag = 1;
                        continue;
                    }
                    else
                    { // 没有请求 什么也不做
                    }
                }
            }

            else
            { // 如果行人优先
                Display_20s();
                flag = 0;
                outportb(PA_Addr, 0xbe);
                continue;
            }
        }
    }
}
