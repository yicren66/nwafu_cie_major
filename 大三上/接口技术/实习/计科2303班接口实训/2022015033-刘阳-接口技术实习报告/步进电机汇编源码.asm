	.MODEL	TINY
EXTRN	InitKeyDisplay:NEAR, GetKeyA:NEAR, DisPlay8:NEAR
 
IO8259_0	EQU	0250H
IO8259_1	EQU	0251H
CTL_ADDR	EQU	0241H	;控制字或状态字cs4
DATA_ADDR	EQU	0240H	;读写数据cs4
Con_8253	EQU	0263H
T0_8253		EQU	0260H
Con_8255	EQU	0273H
PC_8255		EQU	0272H

WR_COM_AD_L	EQU	0234H			;写左半屏指令地址
WR_COM_AD_R	EQU	0230H			;写右半屏指令地址
WR_DATA_AD_L	EQU	0236H			;写左半屏数据地址
WR_DATA_AD_R	EQU	0232H			;写右半屏数据地址
RD_BUSY_AD	EQU	0231H			;查忙地址
RD_DATA_AD	EQU	0233H			;读数据地址

X		EQU	0B8H			;起始显示行基址
Y		EQU	040H			;起始显示列基址
FirstLine	EQU	0C0H			;起始显示行

	.STACK      100
	.DATA    
StepControl	DB	0		;下一次送给步进电机的值
Recieve_buffer	DB	1 DUP(0)	;接受缓冲器
;Send_Buffer     DB      1 DUP(0)
Send_Buffer	EQU	Recieve_buffer	;发送缓冲器
buffer		DB	8 DUP(0)	;显示缓冲区，8个字节
SpeedNo		DB	0		;选择哪一级速度
StepDelay	DB	0		;转动一步后，延时常数
StartStepDelay	DB	0		;如果选择的速度快于启动速度，延时由长到短，最终使用对应的延时常数
StartStepDelay1 DB	0		;StartStepDelay
bFirst		DB	0		;有没有转动过步进电机
bClockwise	DB	0		; =1 顺时针方向  =0 逆时针方向转动
bNeedDisplay	DB	0		;已转动一步，需要显示新步数
StepCount	DW	0		;需要转动的步数
StepDelayTab:	DB	250,125,83,62,50,42,36,32,28,25,22,21
isStop		DB 	0
clickRunStop    DB      0
tempAl          DB      0
Zhuan DB 0C8H,0B8H,08FH,0E8H,088H,088H,040H,048H,048H,0E8H,05FH,048H,048H,048H,040H,0H	
	  DB 08H,018H,08H,0FFH,04H,04H,0H,02H,0BH,012H,022H,0D2H,0AH,06H,0H,0H
Xiang DB 0H,0F8H,08H,08H,0CH,0CAH,049H,048H,048H,0C8H,08H,08H,08H,0F8H,0H,0H
      DB 0H,0FFH,0H,0H,0H,01FH,08H,08H,08H,01FH,0H,040H,080H,07FH,0H,0H
Ding  DB 010H,0CH,044H,044H,044H,044H,045H,0C6H,044H,044H,044H,044H,044H,014H,0CH,0H
      DB 080H,040H,020H,01EH,020H,040H,040H,07FH,044H,044H,044H,044H,044H,040H,040H,0H
Shi	  DB 0H,0FCH,084H,084H,084H,0FCH,0H,010H,010H,010H,010H,010H,0FFH,010H,010H,0H
      DB 0H,03FH,010H,010H,010H,03FH,0H,0H,01H,06H,040H,080H,07FH,0H,0H,0H
Su    DB 040H,040H,042H,0CCH,0H,04H,0F4H,094H,094H,0FFH,094H,094H,0F4H,04H,0H,0H
      DB 0H,040H,020H,01FH,020H,048H,044H,042H,041H,05FH,041H,042H,044H,048H,040H,0H
Du    DB 0H,0H,0FCH,024H,024H,024H,0FCH,025H,026H,024H,0FCH,024H,024H,024H,04H,0H
      DB 040H,030H,08FH,080H,084H,04CH,055H,025H,025H,025H,055H,04CH,080H,080H,080H,0H
Zhuang DB 0H,08H,030H,0H,0FFH,020H,020H,020H,020H,0FFH,020H,020H,022H,02CH,020H,0H
       DB 04H,04H,02H,01H,0FFH,080H,040H,030H,0EH,01H,06H,018H,020H,040H,080H,0H
Tai   DB 0H,04H,084H,084H,044H,024H,054H,08FH,014H,024H,044H,084H,084H,04H,0H,0H
      DB 041H,039H,0H,0H,03CH,040H,040H,042H,04CH,040H,040H,070H,04H,09H,031H,0H
