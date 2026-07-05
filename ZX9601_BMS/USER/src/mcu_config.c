/**
 * @file main.c
 * @author WHXY
 * @brief
 * @version 0.1
 * @date 2024-08-07
 *
 * @copyright Copyright (c) 2021
 *
 */
/*******************************************************************************
*
* 代码许可和免责信息
* 武汉芯源半导体有限公司授予您使用所有编程代码示例的非专属的版权许可，您可以由此
* 生成根据您的特定需要而定制的相似功能。根据不能被排除的任何法定保证，武汉芯源半
* 导体有限公司及其程序开发商和供应商对程序或技术支持（如果有）不提供任何明示或暗
* 含的保证或条件，包括但不限于暗含的有关适销性、适用于某种特定用途和非侵权的保证
* 或条件。
* 无论何种情形，武汉芯源半导体有限公司及其程序开发商或供应商均不对下列各项负责，
* 即使被告知其发生的可能性时，也是如此：数据的丢失或损坏；直接的、特别的、附带的
* 或间接的损害，或任何后果性经济损害；或利润、业务、收入、商誉或预期可节省金额的
* 损失。
* 某些司法辖区不允许对直接的、附带的或后果性的损害有任何的排除或限制，因此某些或
* 全部上述排除或限制可能并不适用于您。
*
*******************************************************************************/
#include "..\inc\main.h"
#include "..\inc\mcu_config.h"


void SYSCTRL_Configuration(void);
void GPIO_Configuration(void);
void GPIO_Config_sleep(void);
void NVIC_Configuration(void);
void I2C_Configuration(void);
void I2C1_IRQHandlerCallback(void);
void DebugUART_Configuration(uint32_t UclkFreq);
void ADC_Configuration(void);
void RTC_Configuration(void);
void LVD_Configuration(void);
void VC_Configuration(void);


void sub_set_OC_OD(uint8_t BMS_ST)
{
//    uint8_t ocTargetOpen;
//    uint8_t odTargetOpen;
//    static uint8_t sLastOcTarget = 0xFFU;
//    static uint8_t sLastOdTarget = 0xFFU;
//    static uint8_t sLastBmsSt = 0xFFU;
    //bit0=1:   过压  
    //bit1=1:   欠压（软件）
    //bit2=1:   欠压（硬件LVD）
    //bit3=1:   过流（放电）
    //bit4=1:   过流（充电）
    //bit7=1:   BMS lock
//    ocTargetOpen = (uint8_t)(((BMS_ST & 0x91U) == 0U) ? 1U : 0U);
//    if(BMS_ST & 0x80U)
//    {
//        odTargetOpen = 0U;
//    }
//    else if(BMS_ST & 0x08U)
//    {
//        odTargetOpen = 0U;
//    }
//    else if(BMS_ST & 0x06U)
//    {
//        odTargetOpen = gUvChargeOdAllow ? 1U : 0U;
//    }
//    else
//    {
//        odTargetOpen = 1U;
//    }
//	
	#if 0
	SET_OC_PIN_H();
	SET_OD_PIN_H();
	#else
    if(BMS_ST&0x80)
    {
        SET_OC_PIN_L();
        SET_OD_PIN_L();
        VC1_DisableIrq();
        VC2_DisableIrq();
    }
    else
    {
        if(BMS_ST&0x11)
        {
            SET_OC_PIN_L();
            VC1_DisableIrq();
        }
        else
        {
            SET_OC_PIN_H();
            VC1_ITConfig(VC_IT_RISE, ENABLE);
        }
        
        if(BMS_ST&0x08)
        {
            SET_OD_PIN_L();
            VC2_DisableIrq();
        }
        else if(BMS_ST&0x06)
        {
            /* 欠压状态下，OD 是否允许打开由主循环里的低压充电状态机决定。 */
            if(gUvChargeOdAllow)
            {
                SET_OD_PIN_H();
                VC2_ITConfig(VC_IT_RISE, ENABLE);
            }
            else
            {
                SET_OD_PIN_L();
                VC2_DisableIrq();
            }
        }
        else
        {
            SET_OD_PIN_H();
            VC2_ITConfig(VC_IT_RISE, ENABLE);
        }
    }
	 #endif
//    if((sLastOcTarget != ocTargetOpen) || (sLastOdTarget != odTargetOpen) || (sLastBmsSt != BMS_ST))
//    {
//        sLastOcTarget = ocTargetOpen;
//        sLastOdTarget = odTargetOpen;
//        sLastBmsSt = BMS_ST;
//        printf("OCOD ST=%02x OC=%s OD=%s PB3=%u PB2=%u\r\n",
//               (unsigned)BMS_ST,
//               ocTargetOpen ? "OPEN" : "OFF",
//               odTargetOpen ? "OPEN" : "OFF",
//               (unsigned)GPIO_ReadPin(CW_GPIOB, GPIO_PIN_3),
//               (unsigned)GPIO_ReadPin(CW_GPIOB, GPIO_PIN_2));
//    }
}


