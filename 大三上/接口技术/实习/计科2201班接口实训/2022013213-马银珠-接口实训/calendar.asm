.MODEL	TINY	
EXTRN	InitKeyDisplay:NEAR, Display8:NEAR, GetKeyA:NEAR, GetKeyB:NEAR
IO8259_0	EQU	0250H	
IO8259_1	EQU	0251H	
Con_8253	EQU	0263H	
T0_8253		EQU	0260H
Ctrl_8255	EQU	0273H
WR_COM_AD_L	EQU	0244H	;写左半屏指令地址
WR_COM_AD_R	EQU	0240H	;写右半屏指令地址
WR_DATA_AD_L	EQU	0246H	;写左半屏数据地址
WR_DATA_AD_R	EQU	0242H	;写右半屏数据地址
RD_BUSY_AD	EQU	0241H	;查忙地址
RD_DATA_AD	EQU	0243H	;读数据地址
X	EQU	0B8H		;起始显示行基址
Y	EQU	040H		;起始显示列基址
FirstLine	EQU	0C0H		;起始显示行	

	.STACK	200	
	.DATA		
halfsec	DB	0		;0.5秒计数
Sec		DB	0	;秒
Min		DB	0	;分
hour		DB	0	;时
day		DB 	0	;日
month		DB	0	;月
year		DW	0	;年
year0		DB	0	;年的低两位
year1		DB	0	;年的高两位
buffer		DB	8 DUP(0)		;显示缓冲区，8个字节
buffer1		DB	8 DUP(0)		;显示缓冲区，8个字节
buffer2		DB	8 DUP(0)		;显示缓冲区，8个字节
buffer3		DB	8 DUP(0)		;显示缓冲区，8个字节
bNeedDisplay	DB	0			;时间需要刷新显示
bNeedDisplay1	DB	0			;日期需要刷新显示
DispTimeorDate	DB	0			;显示日期还是显示时间
number		DB	0			;设置哪一位时间
number1		DB	0			;设置哪一位日期
bFlash		DB	0			;时间设置时是否需要刷新
bFlash1      	DB  	0          		;日期设置时是否需要刷新
Bissextile	DB	0			;闰年标志
MonthHas30Day	DB	0			;天数为30天的月份标志
;--  文字:  ☆  --
;--  宋体12;  此字体下对应的点阵为：宽x高=16x16   --
Line1_1 DB  40H,0C0H,40H,40H,40H,60H,1CH,03H,1CH,60H,40H,40H,40H,0C0H,40H,00H
DB  00H,00H,41H,39H,26H,10H,10H,08H,08H,10H,26H,39H,41H,00H,00H,00H

;--  文字:  数  --
;--  宋体12;  此字体下对应的点阵为：宽x高=16x16   --
Line1_2 DB  10H,92H,54H,30H,0FFH,50H,94H,32H,0D8H,17H,10H,10H,0F0H,18H,10H,00H
DB  02H,82H,4EH,33H,22H,52H,8EH,40H,23H,14H,08H,16H,61H,0C0H,40H,00H
;--  文字:  码  --
;--  宋体12;  此字体下对应的点阵为：宽x高=16x16   --
Line1_3 DB  02H,82H,0F2H,4EH,43H,0E2H,42H,0FAH,02H,02H,02H,0FFH,02H,80H,00H,00H
DB 01H,00H,7FH,20H,20H,7FH,08H,09H,09H,09H,0DH,49H,81H,7FH,01H,00H
;--  文字:  管  --
;--  宋体12;  此字体下对应的点阵为：宽x高=16x16   --
Line1_4 DB  80H,68H,24H,0A3H,0A6H,0AAH,0A2H,0BAH,0A4H,0A3H,0A2H,0A6H,2AH,0A2H,60H,00H
DB  00H,00H,00H,0FFH,4AH,4AH,4AH,4AH,4AH,4AH,4AH,7BH,00H,00H,00H,00H

;--  文字:  日  --
;--  宋体12;  此字体下对应的点阵为：宽x高=16x16   --
Line1_5 DB  00H,00H,00H,0FEH,82H,82H,82H,82H,82H,82H,82H,0FFH,02H,00H,00H,00H
DB  00H,00H,00H,7FH,20H,20H,20H,20H,20H,20H,20H,7FH,00H,00H,00H,00H
;--  文字:  历  --
;--  宋体12;  此字体下对应的点阵为：宽x高=16x16   --
Line1_6 DB  00H,00H,0FEH,42H,42H,42H,42H,0FEH,42H,42H,42H,42H,43H,0E2H,40H,00H
DB  40H,30H,0FH,80H,40H,20H,18H,07H,00H,20H,40H,80H,40H,3FH,00H,00H

