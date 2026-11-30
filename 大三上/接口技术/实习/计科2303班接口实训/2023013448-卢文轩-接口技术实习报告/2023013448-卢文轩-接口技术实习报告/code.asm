; ===================== 端口定义=====================
IO244        EQU 0230H          ; 2位拨码/开关输入（仅用bit0~bit1）
IO8255_CTL   EQU 0273H          ; 8255 控制口
IO8255_PA    EQU 0270H          ; 8255 A口：LED/显示输出
IO8255_PC    EQU 0272H          ; 8255 C口：蜂鸣器等控制（PC7）

; 12864J（KS0108）LCD 端口（左右两片各 64x64）
WR_COM_AD_L  EQU 0264H          ; 左片写命令
WR_COM_AD_R  EQU 0260H          ; 右片写命令
WR_DATA_AD_L EQU 0266H          ; 左片写数据
WR_DATA_AD_R EQU 0262H          ; 右片写数据
RD_BUSY_AD   EQU 0261H          ; 读忙标志（D7=1忙）

; LCD 命令基址
X_BASE       EQU 0B8H           ; 设置页地址：0xB8 + page(0..7)
Y_BASE       EQU 040H           ; 设置列地址：0x40 + col(0..63)
FIRSTLINE    EQU 0C0H           ; 设置起始行（显示起始行）

; ===================== 堆栈 =====================
SSEG SEGMENT STACK
    DW 256 DUP (0)
SSEG ENDS

; ===================== 数据区 =====================
DSEG SEGMENT
; --- 计数与方向 ---
Counter      DB 00H             ; 0..63 计数（用于LED显示）
DirFlag      DB 00H             ; 方向标志：0=Dir2，1=Dir1（由开关bit1决定）
LastSwitch   DB 00H             ; 上一次的开关状态（用于边沿检测）

Total_Car    DB 00H             ; 总车数（0..63饱和）
Car_Dir1     DB 00H             ; Dir1车数（0..63饱和）
Car_Dir2     DB 00H             ; Dir2车数（0..63饱和）

; --- 右半屏曲线：保存最近64次采样（环形缓冲）---
HistIdx      DB 00H             ; 写入索引（0..63）
HistDir1     DB 64 DUP (0)      ; Dir1历史
HistDir2     DB 64 DUP (0)      ; Dir2历史

; --- 右LCD显存缓冲：8页 * 64列 = 512字节 ---
GraphBuf     DB 512 DUP (0)

; --- 左侧文本（0结尾）---
TotalStr     DB 'TOTAL: ',0
Dir1Str      DB 'DIR1: ',0
Dir2Str      DB 'DIR2: ',0

; --- 6x8 数字字模（按列存放，bit0在上）---
DigitFont    DB 3EH,51H,49H,45H,3EH,00H
             DB 00H,42H,7FH,40H,00H,00H
             DB 62H,51H,49H,49H,46H,00H
             DB 22H,49H,49H,49H,36H,00H
             DB 18H,14H,12H,7FH,10H,00H
             DB 2FH,49H,49H,49H,31H,00H
             DB 3EH,49H,49H,49H,32H,00H
             DB 01H,71H,09H,05H,03H,00H
             DB 36H,49H,49H,49H,36H,00H
             DB 26H,49H,49H,49H,3EH,00H

; --- 6x8 字母字模（用于 TOTAL / DIR1 / DIR2 等）---
Font_A       DB 7EH,09H,09H,09H,7EH,00H
Font_D       DB 7FH,41H,41H,41H,3EH,00H
Font_I       DB 41H,41H,7FH,41H,41H,00H
Font_L       DB 7FH,40H,40H,40H,40H,00H
Font_O       DB 3EH,41H,41H,41H,3EH,00H
Font_R       DB 7FH,09H,19H,29H,46H,00H
Font_T       DB 01H,01H,7FH,01H,01H,00H
Font_Colon   DB 00H,00H,14H,00H,00H,00H
SpaceFont    DB 00H,00H,00H,00H,00H,00H
DSEG ENDS

; ===================== 代码区 =====================
CSEG SEGMENT
ASSUME CS:CSEG, DS:DSEG, SS:SSEG

