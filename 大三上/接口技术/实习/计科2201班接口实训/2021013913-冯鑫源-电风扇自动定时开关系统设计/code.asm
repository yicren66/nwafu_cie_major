.MODEL TINY

EXTRN InitKeyDisplay:NEAR, GetKeyA:NEAR, DisPlay8:NEAR

; 设备 I/O 地址
IO8259_0     EQU 0250H        ; 中断控制器 8259 的第一个端口地址
IO8259_1     EQU 0251H        ; 中断控制器 8259 的第二个端口地址
Con_8253     EQU 0263H        ; 计时器 8253 控制端口地址
T0_8253      EQU 0260H        ; 计时器 8253 的计时器 0 数据端口地址
IO8255_Con   EQU 0273H        ; 并口 8255 控制端口地址
IO8255_PC    EQU 0272H        ; 并口 8255 的端口 C 数据端口地址

.STACK 100

.DATA
; 数据变量
StepControl     DB 0            ; 步进电机的下一步控制信号值
buffer          DB 8 DUP(0)      ; 显示缓冲区（8 字节）
SpeedNo         DB 0            ; 当前速度档位编号
StepDelay       DB 0            ; 每步后的延迟常量
StartStepDelay  DB 0            ; 快速模式的初始延迟值（随时间减小）
StartStepDelay1 DB 0            ; StartStepDelay 的备份
bFirst          DB 0            ; 电机是否初次启动标志
bClockwise      DB 0            ; 方向标志（1 = 顺时针，0 = 逆时针）
bNeedDisplay    DB 0            ; 标志是否需要更新显示
StepCount       DW 0            ; 剩余步数
StepDelayTab    DB 250, 200, 150, 125, 100, 88, 77, 66, 55, 44 ; 不同速度档位对应的延迟值表
SpeedFreqTable DB 300, 250, 200, 175, 150, 125, 100, 80, 60, 40; 不同速度档位对应的频率表

START:
    ; 初始化数据段寄存器 DS 和额外段寄存器 ES
    MOV AX, @DATA
    MOV DS, AX
    MOV ES, AX
    NOP

    ; 初始化外设和显示
    CALL InitKeyDisplay          ; 初始化键盘和显示器
    MOV bFirst, 1                ; 设置电机为已启动状态
    MOV bClockwise, 1            ; 初始方向为顺时针
    MOV StepControl, 33H         ; 初始步进信号值
    MOV SpeedNo, 5               ; 初始速度档位设置为 5
    CALL Init8255               ; 初始化 8255
    CALL Init8253               ; 初始化 8253
    CALL Init8259               ; 初始化 8259
    CALL WriIntver              ; 写入中断向量表

    ; 初始化显示缓冲区
    MOV buffer, 0
    MOV buffer+1, 0
    MOV buffer+2, 0
    MOV buffer+3, 0
    MOV buffer+4, 10H
    MOV AL, SpeedNo
    MOV buffer+5, AL
    MOV buffer+6, 10H
    MOV buffer+7, 0

STAR2:
    ; 显示当前缓冲区内容
    LEA SI, buffer
    CALL DisPlay8

STAR3:
    ; 检测按键输入
    CALL GetKeyA
    JB STAR5                  ; 如果按键是减速，则跳转

    ; 检查是否需要更新显示
    CMP bNeedDisplay, 0
    JZ STAR3
    MOV bNeedDisplay, 0
    CALL Adjust_Step         ; 调整步进显示
    JMP STAR2

STAR5:
    ; 禁用电机操作
    CLI                      ; 禁用中断
    CMP AL, 10
    JNB STAR1                ; 如果按键值大于等于 10，跳转

    ; 更新显示缓冲区
    MOV AH, buffer+2
    MOV buffer+3, AH
    MOV AH, buffer+1
    MOV buffer+2, AH
    MOV AH, buffer
    MOV buffer+1, AH
    MOV buffer, AL
    JMP STAR2

STAR1:
    CMP AL, 14
    JNB STAR2
    LEA SI, DriverTab        ; 转向操作表
    SUB AL, 10
    SHL AL, 1
    XOR AH, AH
    MOV BX, AX
    JMP CS:[SI+BX]

DriverTab:
    DW Direction            ; 转向
    DW Speed_up             ; 加速
    DW Speed_Down           ; 减速
    DW Exec                 ; 根据当前状态执行步进操作

; 方向控制
Direction:
    CMP bClockwise, 0
    JZ Clockwise               ; 如果当前是逆时针，则切换到顺时针

    ; 转为逆时针
    MOV bClockwise, 0
    MOV buffer+7, 1
    JMP UpdateDirection

Clockwise:
    ; 转为顺时针
    MOV bClockwise, 1
    MOV buffer+7, 0

UpdateDirection:
    CMP bFirst, 0
    JZ UpdateControl           ; 如果非初次启动，调整步进信号
    MOV StepControl, 33H       ; 初次转动默认步进信号值
    JMP ContinueRotation

UpdateControl:
    CMP bClockwise, 0
    JZ AntiClockwiseAdjust     ; 逆时针调整步进信号
    ROL StepControl, 2         ; 顺时针调整信号
    JMP ContinueRotation

AntiClockwiseAdjust:
    ROR StepControl, 2         ; 逆时针调整信号

ContinueRotation:
    CALL Exec                  ; 调用转动逻辑
    JMP STAR2                  ; 返回主循环


ControlBuzzer PROC NEAR
    MOV AL, SpeedNo         ; 获取当前速度档位
    LEA BX, SpeedFreqTable       ; 获取速度到频率的映射表地址
    XLAT                         ; 查表获取对应频率

    ; 控制蜂鸣器频率 (假设蜂鸣器控制在 IO8255_PC)
    MOV DX, IO8255_PC
    OUT DX, AL              ; 设置蜂鸣器频率
    RET