void sub_mcu_config(void)
{
    SYSCTRL_Configuration();
    
	//IO口初始化
    GPIO_Configuration();
     
    //使用sysTick作为1ms
    InitTick(CPU_Freq);
    
    DebugUART_Configuration(CPU_Freq);
   
    I2C_Configuration();
    
    ADC_Configuration();
    
    RTC_Configuration();
    
    IWDT_SetPeriod(IWDT_2_SECS); 
    
    LVD_Configuration();
    
    VC_Configuration();
    
    NVIC_Configuration();
}

void sub_mcu_sleep(void)
{
    ADC_Disable();
    ADC_DeInit();
    //UART1_DeInit();
    I2C1_DeInit();
    VC_Configuration();
    
	SYSCTRL_HSI_Enable(HSIOSC_DIV);
    __SYSCTRL_GPIOA_CLK_ENABLE();
    __SYSCTRL_GPIOB_CLK_ENABLE();
    
    __SYSCTRL_I2C_CLK_DISABLE();
    //__SYSCTRL_UART1_CLK_DISABLE();
    //__SYSCTRL_IWDT_CLK_ENABLE(); 
    __SYSCTRL_ADC_CLK_ENABLE();
    GPIO_Config_sleep();                //休眠IO配置
    
    
    
    GPIOA_INTFLAG_CLR(GPIO_PIN_All);
    //printf("OPEN GPIOA_IRQ !!! \n");
    NVIC_EnableIRQ(GPIOA_IRQn);         //打开PA口中断
    //printf("GotoDeepSleep  !!! \n");
    
    gWakeUp_by_I2C=0;
    gWakeUp_by_RTC=0;
    //----------休眠--------------------
    SYSCTRL_GotoDeepSleep();
    //----------------------------------
    //printf("CLOSE GPIOA_IRQ !!! \n");
    NVIC_DisableIRQ(GPIOA_IRQn);
    
    //唤醒
    SYSCTRL_Configuration();
    
	//IO口初始化
    GPIO_Configuration();
    //DebugUART_Configuration(CPU_Freq);
    ADC_Configuration();
    I2C_Configuration();
    //RTC_Configuration();
    //IWDT_SetPeriod(IWDT_2_SECS); 
    NVIC_Configuration();
}


/**
  * @brief  Configures the different system clocks.
  * @param  None
  * @retval None
  */
void SYSCTRL_Configuration(void)
{
	SYSCTRL_HSI_Enable(HSIOSC_DIV);
    __SYSCTRL_GPIOA_CLK_ENABLE();
    __SYSCTRL_GPIOB_CLK_ENABLE();
    
    __SYSCTRL_FLASH_CLK_ENABLE();
    FLASH_SetLatency(FLASH_Latency_1);  // 12MHz HCLK, 1等待周期足够
    __SYSCTRL_I2C_CLK_ENABLE();
    __SYSCTRL_UART1_CLK_ENABLE();
    __SYSCTRL_IWDT_CLK_ENABLE(); 
    __SYSCTRL_ADC_CLK_ENABLE();

}

/**
 * @brief LVD 初始化
 *
 */