;--  文字:  表  --
;--  宋体12;  此字体下对应的点阵为：宽x高=16x16   --
Line1_7 DB 80H,84H,94H,94H,94H,94H,94H,0FFH,94H,94H,94H,94H,96H,0C4H,80H,00H
DB  10H,10H,08H,08H,04H,0FEH,41H,22H,04H,08H,14H,12H,20H,60H,20H,00H

;早 
Line1_8 DB  00H,00H,00H,0FEH,92H,92H,92H,92H,92H,92H,92H,0FFH,02H,00H,00H,00H
DB  04H,04H,04H,05H,04H,04H,04H,0FFH,04H,04H,04H,05H,04H,06H,04H,00H

;中 
Line1_9 DB  00H,0F8H,08H,08H,08H,08H,08H,0FFH,08H,08H,08H,08H,08H,0FCH,08H,00H
DB  00H,03H,01H,01H,01H,01H,01H,0FFH,01H,01H,01H,01H,01H,03H,00H,00H

;晚 
Line1_10 DB 00H,0FCH,84H,84H,0FEH,14H,0E8H,24H,27H,0E4H,34H,2CH,24H,0F0H,20H,00H
DB  00H,3FH,10H,10H,3FH,80H,47H,22H,1AH,07H,3EH,42H,42H,47H,70H,00H
;午
Line1_11 DB 00H,40H,20H,18H,07H,04H,04H,0FCH,04H,04H,04H,06H,04H,80H,00H,00H
DB 01H,01H,01H,01H,01H,01H,01H,0FFH,01H,01H,01H,01H,01H,01H,01H,00H
;上
Line1_12 DB 00H,00H,00H,00H,00H,00H,00H,0FFH,20H,20H,20H,30H,20H,00H,00H,00H
DB 40H,40H,40H,40H,40H,40H,40H,7FH,40H,40H,40H,40H,40H,60H,40H,00H
;下
Line1_13 DB 02H,02H,02H,02H,02H,02H,0FEH,02H,22H,42H,82H,82H,02H,03H,02H,00H
DB 00H,00H,00H,00H,00H,00H,0FFH,00H,00H,00H,00H,01H,00H,00H,00H,00H

	.CODE		
START:	MOV	AX,@DATA	
	MOV	DS,AX	
	MOV	ES,AX	
	NOP		
	CALL	InitKeyDisplay	;对键盘、数码管扫描控制器8255初始化
	MOV	sec,58			;时分秒赋初值23:59:55
        MOV	min,59
       	MOV	hour,09
	MOV	day,20			;年月日赋初值20241220
       	MOV	month,12
       	MOV	year1,20
       	MOV	year0,24
	MOV	bNeedDisplay,1	;显示初始值
	CALL	LCD_INIT	;液晶初始化
	CALL	DisLine_Welcome
	CALL	Init8253
	CALL	Init8255
	CALL	Init8259	
	CALL	WriIntver	
	STI		
MAIN:	CALL	GetKeyA	;按键扫描
	JNB	DispTime0
	CMP	AL,0FH	;设置时间
	JNZ	Main0
	CMP	DispTimeorDate,0
	JZ	TimeSet		;DispTimeorDate=0则当前的是显示时间，跳转到时间设置
	CALL	SetDate
DispDate0:	CALL	Display_LED1
		MOV	bNeedDisplay1,0		;1s定时到刷新转速
		JMP	MAIN			;循环进行实验内容介绍与测速功能测试	
TimeSet:	CALL	SetTime			;调用设置时间子程序
	JMP	DispTime1		;无条件跳转到显示时间
Main0:	CMP	AL,0DH			;日期时间转换键
	JZ	Main1			;按键为D则跳转到Main3
	CMP	DispTimeorDate,0
	JZ	DispTime0		;DispTimeorDate=0则显示时间
DispDate1:	CMP	bNeedDisplay1,0		;目前显示的是日期
		JZ	MAIN			;bNeedDisplay1初始化为0，当无按键时日期能持续显示
         		CALL    	Display_LED1 
         		JMP     	MAIN
DispTime0:	CMP	DispTimeorDate,1
		JZ	DispDate1
		CMP	bNeedDisplay,0
		JZ	MAIN
		CALL	Display_LED		;显示时间
		MOV	bNeedDisplay,0		;1s定时到刷新转速
		CALL	Chime
		CALL	JudgeTimePeriod
		JMP	MAIN			;循环进行实验内容介绍与测速功能测试
Main1:		CMP	DispTimeorDate,1	;判断显示是日期还是时间（0为时间，1为日期）
		JZ	DispTime1		;显示时间
        		MOV	DispTimeorDate,1	;现在显示的是时间，将1赋给DispTimeorDate
		CALL	Display_LED1		;按键显示日期
		JMP	MAIN
DispTime1:	CALL	Display_LED
		MOV	DispTimeorDate,0
		MOV	bNeedDisplay,0		;1s定时到刷新转速
		CALL	Chime	
		CALL	JudgeTimePeriod	
		JMP	MAIN			;循环进行实验内容介绍与测速功能测试