START:
    MOV AX, DSEG
    MOV DS, AX

    CALL Init8255            ; 初始化8255
    CALL LCD_INIT            ; 初始化LCD并清屏

    CALL UpdateHistory       ; 初始把(Dir1/Dir2)计数记录进历史（全0）

    CALL ReadSwitch
    MOV  LastSwitch, AL      ; 保存初始开关状态

MAIN_LOOP:
    ; 读取当前开关状态到 AL，同时备份到 AH 传给后续子程序使用
    CALL ReadSwitch
    MOV  AH, AL

    CALL CheckCountTrigger   ; 检测bit0下降沿触发计数/记录曲线/蜂鸣
    CALL UpdateDir           ; 根据bit1更新方向标志
    CALL UpdateLeds          ; 更新LED显示
    CALL LCD_ShowData        ; 刷新左侧数字 + 右侧曲线

    MOV  LastSwitch, AH      ; 更新“上一次开关状态”
    CALL Delay               ; 简单消抖/节拍延时
    JMP  MAIN_LOOP

; ===================== 8255 与输入 =====================

Init8255 PROC NEAR
    ; 8255方式0：全部作为输出
    MOV DX, IO8255_CTL
    MOV AL, 10000000B
    OUT DX, AL

    ; PC 全置1（蜂鸣器默认关闭等）
    MOV DX, IO8255_PC
    MOV AL, 0FFH
    OUT DX, AL
    RET
Init8255 ENDP

ReadSwitch PROC NEAR
    ; 仅取低2位：bit0=计数触发输入，bit1=方向输入
    MOV DX, IO244
    IN  AL, DX
    AND AL, 03H
    RET
ReadSwitch ENDP

; ===================== 计数触发（下降沿） =====================

CheckCountTrigger PROC NEAR
    PUSH AX

    ; 检测 bit0 下降沿：LastSwitch.bit0 = 1 且 Current(AH).bit0 = 0
    MOV AL, LastSwitch
    AND AL, 01H
    CMP AL, 01H
    JNZ TRIGGER_END

    MOV AL, AH
    AND AL, 01H
    CMP AL, 00H
    JNZ TRIGGER_END

    ; 触发一次计数：Counter 0..63循环（用于LED条显示）
    MOV AL, Counter
    ADD AL, 01H
    AND AL, 3FH
    MOV Counter, AL

    ; 总数Total_Car做饱和：最大63
    INC Total_Car
    CMP Total_Car, 64
    JB  NO_CAP_TOTAL
    MOV Total_Car, 63
NO_CAP_TOTAL:

    ; 按方向对Dir1/Dir2计数（同样饱和到63）
    MOV AL, DirFlag
    CMP AL, 01H
    JZ  DIR1_ADD

    ; 方向=Dir2
    INC Car_Dir2
    CMP Car_Dir2, 64
    JB  NO_CAP2
    MOV Car_Dir2, 63
NO_CAP2:
    JMP TRIGGER_CONT

DIR1_ADD:
    INC Car_Dir1
    CMP Car_Dir1, 64
    JB  NO_CAP1
    MOV Car_Dir1, 63
NO_CAP1:

TRIGGER_CONT:
    ; 每次触发都记录历史（两条曲线同步采样）
    CALL UpdateHistory
    CALL Beep

TRIGGER_END:
    POP AX
    RET
CheckCountTrigger ENDP

Beep PROC NEAR
    ; 通过PC7输出产生短促蜂鸣
    PUSH AX
    PUSH DX
    PUSH CX

    MOV DX, IO8255_PC
    MOV AL, 07FH            ; PC7=0
    OUT DX, AL

    MOV CX, 00FFH
BEEP_DELAY:
    LOOP BEEP_DELAY

    MOV AL, 0FFH            ; PC7=1
    OUT DX, AL

    POP CX
    POP DX
    POP AX
    RET
Beep ENDP

UpdateDir PROC NEAR
    ; bit1 -> DirFlag：0=Dir2，1=Dir1
    MOV AL, AH
    AND AL, 02H
    SHR AL, 1
    CMP AL, DirFlag
    JZ  DIR_NO_CHANGE
    MOV DirFlag, AL
DIR_NO_CHANGE:
    RET
UpdateDir ENDP

UpdateLeds PROC NEAR
    ; PA口输出：低2位指示方向；高6位显示Counter（反相后左移2位）
    PUSH AX
    PUSH DX

    ; 方向指示：Dir1点亮LED0，Dir2点亮LED1
    MOV AL, 03H
    CMP DirFlag, 01H
    JZ  DIR1_ON
    MOV AL, 02H
    JMP DIR_END