ControlBuzzer ENDP


; 加速
Speed_up:
    MOV AL, SpeedNo
    CMP AL, 10                  ; 最大速度档位为 10
    JZ Speed_up2                ; 达到最大速度，直接返回
    INC AL                      ; 增加速度档位
    MOV SpeedNo, AL
    MOV buffer+5, AL            ; 更新显示缓冲区

Speed_up2:
    ; 调整步数延迟后继续转动
    LEA BX, StepDelayTab        ; 获取延迟值表地址
    XLAT                        ; 查表获取对应延迟值
    MOV StepDelay, AL           ; 更新步进延迟
    CALL Exec                   ; 调用转动函数

    ; 调整蜂鸣器的频率
    CALL ControlBuzzer

    JMP STAR2                   ; 返回主循环


; 减速
Speed_Down:
    MOV AL, SpeedNo
    CMP AL, 1                   ; 最小速度档位为 1
    JZ Speed_Down1              ; 达到最小速度，直接返回
    DEC AL                      ; 减小速度档位
    MOV SpeedNo, AL
    MOV buffer+5, AL            ; 更新显示缓冲区

Speed_Down1:
    ; 调整步数延迟后继续转动
    LEA BX, StepDelayTab        ; 获取延迟值表地址
    XLAT                        ; 查表获取对应延迟值
    MOV StepDelay, AL           ; 更新步进延迟
    CALL Exec                   ; 调用转动函数

    ; 调整蜂鸣器的频率
    CALL ControlBuzzer

    JMP STAR2                   ; 返回主循环

; 执行步进操作
Exec:
    MOV bFirst, 0
    CALL TakeStepCount       ; 从缓冲区计算步数
    LEA BX, StepDelayTab
    MOV AL, SpeedNo
    XLAT                     ; 查表获取当前速度的延迟值
    MOV StepDelay, AL

    CMP AL, 50               ; 确保最小延迟值为 50
    JNB Exec1
    MOV AL, 50

Exec1:
    MOV StartStepDelay, AL
    MOV StartStepDelay1, AL
    STI                      ; 启用中断
    JMP STAR2

; 计时器中断处理程序
TIMER0:
    PUSH AX
    PUSH DX

    CMP StepCount, 0         ; 检查剩余步数
    JZ TIMER0_1

    DEC StartStepDelay
    JNZ TIMER0_1

    MOV AL, StartStepDelay1
    CMP AL, StepDelay
    JZ TIMER0_2

    DEC AL
    MOV StartStepDelay1, AL

TIMER0_2:
    MOV StartStepDelay, AL
    MOV AL, StepControl
    MOV DX, IO8255_PC
    OUT DX, AL

    CMP bClockwise, 0
    JNZ TIMER0_3
    ROR AL, 1               ; 逆时针旋转
    JMP TIMER0_4

TIMER0_3:
    ROL AL, 1               ; 顺时针旋转

TIMER0_4:
    MOV StepControl, AL
    CMP StepCount, 0
    JZ TIMER0_1

    MOV bNeedDisplay, 1
    DEC StepCount
    JNZ TIMER0_1

    ADD SP, 8
    POPF
    CLI
    PUSHF
    SUB SP, 8
    NOP

TIMER0_1:
    MOV DX, IO8259_0
    MOV AL, 20H
    OUT DX, AL               ; 通知 8259 中断处理结束
    POP DX
    POP AX
    IRET                     ; 返回中断前的代码

; 调整步数显示
Adjust_Step PROC NEAR
    MOV CX, 4
    LEA DI, buffer
    CLD
    MOV AX, StepCount
    MOV BX, 10

Adjust_Step1:
    XOR DX, DX
    DIV BX
    XCHG AX, DX
    STOSB
    MOV AX, DX
    LOOP Adjust_Step1
    RET
Adjust_Step ENDP

; 从显示缓冲区计算步数
TakeStepCount PROC NEAR
    MOV AL, buffer+3
    MOV BX, 10
    MUL BL
    ADD AL, buffer+2
    MUL BL
    ADD AL, buffer+1
    ADC AH, 0
    MUL BX
    ADD AL, buffer
    ADC AH, 0
    MOV StepCount, AX
    RET
TakeStepCount ENDP

; 初始化 8255
Init8255 PROC NEAR
    MOV DX, IO8255_Con
    MOV AL, 81H
    OUT DX, AL               ; 配置端口 C 为输出
    DEC DX
    MOV AL, 0FFH
    OUT DX, AL               ; 初始化端口 C
    RET
Init8255 ENDP

; 初始化 8253
Init8253 PROC NEAR
    MOV DX, Con_8253
    MOV AL, 35H
    OUT DX, AL               ; 配置计时器 0 为模式 2（BCD 计数）
    MOV DX, T0_8253
    MOV AL, 10H
    OUT DX, AL
    MOV AL, 02H
    OUT DX, AL               ; 设置时钟为 CLK0/210
    RET
Init8253 ENDP

; 初始化 8259 中断控制器
Init8259 PROC NEAR
    MOV DX, IO8259_0
    MOV AL, 13H
    OUT DX, AL
    MOV DX, IO8259_1
    MOV AL, 08H
    OUT DX, AL
    MOV AL, 09H
    OUT DX, AL
    MOV AL, 0FEH
    OUT DX, AL
    RET
Init8259 ENDP

; 写入中断向量表
WriIntver PROC NEAR
    PUSH ES
    MOV AX, 0
    MOV ES, AX
    MOV DI, 20H
    LEA AX, TIMER0
    STOSW
    MOV AX, CS
    STOSW
    POP ES
    RET
WriIntver ENDP

END START