void LVD_Configuration(void)
{
    LVD_InitTypeDef LVD_InitStruct = {0};
    //打开GPIO时钟
    __SYSCTRL_GPIOA_CLK_ENABLE();


    //set PA03 as LVD source
    PA03_ANALOG_ENABLE();
    
    LVD_InitStruct.LVD_Action = LVD_Action_Irq; //配置中断功能
    LVD_InitStruct.LVD_Source = LVD_Source_PA03; //配置LVD输入口
    LVD_InitStruct.LVD_Threshold = LVD_Threshold_2p6V; //配置LVD基准电压
    LVD_InitStruct.LVD_FilterClk = LVD_FilterClk_LSI;			
    LVD_InitStruct.LVD_FilterTime = LVD_FilterTime_1N8;  //fSAMPLING = fFLTCLK /4, N=6
    //LVD_InitStruct.LVD_FilterTime = 0;  //fSAMPLING = fFLTCLK /4, N=6
    LVD_Init(&LVD_InitStruct);

    LVD_TrigConfig(LVD_TRIG_FALL, ENABLE);
    LVD_EnableIrq(LVD_INT_PRIORITY);
    LVD_ClearIrq();
    //FirmwareDelay(4800);
    LVD_Enable(); //LVD使能
}



/**
 * @brief VC 初始化
 *
 */
void VC_Configuration(void)
{
    VC_InitTypeDef VC_InitStruct;
    VC_DivTypeDef   VC_DivStruct;
    
    //打开VC时钟
    __SYSCTRL_VC_CLK_ENABLE();
    
    PB04_ANALOG_ENABLE();           //VC2_CH3
    PB05_ANALOG_ENABLE();           //VC1_CH0
    PB06_ANALOG_ENABLE();           //VC2_CH0
    
    //内部电阻分压配置1/8 Vcore = 0.2V
    VC_DivStruct.VC_DivVref = VC_DivVref_VCAP;  //VC_DivVref_VCAP  1.6V
    VC_DivStruct.VC_DivEn = VC_Div_Enable;      //
    VC_DivStruct.VC_DivValue = 0;               //输入电压 ×( 1 + DIV ) / 8
    VC1VC2_DIVInit(&VC_DivStruct);
    
    
    //VC1通道初始化
    VC_InitStruct.VC_InputP = VC_InputP_Ch0;        //正端  VC1-CH0
    VC_InitStruct.VC_InputN = VC_InputN_DivOut;     //负端  内部电阻分压
    VC_InitStruct.VC_Hys = VC_Hys_Off;
    VC_InitStruct.VC_Resp = VC_Resp_Low;
    VC_InitStruct.VC_FilterClk = VC_FltClk_LSI;
    VC_InitStruct.VC_FilterTime = VC_FilterTime_1N2;
    VC_InitStruct.VC_Window = VC_Window_Disable;
    VC_InitStruct.VC_Polarity = VC_Polarity_Low;    //正端 < 负端  触发
    VC1_ChannelInit(&VC_InitStruct);
    
    
    
    //VC2通道初始化
    VC_InitStruct.VC_InputP = VC_InputP_Ch3;        //正端  VC2-CH3
    VC_InitStruct.VC_InputN = VC_InputN_Ch0;        //复端  VC2-CH0
    VC_InitStruct.VC_Hys = VC_Hys_Off;
    VC_InitStruct.VC_Resp = VC_Resp_Low;
    VC_InitStruct.VC_FilterClk = VC_FltClk_LSI;
    VC_InitStruct.VC_FilterTime = VC_FilterTime_1N2;
    //VC_InitStruct.VC_FilterTime = 0;
    VC_InitStruct.VC_Window = VC_Window_Disable;
    VC_InitStruct.VC_Polarity = VC_Polarity_High;   //正端 > 负端  触发
    VC2_ChannelInit(&VC_InitStruct);
    
    
	VC1VC2_INNInit(&VC_InitStruct);//负端输入信号初始化;
    
    
    
    //VC Blank窗口初始化
    //VC1VC2_BlankInit(&VC_BlankStruct);
	//VC_BlankStruct.VC_BlankLevel=VC_BlankLevel_high ;
	//VC_BlankStruct.VC_BlankTime=VC_BlankTime_512Clk ;
   	//VC_BlankStruct.VC_BlankCh5= VC_BlankCh4_Enable ;
    //VC1_BlankCfg(&VC_BlankStruct);
    //VC中断设置
    //VC1_ITConfig(VC_IT_FALL | VC_IT_RISE, ENABLE);
    
    //VC1_ITConfig(VC_IT_HIGH | VC_IT_RISE, ENABLE);
//VC1_ITConfig(VC_IT_RISE, ENABLE);
//VC1_EnableIrq(VC_INT_PRIORITY);
    VC1_ClearIrq();
//  VC1_EnableChannel(); 
    
    //VC2_ITConfig(VC_IT_HIGH | VC_IT_RISE, ENABLE);
    VC2_ITConfig(VC_IT_RISE, ENABLE);
    VC2_EnableIrq(VC_INT_PRIORITY);
    VC2_ClearIrq();
    VC2_EnableChannel(); 
}



