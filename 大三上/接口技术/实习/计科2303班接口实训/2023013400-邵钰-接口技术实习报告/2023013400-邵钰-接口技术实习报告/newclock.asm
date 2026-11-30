.MODEL	TINY	
; ===================== 时钟相关端口（来自clock.txt） =====================
EXTRN	InitKeyDisplay:NEAR, Display8:NEAR, GetKeyA:NEAR, GetKeyB:NEAR
IO8259_0	EQU	0250H	
IO8259_1	EQU	0251H	
Con_8253	EQU	0263H	
T0_8253	EQU	0260H	
PA_8255	EQU	270H		; 8255 PA口
PB_8255	EQU	271H		; 8255 PB口
PC_8255	EQU	272H		; 8255 PC口（控制蜂鸣器）
PCTRL_8255	EQU	273H	; 8255控制寄存器
; ===================== LCD相关端口（来自LCD.txt） =====================
WR_COM_AD_L	EQU	0264H	; 写左半屏指令地址
WR_COM_AD_R	EQU	0260H	; 写右半屏指令地址
WR_DATA_AD_L	EQU	0266H	; 写左半屏数据地址
WR_DATA_AD_R	EQU	0262H	; 写右半屏数据地址
RD_BUSY_AD	EQU	0261H	; 查忙地址
RD_DATA_AD	EQU	0263H	; 读数据地址
X	EQU	0B8H		; LCD起始显示行基址
Y	EQU	040H		; LCD起始显示列基址
FirstLine	EQU	0C0H		; LCD起始显示行

.STACK	200	
.DATA		
; ===================== 时钟/闹钟变量（来自clock.txt） =====================
halfsec	DB	0	; 0.5秒计数
Sec		DB	0	; 秒
Min		DB	58	; 分（初始值）
hour	DB	23	; 时（初始值）
buffer	DB	8 DUP(0)	; 显示缓冲区（时间显示）
buffer1	DB	8 DUP(0)	; 时间设置缓冲区
bNeedDisplay	DB	0	; 需要刷新显示
number	DB	0	; 时间设置位索引
bFlash	DB	0	; 设置时闪烁标志
alarm_hour	DB	0	; 闹钟时
alarm_min	DB	0	; 闹钟分
alarm_sec	DB	0	; 闹钟秒（固定为0）
alarm_buffer	DB	8 DUP(0)	; 闹钟设置缓冲区
alarm_number	DB	0	; 闹钟设置位索引
alarm_enable	DB	0	; 闹钟使能标志（1=启用，0=禁用）
alarm_beep	DB	0	; 闹钟触发标志（1=正在响，0=未触发）
alarm_count	DB	0	; 闹钟长响计数（0.5秒/次，40次=20秒）
in_alarm_set	DB	0	; 是否处于闹钟设置状态
beepFlag	DB	0	; 报时标志（避免整点重复触发）
isBeepOn	DB	0	; 蜂鸣器状态（1=开启，0=关闭）

; ===================== LCD字模（来自LCD.txt，仅保留数字和冒号） =====================
; 8×8数字字模（适配LCD单行显示）
Num0 DB 00H,00H,7CH,82H,82H,82H,7CH,00H,00H,00H,00H,00H,00H,00H,00H,00H
Num1 DB 00H,00H,00H,84H,0FEH,80H,00H,00H,00H,00H,00H,00H,00H,00H,00H,00H
Num2 DB 00H,00H,84H,0C2H,0A2H,92H,8CH,00H,00H,00H,00H,00H,00H,00H,00H,00H
Num3 DB 00H,00H,44H,82H,92H,92H,6CH,00H,00H,00H,00H,00H,00H,00H,00H,00H
Num4 DB 00H,00H,30H,28H,24H,0FEH,20H,00H,00H,00H,00H,00H,00H,00H,00H,00H
Num5 DB 00H,00H,4EH,92H,92H,92H,62H,00H,00H,00H,00H,00H,00H,00H,00H,00H
Num6 DB 00H,00H,78H,94H,92H,92H,60H,00H,00H,00H,00H,00H,00H,00H,00H,00H
Num7 DB 00H,00H,02H,02H,0E2H,1AH,06H,00H,00H,00H,00H,00H,00H,00H,00H,00H
Num8 DB 00H,00H,6CH,92H,92H,92H,6CH,00H,00H,00H,00H,00H,00H,00H,00H,00H
Num9 DB 00H,00H,0CH,92H,92H,52H,3CH,00H,00H,00H,00H,00H,00H,00H,00H,00H
; 冒号":"字模（8×8）
Colon DB 00H,00H,00H,0C6H,0C6H,00H,00H,00H,00H,00H,00H,00H,00H,00H,00H,00H

