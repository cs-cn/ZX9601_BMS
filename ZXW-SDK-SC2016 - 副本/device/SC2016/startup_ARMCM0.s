;/*---------------------------------------------------------------------------------------------------------*/
;/*                                                                                                         */
;/*  Copyright (C)2024 Southchip Semiconductor Technology(Shanghai) Co.Ltd. All rights reserved.            */
;/*                                                                                                         */
;/*---------------------------------------------------------------------------------------------------------*/

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

    IF :LNOT: :DEF: Stack_Size
Stack_Size      EQU     0x000000380
    ENDIF

                AREA    STACK, NOINIT, READWRITE, ALIGN=3
Stack_Mem       SPACE   Stack_Size
__initial_sp

    IF :LNOT: :DEF: Heap_Size
Heap_Size       EQU     0x00000000
    ENDIF

                AREA    HEAP, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE   Heap_Size
__heap_limit


                PRESERVE8
                THUMB


; Vector Table Mapped to Address 0 at Reset
                AREA    RESET, DATA, READONLY
                EXPORT  __Vectors

__Vectors       DCD     __initial_sp              ; Top of Stack
                DCD     Reset_Handler             ; Reset Handler
                DCD     NMI_Handler               ; NMI Handler
                DCD     HardFault_Handler         ; Hard Fault Handler
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     SVC_Handler               ; SVCall Handler
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     PendSV_Handler            ; PendSV Handler
                DCD     SysTick_Handler           ; SysTick Handler

; External Interrupts
; maximum of 32 External Interrupts are possible
                DCD     TIM0_IRQHandler
                DCD     TIM1_IRQHandler
                DCD     TIM2_IRQHandler
                DCD     TPWM_IRQHandler
                DCD     WDT_IRQHandler
                DCD     UART0_IRQHandler
                DCD     UART1_IRQHandler
                DCD     UART2_IRQHandler
                DCD     IIC_ML_IRQHandler
                DCD     IIC_M0_IRQHandler
                DCD     IIC_M1_IRQHandler
                DCD     PD0_IRQHandler
                DCD     PD1_IRQHandler
                DCD     AFCP0_IRQHandler
                DCD     AFCP1_IRQHandler
                DCD     IIC_S_IRQHandler
                DCD     DGPIO_IRQHandler
                DCD     FLASH_IRQHandler
                DCD     ANA_IRQHandler
                DCD     DPDM0_IRQHandler
                DCD     DPDM1_IRQHandler
                DCD     DUMMY0_IRQHandler
                DCD     DUMMY1_IRQHandler

                AREA    |.text|, CODE, READONLY


; Reset Handler

                ENTRY

Reset_Handler   PROC
                EXPORT  Reset_Handler             [WEAK]
                ;IMPORT  SystemInit
                IMPORT  __main

                ;LDR     R0, =0x50000100
                ; Unlock Register
                ;LDR     R1, =0x59
                ;STR     R1, [R0]
                ;LDR     R1, =0x16
                ;STR     R1, [R0]
                ;LDR     R1, =0x88
                ;STR     R1, [R0]

                ; Init POR
                ;LDR     R2, =0x50000024
                ;LDR     R1, =0x00005AA5
                ;STR     R1, [R2]

                ; Lock register
                ;MOVS    R1, #0
                ;STR     R1, [R0]

                ;LDR     R0, =SystemInit
                ;BLX     R0
                LDR     R0, =__main
                BX      R0
                ENDP


; Dummy Exception Handlers (infinite loops which can be modified)

NMI_Handler     PROC
                EXPORT  NMI_Handler               [WEAK]
                B       .
                ENDP
HardFault_Handler\
                PROC
                EXPORT  HardFault_Handler         [WEAK]
                B       .
                ENDP
SVC_Handler     PROC
                EXPORT  SVC_Handler               [WEAK]
                B       .
                ENDP
PendSV_Handler  PROC
                EXPORT  PendSV_Handler            [WEAK]
                B       .
                ENDP
SysTick_Handler PROC
                EXPORT  SysTick_Handler           [WEAK]
                B       .
                ENDP

Default_Handler PROC
                EXPORT  TIM0_IRQHandler             [WEAK]
                EXPORT  TIM1_IRQHandler             [WEAK]
                EXPORT  TIM2_IRQHandler             [WEAK]
                EXPORT  TPWM_IRQHandler             [WEAK]
                EXPORT  WDT_IRQHandler              [WEAK]
                EXPORT  UART0_IRQHandler            [WEAK]
                EXPORT  UART1_IRQHandler            [WEAK]
                EXPORT  UART2_IRQHandler            [WEAK]
                EXPORT  IIC_ML_IRQHandler           [WEAK]
                EXPORT  IIC_M0_IRQHandler           [WEAK]
                EXPORT  IIC_M1_IRQHandler           [WEAK]
                EXPORT  PD0_IRQHandler              [WEAK]
                EXPORT  PD1_IRQHandler              [WEAK]
                EXPORT  AFCP0_IRQHandler            [WEAK]
                EXPORT  AFCP1_IRQHandler            [WEAK]
                EXPORT  IIC_S_IRQHandler            [WEAK]
                EXPORT  DGPIO_IRQHandler             [WEAK]
                EXPORT  FLASH_IRQHandler            [WEAK]
                EXPORT  ANA_IRQHandler              [WEAK]
                EXPORT  DPDM0_IRQHandler            [WEAK]
                EXPORT  DPDM1_IRQHandler            [WEAK]
                EXPORT  DUMMY0_IRQHandler           [WEAK]
                EXPORT  DUMMY1_IRQHandler           [WEAK]

TIM0_IRQHandler
TIM1_IRQHandler
TIM2_IRQHandler
TPWM_IRQHandler
WDT_IRQHandler
UART0_IRQHandler
UART1_IRQHandler
UART2_IRQHandler
IIC_ML_IRQHandler
IIC_M0_IRQHandler
IIC_M1_IRQHandler
PD0_IRQHandler
PD1_IRQHandler
AFCP0_IRQHandler
AFCP1_IRQHandler
IIC_S_IRQHandler
DGPIO_IRQHandler
FLASH_IRQHandler
ANA_IRQHandler
DPDM0_IRQHandler
DPDM1_IRQHandler
DUMMY0_IRQHandler
DUMMY1_IRQHandler

                B       .
                ENDP


                ALIGN


; User Initial Stack & Heap

                IF      :DEF:__MICROLIB

                EXPORT  __initial_sp
                EXPORT  __heap_base
                EXPORT  __heap_limit

                ELSE

                IMPORT  __use_two_region_memory
                EXPORT  __user_initial_stackheap
__user_initial_stackheap

                LDR     R0, =  Heap_Mem
                LDR     R1, = (Stack_Mem + Stack_Size)
                LDR     R2, = (Heap_Mem +  Heap_Size)
                LDR     R3, = Stack_Mem
                BX      LR

                ALIGN

                ENDIF

                END