DIR1_ON:
    MOV AL, 01H
DIR_END:
    ; Counter 显示到 PA[7:2]
    PUSH AX
    MOV AL, Counter
    AND AL, 3FH
    NOT AL
    SHL AL, 2
    MOV BL, AL
    POP AX
    OR  AL, BL

    MOV DX, IO8255_PA
    OUT DX, AL

    POP DX
    POP AX
    RET
UpdateLeds ENDP

Delay PROC NEAR
    ; 主循环粗略延时（兼顾消抖/刷新速度）
    PUSH CX
    MOV CX, 0FFFFH
DLY1:
    LOOP DLY1
    POP CX
    RET
Delay ENDP

; ============ LCD底层：延时 / Busy等待 / 设置页列 ============

LCD_DelayMS PROC NEAR
    ; 粗略延时（与时钟相关，用于LCD上电/命令间隔）
    PUSH CX
    MOV CX, 0100H
DMS1:
    MOV AX, 0100H
DMS2:
    DEC AX
    JNZ DMS2
    LOOP DMS1
    POP CX
    RET
LCD_DelayMS ENDP

; 写左片命令：AL=命令；带忙等待超时保护
WRComL PROC NEAR
    PUSH AX
    PUSH CX
    PUSH DX
    MOV DX, WR_COM_AD_L
    OUT DX, AL
    MOV CX, 4000H
WCL_WAIT:
    MOV DX, RD_BUSY_AD
    IN  AL, DX
    TEST AL, 80H            ; D7=1表示忙
    JZ   WCL_DONE
    LOOP WCL_WAIT
WCL_DONE:
    POP DX
    POP CX
    POP AX
    RET
WRComL ENDP

; 写左片数据：AL=数据；带忙等待
WRDataL PROC NEAR
    PUSH AX
    PUSH CX
    PUSH DX
    MOV DX, WR_DATA_AD_L
    OUT DX, AL
    MOV CX, 4000H
WDL_WAIT:
    MOV DX, RD_BUSY_AD
    IN  AL, DX
    TEST AL, 80H
    JZ   WDL_DONE
    LOOP WDL_WAIT
WDL_DONE:
    POP DX
    POP CX
    POP AX
    RET
WRDataL ENDP

; 写右片命令
WRComR PROC NEAR
    PUSH AX
    PUSH CX
    PUSH DX
    MOV DX, WR_COM_AD_R
    OUT DX, AL
    MOV CX, 4000H
WCR_WAIT:
    MOV DX, RD_BUSY_AD
    IN  AL, DX
    TEST AL, 80H
    JZ   WCR_DONE
    LOOP WCR_WAIT
WCR_DONE:
    POP DX
    POP CX
    POP AX
    RET
WRComR ENDP

; 写右片数据
WRDataR PROC NEAR
    PUSH AX
    PUSH CX
    PUSH DX
    MOV DX, WR_DATA_AD_R
    OUT DX, AL
    MOV CX, 4000H
WDR_WAIT:
    MOV DX, RD_BUSY_AD
    IN  AL, DX
    TEST AL, 80H
    JZ   WDR_DONE
    LOOP WDR_WAIT
WDR_DONE:
    POP DX
    POP CX
    POP AX
    RET
WRDataR ENDP

; 设置左片显示地址：AL=page(0..7)，AH=col(0..63)
SETXYL PROC NEAR
    PUSH AX
    PUSH BX
    MOV BL, AH
    OR  AL, X_BASE
    CALL WRComL
    MOV AL, BL
    OR  AL, Y_BASE
    CALL WRComL
    POP BX
    POP AX
    RET
SETXYL ENDP

; 设置右片显示地址：AL=page(0..7)，AH=col(0..63)
SETXYR PROC NEAR
    PUSH AX
    PUSH BX
    MOV BL, AH
    OR  AL, X_BASE
    CALL WRComR
    MOV AL, BL
    OR  AL, Y_BASE
    CALL WRComR
    POP BX
    POP AX
    RET
SETXYR ENDP

; ===================== LCD初始化/清屏 =====================

LCDClear PROC NEAR
    ; 清左片全屏（8页*64列）
    MOV AL, 0
CL_L_PAGE:
    PUSH AX
    MOV AH, 0
    CALL SETXYL
    MOV CX, 64