; 判断时间属于早中晚，并显示
JudgeTimePeriod PROC NEAR
    CALL LCDClear
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    MOV AL, hour  ; 获取当前小时数到AL寄存器
    MOV AH, 0    ; 将AH清零，把AL中的字节值扩展为字值（因为后续比较用的是字类型比较）
    CMP AX, 10    ; 判断是否小于6点（早上一般认为是6点之前）
    JB Morning    ; 如果小于6点，属于早上
    CMP AX, 14    ; 判断是否小于12点（中午一般认为是12点左右）
    JB Noon       ; 如果小于12点，属于中午
    CMP AX, 19    ; 判断是否小于20点（晚上一般认为是20点之后，这里调整了判断界限以符合你的要求）
    JB Afternoon  ; 如果小于20点，属于下午（暂时当作非晚上情况）
    LEA SI,Line1_10
    MOV AL,0
    MOV AH,48
    CALL WordDISL
    LEA SI,Line1_12
    MOV AL,0
    MOV AH,0
    CALL WordDISR
    JMP Done
Morning:
    LEA SI,Line1_8
    MOV AL,0
    MOV AH,48
    CALL WordDISL
    LEA SI,Line1_12
    MOV AL,0
    MOV AH,0
    CALL WordDISR
    JMP Done
Noon:
    LEA SI,Line1_9
    MOV AL,0
    MOV AH,48
    CALL WordDISL
    LEA SI,Line1_11
    MOV AL,0
    MOV AH,0
    CALL WordDISR
    JMP Done
Afternoon:
    LEA SI,Line1_13
    MOV AL,0
    MOV AH,48
    CALL WordDISL
    LEA SI,Line1_11
    MOV AL,0
    MOV AH,0
    CALL WordDISR
Done:
    POP DX
    POP CX
    POP BX
    POP AX
    RET
JudgeTimePeriod ENDP
;液晶初始化
LCD_INIT	PROC	NEAR	
	MOV	AL,3EH	;初始化左半屏，关显示
	CALL	WRComL	;写指令子程序
	MOV	AL,FirstLine	;设置起始显示行，第0行
	CALL	WRComL	
	MOV	AL,3EH	;初始化右半屏，关显示
	CALL	WRComR	;写指令子程序
	MOV	AL,FirstLine	;设置起始显示行，第0行
	CALL	WRComR	
	CALL	LCDClear	;清屏
	MOV	AL,3FH	;开显示
	CALL	WRComL	
	MOV	AL,3FH	;开显示
	CALL	WRComR	
	RET		
LCD_INIT		ENDP		
;写左半屏控制指令，A-写入指令
WRComL	PROC		NEAR	
	MOV	DX,WR_COM_AD_L	
	OUT		DX,AL	
WRComL1:	MOV	DX,RD_BUSY_AD	
	IN	AL,DX	
	TEST	AL,80H	;检查液晶显示是否处于忙状态
	JNZ	WRComL1	
	RET		
WRComL	ENDP		
;写右半屏控制指令，A-写入指令
WRComR		PROC		NEAR	
	MOV	DX,WR_COM_AD_R	
	OUT	DX,AL	
WRComR1:	MOV	DX,RD_BUSY_AD	
	IN	AL,DX	
	TEST		AL,80H	;检查液晶显示是否处于忙状态
	JNZ	WRComR1	
	RET		
WRComR	ENDP		
;清屏
LCDClear	PROC		NEAR	
;清左半屏
	MOV	AL,0	;起始行，第0行
	MOV	AH,0		;起始列，第0列
LCDClearL1:	PUSH		AX	
	MOV		CX,64	
	CALL		SETXYL	;设置起始显示行列地址
LCDClearL2:	MOV	AL,0	
	CALL	WRDATAL	
	LOOP	LCDClearL2	
	POP	AX	
	INC	AX	
	CMP	AL,8	;共8行
	JNZ	LCDClearL1	
;清右半屏
	MOV		AL,0		;起始行，第0行
	MOV	AH,0		;起始列，第0列
LCDClearR1:	PUSH		AX	
	MOV		CX,64	
	CALL	SETXYR	;设置起始显示行列地址
LCDClearR2:	XOR	AL,AL	
	CALL	WRDATAR	
	LOOP	LCDClearR2	
	POP	AX	
	INC	AL	
	CMP	AL,8		;共8行
	JNZ	LCDClearR1	
	RET		
LCDClear	ENDP		
;设置左半屏起始显示行列地址,AL-X起始行序数(0-7)，AH-Y起始列序数(0-63)
SETXYL	PROC	NEAR	
	OR	AL,X		;行地址=行序数+行基址
	CALL	WRComL	
	MOV	AL,AH	
	OR	AL,Y		;列地址=列序数+列基址
	CALL		WRComL	
	RET		
SETXYL	ENDP		
;写左半屏数据，A-写入数据	
WRDataL	PROC		NEAR	
	MOV	DX,WR_DATA_AD_L	
	OUT		DX,AL	