/**
  * @brief  Configure the GPIO Pins.
  * @param  None
  * @retval None
  */

void GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    PA00_AFx_I2C1SDA();
    PA01_AFx_I2C1SCL();
    GPIO_InitStructure.Pins = I2C1_SCL_GPIO_PIN | I2C1_SDA_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_Init(I2C1_SCL_GPIO_PORT, &GPIO_InitStructure);
    
    PA02_ANALOG_ENABLE();
    PA03_ANALOG_ENABLE();
    GPIO_InitStructure.Pins = GPIO_PIN_4;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    GPIO_WritePin(CW_GPIOA,GPIO_PIN_4,GPIO_Pin_RESET);
    
//	  GPIO_InitStructure.Pins = GPIO_PIN_7;
//    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
//    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
//    GPIO_WritePin(CW_GPIOB,GPIO_PIN_7,GPIO_Pin_RESET);
	
    PA05_AFx_UART1RXD();
    PA06_AFx_UART1TXD();
    
    //未用到的IO口输入上拉
    SYSCTRL_SWDIO_Config(SYSCTRL_SWDIOEN);
    GPIO_InitStructure.Pins = GPIO_PIN_5| GPIO_PIN_6 |GPIO_PIN_7| GPIO_PIN_8;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    
    GPIO_InitStructure.Pins = GPIO_PIN_0| GPIO_PIN_1|GPIO_PIN_2| GPIO_PIN_3;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
    GPIO_WritePin(CW_GPIOB,GPIO_PIN_0|GPIO_PIN_1,GPIO_Pin_SET);
    
    //GPIO_WritePin(CW_GPIOB,GPIO_PIN_2|GPIO_PIN_3,GPIO_Pin_SET);      //OC  OD 打开
    sub_set_OC_OD(gBMS_ST);                                            //配置OC OD状态
    
    PB04_ANALOG_ENABLE();
    PB05_ANALOG_ENABLE();
    PB06_ANALOG_ENABLE();
    
    //未用到的IO口输入上拉
    GPIO_InitStructure.Pins = GPIO_PIN_7;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
    GPIO_RST2GPIO();
    // 关闭PA00中断唤醒
    //GPIO_InitStructure.IT = GPIO_IT_FALLING;
    //GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    //GPIO_InitStructure.Pins = GPIO_PIN_0;
    
    //GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    //NVIC_DisableIRQ(GPIOA_IRQn);
}





