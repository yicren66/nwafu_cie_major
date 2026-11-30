#include "LCD.h"
#include <stdio.h>

#define	u8		unsigned char
#define u16		unsigned int
#define C8255	0x273				//8255
#define PA8255	0x270
#define	PC8255	0x272

extern void outportb( unsigned int, char);
extern char inportb( unsigned int );

int ci=1;

//8255初始化		
void init8255()
{
	outportb(C8255, 0x90);		//PC.7输出,PA输入
	outportb(C8255, 0x0f);
}

//延时 10us
void T1()
{
}

//延时 20us
void T2()
{
	T1();
}

//延时 50us
void T5()
{
	T2();
	T2();
}

//延时 100s
void T10()
{
	T2();
	T2();
	T5();
}

void T20()
{
	T10();
	T10();
}

void T50()
{
	T20();
	T20();
	T10();
}

void T100()
{
	T50();
	T50();
}


//写0(8255.PC.7=0)
void W_L()
{
	asm mov	dx,C8255
	asm mov	al,0x0e
	asm out dx,al
//	outportb(C8255, 0x0e);
}

//写1(8255.PC.7=1)
void W_H()
{
	asm mov	dx,C8255
	asm mov	al,0x0f
	asm out dx,al
//	outportb(C8255, 0x0f);
}

//节拍1(自动放音时用,时间约0.2s)
void G1()
{
	asm MOV		CX,200		
G10:W_L();	
	T100();	
	T100();
	T50();
	T5();
	asm LOOP G11	
G11:W_H();
	T100();	
	T100();
	T50();
	T5();	
	asm	LOOP G10	
}

//节拍2,同上
void A1()
{
	asm	MOV	CX,200
A10:W_L();	
	T100();	
	T100();
	T20();
	T5();
	T2();
	asm	LOOP A11	
A11:W_H();
	T100();	
	T100();
	T20();
	T5();
	T2();
	asm	LOOP A10	
}

//节拍3,同上
void B1()
{
	asm	MOV	CX,200
B10:W_L();
	T100();	
	T100();
	T2();	
	asm	PUSH	AX	
	asm	POP		AX	
	asm	NOP		
	asm	NOP		
	asm	LOOP	B11	
B11:W_H();	
	T100();	
	T100();
	T2();
	asm	LOOP	B10	
}

//节拍4,同上
void C2()
{
	asm	MOV	CX,200	
C20:W_L();
	T100();	
	T50();
	T20();
	T20();
	T1();	
	asm	LOOP	C21	
C21:W_H();	
	T100();	
	T50();
	T20();
	T20();
	T1();	
	asm LOOP	C20	
}

//节拍5,同上
void D2()
{
	asm	MOV	CX,200	
D20:W_L();
	T100();	
	T50();
	T20();
	asm	LOOP	D21	
D21:W_H();
	T100();	
	T50();
	T20();
	asm	LOOP	D20	
}

//节拍6,同上
void E2()
{
	asm	MOV	CX,200	
E20:W_L();
	T100();	
	T50();
	T2();	
	asm	LOOP	E21	
E21:W_H();
	T100();	
	T50();
	T2();	
	asm	LOOP	E20	
}

//节拍7,同上
void F2()
{
	asm	MOV	CX,210	
F20:W_L();
	T100();	
	T20();
	T20();
	T2();
	T1();
	asm	LOOP	F21	
F21:W_H();
	T100();	
	T20();
	T20();
	T2();
	T1();	
	asm	LOOP	F20	
}

void G2()
{
	asm	MOV	CX,210
G20:W_L();
	T100();	
	T20();
	T5();
	T2();
	asm	LOOP	G21	
G21:W_H();
	T100();	
	T20();
	T5();
	T2();	
	asm	LOOP	G20	
}

void A2()
{
	asm	MOV	CX,220	
A20:W_L();
	T100();	
	T10();
	T2();
	T1();
	asm	LOOP	A21	
A21:W_H();
	T100();	
	T10();
	T2();
	T1();	
	asm	LOOP	A20	
}

