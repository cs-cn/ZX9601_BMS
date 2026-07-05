  .syntax unified
  .cpu cortex-m0
  .fpu softvfp
  .thumb

.global g_pfnVectors
.global Default_Handler

/* start address for the initialization values of the .data section. defined in linker script */
.word _sidata
/* start address for the .data section. defined in linker script */
.word _sdata
/* end address for the .data section. defined in linker script */
.word _edata
/* start address for the .bss section. defined in linker script */
.word _sbss
/* end address for the .bss section. defined in linker script */
.word _ebss

  .section .text.Reset_Handler
  .weak Reset_Handler
  .type Reset_Handler, %function
Reset_Handler:
  ldr   r0, =_estack
  mov   sp, r0          /* set stack pointer */

/* Copy the data segment initializers from flash to SRAM */
  ldr r0, =_sdata
  ldr r1, =_edata
  ldr r2, =_sidata
  movs r3, #0
  b LoopCopyDataInit

CopyDataInit:
  ldr r4, [r2, r3]
  str r4, [r0, r3]
  adds r3, r3, #4

LoopCopyDataInit:
  adds r4, r0, r3
  cmp r4, r1
  bcc CopyDataInit

/* Zero fill the bss segment. */
  ldr r2, =_sbss
  ldr r4, =_ebss
  movs r3, #0
  b LoopFillZerobss

FillZerobss:
  str  r3, [r2]
  adds r2, r2, #4

LoopFillZerobss:
  cmp r2, r4
  bcc FillZerobss

/* Call the clock system intitialization function.*/
  bl  SystemInit
/* Call static constructors */
  bl __libc_init_array
/* Call the application's entry point.*/
  bl main

LoopForever:
    b LoopForever


.size Reset_Handler, .-Reset_Handler

/**
 * @brief  This is the code that gets called when the processor receives an
 *         unexpected interrupt.  This simply enters an infinite loop, preserving
 *         the system state for examination by a debugger.
 *
 * @param  None
 * @retval : None
*/
    .section .text.Default_Handler,"ax",%progbits
Default_Handler:
Infinite_Loop:
  b Infinite_Loop
  .size Default_Handler, .-Default_Handler
/******************************************************************************
*
* The minimal vector table for a Cortex M0.  Note that the proper constructs
* must be placed on this to ensure that it ends up at physical address
* 0x0000.0000.
*
******************************************************************************/
   .section .isr_vector,"a",%progbits
  .type g_pfnVectors, %object
  .size g_pfnVectors, .-g_pfnVectors


g_pfnVectors:
  .word  _estack
  .word  Reset_Handler
  .word  NMI_Handler
  .word  HardFault_Handler
  .word  0
  .word  0
  .word  0
  .word  0
  .word  0
  .word  0
  .word  0
  .word  SVC_Handler
  .word  0
  .word  0
  .word  PendSV_Handler
  .word  SysTick_Handler

  .word  TIM0_IRQHandler
  .word  TIM1_IRQHandler
  .word  TIM2_IRQHandler
  .word  TPWM_IRQHandler
  .word  WDT_IRQHandler
  .word  UART0_IRQHandler
  .word  UART1_IRQHandler
  .word  UART2_IRQHandler
  .word  IIC_ML_IRQHandler
  .word  IIC_M0_IRQHandler
  .word  IIC_M1_IRQHandler
  .word  PD0_IRQHandler
  .word  PD1_IRQHandler
  .word  AFCP0_IRQHandler
  .word  AFCP1_IRQHandler
  .word  IIC_S_IRQHandler
  .word  DGPIO_IRQHandler
  .word  FLASH_IRQHandler
  .word  ANA_IRQHandler
  .word  DPDM0_IRQHandler
  .word  DPDM1_IRQHandler
  .word  DUMMY0_IRQHandler
  .word  DUMMY1_IRQHandler

/*******************************************************************************
*
* Provide weak aliases for each Exception handler to the Default_Handler.
* As they are weak aliases, any function with the same name will override
* this definition.
*
*******************************************************************************/

  .weak      NMI_Handler
  .thumb_set NMI_Handler,Default_Handler

  .weak      HardFault_Handler
  .thumb_set HardFault_Handler,Default_Handler

  .weak      SVC_Handler
  .thumb_set SVC_Handler,Default_Handler

  .weak      PendSV_Handler
  .thumb_set PendSV_Handler,Default_Handler

  .weak      SysTick_Handler
  .thumb_set SysTick_Handler,Default_Handler

  .weak      TIM0_IRQHandler
  .thumb_set TIM0_IRQHandler,Default_Handler

  .weak      TIM1_IRQHandler
  .thumb_set TIM1_IRQHandler,Default_Handler

  .weak      TIM2_IRQHandler
  .thumb_set TIM2_IRQHandler,Default_Handler

  .weak      TPWM_IRQHandler
  .thumb_set TPWM_IRQHandler,Default_Handler

  .weak      WDT_IRQHandler
  .thumb_set WDT_IRQHandler,Default_Handler

  .weak      UART0_IRQHandler
  .thumb_set UART0_IRQHandler,Default_Handler

  .weak      UART1_IRQHandler
  .thumb_set UART1_IRQHandler,Default_Handler

  .weak      UART2_IRQHandler
  .thumb_set UART2_IRQHandler,Default_Handler

  .weak      IIC_ML_IRQHandler
  .thumb_set IIC_ML_IRQHandler,Default_Handler

  .weak      IIC_M0_IRQHandler
  .thumb_set IIC_M0_IRQHandler,Default_Handler

  .weak      IIC_M1_IRQHandler
  .thumb_set IIC_M1_IRQHandler,Default_Handler

  .weak      PD0_IRQHandler
  .thumb_set PD0_IRQHandler,Default_Handler

  .weak      PD1_IRQHandler
  .thumb_set PD1_IRQHandler,Default_Handler

  .weak      AFCP0_IRQHandler
  .thumb_set AFCP0_IRQHandler,Default_Handler

  .weak      AFCP1_IRQHandler
  .thumb_set AFCP1_IRQHandler,Default_Handler

  .weak      IIC_S_IRQHandler
  .thumb_set IIC_S_IRQHandler,Default_Handler

  .weak      DGPIO_IRQHandler
  .thumb_set DGPIO_IRQHandler,Default_Handler

  .weak      FLASH_IRQHandler
  .thumb_set FLASH_IRQHandler,Default_Handler

  .weak      ANA_IRQHandler
  .thumb_set ANA_IRQHandler,Default_Handler

  .weak      DPDM0_IRQHandler
  .thumb_set DPDM0_IRQHandler,Default_Handler

  .weak      DPDM1_IRQHandler
  .thumb_set DPDM1_IRQHandler,Default_Handler

  .weak      DUMMY0_IRQHandler
  .thumb_set DUMMY0_IRQHandler,Default_Handler

  .weak      DUMMY1_IRQHandler
  .thumb_set DUMMY1_IRQHandler,Default_Handler