CL_L_LOOP:
    XOR AL, AL
    CALL WRDataL
    LOOP CL_L_LOOP
    POP AX
    INC AL
    CMP AL, 8
    JNZ CL_L_PAGE

    ; 清右片全屏
    MOV AL, 0
CL_R_PAGE:
    PUSH AX
    MOV AH, 0
    CALL SETXYR
    MOV CX, 64
CL_R_LOOP:
    XOR AL, AL
    CALL WRDataR
    LOOP CL_R_LOOP
    POP AX
    INC AL
    CMP AL, 8
    JNZ CL_R_PAGE
    RET
LCDClear ENDP

LCD_INIT PROC NEAR
    ; 上电延时 + 关闭显示/设置起始行/清屏/打开显示
    CALL LCD_DelayMS
    CALL LCD_DelayMS
    CALL LCD_DelayMS

    MOV AL, 3EH             ; Display OFF
    CALL WRComL
    MOV AL, FIRSTLINE
    CALL WRComL

    MOV AL, 3EH
    CALL WRComR
    MOV AL, FIRSTLINE
    CALL WRComR

    CALL LCDClear

    MOV AL, 3FH             ; Display ON
    CALL WRComL
    MOV AL, 3FH
    CALL WRComR
    RET
LCD_INIT ENDP

; 清左片一整行（按页清：64列）
; IN: BH=page(0..7)
ClearLineL PROC NEAR
    PUSH AX
    PUSH CX
    MOV AL, BH
    MOV AH, 0
    CALL SETXYL
    MOV CX, 64
    XOR AL, AL
CLL_LOOP:
    CALL WRDataL
    LOOP CLL_LOOP
    POP CX
    POP AX
    RET
ClearLineL ENDP

; ===================== 左片字符显示（6x8） =====================

; 根据ASCII返回6字节字模指针：SI -> 字模
GetFontPtr6x8 PROC NEAR
    PUSH AX
    PUSH DX

    CMP AL, ' '
    JNZ GF_NOT_SPACE
    LEA SI, SpaceFont
    JMP GF_DONE

GF_NOT_SPACE:
    CMP AL, ':'
    JNZ GF_NOT_COLON
    LEA SI, Font_Colon
    JMP GF_DONE

GF_NOT_COLON:
    ; 数字0..9
    CMP AL, '0'
    JB  GF_LETTERS
    CMP AL, '9'
    JA  GF_LETTERS

    SUB AL, '0'
    XOR AH, AH
    MOV DL, 6
    MUL DL                 ; AX = digit * 6
    LEA SI, DigitFont
    ADD SI, AX
    JMP GF_DONE

GF_LETTERS:
    ; 仅覆盖程序需要的字母，其它回退为空格
    CMP AL, 'A'
    JNZ GF_CHK_D
    LEA SI, Font_A
    JMP GF_DONE
GF_CHK_D:
    CMP AL, 'D'
    JNZ GF_CHK_I
    LEA SI, Font_D
    JMP GF_DONE
GF_CHK_I:
    CMP AL, 'I'
    JNZ GF_CHK_L
    LEA SI, Font_I
    JMP GF_DONE
GF_CHK_L:
    CMP AL, 'L'
    JNZ GF_CHK_O
    LEA SI, Font_L
    JMP GF_DONE
GF_CHK_O:
    CMP AL, 'O'
    JNZ GF_CHK_R
    LEA SI, Font_O
    JMP GF_DONE
GF_CHK_R:
    CMP AL, 'R'
    JNZ GF_CHK_T
    LEA SI, Font_R
    JMP GF_DONE
GF_CHK_T:
    CMP AL, 'T'
    JNZ GF_FALLBACK
    LEA SI, Font_T
    JMP GF_DONE

GF_FALLBACK:
    LEA SI, SpaceFont

GF_DONE:
    POP DX
    POP AX
    RET
GetFontPtr6x8 ENDP

; 在左片绘制一个6x8字符
; IN: AL=ASCII字符，BH=page，BL=col
DrawCharL6x8 PROC NEAR
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    MOV DL, AL
    MOV AL, BH
    MOV AH, BL
    CALL SETXYL

    MOV AL, DL
    CALL GetFontPtr6x8

    MOV CX, 6