.CODE		
START:	MOV	AX,@DATA	
	MOV	DS,AX	
	MOV	ES,AX	
	NOP		
	; 初始化外设
	CALL	InitKeyDisplay	; 初始化键盘、数码管（8255）
	CALL	InitBuzzer		; 初始化蜂鸣器
	CALL	LCD_INIT		; 初始化LCD（新增）
	CALL	LCDClear		; LCD清屏（新增）
	CALL	DisplayWelcome	; LCD显示欢迎语（新增）
	; 初始化时间：23:58:00
	mov	sec,0	
	mov	min,58	
	mov	hour,23	
	; 初始化闹钟（默认禁用）
	MOV	alarm_enable,0
	MOV	alarm_beep,0
	MOV	alarm_count,0
	MOV	bNeedDisplay,1	; 标记需要显示初始值
	CALL	Init8253	
	CALL	Init8259	
	CALL	WriIntver	
	STI		

; ===================== 主循环（保留clock.txt逻辑，替换显示为LCD） =====================
MAIN:	CALL	GetKeyA	; 按键扫描
	JNB	Main1	
	CMP	AL,0FH	; 0FH键：设置时间
	JNZ	CheckAlarmKey
	CALL	SetTime	
	JMP	Main1
CheckAlarmKey:
	CMP	AL,0AH	; 0AH键：设置闹钟
	JNZ	CheckStopAlarmKey
	CALL	SetAlarm	; 进入闹钟设置
	JMP	Main1
CheckStopAlarmKey:
	CMP	AL,0CH	; 0C键：停止闹钟/报时
	JNZ	Main1
	CALL	StopAlarm	; 手动关闭（同时支持停止闹钟和报时）
Main1:	CMP	bNeedDisplay,1
	JNZ	Main_Skip_Beep
	; 整点报时检测
	CALL	CheckHourBeep	
	; 闹钟触发检测
	CALL	CheckAlarmTrigger	
	; 闹钟蜂鸣处理（20秒长响）
	CALL	AlarmBeepHandler	
	; 显示更新（替换原数码管显示为LCD显示）
	CALL	LCD_UpdateTime	; LCD显示当前时间
	CALL	LCD_UpdateAlarm	; LCD显示闹钟时间
	MOV	bNeedDisplay,0	
Main_Skip_Beep:
	JMP	MAIN	; 循环

; ===================== 原有子程序（clock.txt）保持不变 =====================
SetTime	PROC	NEAR	
	LEA	SI,buffer1	
	CALL	TimeToBuffer	
	MOV	Number,0	
Key:	CMP	bFlash,0	
	JZ	Key2	
	LEA	SI,buffer1	
	LEA	DI,buffer	
	MOV	CX,8	
	REP	MOVSB	
	CMP	halfsec,0	
	JNZ	FLASH	
	MOV	BL,number	
	NOT	BL	
	AND	BX,07H	
	LEA	SI,buffer	
	MOV	BYTE PTR [SI+BX],10H	; 当前设置位闪烁
FLASH:	LEA	SI,buffer	
	CALL	Display8	
	MOV	bFlash,0	
Key2:	CALL	GetKeyA	
	JNB	Key	
	CMP	AL,0EH	; 0EH键：放弃设置
	JNZ	Key1	
	JMP	Exit	
Key1:	CMP	AL,0FH	
	JZ	SetTime8	
SetTime1:	CMP	AL,10	
	JNB	Key		; 无效按键（仅接收0-9）
	CMP	number,0	
	JNZ	SetTime2	
	CMP	AL,3		; 时的十位数：0-2（因小时最大23）
	JNB	Key	
	MOV	buffer1 + 7,AL	
	JMP	SetTime7	
SetTime2:	CMP	number,1	
	JNZ	SetTime3	
	CMP	buffer1 + 7,1	; 时的个位数：0-9（若十位为2则0-3）
	JZ	SetTime2_1	
	CMP	AL,4	
	JNB	Key	
SetTime2_1:	MOV	buffer1 + 6,AL	
	INC	number	
	JMP	SetTime7	
SetTime3:	CMP	number,3	
	JNZ	SetTime4	
	CMP	AL,6		; 分的十位数：0-5
	JNB	Key	
	MOV	buffer1 + 4,AL	
	JMP	SetTime7		
SetTime4:	CMP	number,4	
	JNZ	SetTime5	
	MOV	buffer1 + 3,AL	; 分的个位数：0-9
	INC	number	
	JMP	SetTime7	