Ji    DB 040H,040H,042H,0CCH,0H,040H,040H,040H,040H,0FFH,040H,040H,040H,040H,040H,0H
      DB 0H,0H,0H,07FH,020H,010H,0H,0H,0H,0FFH,0H,0H,0H,0H,0H,0H
Shu   DB 090H,052H,034H,010H,0FFH,010H,034H,052H,080H,070H,08FH,08H,08H,0F8H,08H,0H
      DB 082H,09AH,056H,063H,022H,052H,08EH,0H,080H,040H,033H,0CH,033H,040H,080H,0H
Zero  DB 0H,0E0H,010H,08H,08H,010H,0E0H,0H,0H,0FH,010H,020H,020H,010H,0FH,0H
One DB 0H,0H,010H,010H,0F8H,0H,0H,0H,0H,0H,020H,020H,03FH,020H,020H,0H
Two DB 0H,070H,08H,08H,08H,08H,0F0H,0H,0H,030H,028H,024H,022H,021H,030H,0H
Three DB 0H,030H,08H,08H,08H,088H,070H,0H,0H,018H,020H,021H,021H,022H,01CH,0H
Four DB 0H,0H,080H,040H,030H,0F8H,0H,0H,0H,06H,05H,024H,024H,03FH,024H,024H
Five DB 0H,0F8H,088H,088H,088H,08H,08H,0H,0H,019H,020H,020H,020H,011H,0EH,0H
Six  DB 0H,0E0H,010H,088H,088H,090H,0H,0H,0H,0FH,011H,020H,020H,020H,01FH,0H
Seven DB 0H,018H,08H,08H,088H,068H,018H,0H,0H,0H,0H,03EH,01H,0H,0H,0H
Eight DB 0H,070H,088H,08H,08H,088H,070H,0H,0H,01CH,022H,021H,021H,022H,01CH,0H
Nine DB 0H,0F0H,08H,08H,08H,010H,0E0H,0H,0H,01H,012H,022H,022H,011H,0FH,0H
Ten   DB 0H,0H,080H,080H,080H,080H,0H,0H,0H,019H,024H,022H,022H,022H,03FH,020H
Eleven DB 08H,0F8H,0H,080H,080H,0H,0H,0H,0H,03FH,011H,020H,020H,011H,0EH,0H
Number DB 0H,0E0H,010H,08H,08H,010H,0E0H,0H,0H,0FH,010H,020H,020H,010H,0FH,0H
       DB 0H,0H,010H,010H,0F8H,0H,0H,0H,0H,0H,020H,020H,03FH,020H,020H,0H
	   DB 0H,070H,08H,08H,08H,08H,0F0H,0H,0H,030H,028H,024H,022H,021H,030H,0H
	   DB 0H,030H,08H,08H,08H,088H,070H,0H,0H,018H,020H,021H,021H,022H,01CH,0H
	   DB 0H,0H,080H,040H,030H,0F8H,0H,0H,0H,06H,05H,024H,024H,03FH,024H,024H
	   DB 0H,0F8H,088H,088H,088H,08H,08H,0H,0H,019H,020H,020H,020H,011H,0EH,0H
	   DB 0H,0E0H,010H,088H,088H,090H,0H,0H,0H,0FH,011H,020H,020H,020H,01FH,0H
	   DB 0H,018H,08H,08H,088H,068H,018H,0H,0H,0H,0H,03EH,01H,0H,0H,0H
	   DB 0H,070H,088H,08H,08H,088H,070H,0H,0H,01CH,022H,021H,021H,022H,01CH,0H
	   DB 0H,0F0H,08H,08H,08H,010H,0E0H,0H,0H,01H,012H,022H,022H,011H,0FH,0H
	  DB 0H,0H,080H,080H,080H,080H,0H,0H,0H,019H,024H,022H,022H,022H,03FH,020H
	DB 08H,0F8H,0H,080H,080H,0H,0H,0H,0H,03FH,011H,020H,020H,011H,0EH,0H
	.CODE
START:  	MOV     AX,@DATA
        	MOV     DS,AX
        	MOV	ES,AX
        	NOP
        	CALL	InitKeyDisplay
        
        	CALL	LCD_INIT        	
        	CALL	DelayTime        	
		MOV	bFirst,1		;有没有转动过步进电机
		MOV	bClockwise,1		;顺时针方向
		MOV	StepControl,33H		;下一次送给步进电机的值
		MOV	SpeedNo,5		;第五级速度
		CALL	Init8255
		CALL	Init8253
		CALL	Init8259
		CALL	WriIntver
		MOV	buffer,0		;显示缓冲器初始化
		MOV	buffer+1,0
		MOV	buffer+2,0
		MOV	buffer+3,0
		MOV	buffer+4,0
		MOV	AL,SpeedNo
		MOV	buffer+5,AL
		MOV	buffer+6,0
		MOV	buffer+7,0        	
        ;	CALL    InitDisplay
       	;	CALL    DisplayBuffer