DCL_LOOP:
    MOV AL, [SI]
    CALL WRDataL
    INC SI
    LOOP DCL_LOOP

    POP SI
    POP DX
    POP CX
    POP BX
    POP AX
    RET
DrawCharL6x8 ENDP

; 在左片绘制以0结尾的字符串
; IN: DS:SI->字符串，BH=page，BL=起始col；OUT: BL=结束col
DrawStringL PROC NEAR
    PUSH AX
DSL_NEXT:
    MOV AL, [SI]
    CMP AL, 0
    JZ  DSL_DONE
    CALL DrawCharL6x8
    ADD BL, 6
    INC SI
    JMP DSL_NEXT
DSL_DONE:
    POP AX
    RET
DrawStringL ENDP

; 显示0..63的两位数（十位为0时显示空格）
; IN: AL=数值，BH=page，BL=col
Draw2DigitL PROC NEAR
    PUSH AX
    PUSH BX
    PUSH DX

    AAM                     ; AH=十位，AL=个位
    MOV DH, AH
    MOV DL, AL

    ; 十位为0时不显示0，显示空格更美观
    MOV AL, DH
    CMP AL, 0
    JNZ D2_T_OK
    MOV AL, ' '
    JMP D2_T_DRAW
D2_T_OK:
    ADD AL, '0'
D2_T_DRAW:
    CALL DrawCharL6x8

    ADD BL, 6
    MOV AL, DL
    ADD AL, '0'
    CALL DrawCharL6x8

    POP DX
    POP BX
    POP AX
    RET
Draw2DigitL ENDP

; ============== 右半屏曲线：历史/绘制/刷新 =============

; 把当前Dir1/Dir2计数写入历史环形缓冲（每次触发采样一次）
UpdateHistory PROC NEAR
    PUSH AX
    PUSH BX
    PUSH SI

    XOR BH, BH
    MOV BL, HistIdx

    ; Dir1
    LEA SI, HistDir1
    ADD SI, BX
    MOV AL, Car_Dir1
    MOV [SI], AL

    ; Dir2
    LEA SI, HistDir2
    ADD SI, BX
    MOV AL, Car_Dir2
    MOV [SI], AL

    ; 索引递增（0..63循环）
    MOV AL, HistIdx
    INC AL
    AND AL, 3FH
    MOV HistIdx, AL

    POP SI
    POP BX
    POP AX
    RET
UpdateHistory ENDP

; 根据历史数据生成GraphBuf（两条连线曲线）
BuildGraphBuffer PROC NEAR
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI
    PUSH BP
    PUSH ES

    MOV AX, DS
    MOV ES, AX

    ; GraphBuf清零（8页*64列）
    LEA DI, GraphBuf
    MOV CX, 512
    XOR AL, AL
    REP STOSB

    XOR BL, BL              ; x=0..63
    MOV DH, 0               ; prevY1
    MOV DL, 0               ; prevY2

BG_X_LOOP:
    ; idx = (HistIdx + x) & 63 
    MOV AL, HistIdx
    ADD AL, BL
    AND AL, 3FH
    MOV BP, AX

    ; 取Dir1样本（0..63），缩放到0..31，并翻转使值大时更靠上
    LEA SI, HistDir1
    ADD SI, BP
    MOV AL, [SI]
    SHR AL, 1               ; 0..31
    MOV CH, 31
    SUB CH, AL              ; curY1 = 31 - (value>>1)

    ; 取Dir2样本：同样缩放到0..31，再平移到32..63（下半区）
    LEA SI, HistDir2
    ADD SI, BP
    MOV AL, [SI]
    SHR AL, 1               ; 0..31
    MOV CL, 31
    SUB CL, AL
    ADD CL, 32              ; curY2 = 32 + (31 - (value>>1))

    ; --------- 绘制Dir1连线（上半区）---------
    CMP BL, 0
    JZ  BG_DRAW_POINT1_ONLY

    ; 计算需要填充的y范围：min..max
    MOV AL, CH
    MOV AH, DH
    CMP AL, AH
    JBE BG_NO_SWAP1
    XCHG AL, AH
BG_NO_SWAP1:
    MOV DH, AL              ; minY
    MOV BH, AH              ; maxY

