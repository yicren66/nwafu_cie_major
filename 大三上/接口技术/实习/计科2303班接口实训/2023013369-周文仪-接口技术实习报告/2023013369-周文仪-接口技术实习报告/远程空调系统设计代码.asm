.MODEL	TINY	
EXTRN	InitKeyDisplay:NEAR, GetKeyA:NEAR, DisPlay8:NEAR

; 硬件端口定义
IO8259_0	EQU	0250H	
IO8259_1	EQU	0251H	
Con_8253	EQU	0263H	
T0_8253	EQU	0260H	
T1_8253	EQU	0261H		; 8253计数器1
IO8255_Con	EQU	0273H
IO8255_PA	EQU	0270H	; 8255 PA口
IO8255_PC	EQU	0272H

; 液晶控制端口
WR_COM_AD_L	EQU	0234H	;写左半屏指令地址
WR_COM_AD_R	EQU	0230H	;写右半屏指令地址
WR_DATA_AD_L	EQU	0236H	;写左半屏数据地址
WR_DATA_AD_R	EQU	0232H	;写右半屏数据地址
RD_BUSY_AD	EQU	0231H	;查忙地址

X		EQU	0B8H	;起始显示行基址
Y		EQU	040H	;起始显示列基址

	.STACK	256
	
	.DATA		
StepControl	DB	0
buffer	DB	8 DUP(0)
SpeedNo	DB	0
StepDelay	DB	0
StartStepDelay	DB	0
StartStepDelay1 DB	0
bFirst	DB	0
bClockwise	DB	0
bNeedDisplay	DB	0
StepCount	DW	0
BeepTimer	DB	0		; 蜂鸣器计时器
LedState	DB	0		; LED状态

; 速度对应延时表
StepDelayTab:	DB	250,125,83,62,50,42,36,32,28,25,22,21

; 16x16汉字字模 

; "速"字 - 16x16点阵
Su DB 040H,040H,042H,0CCH,0H,04H,0F4H,094H,094H,0FFH,094H,094H,0F4H,04H,0H,0H
   DB 0H,040H,020H,01FH,020H,048H,044H,042H,041H,05FH,041H,042H,044H,048H,040H,0H

; "度"字 - 16x16点阵
Du DB 0H,0H,0FCH,024H,024H,024H,0FCH,025H,026H,024H,0FCH,024H,024H,024H,04H,0H
   DB 040H,030H,08FH,080H,084H,04CH,055H,025H,025H,025H,055H,04CH,080H,080H,080H,0H

; "："冒号 - 16x16点阵
Colon DB 0H,0H,0H,0H,0H,0H,0H,0H,060H,060H,0H,0H,0H,0H,0H,0H
      DB 0H,0H,0H,0H,0H,0H,0H,0H,06H,06H,0H,0H,0H,0H,0H,0H

; 0-11，16x16点阵）
Zero:
DB 000H,0E0H,010H,008H,008H,010H,0E0H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,00FH,010H,020H,020H,010H,00FH,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
One:
DB 000H,000H,010H,010H,0F8H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,000H,020H,020H,03FH,020H,020H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
Two:
DB 000H,070H,008H,008H,008H,008H,0F0H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,030H,028H,024H,022H,021H,030H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
Three:
DB 000H,030H,008H,008H,008H,088H,070H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,018H,020H,021H,021H,022H,01CH,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
Four:
DB 000H,000H,080H,040H,030H,0F8H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,006H,005H,024H,024H,03FH,024H,024H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
Five:
DB 000H,0F8H,088H,088H,088H,008H,008H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,019H,020H,020H,020H,011H,00EH,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
Six:
DB 000H,0E0H,010H,088H,088H,090H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,00FH,011H,020H,020H,020H,01FH,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
Seven:
DB 000H,018H,008H,008H,088H,068H,018H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,000H,000H,03EH,001H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
Eight:
DB 000H,070H,088H,008H,008H,088H,070H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,01CH,022H,021H,021H,022H,01CH,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
Nine:
DB 000H,0F0H,008H,008H,008H,010H,0E0H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,001H,012H,022H,022H,011H,00FH,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
Ten:
DB 000H,000H,080H,080H,080H,080H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,019H,024H,022H,022H,022H,03FH,020H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏
Eleven:
DB 000H,008H,0F8H,000H,080H,080H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 上半屏
DB 000H,03FH,011H,020H,020H,011H,00EH,000H,000H,000H,000H,000H,000H,000H,000H,000H	; 下半屏

	.CODE		