STAR2:		LEA	SI,buffer
		CALL	DisPlay8
		CALL    DisplayBuffer
STAR3:		;CALL	GetKeyA
		CALL	GetKey
		MOV	AL,[Recieve_buffer]
NOT_IN_RANGE:	TEST	AL,AL
		JNZ	STAR5
		;JB	STAR5			
Dao_Dis:	CMP	bNeedDisplay,0 ;相等则跳转
		JZ	STAR3
		MOV	bNeedDisplay,0
	
		CALL	Adjust_Step
		CMP	clickRunStop,0
		JNZ	STAR2
		CLI	
		JMP	STAR2

STAR5:
		CMP	AL,10
		JNB	STAR1 ;大于10则跳转，否则继续
		MOV	AH,buffer+2
		MOV	buffer+3,AH
		MOV	AH,buffer+1
		MOV	buffer+2,AH
		MOV	AH,buffer
		MOV	buffer+1,AH
		MOV	buffer,AL		
		JMP	STAR2;从后往前填写数字
STAR1:		CMP	AL,15 ;e，功能选择
	;	JNB	STAR2
		JZ	Click
		LEA	SI,DriverTab
		SUB	AL,10
		SHL	AL,1 ;逻辑左移，最高位移入cf
		XOR	AH,AH
		MOV	BX,AX
		JMP	CS:[SI+BX]
DriverTab:	DW	Direction		;转动方向
		DW	Speed_up		;提高转速
		DW	Speed_Down		;降低转速
		DW	ClickRunalong		;步进电机根据方向、转速、步数开始转动
		DW	OpenClock		;计数停止开关
		DW	Click			;点动
ClickRunalong:	;mov buffer,9
		;mov isStop,1
	;	jmp Exec
	        push  	cx
	        sti
	        mov 	cx,60000
	        loop 	$
		mov 	cx,60000
	        loop 	$
	        cli
	        jmp 	STAR2
	        
		
Click:	;	CLI
		CMP	clickRunStop,0	;运行状态为停止，跳转
		JZ      Click1
		MOV	clickRunStop,0
		nop
		MOV     AL,0
		MOV	buffer+4,AL
		CLI
		JMP 	STAR2
Click1:		MOV	clickRunStop,1
		MOV     AL,clickRunStop
		MOV	buffer+4,AL

	;	JMP	STAR2
		JMP 	Exec	
OpenClock:	CMP 	isStop,0 ;新添
		JNZ 	StopCli
		MOV 	isStop,1
		MOV 	AL,isStop
		MOV 	buffer+6,AL
		CALL	STAR2
StopCli:        MOV 	isStop,0
		MOV 	AL,isStop
		MOV 	buffer+6,AL
		CALL 	STAR2    ;新添
Direction:	CLI
		MOV	clickRunStop,0
		MOV     AL,clickRunStop
		MOV	buffer+4,AL    
		CMP	bClockwise,0
		JZ	Clockwise ;逆时针则跳转，相等则转移0
		MOV	bClockwise,0
		MOV	buffer+7,1 ;逆时针输出1？
AntiClockwise:	CMP	bFirst,0 ;没转动过
		JZ	AntiClockwise1 ;等于则转移
		MOV	StepControl,91H ;第二次转需要的输出
		JMP	Direction1
AntiClockwise1:	MOV	AL,StepControl
		ROR	AL,2 ;右移两位？没转过右移，
		MOV	StepControl,AL
		JMP	Direction1
Clockwise:	MOV	bClockwise,1 ;改为顺时针
		MOV	buffer+7,0 ;输出0
		CMP	bFirst,0 ;若没转动过，相等跳转
		JZ	Clockwise1 
		MOV	StepControl,33H
		JMP	Direction1
Clockwise1:	MOV	AL,StepControl
		ROL	AL,2 ;循环左移两位
		MOV	StepControl,AL
Direction1:	JMP	STAR2
Speed_up:	CMP    clickRunStop,0
		JZ    Speed1
		CLI	
Speed1:		MOV	AL,SpeedNo
		CMP	AL,11
		JZ	Speed_up2
Speed_up1:	INC	AL
		MOV	SpeedNo,AL
		MOV	buffer+5,AL
Speed_up2: ;	JMP	STAR2 
		CMP     clickRunStop,0
		JZ	Mark1
		JMP	Exec ;加速不停
Mark1:		CALL	STAR2	
Speed_Down:;	CMP    clickRunStop,0
		JZ    Speed2
		CLI