WRDataL1:	MOV	DX,RD_BUSY_AD	
	IN	AL,DX	
	TEST		AL,80H	;检查液晶显示是否处于忙状态
	JNZ	WRDataL1	
	RET		
WRDataL	ENDP
;设置右半屏起始显示行列地址,AL-X起始行序数(0-7)，AH-Y起始列序数(0-63)
SETXYR	PROC	NEAR	
	OR	AL,X		;行地址=行序数+行基址
	CALL		WRComR	
	MOV	AL,AH	
	OR	AL,Y		;列地址=列序数+列基址
	CALL	WRComR	
	RET		
SETXYR	ENDP		
;写右半屏数据，A-写入数据	
WRDataR	PROC		NEAR	
	MOV		DX,WR_DATA_AD_R	
	OUT	DX,AL	
WRDataR1:	MOV	DX,RD_BUSY_AD	
	IN	AL,DX	
	TEST		AL,80H		;检查液晶显示是否处于忙状态
	JNZ	WRDataR1	
	RET		
WRDataR	ENDP		
DisLine_Welcome	PROC	NEAR
	PUSH	AX
	PUSH	BX
	PUSH	CX
	PUSH	DX	

	LEA	SI,Line1_1	
	MOV	AL,0	
	MOV	AH,32	
	CALL	WordDISL	
	LEA	SI,Line1_1	
	MOV	AL,0	
	MOV	AH,48	
	CALL	WordDISL
	LEA	SI,Line1_1	
	MOV	AL,0	
	MOV	AH,0	
	CALL	WordDISR
	LEA	SI,Line1_1	
	MOV	AL,0	
	MOV	AH,16	
	CALL	WordDISR	
	
	LEA	SI,Line1_2	
	MOV	AL,4		;A-起始显示行地址，第6行
	MOV	AH,16	;B-起始显示列地址，第32列，以下同
	CALL	WordDISL	;左半屏，显示一个字子程序
	LEA	SI,Line1_3	
	MOV	AL,4	
	MOV	AH,32	
	CALL	WordDISL	
	LEA	SI,Line1_4	
	MOV	AL,4	
	MOV	AH,48	
	CALL	WordDISL	;右半屏，显示一个字子程序
	LEA	SI,Line1_5	
	MOV	AL,4	
	MOV	AH,0	
	CALL	WordDISR
	LEA	SI,Line1_6	
	MOV	AL,4	
	MOV	AH,16	
	CALL	WordDISR
	LEA	SI,Line1_7	
	MOV	AL,4	
	MOV	AH,32	
	CALL	WordDISR	
		
	POP	DX
	POP	CX
	POP	BX
	POP	AX
	RET		
DisLine_Welcome	ENDP				
WordDisL	PROC	NEAR	
	MOV	CX,16	;显示16字节数据，用于显示一个汉字
	CALL	DispL	
	RET		
WordDisL	ENDP		
WordDisR	PROC	NEAR	
	MOV	CX,16	;显示16字节数据，用于显示一个汉字
	CALL	DispR	
	RET		
WordDisR	ENDP	
DispL	PROC	NEAR	
	PUSH	AX	
	PUSH		CX	
	CALL	SETXYL	;设置起始显示行列地址
	CALL	DisplayL	;显示上半行数据
	POP	CX	
	POP	AX	
	INC	AL	
	CALL	SETXYL	;设置起始显示行列地址
	CALL		DisplayL		;显示下半行数据
	RET			
DispL	ENDP		
DispR	PROC		NEAR	
	PUSH		AX	
	PUSH		CX	
	CALL		SETXYR	;设置起始显示行列地址
	CALL		DisplayR		;显示上半行数据
	POP	CX	
	POP	AX	
	INC	AL	
	CALL	SETXYR	;设置起始显示行列地址
	CALL	DisplayR	;显示下半行数据
	RET		
DispR	ENDP	
DisplayL		PROC		NEAR	
	LODSB		
	CALL		WRDataL	;写左半屏数据
	LOOP	DisplayL	
	RET		
DisplayL	ENDP		
DisplayR	PROC		NEAR	
	LODSB		
	CALL		WRDataR	;写左半屏数据
	LOOP	DisplayR	
	RET		
DisplayR	ENDP		

;整点报时
Chime           PROC    NEAR
                PUSH    CX
                PUSH    DX
                MOV     DH, sec
                MOV     DL, min
                MOV     CL, hour
		MOV     CH, 0
                CMP     DH, 0
                JNE     EXIT
                CMP     DL, 0
                JNE     EXIT
                CMP     hour, 22
                JNB	EXIT
                CMP	hour, 6
                JB	EXIT
                CMP	hour,13
                JB	LOOP1
                SUB	CX,12