; 主程序入口
START:	
	MOV  	AX,@DATA	
	MOV	DS,AX	
	MOV	ES,AX	
	NOP		

	; 初始化
	CALL	InitKeyDisplay
	CALL	LCD_INIT		;初始化液晶显示
	
	MOV	bFirst,1		;标记首次未转动
	MOV	bClockwise,1	;默认顺时针
	MOV	StepControl,33H	;电机初始控制字
	MOV	SpeedNo,5		;默认5级速度
	MOV	buffer+5,5		;数码管第5位同步速度
	MOV	BeepTimer,0		;初始化蜂鸣器计时器
	MOV	LedState,0		;初始化LED状态为灭

	; 初始化外设
	CALL	Init8255		;初始化8255（PA口控制LED/蜂鸣器，PC口控制电机）
	CALL	Init8253		;初始化8253（定时器0用于电机，定时器1用于蜂鸣器）
	CALL	Init8259		;初始化8259（中断控制器）
	CALL	WriIntver		;写入中断向量（TIMER0）
	
	; 初始化显示缓冲区
	MOV	buffer,0		;步数个位
	MOV	buffer+1,0		;步数十位
	MOV	buffer+2,0		;步数百位
	MOV	buffer+3,0		;步数千位
	MOV	buffer+4,010H	;功能位
	MOV	buffer+6,010H	;功能位
	MOV	buffer+7,0		;方向显示（0=顺时针）

	;速度：数字
	CALL	DisplaySpeedText

; 显示+按键处理
STAR2:	
	LEA	SI,buffer	
	CALL	DisPlay8		;更新数码管显示

STAR3:	
	CALL	GetKeyA			;读取按键（返回AL，JB=有按键）
	JB	STAR5			;有按键则跳转处理
	
	; 检查蜂鸣器计时
	CMP	BeepTimer,0
	JZ	STAR3_1
	DEC	BeepTimer
	JNZ	STAR3_1
	; 蜂鸣器时间到，关闭蜂鸣器和LED
	MOV	AL,0FFH		; 关闭所有LED和蜂鸣器
	MOV	DX,IO8255_PA
	OUT	DX,AL
	MOV	LedState,0
	
STAR3_1:
	; 无按键时，检查是否需要更新显示
	CMP	bNeedDisplay,0	
	JZ	STAR3			;无需更新则等待
	MOV	bNeedDisplay,0	;清零标记
	CALL	Adjust_Step		;更新步数显示
	JMP	STAR2			;回到显示循环

; 按键处理逻辑
STAR5:	
	CLI						;关中断
	CMP	AL,10				;判断是否为数字键（0-9）
	JNB	STAR1				;非数字键则跳功能键处理
	
	; 数字键：设置转动步数
	MOV	AH,buffer+2	
	MOV	buffer+3,AH	
	MOV	AH,buffer+1	
	MOV	buffer+2,AH	
	MOV	AH,buffer	
	MOV	buffer+1,AH	
	MOV	buffer,AL			;新数字存入个位
	JMP	STAR2				;回到显示

; 10=方向，11=加速，12=减速，13=启动
STAR1:	
	CMP	AL,14				;仅处理10-13号功能键
	JNB	STAR2				;超出则返回
	
	; 功能键跳转表
	LEA	SI,DriverTab	
	SUB	AL,10				;功能键编号转偏移（0-3）
	SHL	AL,1				;转为字偏移
	XOR	AH,AH	
	MOV	BX,AX	
	JMP	[SI+BX]				;跳转到对应功能

; 功能键跳转表（DW=字地址）
DriverTab:	
	DW	Direction		;10号键：切换方向
	DW	Speed_up		;11号键：提高转速
	DW	Speed_Down		;12号键：降低转速
	DW	Exec	    	;13号键：启动转动