SetTime5:	CMP	number,6	
	JNZ	SetTime6	
	CMP	AL,6		; 秒的十位数：0-5
	JB	SetTime5_1	
	JMP	Key	
SetTime5_1:	MOV	buffer1 + 1,AL	
	JMP	SetTime7	
SetTime6:	MOV	buffer1,AL	; 秒的个位数：0-9
SetTime7:	INC	number	
	CMP	number,8	
	JNB	SetTime8	
	MOV	bFlash,1	
	JMP	Key		
SetTime8:	; 确认设置，更新时分秒
	MOV	AL,buffer1 + 1	
	MOV	BL,10	
	MUL	BL	
	ADD	AL,buffer1	
	MOV	sec,AL	
	MOV	AL,buffer1 + 4	
	MUL	BL	
	ADD	AL,buffer1 + 3	
	MOV	min,AL	
	MOV	AL,buffer1 + 7	
	MUL	BL	
	ADD	AL,buffer1 + 6	
	MOV	hour,AL	
	; 重置报时标志（避免设置时间后误触发）
	MOV	beepFlag,0	
	MOV	isBeepOn,0	
	MOV	DX,PC_8255	
	MOV	AL,0FFH	
	OUT	DX,AL	
Exit:	RET		
SetTime	ENDP		

TimeToBuffer	PROC	NEAR	
	MOV	AL,sec	
	XOR	AH,AH	
	MOV	BL,10	
	DIV	BL	
	MOV	[SI],AH	
	MOV	[SI + 1],AL	; 秒（个位+十位）
	MOV	BYTE PTR [SI + 2],10H	; 分隔位（不显示）
	MOV	AL,min	
	XOR	AH,AH	
	DIV	BL	
	MOV	[SI + 3],AH	
	MOV	[SI + 4],AL	; 分（个位+十位）
	MOV	BYTE PTR [SI + 5],10H  	; 分隔位（不显示）
	MOV	AL,hour	
	XOR	AH,AH	
	DIV	BL	
	MOV	[SI + 6],AH		
	MOV	[SI + 7],AL	; 时（个位+十位）
	RET		
TimeToBuffer	ENDP		

Timer0Int:	PUSH	AX	
	PUSH	DX	
	MOV	bFlash,1	
	INC	halfsec	
	CMP	halfsec,2	
	JNZ	Timer0Int1	
	MOV	bNeedDisplay,1	
	MOV	halfsec,0	
	; 时间累加
	INC	sec	
	CMP	sec,60	
	JNZ	Timer0Int1	
	MOV	sec,0	
	INC	min	
	CMP	min,60	
	JNZ	Timer0Int1	
	MOV	min,0	
	INC	hour	
	CMP	hour,24	
	JNZ	Timer0Int1	
	MOV	hour,0	
Timer0Int1:	; 闹钟计数累加（若正在响）
	CMP	alarm_beep,1
	JNZ	Timer0Int2
	INC	alarm_count	; 0.5秒+1，40次=20秒
Timer0Int2:	MOV	DX,IO8259_0	
	MOV	AL,20H	
	OUT	DX,AL	
	POP	DX	
	POP	AX	
	IRET			

Init8253	PROC	NEAR	
	MOV	DX,Con_8253	
	MOV	AL,34H	
	OUT	DX,AL	; 计数器T0，模式2，16位计数
	MOV	DX,T0_8253	
	MOV	AL,12H	
	OUT	DX,AL	
	MOV	AL,7AH	
	OUT	DX,AL	; CLK0=62.5kHz，0.5秒定时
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

WriIntver	PROC	NEAR	
	PUSH	ES	
	MOV	AX,0	
	MOV	ES,AX	
	MOV	DI,20H	
	LEA	AX,Timer0Int	
	STOSW		
	MOV	AX,CS	
	STOSW		
	POP	ES	
	RET		
WriIntver	ENDP		

InitBuzzer	PROC	NEAR
	PUSH	AX
	PUSH	DX
	; 8255控制字：方式0，PC口输出（控制蜂鸣器）
	MOV	DX,PCTRL_8255
	MOV	AL,81H	; 10000001B，PC口输出，其他口默认
	OUT	DX,AL
	; 初始关闭蜂鸣器（PC口高电平）
	MOV	DX,PC_8255
	MOV	AL,0FFH
	OUT	DX,AL
	MOV	isBeepOn,0
	MOV	beepFlag,0
	POP	DX
	POP	AX
	RET
InitBuzzer	ENDP