Speed2:		MOV	AL,SpeedNo
		CMP	AL,0
		JZ	Speed_Down1
		DEC	AL
		MOV	SpeedNo,AL
		MOV	buffer+5,AL
Speed_Down1: ;	JMP	STAR2
		CMP     clickRunStop,0
		JZ	Mark1
		JMP	Exec ;减速不停

Exec:		CLI
		MOV	clickRunStop,1
		MOV     AL,clickRunStop
		MOV	buffer+4,AL 
		MOV	bFirst,0
		CALL	TakeStepCount
		LEA	BX,StepDelayTab
		MOV	AL,SpeedNo
		XLAT ;DS:[BX+AL]为地址，提取存储器中的一个字节再送入AL
		MOV	StepDelay,AL
		CMP	AL,50 ;不小于50
		JNB	Exec1 ;JNB是不为1则转
		MOV	AL,50;保证延迟最低50
Exec1:		MOV	StartStepDelay,AL
		MOV	StartStepDelay1,AL
		STI ;恢复转圈圈
		JMP	STAR2

TIMER0:	PUSH	AX
		PUSH	DX
		DEC	StartStepDelay
		JNZ	TIMER0_1 ;初始延迟
		MOV	AL,StartStepDelay1
		CMP	AL,StepDelay ;每转一次的延时
		JZ	TIMER0_2 ;为0跳转 ，相等跳转，不增速
		DEC	AL;减小延时，即加速启动
		MOV	StartStepDelay1,AL
TIMER0_2:	MOV	StartStepDelay,AL
		MOV	AL,StepControl
		MOV	DX,PC_8255
		OUT	DX,AL ;给电机输入值
		CMP	bClockwise,0 ;
		JNZ	TIMER0_3 ;顺时针则跳转
		ROR	AL,1 ;右移
		JMP	TIMER0_4
TIMER0_3:	ROL	AL,1
TIMER0_4:	MOV	StepControl,AL
		CMP	isStop,0
		JZ	TIMER0_1
		CMP	StepCount,0
		JZ	TIMER0_1 ;等于0跳转
		MOV	bNeedDisplay,1
		DEC	StepCount
		JNZ	TIMER0_1 ;zf不为0跳转
		MOV     isStop,0;,计数停止，计数开关置0
		MOV     AL,0
		MOV	buffer+6,AL
		MOV	clickRunStop,0  ;改变状态显示
		MOV     AL,clickRunStop
		MOV	buffer+4,AL 	
		add	sp,8			;小写部分允许使用单步、单步进入命令
		popf ;恢复flags
		cli ;关中断，禁止中断发生
		pushf
		sub	sp,8
		nop
TIMER0_1:	MOV	DX,IO8259_0
		MOV	AL,20H
		OUT	DX,AL
		POP	DX
		POP	AX
		IRET

Adjust_Step	PROC	NEAR
		push	CX
		MOV	CX,4
		LEA	DI,buffer
		CLD ;向前移动，指针自增
		MOV	AX,StepCount
		MOV	BX,10 ;余数在dx，商在ax
Adjust_Step1:	XOR	DX,DX ;清空 
		DIV	BX
		XCHG	AX,DX ;交换
		STOSB  ;余数ax中的al放到buffer里，此时ah为0
		MOV	AX,DX  ;
		LOOP	Adjust_Step1
		POP	CX
		RET
Adjust_Step	ENDP

TakeStepCount	PROC	NEAR
		MOV	AL,buffer+3		;转动步数送入StepCount
		MOV	BX,10
		MUL	BL
		ADD	AL,buffer+2
		MUL	BL
		ADD	AL,buffer+1
		ADC	AH,0 ;ADC执行加法运算时，会将CF位的值一起加到目标操作数中
		MUL	BX
		ADD	AL,buffer
		ADC	AH,0
		MOV	StepCount,AX
		RET
TakeStepCount	ENDP
	
Init8255	PROC	NEAR
		MOV	DX,Con_8255
		MOV	AL,81H			;PA、PB、PC4-7输出，PC0-3输入
		OUT	DX,AL
		MOV	DX,PC_8255
		MOV	AL,0FFH
		OUT	DX,AL			;0FFH->8255 PC
		RET
Init8255	ENDP

Init8253	PROC	NEAR
		MOV     DX,Con_8253
	        MOV     AL,35H
        	OUT     DX,AL			;计数器T0设置在模式2状态,BCD码计数
	        MOV     DX,T0_8253
	        MOV     AL,10H
	        OUT     DX,AL
	        MOV     AL,02H
	        OUT     DX,AL			;CLK0/210
	        ;--------------------------------------------------------	
	        MOV	DX,Con_8253	
		MOV	AL,77H	;定时器1，方式3
		OUT	DX,AL	
		MOV	DX,T0_8253+1	
		MOV	AL,26H	;BCD码26(2000000/26)=16*4800
		OUT	DX,AL	
		MOV	AL,0	
		OUT	DX,AL	
		RET