BG_Y_LOOP1:
    ; 定位到 GraphBuf[page*64 + x]，并置位对应bit
    MOV AL, DH
    SHR AL, 3               ; page = y/8
    XOR AH, AH
    SHL AX, 6               ; page*64

    LEA DI, GraphBuf
    ADD DI, AX

    XOR AH, AH
    MOV AL, 63
    SUB AL, BL              ; x映射
    ADD DI, AX

    MOV AL, DH
    AND AL, 7               ; bit = y%8
    PUSH CX
    MOV CL, AL
    MOV AL, 1
    SHL AL, CL
    OR  [DI], AL
    POP CX

    INC DH
    CMP DH, BH
    JBE BG_Y_LOOP1
    JMP BG_AFTER_DRAW1

BG_DRAW_POINT1_ONLY:
    ; x=0时仅画一个点
    MOV DH, CH
    MOV BH, CH
    JMP BG_Y_LOOP1

BG_AFTER_DRAW1:
    MOV DH, CH              ; prevY1 = curY1

    ; --------- 绘制Dir2连线（下半区）---------
    CMP BL, 0
    JZ  BG_DRAW_POINT2_ONLY

    MOV AL, CL
    MOV AH, DL
    CMP AL, AH
    JBE BG_NO_SWAP2
    XCHG AL, AH
BG_NO_SWAP2:
    MOV DL, AL              ; minY
    MOV BH, AH              ; maxY

BG_Y_LOOP2:
    MOV AL, DL
    SHR AL, 3               ; page
    XOR AH, AH
    SHL AX, 6               ; page*64

    LEA DI, GraphBuf
    ADD DI, AX

    XOR AH, AH
    MOV AL, 63
    SUB AL, BL
    ADD DI, AX

    MOV AL, DL
    AND AL, 7
    PUSH CX
    MOV CL, AL
    MOV AL, 1
    SHL AL, CL
    OR  [DI], AL
    POP CX

    INC DL
    CMP DL, BH
    JBE BG_Y_LOOP2
    JMP BG_AFTER_DRAW2

BG_DRAW_POINT2_ONLY:
    MOV DL, CL
    MOV BH, CL
    JMP BG_Y_LOOP2

BG_AFTER_DRAW2:
    MOV DL, CL              ; prevY2 = curY2

    INC BL
    CMP BL, 64
    JZ  BG_X_LOOP_END
    JMP BG_X_LOOP

BG_X_LOOP_END:
    POP ES
    POP BP
    POP DI
    POP SI
    POP DX
    POP CX
    POP BX
    POP AX
    RET
BuildGraphBuffer ENDP

; 将GraphBuf整屏刷新到右片LCD（8页*64列）
FlushGraphR PROC NEAR
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH SI

    MOV BL, 0               ; page=0..7
FGR_PAGE_LOOP:
    MOV AL, BL
    MOV AH, 0
    CALL SETXYR

    XOR AH, AH
    MOV AL, BL
    SHL AX, 6               ; page*64
    LEA SI, GraphBuf
    ADD SI, AX

    MOV CX, 64
FGR_COL_LOOP:
    MOV AL, [SI]
    CALL WRDataR
    INC SI
    LOOP FGR_COL_LOOP

    INC BL
    CMP BL, 8
    JZ  FGR_PAGE_LOOP_END
    JMP FGR_PAGE_LOOP

FGR_PAGE_LOOP_END:
    POP SI
    POP CX
    POP BX
    POP AX
    RET
FlushGraphR ENDP

; ========= 综合显示：左侧文字/数字 + 右侧曲线 ========

LCD_ShowData PROC NEAR
    PUSH AX
    PUSH BX
    PUSH SI

    ; 左片：3行
    MOV BH, 0
    CALL ClearLineL
    MOV BL, 0
    LEA SI, TotalStr
    CALL DrawStringL
    MOV AL, Total_Car
    CALL Draw2DigitL

    MOV BH, 2
    CALL ClearLineL
    MOV BL, 0
    LEA SI, Dir1Str
    CALL DrawStringL
    MOV AL, Car_Dir1
    CALL Draw2DigitL

    MOV BH, 4
    CALL ClearLineL
    MOV BL, 0
    LEA SI, Dir2Str
    CALL DrawStringL
    MOV AL, Car_Dir2
    CALL Draw2DigitL

    ; 右片：两条曲线（Dir1上半区，Dir2下半区）
    CALL BuildGraphBuffer
    CALL FlushGraphR

    POP SI
    POP BX
    POP AX
    RET
LCD_ShowData ENDP

CSEG ENDS
END START