LOOP1:          CALL	Display_LED
		CALL	alarm_1
                CALL    Delay500ms
                CALL	Display_LED
                CALL    Delay500ms
                CALL	Display_LED
		LOOP   	LOOP1
EXIT:           POP     DX
                POP     CX
                RET
CHIME           ENDP
;延时程序
Delay500ms      proc    near
		CALL	Display_LED
		push    cx
		mov     cx, 50000			
		loop    $
		pop     cx
		ret
Delay500ms      endp 
;闹铃响
alarm_1         proc    near
                push    ax
                push    dx
                push    cx
                call	Display_LED
                mov     dx, Ctrl_8255
                mov     al, 0EH
                out     dx, al
                call	Display_LED
		call    Delay500ms
		call	Display_LED
		mov     dx, Ctrl_8255
		mov     al, 0FH
		out     dx, al
		call	Display_LED
		pop     cx
		pop     dx
		pop     ax
		call	Display_LED
		ret
alarm_1	        endp

SetTime		PROC	NEAR
		LEA	SI,buffer1
		CALL	TimeToBuffer
		MOV	number,0		
Key:		CMP	bFlash,0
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
		MOV	BYTE PTR [SI+BX],10H	;当前设置位置产生闪烁效果
FLASH:		LEA	SI,buffer
		CALL	Display8
		MOV	bFlash,0
Key2:		CALL	GetKeyA
		JNB	Key
		CMP	AL,0EH			;放弃设置
		JNZ	Key1
		JMP	Exit0
Key1:		CMP	AL,0FH
		JZ	SetTime8
SetTime1:	CMP	AL,10			;数值范围为0~9
		JNB	Key			;无效按键
		CMP	number,0
		JNZ	SetTime2
		CMP	AL,3			;调整时的十位数（范围为0~2）
		JNB	Key
		MOV	buffer1 + 7,AL
		JMP	SetTime7
SetTime2:	CMP	number,1
		JNZ	SetTime3
		CMP	buffer1 + 7,2		;调整时的个位当(当时的十位为0和1时,
		JB	SetTime2_1		;其个位范围为0~9，当时为2时，个位范围为0~3)
		CMP	AL,4
		JNB	Key
SetTime2_1:	MOV	buffer1 + 6,AL
		INC	number
		JMP	SetTime7
SetTime3:	CMP	number,3
		JNZ	SetTime4
		CMP	AL,6			;调整分的十位数（范围为0~5）
		JNB	Key
		MOV	buffer1 + 4,AL
		JMP	SetTime7	
SetTime4:	CMP	number,4
		JNZ	SetTime5
		MOV	buffer1 + 3,AL		;调整分的个位数（范围为0~9）
		INC	number
		JMP	SetTime7
SetTime5:	CMP	number,6
		JNZ	SetTime6
		CMP	AL,6			;调整秒的十位数（范围为0~5）
		JB	SetTime5_1
		JMP	Key
SetTime5_1:	MOV	buffer1 + 1,AL
		JMP	SetTime7
SetTime6:	MOV	buffer1,AL		;调整秒的个位数（范围为0~9）
SetTime7:	INC	number
		CMP	number,8
		JNB	SetTime8
		MOV	bFlash,1		;需要刷新
		JMP	Key		
SetTime8:	MOV	AL,buffer1 + 1		;确认
		MOV	BL,10
		MUL	BL
		ADD	AL,buffer1
		MOV	sec,AL			;秒
		MOV	AL,buffer1 + 4
		MUL	BL
		ADD	AL,buffer1 + 3
		MOV	min,AL			;分
		MOV	AL,buffer1 + 7
		MUL	BL
		ADD	AL,buffer1 + 6
		MOV	hour,AL			;时
		CMP	hour,24			;以下程序是实现避免非法显示功能的
		JB	Exit0
		SUB	hour,24
Exit0:		RET
SetTime		ENDP

SetDate		PROC	NEAR
		LEA	SI,buffer3
		CALL	DateToBuffer
		MOV	number1,0		
Key3:		CMP	bFlash1,0
		JZ	Key4
		LEA	SI,buffer3    		;将buffer3中的数据存SI中
		LEA	DI,buffer2
		MOV	CX,8
		REP	MOVSB         		;将buffer3中的数据拷贝到buffer2中
		CMP	halfsec,0
		JNZ	FLASH1
		MOV	BL,number1
		NOT	BL            		;BL = 1111H
		AND	BX,07H        		;BX = 07H
		LEA	SI,buffer2    		;将buffer2的偏移地址存入SI中
		MOV	BYTE PTR [SI+BX],10H	;当前设置位置产生闪烁效果
FLASH1:		LEA	SI,buffer2
		CALL	Display8		;调用显示日期子程序
		MOV	bFlash1,0
Key4:		CALL	GetKeyA   	 	;扫描键盘
		JNB	Key3              	;若无按键则跳转
		CMP	AL,0EH			;放弃设置
		JNZ	Key5            
		JMP	Exit1          		;按E放弃设置，退出返回