void B2()
{
	asm	MOV	CX,220
B20:W_L();
	T100();	
	T1();
	asm	LOOP	B21	
B21:W_H();
	T100();	
	T1();	
	asm	LOOP	B20	
}

void Z0()
{
	asm	MOV	CX,1000
	T100();
	T100();
	T100();
	T100();
}


//节拍1(手动按键时用)
void Music1()
{
	W_L();			//写0,蜂鸣器响
	T100();			//延时1000us
	T50();			//延时500us
	T20();
	T20();
	T1();
	W_H();			//写1,蜂鸣器不响
	T100();			//延时1000us
	T50();			//延时500us
	T20();
	T20();
	T1();
}	

//节拍2,同上
void Music2()
{
	W_L();	
	T100();
	T50();	
	T20();		
	W_H();
	T100();
	T50();	
	T20();
}

//节拍3,同上
void Music3()
{
	W_L();
	T100();
	T50();	
	T2();		
	W_H();	
	T100();
	T50();	
	T2();
}	

//节拍4,同上
void Music4()
{
	W_L();
	T100();	
	T20();	
	T20();
	T2();
	T1();		
	W_H();	
	T100();	
	T20();	
	T20();
	T2();
	T1();
}

//节拍5,同上
void Music5()
{
	W_L();
	T100();
	T20();
	T5();
	T2();	
	W_H();
	T100();
	T20();
	T5();
	T2();	
}

//节拍6,同上
void Music6()
{
	W_L();
	T100();
	T10();
	T2();
	T1();
	W_H();
	T100();
	T10();
	T2();
	T1();
}	

//节拍7,同上
void Music7()
{
	W_L();
	T100();	
	T2();
	T1();
	W_H();
	T100();
	T2();
	T1();
}

// 小星星的简谱
void Demo1()  // 小星星
{
    int i;
    int flog = 0;
    u8 key;
    // 简谱: 1 1 5 5 6 6 5 - 4 4 3 3 2 2 1 -
      
    // 但实际上我们需要42个元素（6句 * 7个元素），让我们重新定义：
    u8 Music[42] = {1,1,5,5,6,6,5,   // 第一句: 7个元素
                    4,4,3,3,2,2,1,   // 第二句: 7个元素
                    5,5,4,4,3,3,2,   // 第三句: 7个元素
                    5,5,4,4,3,3,2,   // 第四句: 7个元素
                    1,1,5,5,6,6,5,   // 第五句: 7个元素
                    4,4,3,3,2,2,1};  // 第六句: 7个元素
    // 总共 6*7 = 42 个元素
    
    for (i = 0; i < 42; i++)  // 修改循环条件为 42
    {
        key = ~inportb(PA8255);    //读键值
        if (key == 0x80) {
            break;     //按8键退出
        }
        if (key == 8) {
            flog = 0;//按4键恢复使能
        }
        //按2键回退5个音符
        if (key == 2 || flog == 0) {
            flog = 1;
            if (i > 5) {
                i = i - 5;
            }
            else
            {
                i = 0;
            }
        }
        //按3键快进5个音符
        else if (key == 4 || flog == 0)
        {
            flog = 1;
            if (i < 37) {  // 42-5=37
                i = i + 5;
            }
            else
            {
                i = 42;
            }
        }
        switch(Music[i])
        {
        case 0:
            Z0();  // 休止符
            break;
        case 1:
            C2();  // do
            break;
        case 2:
            D2();  // re
            break;
        case 3:
            E2();  // mi
            break;
        case 4:
            F2();  // fa
            break;
        case 5:
            G2();  // so
            break;
        case 6:
            A2();  // la
            break;
        case 7:
            B2();  // xi
            break;
        }
    }
}