void GPIO_Config_sleep(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    PA00_AFx_GPIO();
    PA01_AFx_GPIO();
    PA02_ANALOG_ENABLE();
    PA03_ANALOG_ENABLE();
    
    GPIO_InitStructure.Pins = GPIO_PIN_4;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    GPIO_WritePin(CW_GPIOA,GPIO_PIN_4,GPIO_Pin_SET);
    PA05_AFx_UART1RXD();
    PA06_AFx_UART1TXD();
    
    //未用到的IO口输入上拉
    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_InitStructure.Pins = GPIO_PIN_0 | GPIO_PIN_1| GPIO_PIN_5| GPIO_PIN_6| GPIO_PIN_7| GPIO_PIN_8;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    
    
    SYSCTRL_SWDIO_Config(SYSCTRL_SWDIODIS);                           //复位默认SWDIO，并且打开上拉
    GPIO_InitStructure.Pins = GPIO_PIN_7| GPIO_PIN_8;          
    GPIO_InitStructure.Mode = GPIO_MODE_ANALOG;                       //虽然不带ADC，配置模拟口仍可降低功耗
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    
    //GPIO_InitStructure.Pins = GPIO_PIN_7| GPIO_PIN_8;
    //GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;                  //配置输出，不会自动关闭上拉
    //GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    //GPIO_WritePin(CW_GPIOA,GPIO_PIN_7|GPIO_PIN_8,GPIO_Pin_RESET);
    
    GPIO_InitStructure.Pins = GPIO_PIN_0| GPIO_PIN_1|GPIO_PIN_2| GPIO_PIN_3;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
    GPIO_WritePin(CW_GPIOB,GPIO_PIN_0|GPIO_PIN_1,GPIO_Pin_RESET);
    
    //GPIO_WritePin(CW_GPIOB,GPIO_PIN_2|GPIO_PIN_3,GPIO_Pin_SET);      //OC  OD 打开
    sub_set_OC_OD(gBMS_ST);                                            //配置OC OD状态
    
    PB04_ANALOG_ENABLE();
    PB05_ANALOG_ENABLE();
    PB06_ANALOG_ENABLE();
    
    //未用到的IO口输入上拉    
    GPIO_InitStructure.Pins = GPIO_PIN_7;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
    

    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_InitStructure.Pins = GPIO_PIN_6;
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);

    // 配置PA00中断唤醒
    GPIO_InitStructure.IT = GPIO_IT_FALLING;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_InitStructure.Pins = GPIO_PIN_0;
    
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    GPIOA_INTFLAG_CLR(GPIO_PIN_0);
    

}

void I2C_Configuration(void)
{
	I2C_InitTypeDef I2C_InitStruct;
	
	//I2C初始化
	I2C_InitStruct.PCLK_Freq = CPU_Freq;
    I2C_InitStruct.I2C_SCL_Freq = 400000;
    I2C_InitStruct.I2C_OwnSlaveAddr0 = I2C_SLAVEADDRESS;         //TEST ADDRESS0
    I2C_InitStruct.I2C_OwnSlaveAddr1 = I2C_SLAVEADDRESS_OTHER1;  //TEST ADDRESS1
    I2C_InitStruct.I2C_OwnSlaveAddr2 = I2C_SLAVEADDRESS_OTHER2;  //TEST ADDRESS2

    I2C_InitStruct.I2C_OwnGc = DISABLE;
	
	I2C1_DeInit();
    I2C_Slave_Init(CW_I2C1,&I2C_InitStruct);//初始化模块
	CW_I2C1->CR_f.FLT = 1;
    I2C_Cmd(CW_I2C1, ENABLE);//模块使能
    I2C_AcknowledgeConfig(CW_I2C1,ENABLE);//ACK打开
}


void ADC_Configuration(void)
{
    ADC_InitTypeDef ADC_InitStructure = {0};
    
    ADC_InitStructure.ADC_ClkDiv = ADC_Clk_Div4;                    // ADCCLK = PCLK/4 = 3MHz
    ADC_InitStructure.ADC_ConvertMode = ADC_ConvertMode_Continuous; // 连续模式
    ADC_InitStructure.ADC_SQREns = ADC_SqrEns0to3;                  // 3通道
    ADC_InitStructure.ADC_IN0.ADC_InputChannel = ADC_InputCH11;     // 电流 
    ADC_InitStructure.ADC_IN0.ADC_SampTime = ADC_SampTime198Clk;
    ADC_InitStructure.ADC_IN1.ADC_InputChannel = ADC_InputCH2;      // 温度
    ADC_InitStructure.ADC_IN1.ADC_SampTime = ADC_SampTime70Clk;
    ADC_InitStructure.ADC_IN2.ADC_InputChannel = ADC_InputVref1P2;  // 采内部BGR1.2V，反推MCU供电电压VDD
    ADC_InitStructure.ADC_IN2.ADC_SampTime = ADC_SampTime70Clk;

    ADC_Init(&ADC_InitStructure);
    
	CW_ADC->ICR = 0x00;
    ADC_Enable();
    ADC_SoftwareStartConvCmd(ENABLE);
}

/**
  * @brief  Configure the nested vectored interrupt controller.
  * @param  None
  * @retval None
  */
void NVIC_Configuration(void)
{
    __disable_irq();
    NVIC_EnableIRQ(I2C1_IRQn);
    //NVIC_EnableIRQ(SysTick_IRQn);
    __enable_irq();
}

/**
 * @brief 配置UART
 *
 */