SetAlarm	PROC	NEAR
	PUSH	AX
	PUSH	SI
	PUSH	DI
	PUSH	CX
	MOV	in_alarm_set,1	; 标记进入闹钟设置
	LEA	SI,alarm_buffer
	CALL	AlarmToBuffer	; 闹钟时间转缓冲区（供显示）
	MOV	alarm_number,0	; 初始化设置位索引
AlarmKey:
	; 设置时闪烁逻辑
	CMP	bFlash,0 
	JZ	AlarmKey2 
	LEA	SI,alarm_buffer
	LEA	DI,buffer	
	MOV	CX,8	
	REP	MOVSB	
	CMP	halfsec,0	
	JNZ	AlarmFlash 
	MOV	BL,alarm_number 
	NOT	BL	
	AND	BX,07H	
	LEA	SI,buffer	
	MOV	BYTE PTR [SI+BX],10H	; 当前设置位闪烁
AlarmFlash:
	LEA	SI,buffer
	CALL	Display8	; 数码管显示闹钟设置界面（可保留，或替换为LCD闪烁）
	MOV	bFlash,0 
AlarmKey2:
	CALL	GetKeyA	; 扫描按键
	JNB	AlarmKey
	CMP	AL,0EH	; 0EH键：放弃设置
	JNZ	AlarmKey1
	JMP	AlarmExit
AlarmKey1:
	CMP	AL,0BH	; 0BH键：确认设置
	JZ	SaveAlarmSet
	CMP	AL,10	; 仅接收0-9按键
	JNB	AlarmKey
	; 按设置位索引更新闹钟缓冲区
	CMP	alarm_number,0
	JNZ	AlarmSet2
	; 设置闹钟时的十位数（0-2）
	CMP	AL,3
	JNB	AlarmKey
	MOV	alarm_buffer+7,AL
	JMP	AlarmSet7
AlarmSet2:
	CMP	alarm_number,1
	JNZ	AlarmSet3
	; 设置闹钟时的个位数（0-9，十位为2时0-3）
	CMP	alarm_buffer+7,1
	JZ	AlarmSet2_1
	CMP	AL,4
	JNB	AlarmKey
AlarmSet2_1:
	MOV	alarm_buffer+6,AL
	INC	alarm_number
	JMP	AlarmSet7
AlarmSet3:
	CMP	alarm_number,3
	JNZ	AlarmSet4
	; 设置闹钟分的十位数（0-5）
	CMP	AL,6
	JNB	AlarmKey
	MOV	alarm_buffer+4,AL
	JMP	AlarmSet7
AlarmSet4:
	CMP	alarm_number,4
	JNZ	AlarmSet7
	; 设置闹钟分的个位数（0-9）
	MOV	alarm_buffer+3,AL
	INC	alarm_number
AlarmSet7:
	INC	alarm_number
	CMP	alarm_number,5	; 仅设置时、分（共4位，索引0-4）
	JNB	SaveAlarmSet
	MOV	bFlash,1 
	JMP	AlarmKey
SaveAlarmSet:
	; 确认设置，更新闹钟时、分（秒固定为0）
	MOV	AL,alarm_buffer+7
	MOV	BL,10
	MUL	BL
	ADD	AL,alarm_buffer+6
	MOV	alarm_hour,AL	; 闹钟时
	MOV	AL,alarm_buffer+4
	MUL	BL
	ADD	AL,alarm_buffer+3
	MOV	alarm_min,AL	; 闹钟分
	MOV	alarm_sec,0		; 闹钟秒固定为0
	MOV	alarm_enable,1	; 启用闹钟
	MOV	alarm_beep,0	; 重置触发标志
	MOV	alarm_count,0	; 重置长响计数
AlarmExit:
	MOV	in_alarm_set,0	; 退出闹钟设置
	POP	CX
	POP	DI
	POP	SI
	POP	AX
	RET
SetAlarm	ENDP

AlarmToBuffer	PROC	NEAR
	LEA	SI,alarm_buffer
	MOV	AL,alarm_sec
	XOR	AH,AH
	MOV	BL,10
	DIV	BL
	MOV	[SI],AH
	MOV	[SI+1],AL	; 闹钟秒（个位+十位）
	MOV	BYTE PTR [SI+2],10H	; 分隔位
	MOV	AL,alarm_min
	XOR	AH,AH
	DIV	BL
	MOV	[SI+3],AH
	MOV	[SI+4],AL	; 闹钟分（个位+十位）
	MOV	BYTE PTR [SI+5],10H	; 分隔位
	MOV	AL,alarm_hour
	XOR	AH,AH
	DIV	BL
	MOV	[SI+6],AH
	MOV	[SI+7],AL	; 闹钟时（个位+十位）
	RET
AlarmToBuffer	ENDP