Key5:		CMP	AL,0FH      
		JNZ	SetDate1        	;按键不为F则继续设定
		JMP	SetDate8       	        ;按键为F则确定
SetDate1:	CMP	AL,10       		;日期各个为中在10以内
		JNB	Key3			;大于等于10的按键则为无效按键
		CMP	number1,0       	;是否为第一位
		JNZ	SetDate2		
		MOV	buffer3 + 7,AL		;调整年的千位数
		JMP	SetDate7
SetDate2:	CMP	number1,1
		JNZ	SetDate2_1
		MOV	buffer3 + 6,AL		;调整年的百位数
		JMP	SetDate7
SetDate2_1:	CMP	number1,2
		JNZ	SetDate3
		MOV	buffer3 + 5,AL		;调整年的十位数
		JMP	SetDate7
SetDate3:	CMP	number1,3
		JNZ	SetDate4
		MOV	buffer3 + 4,AL		;调整年的个位数
		JMP	SetDate7
SetDate4:       CALL    IsBissextile 		;判断是否为闰年		
		CMP	number1,4
		JNZ	SetDate4_1
		CMP	AL,2
		JB	SetDate4_0
		JMP 	Key3			;无效按键
SetDate4_0:	MOV	buffer3 + 3,AL		;调整月的十位数
		JMP	SetDate7
SetDate4_1:	CMP	number1,5
		JNZ	SetDate5
		CMP	buffer3 + 3,0		;调整月的个位数
		JZ	SetDate4_2		;月的十位是0则跳转
		CMP	AL,3
		JB	SetDate4_2_0
		JMP     Key3			;无效按键
SetDate4_1_0:	CMP	AL,0
		JNB	SetDate4_2_0
		JMP	Key3
SetDate4_2:	CMP	AL,0
		JA	SetDate4_2_0
		JMP 	Key3
SetDate4_2_0:	MOV	buffer3 + 2,AL		;月的个位数
		JMP	SetDate7 
SetDate5:	CALL    IsMonthHas30day   	;判断是否为天数为30天的月份
		PUSH    AX
		MOV     AL,buffer3 + 3
		MOV	BL,10
		MUL     BL
		ADD     AL,buffer3 + 2    	;将当前月份记入AL中
		MOV     month,AL          	;将AL存入month中
		POP	AX
		CMP	number1,6
		JNZ	SetDate6
		CMP     month,2         	;是否为2月
		JNZ     SetDate5_0		;不是2月则跳转
		CMP     AL,3
		JB	SetDate5_2
		JMP     Key3
SetDate5_2:	JMP     SetDate5_1
SetDate5_0:	CMP 	AL,4			;调整日的十位数
		JB	SetDate5_1
		JMP	Key3
SetDate5_1:	MOV	buffer3 + 1,AL
		JMP	SetDate7
SetDate6:	CMP	number1,7
		JNZ	SetDate8
		CMP 	month,2			;判断是否为2月
        	JNZ 	SetDate6_0		;不是2月则跳转
		CMP	Bissextile,0		;是2月，判断是否为闰年
		JZ	SetDate6_2		;不是闰跳转
		JMP	SetDate6_1		;是闰年
SetDate6_2:	CMP	AL,9
		JB	SetDate6_1
		JMP	Key3
SetDate6_0: 	CMP 	buffer3 + 1 ,3		;判断日的十位是否为3
		JNZ	SetDate6_1		;不是3跳转
		CMP	MonthHas30Day,0		;是3，判断是否为小月
		JZ	SetDate6_3		;不是小月则跳转
		CMP	AL,1
		JB	SetDate6_1
		JMP	Key3
SetDate6_3:	CMP	AL,2
		JB	SetDate6_1
		JMP	Key3			
SetDate6_1: 	MOV	buffer3,AL		;调整年的个位数
SetDate7:	INC	number1
		CMP	number1,8
		JNB	SetDate8       	 	;大于等于第8位则确定
		MOV	bFlash1,1		;8位没设定完则继续，日期需要刷新
		JMP	Key3		
SetDate8:	MOV	AL,buffer3 + 1		;确认
		MOV	BL,10
		MUL	BL
		ADD	AL,buffer3
		MOV	day,AL			;日
		MOV	AL,buffer3 + 3
		MUL	BL
		MOV	BL,buffer3 + 2
		CMP	BL,80H
		JB	SetDate8_4
		SUB	BL,80H
SetDate8_4:	ADD	AL,BL
		MOV	month,AL		;月
		MOV	AL,buffer3 + 5
		MOV	BL,10
		MUL	BL
		MOV	BL,buffer3 + 4
		CMP	BL,080H
		JB	SetDate8_5
		SUB	BL,080H