void DebugUART_Configuration(uint32_t UclkFreq)
{
    UART_InitTypeDef UART_InitStructure = {0};
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    GPIO_InitStructure.Pins = DEBUG_UART_TX_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(DEBUG_UART_TX_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.Pins = DEBUG_UART_RX_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(DEBUG_UART_RX_GPIO_PORT, &GPIO_InitStructure);
    
    //UART TX RX 复用
    DEBUG_UART_AFTX;
    DEBUG_UART_AFRX;    

    UART_InitStructure.UART_BaudRate = DEBUG_UART_BaudRate;
    UART_InitStructure.UART_Over = UART_Over_16;
    UART_InitStructure.UART_Source = UART_Source_PCLK;
    UART_InitStructure.UART_UclkFreq = UclkFreq;
    UART_InitStructure.UART_StartBit = UART_StartBit_FE;
    UART_InitStructure.UART_StopBits = UART_StopBits_1;
    UART_InitStructure.UART_Parity = UART_Parity_No ;
    UART_InitStructure.UART_HardwareFlowControl = UART_HardwareFlowControl_None;
    UART_InitStructure.UART_Mode = UART_Mode_Rx | UART_Mode_Tx;
    UART_Init(DEBUG_UARTx, &UART_InitStructure);
}


 void RTC_Configuration(void)
 {
     RTC_InitTypeDef RTC_InitStruct ={0};
     
     RTC_InitStruct.DateStruct.Year = product_date[1];
     RTC_InitStruct.DateStruct.Month = product_date[2];
     RTC_InitStruct.DateStruct.Day = product_date[3];
     RTC_InitStruct.DateStruct.Week = product_date[4];;
     RTC_InitStruct.RTC_ClockSource = RTC_RTCCLK_FROM_LSI;
     RTC_InitStruct.TimeStruct.AMPM = RTC_H12_PM;
     RTC_InitStruct.TimeStruct.H24 = 1;
     RTC_InitStruct.TimeStruct.Hour = product_date[5];
     RTC_InitStruct.TimeStruct.Minute = product_date[6];
     RTC_InitStruct.TimeStruct.Second = product_date[7];
     
     SYSCTRL_LSI_Enable();    // 使用LSI作为RTC的时钟源，必须在配置RTC前准备好时钟     
     RTC_Init(&RTC_InitStruct);
     RTC_SetInterval(RTC_INTERVAL_EVERY_1S);    // 1s间隔一次产生中断
     //RTC_SetInterval(RTC_INTERVAL_EVERY_1M);    // 1min间隔一次产生中断
     RTC_ITConfig(RTC_IT_INTERVAL, ENABLE);
     RTC_ClearITPendingBit(RTC_IT_ALL);
     
     NVIC_EnableIRQ(RTC_IRQn);
     RTC_Cmd(ENABLE);  
     
 }





 #if 1
 #ifdef __GNUC__
    /* With GCC/RAISONANCE, small printf (option LD Linker->Libraries->Small printf
    set to 'Yes') calls __io_putchar() */
    #define PUTCHAR_PROTOTYPE int __/io_putchar(int ch)
#else
    #define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif /* __GNUC__ */

/**
 * @brief Retargets the C library printf function to the UART.
 *
 */
PUTCHAR_PROTOTYPE
{
    UART_SendData_8bit(DEBUG_UARTx, (uint8_t)ch);

    while (UART_GetFlagStatus(DEBUG_UARTx, UART_FLAG_TXE) == RESET);

    return ch;
}

size_t __write(int handle, const unsigned char * buffer, size_t size)
{
    size_t nChars = 0;

    if (buffer == 0)
    {
        /*
         * This means that we should flush internal buffers.  Since we
         * don't we just return.  (Remember, "handle" == -1 means that all
         * handles should be flushed.)
         */
        return 0;
    }


    for (/* Empty */; size != 0; --size)
    {
        UART_SendData_8bit(DEBUG_UARTx, *buffer++);
        while (UART_GetFlagStatus(DEBUG_UARTx, UART_FLAG_TXE) == RESET);
        ++nChars;
    }

    return nChars;
}
/******************************************************************************
 * EOF (not truncated)
 ******************************************************************************/
#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @return None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
#endif