; 切换转动方向
Direction:	
	CMP	bClockwise,0	
	JZ	Clockwise			;当前逆时针→切顺时针
	
	; 切为逆时针
	MOV	bClockwise,0	
	MOV	buffer+7,1			;显示缓冲区标记为1
AntiClockwise:	
	CMP	bFirst,0			
	JZ	AntiClockwise1		;非首次转动→更新控制字
	MOV	StepControl,91H		;首次逆时针初始控制字
	JMP	Direction1	
AntiClockwise1:	
	MOV	AL,StepControl	
	ROR	AL,2					;控制字右移（适配逆时针）
	MOV	StepControl,AL	
	JMP	Direction1	

; 切为顺时针
Clockwise:	
	MOV	bClockwise,1	
	MOV	buffer+7,0			;显示缓冲区标记为0
	CMP	bFirst,0			
	JZ	Clockwise1			
	MOV	StepControl,33H		;首次顺时针初始控制字
	JMP	Direction1	
Clockwise1:	
	MOV	AL,StepControl	
	ROL	AL,2					;控制字左移（适配顺时针）
	MOV	StepControl,AL	
Direction1:	
	JMP	STAR2					;返回主循环

;提高转速（加速）
Speed_up:	
	MOV	AL,SpeedNo	
	CMP	AL,11				;最大速度等级11
	JZ	Speed_up2			;已到最大则不调整
	INC	AL						;速度等级+1
	MOV	SpeedNo,AL	
	MOV	buffer+5,AL			;更新数码管显示
	CALL	UpdateSpeedDisplay	;更新液晶速度显示
Speed_up2:	
	JMP	STAR2					;返回主循环

; 功能3：降低转速（减速）
Speed_Down:	
	MOV	AL,SpeedNo	
	CMP	AL,0					;最小速度等级0
	JZ	Speed_Down1			;已到最小则不调整
	DEC	AL						;速度等级-1
	MOV	SpeedNo,AL	
	MOV	buffer+5,AL			;更新数码管显示
	CALL	UpdateSpeedDisplay	;更新液晶速度显示
Speed_Down1:	
	JMP	STAR2					;返回主循环

; 功能4：启动步进电机转动 
Exec:	
	; 启动蜂鸣器和LED
	CALL	StartBeepLed
	
	MOV	bFirst,0				;标记非首次转动
	CALL	TakeStepCount		;读取显示缓冲区的步数→StepCount
	
	; 读取当前速度对应的延时常数
	LEA	BX,StepDelayTab	
	MOV	AL,SpeedNo	
	XLAT						;查表获取延时值
	MOV	StepDelay,AL			;保存单步延时
	
	; 启动延时渐变
	CMP	AL,50					
	JNB	Exec1					
	MOV	AL,50					
Exec1:	
	MOV	StartStepDelay,AL
	MOV	StartStepDelay1,AL
	STI							;开中断
	JMP	STAR2					;返回主循环

; 启动蜂鸣器和LED 
StartBeepLed	PROC	NEAR
	PUSH	AX
	PUSH	DX
	
	; 打开LED（假设PA0控制LED，低电平点亮）
	MOV	AL,0FEH			; PA0=0（点亮LED），其他位=1
	MOV	DX,IO8255_PA
	OUT	DX,AL
	MOV	LedState,1		; 记录LED状态
	
	; 启动蜂鸣器（假设PA1控制蜂鸣器，低电平响）
	; 注意：这里直接控制蜂鸣器，0.3秒后由主循环关闭
	MOV	AL,0FCH			; PA0=0（LED亮），PA1=0（蜂鸣器响）
	OUT	DX,AL
	
	; 设置蜂鸣器计时器（0.3秒）
	; 假设定时器中断频率为100Hz（10ms一次），则0.3秒需要30次
	MOV	BeepTimer,30
	
	; 初始化8253计数器1用于蜂鸣器定时
	; 这里使用软件定时，由主循环检测BeepTimer
	
	POP	DX
	POP	AX
	RET
StartBeepLed	ENDP

