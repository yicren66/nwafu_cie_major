.MODEL TINY
.STACK 100

IO_B4_244_IN EQU 0230H    ; 拨码开关
IO_8255_CON  EQU 0273H    ; 8255控制寄存器
IO_8255_PC   EQU 0272H    ; 8255 PC口（PC0=蜂鸣器，PC4-7=步进电机）
BUZZER_BIT   EQU 01H      ; 蜂鸣器控制位（PC0，1=关，0=响）
DA0832       EQU 0240H    ; D2区DAC0832（直流电机PWM驱动）
Con_8253     EQU 0263H    ; C4区8253控制寄存器
T0_8253      EQU 0260H    ; 8253计数器0（直流电机PWM，保留CLK0）
T1_8253      EQU 0261H    ; 8253计数器1（步进电机中断，使用CLK1，规避CLK0冲突）

; 步进电机+中断端口
IO8259_0     EQU 0250H    ; B3区8259偶地址（ICW1/OCW2）
IO8259_1     EQU 0251H    ; B3区8259奇地址（ICW2/ICW3/ICW4/OCW1）

.DATA
InitVal     DB 25
SwitchVal   DB 0
Diff        DB 0
MOTOR_VAL   DB 0C0H       ; 直流电机驱动电压（0C0H≈3.7V，适配12V电机）

StepCtrl    DB 01H        ; 步进电机当前控制字（初始A相导通，对应PC4=1）
StepDelay   DB 50         ; 步进间隔延时（值越大转速越慢，可通过拨码扩展调速）
bStepRun    DB 0          ; 步进电机运行标志（0=停止，1=运行）
; 单双8拍控制表（低4位对应A/B/C/D相，左移4位映射到PC4-7）
StepModeTab DB 01H,03H,02H,06H,04H,0CH,08H,09H  ; 拍序：A→AB→B→BC→C→CD→D→DA

.CODE
START:
    ; 1. 8255初始化：PC口全输出（PC0=蜂鸣器，PC4-7=步进电机）
    MOV DX, IO_8255_CON
    MOV AL, 80H         ; 控制字：方式0，PC口全输出（D7=1，PC7-0输出）
    OUT DX, AL
    ; 2. 蜂鸣器初始关闭（PC0=1）
    MOV DX, IO_8255_PC
    MOV AL, 0FFH        ; PC0=1（关），PC4-7=1（步进电机初始断电）
    OUT DX, AL
    ; 3. 直流电机初始停止（DAC0832输出0V）
    MOV DX, DA0832
    MOV AL, 00H
    OUT DX, AL
    ; 4. 直流电机PWM初始化（保留原有8253计数器0+CLK0）
    CALL Init8253_DC_Motor


    CALL Init8253_StepMotor  ; 8253计数器1（CLK1=1M）产生10ms中断
    CALL Init8259            ; 初始化8259，开放IR1中断
    CALL WriIntVec           ; 写入IR1中断向量（指向步进电机中断服务）
    STI                     ; 开总中断

; 主循环：仅处理原有功能（拨码读取+蜂鸣器+直流电机），步进电机由中断驱动
MAIN_LOOP:
    ; 1. 读取B4区拨码开关值
    MOV DX, IO_B4_244_IN
    IN AL, DX
    AND AL, 0FFH            ; 屏蔽无效位，保留拨码值
    MOV SwitchVal, AL

    ; 2. 计算拨码值与基准值（25）的差值绝对值
    MOV AL, InitVal
    SUB AL, SwitchVal
    JNC CAL_ABS             ; 无借位（AL≥0）直接取绝对值
    NEG AL                  ; 有借位（AL<0）取反
CAL_ABS:
    MOV Diff, AL

    ; 3. 蜂鸣器控制（差值>5响，≤5关）
    CMP AL, 5
    JBE BUZZER_OFF          ; 差值≤5蜂鸣器关
BUZZER_ON:
    MOV DX, IO_8255_PC
    IN AL, DX               ; 读取当前PC口值（保留步进电机状态）
    AND AL, 0F0H            ; 仅保留PC4-7（步进电机），清空PC0-3
    OR AL, (0FFH XOR BUZZER_BIT)  ; PC0=0（响），PC1-3=1
    OUT DX, AL
    JMP DC_MOTOR_CTRL
BUZZER_OFF:
    MOV DX, IO_8255_PC
    IN AL, DX               ; 读取当前PC口值（保留步进电机状态）
    AND AL, 0F0H            ; 保留PC4-7（步进电机）
    OR AL, 00FH            ; PC0=1（关），PC1-3=1
    OUT DX, AL

    ; 4. 直流电机控制
DC_MOTOR_CTRL:
    MOV AL, SwitchVal
    CMP AL, 25
    JLE DC_MOTOR_STOP   
DC_MOTOR_RUN:
    MOV DX, DA0832
    MOV AL, MOTOR_VAL       ; 输出驱动电压（≈3.7V）
    OUT DX, AL
    ; 步进电机停止
    MOV bStepRun, 0
    JMP MAIN_LOOP
DC_MOTOR_STOP:
    MOV DX, DA0832
    MOV AL, 00H             ; 输出0V，电机停
    OUT DX, AL
    ; 步进电机启动
    MOV bStepRun, 1
    ; 停止时关闭步进电机所有相（PC4-7=1）
    MOV DX, IO_8255_PC
    IN AL, DX
    AND AL, 00FH        ; 保留PC0-3（蜂鸣器）
    MOV AH, StepCtrl
    SHL AH, 4           ; 初始控制字映射到PC4-7
    OR AL, AH
    OUT DX, AL

    JMP MAIN_LOOP  ; 主循环往复


