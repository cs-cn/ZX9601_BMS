/* include ------------------------------------------------------------------*/
#include "all.h"
#if ENABLE_DPDM_IICS


/* private define -----------------------------------------------------------*/



/* private variables --------------------------------------------------------*/



/* public function prototype ------------------------------------------------*/


uint8_t iics_reg[IICS_REG_NUM] = {0};
/* private function prototype -----------------------------------------------*/


void user_dpdm_iics_write_ctrl(void) {
    for (uint8_t i = 0; i < IICS_REG_NUM/2; i++) {
        iics_reg[i] = i;
    }
}

void user_dpdm_iics_print(void) {
    static uint16_t printf_ts = 0; 
    if (!systick_timeout(&printf_ts, 500))
    {
        return;
    }
    PRINT((LOG_APP | INFO), "iics_reg: " NEWLINE);
    for (uint8_t i = 0; i < IICS_REG_NUM; i++) {
        PRINT((LOG_APP | INFO), "%02X ", iics_reg[i]);
    }
    PRINT((LOG_APP | INFO), NEWLINE);
}

void user_dpdm_iics_module(void) //测试打印
{
    user_dpdm_iics_write_ctrl();
    user_dpdm_iics_print();
}

void user_dpdm_iics_init(void) 
{
    hal_iic_s_deinit(); 
    hal_dpdm_sel_path(DPDM_IICS, settings_in_ram.dpdm.comm.phy_path1);
    hal_iic_s_init(IIC_S_SRAM, settings_in_rom.iics.addr);
    hal_pmu_set_wakeup(IIC_S_WAKEUP, ENABLE);
    hal_ate_config_test_iic(SEL_DPDM);
    hal_iic_s_set_sram_addr((uint32_t *)iics_reg, sizeof(iics_reg));
}



#endif