; 定时器0中断服务程序（电机转动核心）
TIMER0:	
	PUSH	AX		;保护寄存器
	PUSH	DX		

	; 启动延时渐变（从慢到快）
	DEC	StartStepDelay	
	JNZ	TIMER0_1				;延时未到则跳过本次转动
	MOV	AL,StartStepDelay1
	CMP	AL,StepDelay			
	JZ	TIMER0_2				;已到目标延时则不调整
	DEC	AL						;渐变加速
	MOV	StartStepDelay1,AL
TIMER0_2:	
	MOV	StartStepDelay,AL		;重置延时计数器

	; 输出控制字到8255 PC口（驱动电机）
	MOV	AL,StepControl	
	MOV	DX,IO8255_PC	
	OUT	DX,AL					;控制字输出
	
	; 根据方向更新下一次控制字
	CMP	bClockwise,0			
	JNZ	TIMER0_3				;顺时针→左移
	ROR	AL,1					;逆时针→右移
	JMP	TIMER0_4	
TIMER0_3:	
	ROL	AL,1					;顺时针→左移
TIMER0_4:	
	MOV	StepControl,AL			;保存新控制字

	; 步数计数（减到0则停止）
	CMP	StepCount,0			
	JZ	TIMER0_1				;步数为0则不更新
	MOV	bNeedDisplay,1			;标记需要更新显示
	DEC	StepCount				;剩余步数-1

; 中断结束处理
TIMER0_1:	
	MOV	DX,IO8259_0	
	MOV	AL,20H	
	OUT	DX,AL					;发送EOI中断结束信号
	POP	DX		;恢复寄存器
	POP	AX	
	IRET							;中断返回

;更新步数显示
Adjust_Step	PROC	NEAR	
	MOV	CX,4					;四位数字（个位到千位）
	LEA	DI,buffer				
	CLD							;正向存储
	MOV	AX,StepCount			;剩余步数
	MOV	BX,10					;除数（十进制）
Adjust_Step1:	
	XOR	DX,DX					
	DIV	BX						;AX=商，DX=余数
	XCHG	AX,DX				
	STOSB						;余数存入显示缓冲区
	MOV	AX,DX					
	LOOP	Adjust_Step1			
	RET		
Adjust_Step	ENDP		

;  辅助函数：读取显示缓冲区的步数 
TakeStepCount	PROC	NEAR	
	; 计算buffer[0-3]的四位数值→StepCount
	MOV	AL,buffer+3	;千位
	MOV	BX,10	
	MUL	BL					
	ADD	AL,buffer+2	;百位
	MUL	BL					
	ADD	AL,buffer+1	;十位
	MUL	BL					
	ADD	AL,buffer	;个位
	ADC	AH,0					
	MOV	StepCount,AX			;存入步数寄存器
	RET		
TakeStepCount	ENDP		

; 初始化8255（PA口控制LED/蜂鸣器，PC口控制电机） 
Init8255	PROC	NEAR	
	MOV	DX,IO8255_Con	
	; 模式0：PA输出，PB输入，PC输出
	MOV	AL,81H			;10000001B：PA方式0输出，PB方式0输入，PC方式0输出
	OUT	DX,AL			
	; 初始化PA口（LED和蜂鸣器全部关闭）
	MOV	DX,IO8255_PA	
	MOV	AL,0FFH			;全1，全部关闭
	OUT	DX,AL			
	; 初始化PC口（电机控制口）
	MOV	DX,IO8255_PC	
	MOV	AL,0FFH			;初始值（电机静止）
	OUT	DX,AL			
	RET		
Init8255	ENDP		

; 初始化8253（定时器0用于电机，定时器1用于蜂鸣器） 
Init8253	PROC	NEAR	
	; 初始化计数器0（用于电机定时中断）
	MOV	DX,Con_8253	
	MOV	AL,35H			;计数器0：模式2，二进制，低8+高8位
	OUT	DX,AL			
	MOV	DX,T0_8253	
	MOV	AL,10H			;低8位初值
	OUT	DX,AL			
	MOV	AL,02H			;高8位初值
	OUT	DX,AL			;CLK0分频：210→中断频率≈952Hz
	
	; 初始化计数器1（用于蜂鸣器定时，可选）
	MOV	DX,Con_8253
	MOV	AL,76H			;计数器1：模式3，方波发生器，二进制
	OUT	DX,AL
	MOV	DX,T1_8253
	MOV	AL,00H			;低8位初值
	OUT	DX,AL
	MOV	AL,04H			;高8位初值（分频值）
	OUT	DX,AL
	
	RET		