Init8253	ENDP

Init8259	PROC	NEAR
		MOV	DX,IO8259_0
		MOV	AL,13H
		OUT	DX,AL
		MOV	DX,IO8259_1
		MOV	AL,08H
		OUT	DX,AL
		MOV	AL,09H
		OUT	DX,AL
		MOV	AL,0FEH
		OUT	DX,AL
		RET
Init8259	ENDP

GetKey		PROC	NEAR
		PUSH	CX
		PUSH	DI
		PUSH	SI
		MOV	Recieve_buffer,0
;		CALL	DisPlay8
START1:		MOV	CX,1
		CALL	Receive_Group
;		CMP	Recieve_buffer,0
;		JZ	START1
		MOV	CX,1
		CALL	Send_Group
		POP	SI
		POP	DI
		POP	CX
		RET
GetKey 		ENDP
INIT_8251	PROC	NEAR	
		CALL	Reset_8251	
		MOV	DX,CTL_ADDR	
		MOV	AL,7EH	;波特率系数为16，8个数据位
		OUT	DX,AL	;一个停止位，偶校验
		CALL	DLTIME	;延时
		MOV	AL,15H	       ;允许接收和发送发送数据，清错误标志
		OUT	DX,AL	
		CALL	DLTIME	
		RET		
INIT_8251	ENDP		
Reset_8251	PROC	NEAR	
		MOV	DX,CTL_ADDR	
		MOV	AL,0	
		OUT	DX,AL	;向控制口写入"0"
		CALL	DLTIME	;延时，等待写操作完成
		OUT	DX,AL	;向控制口写入"0"
		CALL	DLTIME	;延时
		OUT	DX,AL	;向控制口写入"0"
		CALL		DLTIME	;延时
		MOV  	AL,40H	;向控制口写入复位字40H
		OUT	DX,AL	
		CALL	DLTIME	
		RET		
Reset_8251	ENDP		
;接受一组数据,CX--接受数目
Receive_Group	PROC	NEAR	
		LEA	DI,Recieve_buffer
Receive_Group1: 	
		CALL	Receive_Byte	
		STOSB		
		LOOP	Receive_Group1	
		RET		
Receive_Group	ENDP		
;接受一个字节
Receive_Byte	PROC	NEAR	
		MOV	DX,CTL_ADDR	
Receive_Byte1:
		;CALL	Adjust_Step	
		CALL	Display8
		IN	AL,DX	;读入状态
		TEST	AL,2	
		JNZ	HAS	;有数据吗？
		;JMP	Receive_Byte1
		;===================================================
		CMP	bNeedDisplay,0 ;相等则跳转
		JZ	Receive_Byte1
		MOV	bNeedDisplay,0	
		CALL	Adjust_Step
		CMP	clickRunStop,0
		JNZ	AGAIN
		CLI	
		JMP	AGAIN
AGAIN:		LEA	SI,buffer
		CALL	DisPlay8
		CALL    DisplayBuffer
		JMP	Receive_Byte1
		;====================================================
HAS:		MOV	DX,DATA_ADDR		;有
		IN	AL,DX	
		RET		
Receive_Byte	ENDP		
;发送一组数据,CX--发送数目
Send_Group	PROC	NEAR
		LEA	SI,Send_Buffer	
Send_Group1:	LODSB		
		CALL	SendByte	
		LOOP	Send_Group1
		RET		
Send_Group	ENDP		
;发送一个字节
Sendbyte	PROC	NEAR	
		PUSH	AX	
		MOV	DX,CTL_ADDR	;读入状态
Sendbyte1:	
		IN	AL,DX	
		TEST	AL,1	
		JZ	Sendbyte1	;允许数据发送吗？
		POP	AX	;发送
		MOV	DX,DATA_ADDR	
		OUT	DX,AL	
		RET		
Sendbyte		ENDP		
;延时init时使用
DLTIME	PROC	NEAR	
		MOV	CX,10	
		LOOP	$	
		RET		
DLTIME	ENDP		

WriIntver	PROC	NEAR
		PUSH	ES
		MOV	AX,0
		MOV	ES,AX
		MOV	DI,20H
		LEA	AX,TIMER0
		STOSW
		MOV	AX,CS
		STOSW
		POP	ES
		RET
WriIntver	ENDP

