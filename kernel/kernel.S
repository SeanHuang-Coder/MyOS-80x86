[bits 32]
%define ERROR_CODE nop      ; 如果相关的异常中CPU已经自动将错误码压入栈中，这里就不需要再压入了
                            ; 传一个空操作参数，统一格式

%define ZERO push 0         ; 如果相关的异常中CPU没有压入错误码，为了保持统一，这里压入0

extern put_str              ; 外部函数，用于显示字符串
extern idt_table
;--------------------------------------------------------------------

section .data
    intr_str db "interrupt occur!", 0xa, 0
global intr_entry_table:
intr_entry_table:           ; 中断向量表

%macro VECTOR 2
section .text
intr%1entry:
    %2
    ; 保存上下文
    push ds
    push es
    push fs
    push gs
    pushad              ; pushad的意思是 push all double word register，压栈顺序是eax, ecx, edx, ebx, esp, ebp, esi, edi
    mov al, 0x20

    ; 我们采用的手动EOI模式，所以需要给中断控制器8259A发送EOI信号
    mov al, 0x20        ; 中断结束命令EOI 操作的OCW2
    out 0xa0, al        ; 先给从片发送EOI信号
    out 0x20, al        ; 再给主片发送EOI信号

    push %1
    call [idt_table + %1*4]     ; 调用具体的中断处理函数
    jmp intr_exit

    iret

section .data
    dd intr%1entry
%endmacro

section .text
global intr_exit
intr_exit:
    add esp, 4          ; 跳过错误码
    popad
    pop gs
    pop fs
    pop es
    pop ds
    add esp, 4          ; 跳过错误码
    iret



VECTOR 0x00,ZERO
VECTOR 0x01,ZERO
VECTOR 0x02,ZERO
VECTOR 0x03,ZERO
VECTOR 0x04,ZERO
VECTOR 0x05,ZERO
VECTOR 0x06,ZERO
VECTOR 0x07,ZERO
VECTOR 0x08,ERROR_CODE
VECTOR 0x09,ZERO
VECTOR 0x0a,ERROR_CODE
VECTOR 0x0b,ERROR_CODE
VECTOR 0x0c,ERROR_CODE
VECTOR 0x0d,ERROR_CODE
VECTOR 0x0e,ERROR_CODE
VECTOR 0x0f,ZERO
VECTOR 0x10,ZERO
VECTOR 0x11,ERROR_CODE
VECTOR 0x12,ZERO
VECTOR 0x13,ZERO
VECTOR 0x14,ZERO
VECTOR 0x15,ZERO
VECTOR 0x16,ZERO
VECTOR 0x17,ZERO
VECTOR 0x18,ZERO
VECTOR 0x19,ZERO
VECTOR 0x1a,ZERO
VECTOR 0x1b,ZERO
VECTOR 0x1c,ZERO
VECTOR 0x1d,ZERO
VECTOR 0x1e,ERROR_CODE
VECTOR 0x1f,ZERO
VECTOR 0x20,ZERO
VECTOR 0x21,ZERO ;键盘中断对应的入口
VECTOR 0x22,ZERO ;级联使用
VECTOR 0x23,ZERO ;串口2对应的入口
VECTOR 0x24,ZERO ;串口1对应的入口
VECTOR 0x25,ZERO ;并口2对应的入口
VECTOR 0x26,ZERO ;软盘对应的入口
VECTOR 0x27,ZERO ;并口1对应的入口
VECTOR 0x28,ZERO ;实时时钟对应的入口
VECTOR 0x29,ZERO ;重定向
VECTOR 0x2a,ZERO ;保留
VECTOR 0x2b,ZERO ;保留
VECTOR 0x2c,ZERO ;ps/2鼠标
VECTOR 0x2d,ZERO ;fpu浮点单元异常
VECTOR 0x2e,ZERO ;硬盘
VECTOR 0x2f,ZERO ;保留




; 中断向量	名称	描述
; 0x00	#DE	除零错误
; 0x01	#DB	调试异常
; 0x02	NMI	不可屏蔽中断
; 0x03	#BP	断点异常
; 0x04	#OF	溢出异常
; 0x05	#BR	边界检查异常
; 0x06	#UD	无效操作码
; 0x07	#NM	设备不可用
; 0x08	#DF	双重故障
; 0x09	-	协处理器段溢出
; 0x0a	#TS	无效TSS
; 0x0b	#NP	段不存在
; 0x0c	#SS	栈故障
; 0x0d	#GP	通用保护故障
; 0x0e	#PF	页故障
; 0x0f	-	浮点错误
; 0x10-0x1f	-	其他保留异常


;;;;;;;;;;;;;;;;;; 0x80号中断  ;;;;;;;;;;;;;