Init8253	ENDP		

; 初始化8259（中断控制器） 
Init8259	PROC	NEAR	
	MOV	DX,IO8259_0	
	MOV	AL,13H			;ICW1：边沿触发，单片，需要ICW4
	OUT	DX,AL			
	MOV	DX,IO8259_1	
	MOV	AL,08H			;ICW2：中断向量基址08H
	OUT	DX,AL			
	MOV	AL,09H			;ICW4：8086模式，自动EOI
	OUT	DX,AL			
	MOV	AL,0FEH			;OCW1：仅开启IR0中断
	OUT	DX,AL			
	RET		
Init8259	ENDP		

;  写入中断向量（TIMER0→08H中断） 
WriIntver	PROC	NEAR	
	PUSH	ES			
	MOV	AX,0			;ES=0（中断向量表段地址）
	MOV	ES,AX			
	MOV	DI,20H			;08H中断向量偏移=08H*4=20H
	LEA	AX,TIMER0		;中断服务程序偏移地址
	STOSW				
	MOV	AX,CS			;中断服务程序段地址（TINY模式=CS）
	STOSW				
	POP	ES			
	RET		
WriIntver	ENDP		

; 液晶显示

; 液晶初始化
LCD_INIT	PROC	NEAR
	; 左半屏初始化
	MOV	AL,3EH	 		;关显示
	CALL	WRComL
	CALL	DelayShort
	MOV	AL,0B8H			;设置起始行0
	CALL	WRComL
	CALL	DelayShort
	MOV	AL,040H			;设置起始列0
	CALL	WRComL
	CALL	DelayShort
	
	CALL	LCDClear		;清屏
	
	MOV	AL,3FH			;开显示
	CALL	WRComL
	CALL	DelayShort
	RET
LCD_INIT	ENDP

; 短延时函数
DelayShort	PROC	NEAR
	PUSH	CX
	MOV	CX,00FFH
DelayShort1:
	LOOP	DelayShort1
	POP	CX
	RET
DelayShort	ENDP

; 清屏
LCDClear	PROC	NEAR
	MOV	AL,0			;起始行0
	MOV	AH,0			;起始列0
LCDClearL1:	
	PUSH	AX
	MOV	CX,64			;一行64列
	CALL	SETXYL
	CALL	DelayShort
LCDClearL2:	
	MOV	AL,0			;写0清屏
	CALL	WRDataL
	CALL	DelayShort
	LOOP	LCDClearL2
	POP	AX
	INC	AL
	CMP	AL,8			;共8行
	JNZ	LCDClearL1
	RET
LCDClear	ENDP

; 显示"速度："文字和数字
DisplaySpeedText PROC NEAR
	PUSH	AX
	PUSH	SI
	PUSH	CX
	
	; 显示"速"字（行0，列0-15）
	LEA	SI,Su
	MOV	AL,0			;第0行
	MOV	AH,0			;第0列
	CALL	DisplayHanzi16
	CALL	DelayShort
	
	; 显示"度"字（行0，列16-31）
	LEA	SI,Du
	MOV	AL,0			;第0行
	MOV	AH,16			;第16列
	CALL	DisplayHanzi16
	CALL	DelayShort
	
	; 显示"："冒号（行0，列32-47）
	LEA	SI,Colon
	MOV	AL,0			;第0行
	MOV	AH,32			;第32列
	CALL	DisplayHanzi16
	CALL	DelayShort
	
	; 显示当前速度数字（行0，列48-63）
	CALL	UpdateSpeedDisplay
	CALL	DelayShort
	
	POP	CX
	POP	SI
	POP	AX
	RET
DisplaySpeedText ENDP

; 显示16x16汉字/数字
DisplayHanzi16 PROC NEAR
	PUSH	CX
	
	; 显示上半部分16字节（第0行）
	MOV	CX,16
	CALL	SETXYL
	CALL	DelayShort
	