InitDisplay PROC	NEAR
		;转向
		PUSH	ES
		PUSH	DI
		PUSH	SI
		PUSH	CX
		PUSH	DS
	;	POP	ES
        	LEA	SI,Zhuan
		MOV	AL,0			;A-起始显示行地址，第2行
		MOV	AH,0			;B-起始显示列地址，第32列，以下同
		CALL	WordDISL		;左半屏，显示一个字子程序
		LEA	SI,Xiang
		MOV	AL,0
		MOV	AH,16
		CALL	WordDISL
		
		LEA	SI,Zero
		MOV	AL,0
		MOV	AH,48
		CALL	ByteDisL
		
		;定时
		LEA	SI,Ding		
		MOV	AL,0			;A-起始显示行地址，第6行
		MOV	AH,0			;B-起始显示列地址，第32列，以下同
		CALL	WordDISR		;左半屏，显示一个字子程序
		LEA	SI,Shi
		MOV	AL,0
		MOV	AH,16
		CALL	WordDISR
	
		LEA	SI,Zero
		MOV	AL,0
		MOV	AH,48
		CALL	ByteDISR
		
		;速度
		LEA	SI,Su
		MOV	AL,2			;A-起始显示行地址，第2行
		MOV	AH,0			;B-起始显示列地址，第32列，以下同
		CALL	WordDISL		;左半屏，显示一个字子程序
		LEA	SI,Du
		MOV	AL,2
		MOV	AH,16
		CALL	WordDISL
	
		LEA	SI,Five
		MOV	AL,2
		MOV	AH,48
		CALL	ByteDisL
		
		;状态
		LEA	SI,Zhuang		
		MOV	AL,2			;A-起始显示行地址，第6行
		MOV	AH,0			;B-起始显示列地址，第32列，以下同
		CALL	WordDISR		;左半屏，显示一个字子程序
		LEA	SI,Tai
		MOV	AL,2
		MOV	AH,16
		CALL	WordDISR
	
		LEA	SI,Zero
		MOV	AL,2
		MOV	AH,48
		CALL	ByteDISR
		
		;计数
		LEA	SI,Ji
		MOV	AL,4			;A-起始显示行地址，第2行
		MOV	AH,48			;B-起始显示列地址，第32列，以下同
		CALL	WordDISL		;左半屏，显示一个字子程序
		LEA	SI,Shu
		MOV	AL,4
		MOV	AH,0
		CALL	WordDISR
		
		;数字
		LEA	SI,Zero
		MOV	AL,6			
		MOV	AH,48			
		CALL	ByteDISL		
		LEA	SI,Number
		MOV	AL,6
		MOV	AH,56		
		CALL	ByteDISL
		LEA	SI,Zero
		MOV	AL,6
		MOV	AH,0
		CALL	ByteDISR
		LEA	SI,Zero		
		MOV	AL,6
		MOV	AH,8
		CALL	ByteDISR
	
		POP     DS
		POP	CX
		POP	SI
		POP	DI
		POP	ES
		RET
InitDisplay     ENDP

DisplayBuffer	PROC  NEAR
		;转向
		PUSH	ES
		PUSH	DI
		PUSH	SI
		PUSH	CX
		PUSH	DS	
        	LEA	SI,Zhuan
		MOV	AL,0			;A-起始显示行地址，第2行
		MOV	AH,0			;B-起始显示列地址，第32列，以下同
		CALL	WordDISL		;左半屏，显示一个字子程序
		LEA	SI,Xiang
		MOV	AL,0
		MOV	AH,16
		CALL	WordDISL
		
		MOV AL,buffer+7
		CMP AL,1
		JZ J0
		LEA	SI,Zero
		JMP	J01
J0:		LEA SI,One
J01:		MOV	AL,0
		MOV	AH,48
		CALL	ByteDisL
		
		;定时
		LEA	SI,Ding		
		MOV	AL,0			;A-起始显示行地址，第6行
		MOV	AH,0			;B-起始显示列地址，第32列，以下同
		CALL	WordDISR		;左半屏，显示一个字子程序
		LEA	SI,Shi
		MOV	AL,0
		MOV	AH,16
		CALL	WordDISR
	
		MOV AL,buffer+6	
		CMP AL,0
		JNZ J1
		LEA	SI,Zero
		JMP    J11
J1:		LEA SI,One
J11:		MOV	AL,0
		MOV	AH,48
		CALL	ByteDisR	
		
		;状态
		LEA	SI,Zhuang		
		MOV	AL,2			;A-起始显示行地址，第6行
		MOV	AH,0			;B-起始显示列地址，第32列，以下同
		CALL	WordDISR		;左半屏，显示一个字子程序
		LEA	SI,Tai
		MOV	AL,2
		MOV	AH,16
		CALL	WordDISR
	
		MOV AL,buffer+4	
		CMP	 AL,0
		JNZ 	J3
		LEA	SI,Zero
		JMP	J31