CheckAlarmTrigger	PROC	NEAR
	PUSH	AX
	; 检测条件：闹钟启用、未触发、时间匹配
	CMP	alarm_enable,1
	JNZ	AlarmCheckExit
	CMP	alarm_beep,1
	JNZ	AlarmCheck1
	JMP	AlarmCheckExit
AlarmCheck1:
	MOV	AL,hour
	CMP	AL,alarm_hour
	JNZ	AlarmCheckExit
	MOV	AL,min
	CMP	AL,alarm_min
	JNZ	AlarmCheckExit
	MOV	AL,sec
	CMP	AL,alarm_sec
	JNZ	AlarmCheckExit
	; 时间匹配，触发闹钟
	MOV	alarm_beep,1
	MOV	alarm_count,0
AlarmCheckExit:
	POP	AX
	RET
CheckAlarmTrigger	ENDP

AlarmBeepHandler	PROC	NEAR
	PUSH	AX
	PUSH	DX
	CMP	alarm_beep,0
	JNZ	AlarmBeep1
	JMP	AlarmBeepExit
AlarmBeep1:
	; 检测是否达到20秒（alarm_count=40，0.5秒/次）
	CMP	alarm_count,40
	JNZ	AlarmBeep2
	; 20秒到，自动关闭闹钟
	CALL	StopAlarm
	JMP	AlarmBeepExit
AlarmBeep2:
	; 持续长响（PC口低电平）
	MOV	DX,PC_8255
	MOV	AL,7FH
	OUT	DX,AL
	MOV	isBeepOn,1
AlarmBeepExit:
	POP	DX
	POP	AX
	RET
AlarmBeepHandler	ENDP

StopAlarm	PROC	NEAR
	PUSH	AX
	PUSH	DX
	; 关闭蜂鸣器（PC口高电平）
	MOV	DX,PC_8255
	MOV	AL,0FFH
	OUT	DX,AL
	; 重置闹钟和报时状态标志
	MOV	alarm_beep,0
	MOV	alarm_count,0
	MOV	beepFlag,0
	MOV	isBeepOn,0
	POP	DX
	POP	AX
	RET
StopAlarm	ENDP

CheckHourBeep	PROC	NEAR
	PUSH	AX
	PUSH	DX
	PUSH	CX
	; 1. 检测是否为整点（分=0，秒=0）
	MOV	AL,Min
	CMP	AL,0
	JNZ	ResetBeepFlag	; 不是整点，重置标志
	MOV	AL,Sec
	CMP	AL,0
	JNZ	ResetBeepFlag	; 不是整分整秒，重置标志
	CMP	beepFlag,1
	JZ	ExitBeepCheck	; 已报时，跳过
	CMP	alarm_beep,1
	JZ	ExitBeepCheck	; 闹钟正在响，优先闹钟
	; 2. 开始3次“长响-短停”循环
	MOV	beepFlag,1		; 置位报时标志，避免重复触发
	MOV	CX,3			; 循环3次
HourBeep_Loop:
	; 蜂鸣器开启（长响：约0.6秒）
	MOV	DX,PC_8255
	MOV	AL,7FH	; PC口低电平，触发蜂鸣器
	OUT	DX,AL
	MOV	isBeepOn,1
	CALL	LongBeepDelay	; 长延时（蜂鸣持续）
	; 蜂鸣器关闭（短停：约0.4秒）
	MOV	AL,0FFH	; PC口高电平，关闭蜂鸣器
	OUT	DX,AL
	MOV	isBeepOn,0
	CALL	ShortBeepDelay	; 短延时（停顿间隔）
	LOOP	HourBeep_Loop	; 3次循环，总时长3秒
	JMP	ExitBeepCheck
ResetBeepFlag:
	MOV	beepFlag,0	; 非整点，重置标志
ExitBeepCheck:
	POP	CX
	POP	DX
	POP	AX
	RET
CheckHourBeep	ENDP

LongBeepDelay	PROC	NEAR
	PUSH	CX
	MOV	CX,0FFFFH	; 1次全循环（8086CPU约0.6秒）
LongDelayLoop:
	LOOP	LongDelayLoop
	POP	CX
	RET
LongBeepDelay	ENDP

ShortBeepDelay	PROC	NEAR
	PUSH	CX
	MOV	CX,05FFFH	; 05FFFH循环（8086CPU约0.4秒）
ShortDelayLoop:
	LOOP	ShortDelayLoop
	POP	CX
	RET
ShortBeepDelay	ENDP