DisplayHanziUpper:
	LODSB			; 从SI读取1字节
	CALL	WRDataL
	CALL	DelayShort
	LOOP	DisplayHanziUpper
	
	; 显示下半部分16字节（第1行）
	POP	CX			
	PUSH	AX		
	
	; 设置到下一行（行号+1）
	MOV	AL,1		; 第1行
	MOV	AH,AH		; 保持原列号
	CALL	SETXYL
	CALL	DelayShort
	
	MOV	CX,16
DisplayHanziLower:
	LODSB			; 从SI读取1字节
	CALL	WRDataL
	CALL	DelayShort
	LOOP	DisplayHanziLower
	
	POP	AX		
	RET
DisplayHanzi16 ENDP

; 更新速度数字显示
UpdateSpeedDisplay PROC NEAR
	PUSH	AX
	PUSH	SI
	
	; 根据SpeedNo选择对应数字字模
	MOV	AL,SpeedNo
	CMP	AL,0
	JZ	DispZero
	CMP	AL,1
	JZ	DispOne
	CMP	AL,2
	JZ	DispTwo
	CMP	AL,3
	JZ	DispThree
	CMP	AL,4
	JZ	DispFour
	CMP	AL,5
	JZ	DispFive
	CMP	AL,6
	JZ	DispSix
	CMP	AL,7
	JZ	DispSeven
	CMP	AL,8
	JZ	DispEight
	CMP	AL,9
	JZ	DispNine
	CMP	AL,10
	JZ	DispTen
	CMP	AL,11
	JZ	DispEleven

; 数字0
DispZero:
	LEA	SI,Zero
	JMP	DispNum
; 数字1
DispOne:
	LEA	SI,One
	JMP	DispNum
; 数字2
DispTwo:
	LEA	SI,Two
	JMP	DispNum
; 数字3
DispThree:
	LEA	SI,Three
	JMP	DispNum
; 数字4
DispFour:
	LEA	SI,Four
	JMP	DispNum
; 数字5
DispFive:
	LEA	SI,Five
	JMP	DispNum
; 数字6
DispSix:
	LEA	SI,Six
	JMP	DispNum
; 数字7
DispSeven:
	LEA	SI,Seven
	JMP	DispNum
; 数字8
DispEight:
	LEA	SI,Eight
	JMP	DispNum
; 数字9
DispNine:
	LEA	SI,Nine
	JMP	DispNum
; 数字10
DispTen:
	LEA	SI,Ten
	JMP	DispNum
; 数字11
DispEleven:
	LEA	SI,Eleven

; 显示选中的数字
DispNum:
	MOV	AL,0		; 第0行
	MOV	AH,48		; 第48列
	CALL	DisplayHanzi16
	
	POP	SI
	POP	AX
	RET
UpdateSpeedDisplay ENDP

; 设置左半屏起始行列地址
SETXYL	PROC	NEAR
	PUSH	AX
	MOV	AL,AL
	AND	AL,07H		; 确保行号在0-7范围内
	OR	AL,0B8H		; 行地址 = 行序数 + 行基址（0B8H）
	CALL	WRComL
	CALL	DelayShort
	MOV	AL,AH
	AND	AL,03FH		; 确保列号在0-63范围内
	OR	AL,040H		; 列地址 = 列序数 + 列基址（040H）
	CALL	WRComL
	CALL	DelayShort
	POP	AX
	RET
SETXYL	ENDP

; 写左半屏控制指令
WRComL	PROC	NEAR
	PUSH	DX
	MOV	DX,WR_COM_AD_L	
	OUT	DX,AL
WRComL1:	
	MOV	DX,RD_BUSY_AD
	IN	AL,DX
	TEST	AL,80H		; 检查忙状态（BIT7=1忙）
	JNZ	WRComL1		; 忙则等待
	POP	DX
	RET
WRComL	ENDP

; 写左半屏数据
WRDataL	PROC	NEAR
	PUSH	DX
	MOV	DX,WR_DATA_AD_L
	OUT	DX,AL
WRDataL1:	
	MOV	DX,RD_BUSY_AD
	IN	AL,DX
	TEST	AL,80H		; 检查忙状态
	JNZ	WRDataL1	; 忙则等待
	POP	DX
	RET
WRDataL	ENDP

	END	START