J3:		LEA 	SI,One
J31:		MOV	AL,2
		MOV	AH,48
		CALL	ByteDisR
		
		;速度
		LEA	SI,Su
		MOV	AL,2			;A-起始显示行地址，第2行
		MOV	AH,0			;B-起始显示列地址，第32列，以下同
		CALL	WordDISL		;左半屏，显示一个字子程序
		LEA	SI,Du
		MOV	AL,2
		MOV	AH,16
		CALL	WordDISL
	
		XOR 	AH,AH
		MOV 	AL,buffer+5
		MOV     BX,16
		MUL	BX		
		LEA	SI,Number
		ADD	SI,AX
		MOV	AL,2
		MOV	AH,48
		CALL	ByteDISL
	
				
		;计数
		LEA	SI,Ji
		MOV	AL,4			;A-起始显示行地址，第2行
		MOV	AH,48			;B-起始显示列地址，第32列，以下同
		CALL	WordDISL		;左半屏，显示一个字子程序
		LEA	SI,Shu
		MOV	AL,4
		MOV	AH,0
		CALL	WordDISR
	
	
		XOR AH,AH
		MOV 	AL,buffer+3
		MOV     BX,16
		MUL	BX		
		LEA	SI,Number
		ADD	SI,AX
		MOV	AL,6			
		MOV	AH,48			
		CALL	ByteDISL
		
		XOR	AH,AH
		MOV 	AL,buffer+2
		MOV     BX,16
		MUL	BX		
		LEA	SI,Number
		ADD	SI,AX
		MOV	AL,6
		MOV	AH,56		
		CALL	ByteDISL
		
		XOR 	AH,AH
		MOV 	AL,buffer+1
		MOV     BX,16
		MUL	BX		
		LEA	SI,Number
		ADD	SI,AX
		MOV	AL,6
		MOV	AH,0
		CALL	ByteDISR
		
		XOR	AH,AH
		MOV 	AL,buffer
		MOV     BX,16
		MUL	BX		
		LEA	SI,Number
		ADD	SI,AX
		MOV	AL,6
		MOV	AH,8
		CALL	ByteDISR
	
		POP     DS
		POP	CX
		POP	SI
		POP	DI
		POP	ES	
		RET
DisplayBuffer   ENDP
;延时程序
DelayTime	PROC	NEAR
		PUSH    CX
		MOV	CX,0
		LOOP	$
		LOOP	$
		POP     CX
		RET
DelayTime	ENDP
	
;液晶初始化	
LCD_INIT	PROC	NEAR
		MOV	AL,3EH	 		;初始化左半屏，关显示
		CALL	WRComL			;写指令子程序
		MOV	AL,FirstLine		;设置起始显示行，第0行
		CALL	WRComL
		MOV	AL,3EH	 		;初始化右半屏，关显示
		CALL	WRComR			;写指令子程序
		MOV	AL,FirstLine		;设置起始显示行，第0行
		CALL	WRComR
		CALL	LCDClear		;清屏
		MOV	AL,3FH			;开显示
		CALL	WRComL
		MOV	AL,3FH			;开显示
		CALL	WRComR
		RET
LCD_INIT	ENDP
;清屏
LCDClear	PROC	NEAR
;清左半屏
		MOV	AL,0			;起始行，第0行
		MOV	AH,0			;起始列，第0列
LCDClearL1:	PUSH	AX
		MOV	CX,64
		CALL	SETXYL			;设置起始显示行列地址
LCDClearL2:	MOV	AL,0
		CALL	WRDATAL
		LOOP	LCDClearL2
		POP	AX
		INC	AX
		CMP	AL,8			;共8行
		JNZ	LCDClearL1	
		;清右半屏
		MOV	AL,0			;起始行，第0行
		MOV	AH,0			;起始列，第0列
LCDClearR1:	PUSH	AX
		MOV	CX,64
		CALL	SETXYR			;设置起始显示行列地址
LCDClearR2:	XOR	AL,AL
		CALL	WRDATAR
		LOOP	LCDClearR2		
		POP	AX
		INC	AL
		CMP	AL,8			;共8行
		JNZ	LCDClearR1
		RET
LCDClear	ENDP

;***************************************
;显示字体，显示一个数据要占用X行两行位置
;***************************************
;左半屏显示一个字节/字：AL-起始显示行序数X(0-7)；AH-起始显示列序数Y(0-63)；SI-显示字数据首地址
ByteDisL	PROC	NEAR
		MOV	CX,8			;显示8个字节数据，用于显示一个英文/符号
		CALL	DispL
		RET
ByteDisL	ENDP
		
WordDisL	PROC	NEAR
		MOV	CX,16			;显示16字节数据，用于显示一个汉字
		CALL	DispL
		RET
WordDisL	ENDP