SetDate8_5:	ADD	AL,BL
		MOV	year0,AL
		MOV	AL,buffer3 + 7
		MOV	BL,10
		MUL	BL
		ADD	AL,buffer3 + 6
		MOV	year1,AL
		CALL	IsBissextile
		CMP	month,12
		JNA	SetDate8_0		;以下程序是实现避免非法显示功能的
		SUB	month,12
SetDate8_0:	CMP	month,2
		JNZ	SetDate8_1
		CMP	Bissextile,1
		JZ	SetDate8_3
		CMP	day,28
		JNA	Exit1
		SUB	day,28
		JMP	Exit1
SetDate8_1:	CALL	IsMonthHas30day
		CMP	MonthHas30Day,1
		JNZ	SetDate8_2
		CMP	day,30
		JNA	Exit1
		SUB	day,30
		JMP	Exit1
SetDate8_2:	CMP	day,31
		JNA	Exit1
		SUB	day,31
		JMP	Exit1
SetDate8_3:	CMP	day,29
		JNA	Exit1
		SUB	day,29
		JMP	Exit1
Exit1:		RET
SetDate		ENDP

IsBissextile	PROC	NEAR
                PUSH    AX
                PUSH    BX
                PUSH    DX
                LEA     SI,buffer3
                MOV     AL,buffer3 + 7      	;年的千位数
                XOR	AH,AH
                MOV     BL,10               
                MUL     BL                  	;年的千位数*10
                ADD     AL,buffer3 + 6      	;年的千位数*10+年的百位数
                MUL     BL                  	;(年的千位数*10+年的百位数)*10
                ADD     AL,buffer3 + 5      	;(年的千位数*10+年的百位数)*10+年的十位数
                MUL     BL                  	;[(年的千位数*10+年的百位数)*10+年的十位数]*10
                ADD     AL,buffer3 + 4      	;[(年的千位数*10+年的百位数)*10+年的十位数]*10+年的各位位数
                MOV     year,AX
                XOR     DX,DX 
                MOV     BX,400
                DIV     BX
                CMP     DX,0               	;能整除DX＝0
                JZ      IsBissextile2      	;能被400整除为闰年
                
                MOV     AX,year 
                XOR     DX,DX
                MOV     BX,4
                DIV     BX
                CMP     DX,0
                JZ      IsBissextile1      	;能被4整除则跳转
                JMP     IsBissextile3
IsBissextile1:  MOV     AX,year 
                XOR     DX,DX
                MOV     BX,100
                DIV     BX
                CMP     DX,0
                JZ      IsBissextile3       	;能被100整除则跳转    
IsBissextile2:  MOV     Bissextile,1       	;能被4整除不能被100整除为闰年
		JMP	PopT

IsBissextile3:  MOV     Bissextile,0       	;不能被4整除不是闰年
                                           	;能被4整除且能被100整除的不是闰年
PopT:		POP	DX
		POP	BX
		POP	AX
		RET          
IsBissextile	ENDP

IsMonthHas30day	PROC	NEAR
		PUSH 	AX
   		PUSH	BX
    		MOV	AL,buffer3 + 3
    		MOV	BL,10
    		MUL	BL
    		ADD	AL,buffer3 + 2
    		CMP	AX,4
    		JZ	Yes
    		CMP	AX,6
    		JZ	Yes
    		CMP	AX,9
    		JZ	Yes
    		CMP	AX,11
    		JZ	Yes
    		MOV	MonthHas30Day,0
    		JMP	Pop1
 Yes:		MOV	MonthHas30Day,1
 Pop1:   	POP	BX
 		POP	AX
 		RET	
IsMonthHas30day	ENDP

;显示时分秒
Display_LED	PROC	NEAR	
		LEA	SI,buffer	
		CALL	TimeToBuffer	
		LEA	SI,buffer	
		CALL	Display8		;显示
			RET		
Display_LED	ENDP

;显示年月日
Display_LED1	PROC	NEAR
		LEA	SI,buffer2
		CALL	DateToBuffer
		LEA	SI,buffer2
		CALL	Display8		;显示
		RET
Display_LED1	ENDP

;hour min sec转化成可显示格式
TimeToBuffer	PROC	NEAR	
	MOV	AL,sec	
	XOR	AH,AH	
	MOV	BL,10	
	DIV	BL	
	MOV	[SI],AH	
	MOV	[SI + 1],AL	;秒
	MOV	BYTE PTR [SI + 2],10H	;这位只显示g（中间的横杠）
	MOV	AL,min	
	XOR	AH,AH	
	DIV	BL	
	MOV	[SI + 3],AH	
	MOV	[SI + 4],AL		;分
	MOV	BYTE PTR [SI + 5],10H	;这位只显示g（中间的横杠）
	MOV	AL,hour	
	XOR	AH,AH	
	DIV	BL	
	MOV	[SI + 6],AH		
	MOV	[SI + 7],AL	;时
	RET		
TimeToBuffer	ENDP