; ===================== LCD相关子程序（来自LCD.txt，新增时间显示逻辑） =====================
; LCD初始化
LCD_INIT	PROC	NEAR	
	MOV	AL,3EH	; 初始化左半屏，关显示
	CALL	WRComL	; 写指令子程序
	MOV	AL,FirstLine	; 设置起始显示行，第0行
	CALL	WRComL	
	MOV	AL,3EH	; 初始化右半屏，关显示
	CALL	WRComR	; 写指令子程序
	MOV	AL,FirstLine	; 设置起始显示行，第0行
	CALL	WRComR	
	CALL	LCDClear	; 清屏
	MOV	AL,3FH	; 开显示
	CALL	WRComL	
	MOV	AL,3FH	; 开显示
	CALL	WRComR	
	RET		
LCD_INIT	ENDP		

; LCD清屏
LCDClear	PROC	NEAR	
; 清左半屏
	MOV	AL,0	; 起始行，第0行
	MOV	AH,0	; 起始列，第0列
LCDClearL1:	
	PUSH	AX	
	MOV	CX,64	
	CALL	SETXYL	; 设置起始显示行列地址
LCDClearL2:	
	MOV	AL,0	
	CALL	WRDATAL	
	LOOP	LCDClearL2	
	POP	AX	
	INC	AX	
	CMP	AL,8	; 共8行
	JNZ	LCDClearL1	
; 清右半屏
	MOV	AL,0	; 起始行，第0行
	MOV	AH,0	; 起始列，第0列
LCDClearR1:	
	PUSH	AX	
	MOV	CX,64	
	CALL	SETXYR	; 设置起始显示行列地址
LCDClearR2:	
	XOR	AL,AL	
	CALL	WRDATAR	
	LOOP	LCDClearR2	
	POP	AX	
	INC	AL	
	CMP	AL,8	; 共8行
	JNZ	LCDClearR1	
	RET		
LCDClear	ENDP		

; 显示欢迎语（居中显示“欢迎使用”）
DisplayWelcome	PROC	NEAR	
	; 定义“欢迎使用”汉字字模（来自LCD.txt）
Line1_1 DB   14H,24H,44H,84H,64H,1CH,20H,18H,0FH,0E8H,08H,08H,28H,18H,08H,00H
DB   20H,10H,4CH,43H,43H,2CH,20H,10H,0CH,03H,06H,18H,30H,60H,20H,00H
Line1_2 DB   40H,41H,0CEH,04H,00H,0FCH,04H,02H,02H,0FCH,04H,04H,04H,0FCH,00H,00H
DB   40H,20H,1FH,20H,40H,47H,42H,41H,40H,5FH,40H,42H,44H,43H,40H,00H
Line1_3 DB   40H,20H,0F0H,1CH,07H,0F2H,94H,94H,94H,0FFH,94H,94H,94H,0F4H,04H,00H
DB   00H,00H,7FH,00H,40H,41H,22H,14H,0CH,13H,10H,30H,20H,61H,20H,00H
Line1_4 DB   00H,00H,00H,0FEH,22H,22H,22H,22H,0FEH,22H,22H,22H,22H,0FEH,00H,00H
DB   80H,40H,30H,0FH,02H,02H,02H,02H,0FFH,02H,02H,42H,82H,7FH,00H,00H

	; 居中显示：4个汉字（64列），从第32列开始
	LEA	SI,Line1_1	
	MOV	AL,1		; 第1行
	MOV	AH,32		; 左半屏第32列（总列32）
	CALL	WordDISL	; 左半屏显示“欢”
	
	LEA	SI,Line1_2	
	MOV	AL,1	
	MOV	AH,48		; 左半屏第48列（总列48）
	CALL	WordDISL	; 左半屏显示“迎”
	
	LEA	SI,Line1_3	
	MOV	AL,1	
	MOV	AH,0		; 右半屏第0列（总列64）
	CALL	WordDISR	; 右半屏显示“使”
	
	LEA	SI,Line1_4	
	MOV	AL,1	
	MOV	AH,16		; 右半屏第16列（总列80）
	CALL	WordDISR	; 右半屏显示“用”
	
	RET		
DisplayWelcome	ENDP			