DispL		PROC	NEAR
		PUSH	AX
		PUSH	CX
		CALL	SETXYL			;设置起始显示行列地址
		CALL	DisplayL		;显示上半行数据
		POP	CX
		POP	AX
		INC	AL
		CALL	SETXYL			;设置起始显示行列地址
		CALL	DisplayL		;显示下半行数据
		RET	
DispL		ENDP

;右半屏显示一个字节/字：AL-起始显示行序数X(0-7)；AH-起始显示列序数Y(0-63)；SI-显示字数据首地址
ByteDisR	PROC	ENAR
		MOV	CX,8			;显示8个字节数据，用于显示一个英文/符号
		CALL	DispR
		RET
ByteDisR	ENDP
		
WordDisR	PROC	NEAR
		MOV	CX,16			;显示16字节数据，用于显示一个汉字
		CALL	DispR
		RET
WordDisR	ENDP
		
DispR		PROC	NEAR
		PUSH	AX
		PUSH	CX
		CALL	SETXYR			;设置起始显示行列地址
		CALL	DisplayR		;显示上半行数据
		POP	CX
		POP	AX
		INC	AL
		CALL	SETXYR			;设置起始显示行列地址
		CALL	DisplayR		;显示下半行数据
		RET	
DispR		ENDP

;***************************************
;显示图形		
;***************************************
;显示左半屏一行图形,AL-X起始行序数(0-7)，AH-Y起始列地址序数(0-63)
LineDisL	PROC	NEAR
		MOV	CX,64		
		CALL	SETXYL			;设置起始显示行列
		CALL	DisplayL		;显示数据
		RET
LineDisL	ENDP		
;显示右半屏一行图形,AL-X起始行地址序数(0-7)，AH-Y起始列地址序数(0-63)
LineDisR	PROC	NEAR
		MOV	CX,64
		CALL	SETXYR			;设置起始显示行列
		CALL	DisplayR		;显示数据
		RET		
LineDisR	ENDP

;***************************************
;基本控制		
;***************************************
;显示左半屏数据，R7-显示数据个数
DisplayL	PROC	NEAR
		LODSB
		CALL	WRDataL			;写左半屏数据
		LOOP	DisplayL
		RET
DisplayL	ENDP

;显示右半屏数据，R7-显示数据个数
DisplayR	PROC	NEAR
		LODSB
		CALL	WRDataR			;写左半屏数据
		LOOP	DisplayR
		RET
DisplayR	ENDP

;设置左半屏起始显示行列地址,AL-X起始行序数(0-7)，AH-Y起始列序数(0-63)
SETXYL		PROC	NEAR
		OR	AL,X			;行地址=行序数+行基址
		CALL	WRComL
		MOV	AL,AH
		OR	AL,Y			;列地址=列序数+列基址
		CALL	WRComL
		RET
SETXYL		ENDP

;设置右半屏起始显示行列地址,AL-X起始行序数(0-7)，AH-Y起始列序数(0-63)
SETXYR		PROC	NEAR
		OR	AL,X			;行地址=行序数+行基址
		CALL	WRComR
		MOV	AL,AH
		OR	AL,Y			;列地址=列序数+列基址
		CALL	WRComR
		RET
SETXYR		ENDP

;写左半屏控制指令，A-写入指令
WRComL		PROC	NEAR
		MOV	DX,WR_COM_AD_L	
		OUT	DX,AL
WRComL1:	MOV	DX,RD_BUSY_AD
		IN	AL,DX
		TEST	AL,80H			;检查液晶显示是否处于忙状态
		JNZ	WRComL1
		RET
WRComL		ENDP


;写右半屏控制指令，A-写入指令
WRComR		PROC	NEAR
		MOV	DX,WR_COM_AD_R
		OUT	DX,AL
WRComR1:	MOV	DX,RD_BUSY_AD
		IN	AL,DX
		TEST	AL,80H			;检查液晶显示是否处于忙状态
		JNZ	WRComR1
		RET	
WRComR		ENDP

;写左半屏数据，A-写入数据	
WRDataL		PROC	NEAR
		MOV	DX,WR_DATA_AD_L
		OUT	DX,AL
WRDataL1:	MOV	DX,RD_BUSY_AD
		IN	AL,DX
		TEST	AL,80H			;检查液晶显示是否处于忙状态
		JNZ	WRDataL1
		RET	
WRDataL		ENDP


;写右半屏数据，A-写入数据	
WRDataR		PROC	NEAR
		MOV	DX,WR_DATA_AD_R
		OUT	DX,AL
WRDataR1:	MOV	DX,RD_BUSY_AD
		IN	AL,DX
		TEST	AL,80H			;检查液晶显示是否处于忙状态
		JNZ	WRDataR1
		RET
WRDataR		ENDP
		
		END	START


		