DateToBuffer	PROC	NEAR
		MOV	AL,day
		XOR	AH,AH
		MOV	BL,10
		DIV	BL
		MOV	[SI],AH			;余数为日的个位
		MOV	[SI + 1],AL		;商为日的十位
		MOV	AL,month
		XOR	AH,AH
		DIV	BL
		MOV	[SI + 3],AL
		;MOV	[SI + 2],AH		;余数为月的个位
		;MOV	AL,0FFH
		MOV	BL,80H
		OR	AH,BL
		mov	[SI + 2],AH
		;MOV	[SI + 3],AL		;商为月的十位
		MOV	AL,year0
		XOR	AH,AH
		mov	bl,10
		DIV	BL
		MOV	[SI + 5],AL		;商为年的十位
		MOV	BL,80H
		OR	AH,BL
		MOV	[SI + 4],AH		;余数为年的个位
		;MOV	[SI + 5],AL		;商为年的十位
		MOV	BL,10
		MOV	AL,year1
		XOR	AH,AH
		DIV	BL
		MOV	[SI + 6],AH		;余数为年的百位
		MOV	[SI + 7],AL		;商为年的千位
		RET
DateToBuffer	ENDP
		
;0.5s产生一次中断
CalendarInt:	PUSH	AX
		PUSH	DX
		MOV	bFlash,1		;时间是否需要刷新
		MOV	bFlash1,1		;日期是否需要刷新
		INC	halfsec
		CMP	halfsec,2
		JZ	CalendarInt7
		JMP	CalendarInt1
CalendarInt7:	MOV	bNeedDisplay,1
		MOV	bNeedDisplay1,1
		MOV	halfsec,0
		INC	sec
		CMP	sec,60                 
		JZ	CalendarInt8            ;秒满60则跳转
		JMP	CalendarInt1             
CalendarInt8:	MOV	sec,0           ;当秒为60时将秒置为0
		INC	min                     ;给分加1
		CMP	min,60
		JZ	CalendarInt9            ;分满60则跳转
		JMP	CalendarInt1            
CalendarInt9:	MOV	min,0           ;当分为60时将分置为0
		INC	hour                    ;给时加1
		CMP	hour,24
		JNZ	CalendarInt1
		MOV	hour,0                  ;当时满24时将时置为0
		INC	day                     ;给天加1
     	
CalendarInt2:	CMP	month,2			;是否为2月
		JNZ     CalendarInt3		;不是2月则跳转
		CMP	Bissextile,1		;是否为闰年（0为否，1为是）
		JNZ	CalendarInt5		;不是闰年则跳转
		CMP	day,30			;是闰年
		JNZ	CalendarInt1
		JMP	CalendarInt6 
		
CalendarInt5:	CMP	day,29
		JNZ	CalendarInt1
		JMP	CalendarInt6
      
CalendarInt3:	CMP	MonthHas30Day,0 	;是否为天数为30天的月份（0为否，1为是）
		JNZ	CalendarInt4		;是小月则跳转
		CMP	day,32			;不是小月
		JNZ	CalendarInt1
		JMP	CalendarInt6  
		
CalendarInt4:	CMP	day,31
		JNZ	CalendarInt1  
		
CalendarInt6:	MOV	day,1
		INC 	month
		CMP	month,13
		JNZ	CalendarInt1
		MOV	month,1
		INC 	year0
		CMP	year0,100
		JNZ	CalendarInt1
		MOV	year0,0
		INC	year1  
		
CalendarInt1:	MOV	DX,IO8259_0
		MOV	AL,20H
		OUT	DX,AL
		POP	DX
		POP	AX
		IRET

Init8255	PROC		NEAR
	MOV 	DX,	Ctrl_8255
	MOV	AL,	0FH
	OUT	DX,	AL
	CALL	Display_LED
	RET
Init8255	ENDP
Init8253	PROC		NEAR	
	MOV	DX,Con_8253	
	MOV	AL,34H	
	OUT	DX,AL	;计数器T0设置在模式2状态,HEX计数
	MOV	DX,T0_8253	
	MOV	AL,12H	
	OUT	DX,AL	
	MOV	AL,7AH	
	OUT	DX,AL	;CLK0=62.5kHz,0.5s定时
	RET		
Init8253		ENDP		
Init8259	PROC	NEAR	
	MOV	DX,IO8259_0	
	MOV		AL,13H	
	OUT		DX,AL	
	MOV		DX,IO8259_1	
	MOV		AL,08H	
	OUT	DX,AL	
	MOV	AL,09H	
	OUT		DX,AL	
	MOV	AL,0FEH	
	OUT		DX,AL	
	RET		
Init8259		ENDP		
WriIntver	PROC	NEAR	
	PUSH		ES	
	MOV	AX,0	
	MOV		ES,AX	
	MOV		DI,20H	
	LEA	AX,CalendarInt	
	STOSW		
	MOV	AX,CS	
	STOSW		
	POP		ES	
	RET		
WriIntver	ENDP	

	END	START	