; LCD显示当前时间（格式：HH:MM:SS，第4行居中）
LCD_UpdateTime	PROC	NEAR
	PUSH	AX
	PUSH	SI
	; 拆分当前时间为十位/个位
	MOV	AL,hour
	XOR	AH,AH
	MOV	BL,10
	DIV	BL		; AL=时十位，AH=时个位
	MOV	hour_tens,AL
	MOV	hour_ones,AH
	
	MOV	AL,min
	XOR	AH,AH
	DIV	BL		; AL=分十位，AH=分个位
	MOV	min_tens,AL
	MOV	min_ones,AH
	
	MOV	AL,sec
	XOR	AH,AH
	DIV	BL		; AL=秒十位，AH=秒个位
	MOV	sec_tens,AL
	MOV	sec_ones,AH

	; 显示位置：第4行，从第32列开始（居中）
	; 时十位
	CALL	GetNumOffset	; 根据时十位获取字模偏移
	LEA	SI,Num0[BX]
	MOV	AL,4		; 第4行
	MOV	AH,32		; 左半屏第32列
	CALL	ByteDISL
	
	; 时个位
	MOV	AL,hour_ones
	CALL	GetNumOffset
	LEA	SI,Num0[BX]
	MOV	AL,4
	MOV	AH,40		; 左半屏第40列
	CALL	ByteDISL
	
	; 冒号1
	LEA	SI,Colon
	MOV	AL,4
	MOV	AH,48		; 左半屏第48列
	CALL	ByteDISL
	
	; 分十位
	MOV	AL,min_tens
	CALL	GetNumOffset
	LEA	SI,Num0[BX]
	MOV	AL,4
	MOV	AH,56		; 左半屏第56列
	CALL	ByteDISL
	
	; 分个位
	MOV	AL,min_ones
	CALL	GetNumOffset
	LEA	SI,Num0[BX]
	MOV	AL,4
	MOV	AH,0		; 右半屏第0列（总列64）
	CALL	ByteDISR
	
	; 冒号2
	LEA	SI,Colon
	MOV	AL,4
	MOV	AH,8		; 右半屏第8列（总列72）
	CALL	ByteDISR
	
	; 秒十位
	MOV	AL,sec_tens
	CALL	GetNumOffset
	LEA	SI,Num0[BX]
	MOV	AL,4
	MOV	AH,16		; 右半屏第16列（总列80）
	CALL	ByteDISR
	
	; 秒个位
	MOV	AL,sec_ones
	CALL	GetNumOffset
	LEA	SI,Num0[BX]
	MOV	AL,4
	MOV	AH,24		; 右半屏第24列（总列88）
	CALL	ByteDISR

	POP	SI
	POP	AX
	RET
LCD_UpdateTime	ENDP

; LCD显示闹钟时间（格式：HH:MM，第6行居中）
LCD_UpdateAlarm	PROC	NEAR
	PUSH	AX
	PUSH	SI
	; 拆分闹钟时间为十位/个位
	MOV	AL,alarm_hour
	XOR	AH,AH
	MOV	BL,10
	DIV	BL		; AL=闹钟时十位，AH=闹钟时个位
	MOV	ah_tens,AL
	MOV	ah_ones,AH
	
	MOV	AL,alarm_min
	XOR	AH,AH
	DIV	BL		; AL=闹钟分十位，AH=闹钟分个位
	MOV	am_tens,AL
	MOV	am_ones,AH

	; 显示位置：第6行，从第44列开始（居中）
	; 闹钟时十位
	MOV	AL,ah_tens
	CALL	GetNumOffset
	LEA	SI,Num0[BX]
	MOV	AL,6		; 第6行
	MOV	AH,44		; 左半屏第44列
	CALL	ByteDISL
	
	; 闹钟时个位
	MOV	AL,ah_ones
	CALL	GetNumOffset
	LEA	SI,Num0[BX]
	MOV	AL,6
	MOV	AH,52		; 左半屏第52列
	CALL	ByteDISL
	
	; 冒号
	LEA	SI,Colon
	MOV	AL,6
	MOV	AH,60		; 左半屏第60列
	CALL	ByteDISL
	
	; 闹钟分十位
	MOV	AL,am_tens
	CALL	GetNumOffset
	LEA	SI,Num0[BX]
	MOV	AL,6
	MOV	AH,4		; 右半屏第4列（总列68）
	CALL	ByteDISR
	
	; 闹钟分个位
	MOV	AL,am_ones
	CALL	GetNumOffset
	LEA	SI,Num0[BX]
	MOV	AL,6
	MOV	AH,12		; 右半屏第12列（总列76）
	CALL	ByteDISR

	POP	SI
	POP	AX
	RET
LCD_UpdateAlarm	ENDP

; 辅助子程序：根据数字获取字模偏移（每个数字字模占16字节）
GetNumOffset	PROC	NEAR
	PUSH	AX
	MOV	BL,16		; 每个数字字模16字节
	MUL	BL		; AX=数字×16=偏移量
	MOV	BX,AX
	POP	AX
	RET
GetNumOffset	ENDP