; 直流电机PWM初始化（8253计数器0+CLK0）
Init8253_DC_Motor PROC NEAR
    ; 8253计数器0控制字：00110111B（37H计数器0、16位读写、模式3（方波）、BCD码
    MOV DX, Con_8253
    MOV AL, 37H
    OUT DX, AL
    ; 计数初值：1MHz / 100Hz = 10000（BCD码0000H，产生100Hz方波）
    MOV DX, T0_8253
    MOV AL, 00H         ; 低8位
    OUT DX, AL
    MOV AL, 10H         ; 高8位
    OUT DX, AL
    RET
Init8253_DC_Motor ENDP

; 步进电机中断定时器（8253计数器1+CLK1）
Init8253_StepMotor PROC NEAR
    ; 8253计数器1控制字：01110100B（54H）计数器1、16位读写、模式2（速率波）、二进制
    MOV DX, Con_8253
    MOV AL, 54H         ; 选择计数器1，规避CLK0冲突
    OUT DX, AL
    ; 计数初值：1MHz（CLK1）/ 100Hz = 10000（十进制，十六进制0x2710）
    MOV DX, T1_8253
    MOV AL, 10H         ; 低8位：0x10
    OUT DX, AL
    MOV AL, 27H         ; 高8位：0x27
    OUT DX, AL
    RET
Init8253_StepMotor ENDP


; 8259中断控制器初始化
Init8259 PROC NEAR
    ; ICW1：00010011B（13H）边沿触发、单片8259、需要ICW4
    MOV DX, IO8259_0
    MOV AL, 13H
    OUT DX, AL
    ; ICW2：00001000B（08H）中断向量基址08H，IR1对应向量09H（物理地址0024H）
    MOV DX, IO8259_1
    MOV AL, 08H
    OUT DX, AL
    ; ICW4：00001001B（09H）8086模式、普通EOI、非缓冲
    MOV AL, 09H
    OUT DX, AL
    ; OCW1：11111101B（0FDH）仅开放IR1中断，屏蔽其他中断
    MOV AL, 0FDH
    OUT DX, AL
    RET
Init8259 ENDP


; 写入IR1中断向量
WriIntVec PROC NEAR
    PUSH ES
    MOV AX, 0000H       ; ES指向0段（中断向量表基址）
    MOV ES, AX
    MOV DI, 0024H       ; IR1中断向量地址=1×4=0024H
    ; 写入中断服务程序IP（StepISR偏移地址）
    LEA AX, StepISR
    STOSW
    ; 写入中断服务程序CS（当前代码段）
    MOV AX, CS
    STOSW
    POP ES
    RET
WriIntVec ENDP


; 步进电机8拍驱动
StepISR PROC FAR
    PUSH AX             ; 保护寄存器（避免影响主程序）
    PUSH BX
    PUSH DX
    PUSH CX

    ; 1. 检查步进电机运行标志（bStepRun=0则退出）
    MOV AL, bStepRun
    CMP AL, 0
    JZ StepISR_EXIT

    ; 2. 读取当前PC口状态（保留PC0-3，仅更新PC4-7）
    MOV DX, IO_8255_PC
    IN AL, DX           ; AL = 原有PC口值（PC0=蜂鸣器状态）
    AND AL, 00FH        ; 清空PC4-7（步进电机控制位），保留PC0-3
    MOV AH, AL          ; AH暂存PC0-3状态

    ; 3. 加载当前步进控制字，左移4位映射到PC4-7
    MOV AL, StepCtrl    ; AL = 步进控制字（如01H→A相，03H→AB相）
    SHL AL, 4           ; 左移4位：01H→10H（PC4=1），03H→30H（PC4-5=1）

    ; 4. 合并PC0-3与步进控制字，输出到PC口
    OR AL, AH           ; AL = （PC4-7=步进） + （PC0-3=蜂鸣器）
    OUT DX, AL

    ; 5. 查表更新步进控制字（循环扫描StepModeTab）
    LEA BX, StepModeTab ; BX指向控制表首地址
    MOV AL, StepCtrl    ; AL=当前控制字
    MOV CX, 8           ; 表长度=8个控制字
StepFind:
    CMP [BX], AL        ; 查找当前控制字在表中的位置
    JE StepNext         ; 找到则跳至更新
    INC BX              ; 未找到，继续查找下一个
    LOOP StepFind

StepNext:
    INC BX              ; 指向表中下一个控制字
    CMP BX, OFFSET StepModeTab + 8  ; 判断是否超出表尾（8个控制字）
    JNE StepUpdate      ; 未超出，直接更新
    LEA BX, StepModeTab ; 超出表尾，回到表头

StepUpdate:
    MOV AL, [BX]        ; 读取新控制字
    MOV StepCtrl, AL    ; 更新当前控制字

    ; 6. 发送EOI（中断结束，通知8259清除IR1请求）
    MOV DX, IO8259_0
    MOV AL, 20H         ; OCW2：普通EOI命令（00100000B）
    OUT DX, AL

StepISR_EXIT:
    POP CX              ; 恢复寄存器
    POP DX
    POP BX
    POP AX
    IRET                ; 中断返回
StepISR ENDP

END START