// 太阳照常升起的简谱
void Demo2()  // 太阳照常升起
{
    int i;
    int flog = 0;
    u8 key;
    // 简化的太阳照常升起旋律
    u8 Music[40] = {5,6,1,2,3,2,1,6,  // 第一句: 8个元素
                   5,6,1,2,3,2,3,5,  // 第二句: 8个元素
                   6,5,3,2,1,6,5,3,  // 第三句: 8个元素
                   2,3,5,6,1,2,3,5,  // 第四句: 8个元素
                   6,5,3,2,1,2,3,1}; // 第五句: 8个元素
    // 总共 5*8 = 40 个元素
    
    for (i = 0; i < 40; i++)  // 修改循环条件为 40
    {
        key = ~inportb(PA8255);    //读键值
        if (key == 0x80) {
            break;     //按8键退出
        }
        if (key == 8) {
            flog = 0;  //按4键恢复使能
        }
        //按2键回退5个音符
        if (key == 2 || flog == 0) {
            flog = 1;
            if (i > 5) {
                i = i - 5;
            }
            else
            {
                i = 0;
            }
        }
        //按3键快进5个音符
        else if (key == 4 || flog == 0)
        {
            flog = 1;
            if (i < 35) {  // 40-5=35
                i = i + 5;
            }
            else
            {
                i = 40;
            }
        }
        switch(Music[i])
        {
        case 0:
            Z0();
            break;
        case 1:
            C2();
            break;
        case 2:
            D2();
            break;
        case 3:
            E2();
            break;
        case 4:
            F2();
            break;
        case 5:
            G2();
            break;
        case 6:
            A2();
            break;
        case 7:
            B2();
            break;
        case 50:
            G1();
            break;
        case 60:
            A1();
            break;
        case 70:
            B1();
            break;
        }
    }
}

void main()
{
	u8 key;
	init8255();					//8255初始化
	
	LCD_INIT();					//液晶初始化

	DisLine1();					//模拟电子琴
	DisLine2();					//播放恋爱循环
	DisLine3();					//播放反方向的钟
	DisLine4();					//进入电子琴
	DisOption(1);
	
	while(1)
	{
		key = ~inportb(PA8255);	//读键值
		switch(key)
		{	
			case 1:
			//确定
				if(ci==1){
					Demo1();
					break;
				}
				else if(ci==2){
					Demo2();
					break;
				}
				else if(ci==3){
					LCD_INIT();
					while (1)
					{	
						key = ~inportb(PA8255);	//读键值
						
						switch (key)
						{
							
							case 1:
								DisNote(1);
								Music1();			//1号键do
								break;
							case 2:
								DisNote(2);
								Music2();			//2号键re
								break;
							case 4:
								DisNote(3);
								Music3();			//3号键mi
								break;
							case 8:
								DisNote(4);
								Music4();			//4号键fa
								break;
							case 0x10:
								DisNote(5);
								Music5();			//5号键su
								break;
							case 0x20:
								DisNote(6);
								Music6();			//6号键la
								break;
							case 0x40:
								DisNote(7);
								Music7();			//7号键xi
								break;
							case 0x80:
								ci = 1;				//8键退出电子琴模式复位ci
								goto out;
						}
					}
				out:
					LCD_INIT();					//液晶初始化
					DisLine1();					//模拟电子琴
					DisLine2();					//播放恋爱循环
					DisLine3();					//播放反方向的钟
					DisLine4();					//进入电子琴
					DisOption(ci);
					continue;
				}
			case 2:
			//向上
				ci--;
				if(ci<1)ci=3;	
				LCD_INIT();					//液晶初始化
				DisLine1();					//模拟电子琴
				DisLine2();					//播放恋爱循环
				DisLine3();					//播放反方向的钟
				DisLine4();					//进入电子琴
				DisOption(ci);
				T100();
				break;
			case 4:
			//向下
				ci++;
				if(ci>3)ci=1;
				LCD_INIT();					//液晶初始化
				DisLine1();					//模拟电子琴
				DisLine2();					//播放恋爱循环
				DisLine3();					//播放反方向的钟
				DisLine4();					//进入电子琴
				DisOption(ci);
				T100();
				break;
		}	
		
	}
}