; 左半屏显示一个字节（8×16）
ByteDISL	PROC	NEAR	
	MOV	CX,8      ; 显示8个字节数据
	CALL	DispL	
	RET		
ByteDISL	ENDP		

; 右半屏显示一个字节（8×16）
ByteDISR	PROC	NEAR	
	MOV	CX,8       ; 显示8个字节数据
	CALL	DispR	
	RET		
ByteDISR	ENDP		

; 左半屏显示一个汉字（16×16）
WordDISL	PROC	NEAR	
	MOV	CX,16	; 显示16字节数据
	CALL	DispL	
	RET		
WordDISL	ENDP		

; 左半屏显示核心逻辑
DispL	PROC	NEAR	
	PUSH	AX	
	PUSH	CX	
	CALL	SETXYL	; 设置起始显示行列地址
	CALL	DisplayL	; 显示上半行数据
	POP	CX	
	POP	AX	
	INC	AL	
	CALL	SETXYL	; 设置起始显示行列地址
	CALL	DisplayL	; 显示下半行数据
	RET			
DispL	ENDP		

; 右半屏显示一个汉字（16×16）
WordDISR	PROC	NEAR	
	MOV	CX,16	; 显示16字节数据
	CALL	DispR	
	RET		
WordDISR	ENDP		

; 右半屏显示核心逻辑
DispR	PROC	NEAR	
	PUSH	AX	
	PUSH	CX	
	CALL	SETXYR	; 设置起始显示行列地址
	CALL	DisplayR	; 显示上半行数据
	POP	CX	
	POP	AX	
	INC	AL	
	CALL	SETXYR	; 设置起始显示行列地址
	CALL	DisplayR	; 显示下半行数据
	RET		
DispR	ENDP		

; 左半屏数据写入
DisplayL	PROC	NEAR	
	LODSB		
	CALL	WRDATAL	; 写左半屏数据
	LOOP	DisplayL	
	RET		
DisplayL	ENDP		

; 右半屏数据写入
DisplayR	PROC	NEAR	
	LODSB		
	CALL	WRDATAR	; 写右半屏数据
	LOOP	DisplayR	
	RET		
DisplayR	ENDP		

; 设置左半屏起始行列地址
SETXYL	PROC	NEAR	
	OR	AL,X		; 行地址=行序数+行基址
	CALL	WRComL	
	MOV	AL,AH	
	OR	AL,Y		; 列地址=列序数+列基址
	CALL	WRComL	
	RET		
SETXYL	ENDP		

; 设置右半屏起始行列地址
SETXYR	PROC	NEAR	
	OR	AL,X		; 行地址=行序数+行基址
	CALL	WRComR	
	MOV	AL,AH	
	OR	AL,Y		; 列地址=列序数+列基址
	CALL	WRComR	
	RET		
SETXYR	ENDP		

; 写左半屏控制指令
WRComL	PROC	NEAR	
	MOV	DX,WR_COM_AD_L	
	OUT	DX,AL	
WRComL1:	
	MOV	DX,RD_BUSY_AD	
	IN	AL,DX	
	TEST	AL,80H	; 检查LCD是否忙
	JNZ	WRComL1	
	RET		
WRComL	ENDP		

; 写右半屏控制指令
WRComR	PROC	NEAR	
	MOV	DX,WR_COM_AD_R	
	OUT	DX,AL	
WRComR1:	
	MOV	DX,RD_BUSY_AD	
	IN	AL,DX	
	TEST	AL,80H	; 检查LCD是否忙
	JNZ	WRComR1	
	RET		
WRComR	ENDP		

; 写左半屏数据
WRDATAL	PROC	NEAR	
	MOV	DX,WR_DATA_AD_L	
	OUT	DX,AL	
WRDATAL1:	
	MOV	DX,RD_BUSY_AD	
	IN	AL,DX	
	TEST	AL,80H	; 检查LCD是否忙
	JNZ	WRDATAL1	
	RET		
WRDATAL	ENDP		

; 写右半屏数据
WRDATAR	PROC	NEAR	
	MOV	DX,WR_DATA_AD_R	
	OUT	DX,AL	
WRDATAR1:	
	MOV	DX,RD_BUSY_AD	
	IN	AL,DX	
	TEST	AL,80H	; 检查LCD是否忙
	JNZ	WRDATAR1	
	RET		
WRDATAR	ENDP		

; 临时变量（存储时间拆分后的十位/个位）
hour_tens	DB	0
hour_ones	DB	0
min_tens	DB	0
min_ones	DB	0
sec_tens	DB	0
sec_ones	DB	0
ah_tens		DB	0
ah_ones		DB	0
am_tens		DB	0
am_ones		DB	0

END	START