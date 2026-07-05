#include "scp_reg_map.h"

/****************************** FCP ******************************/
// -------------------- addr & access
const SCP_SLAVE_REG fcp_reg_default_addr_access[] = {
    {0x00, 0x01}, // 0  DVCTYPE
    {0x01, 0x01}, // 1  SPEC_VER
    {0x02, 0x03}, // 2  SCNTL
    {0x03, 0x81}, // 3  SSTAT
    {0x04, 0x01}, // 4  IDOUT0
    {0x05, 0x01}, // 5  IDOUT1
    {0x20, 0x01}, // 6  CAPABILOTIES
    {0x21, 0x01}, // 7  DISCRETE_V_CAPABILOTIES
    {0x22, 0x01}, // 8  MAX_PWR         (18W)
    {0x28, 0x81}, // 9  ADAPTER STATUS
    {0x29, 0x01}, // 10 VOUT_STATUS
    {0x2b, 0x03}, // 11 OUTPUT_CONTROL
    {0x2c, 0x03}, // 12 VOUT_CONFIG     (5V)
    {0x2d, 0x03}, // 13 IOUT_CONFIG     (3A)
    {0x2f, 0x01}, // 14 DISCRETE_I_CAPABILOTIES
    {0x30, 0x01}, // 15 OUTPUT_V0       (0x32:5V)
    {0x31, 0x01}, // 16 OUTPUT_V1       (0x5A:9V)
    {0x32, 0x01}, // 17 OUTPUT_V2       (0x78:12V)
    {0x33, 0x01}, // 18 OUTPUT_V3       (0x96:15V)
    {0x34, 0x01}, // 19 OUTPUT_V4       (0xC8:20V)
    {0x40, 0x01}, // 20 DISCRETE_UVP_0  (4.2V)
    {0x41, 0x01}, // 21 DISCRETE_UVP_1  (9V * 0.7)
    {0x42, 0x01}, // 22 DISCRETE_UVP_2  (12V * 0.7)
    {0x43, 0x01}, // 23 DISCRETE_UVP_3  (15V * 0.7)
    {0x44, 0x01}, // 24 DISCRETE_UVP_4  (20V * 0.7)
    {0x50, 0x01}, // 25 OUTPUT_I0       (0x1E:3A)
    {0x51, 0x01}, // 26 OUTPUT_I1       (0x1E:3A)
    {0x52, 0x01}, // 27 OUTPUT_I2       (0x1E:3A)
    {0x53, 0x01}, // 28 OUTPUT_I3       (0x1A:2.6A)
    {0x54, 0x01}, // 29 OUTPUT_I4       (0x14:2A)
};

// -------------------- data
const uint8_t fcp_reg_default[] = {
    /*0x00,  DVCTYPE                   offset 0  */  0x00,
    /*0x01,  SPEC_VER                  offset 1  */  0x00,
    /*0x02,  SCNTL                     offset 2  */  0x00,
    /*0x03,  SSTAT                     offset 3  */  0x00,
    /*0x04,  IDOUT0                    offset 4  */  0xac,
    /*0x05,  IDOUT1                    offset 5  */  0x00,
    /*0x20,  CAPABILOTIES              offset 6  */  0x01,
    /*0x21,  DISCRETE_V_CAPABILOTIES   offset 7  */  0x02,
    /*0x22,  MAX_PWR                   offset 8  */  0x24,     // (18W)
    /*0x28,  ADAPTER STATUS            offset 9  */  0x00,
    /*0x29,  VOUT_STATUS               offset 10 */  0x00,
    /*0x2b,  OUTPUT_CONTROL            offset 11 */  0x00,
    /*0x2c,  VOUT_CONFIG               offset 12 */  0x32,     // (5V)
    /*0x2d,  IOUT_CONFIG               offset 13 */  0x1E,     // (3A)
    /*0x2f,  DISCRETE_I_CAPABILOTIES   offset 14 */  0x32,
    /*0x30,  OUTPUT_V0                 offset 15 */  0x00,     // (0x32:5V)
    /*0x31,  OUTPUT_V1                 offset 16 */  0x00,     // (0x5A:9V)
    /*0x32,  OUTPUT_V2                 offset 17 */  0x00,     // (0x78:12V)
    /*0x33,  OUTPUT_V3                 offset 18 */  0x00,     // (0x96:15V)
    /*0x34,  OUTPUT_V4                 offset 19 */  0x00,     // (0xC8:20V)
    /*0x40,  DISCRETE_UVP_0            offset 20 */  0x2A,     // (4.2V)
    /*0x41,  DISCRETE_UVP_1            offset 21 */  0x3F,     // (9V * 0.7)
    /*0x42,  DISCRETE_UVP_2            offset 22 */  0x54,     // (12V * 0.7)
    /*0x43,  DISCRETE_UVP_3            offset 23 */  0x69,     // (15V * 0.7)
    /*0x44,  DISCRETE_UVP_4            offset 24 */  0x8C,     // (20V * 0.7)
    /*0x50,  OUTPUT_I0                 offset 25 */  0x00,     // (0x1E:3A)
    /*0x51,  OUTPUT_I1                 offset 26 */  0x00,     // (0x1E:3A)
    /*0x52,  OUTPUT_I2                 offset 27 */  0x00,     // (0x1E:3A)
    /*0x53,  OUTPUT_I3                 offset 28 */  0x00,     // (0x1A:2.6A)
    /*0x54,  OUTPUT_I4                 offset 29 */  0x00,     // (0x14:2A)
};

/****************************** SCP ******************************/
// -------------------- access
const uint8_t scp_reg_default_access[] = {
    /*0x7c,  COMPILIEDVER_HByte    offset 0   */  0x01, 
    /*0x7d,  COMPILIEDVER_LByte    offset 1   */  0x01, 
    /*0x7e,  ADP_TYPE0             offset 2   */  0x01, 
    /*0x7f,  Reserverd             offset 3   */  0x00, 
    /*0x80,  ADP_TYPE1             offset 4   */  0x01, 
    /*0x81,  B_ADP_TYPE            offset 5   */  0x01, 
    /*0x82,  VENDER_ID_HByte       offset 6   */  0x01, 
    /*0x83,  VENDER_ID_LByte       offset 7   */  0x01, 
    /*0x84,  MODULE_ID_HByte       offset 8   */  0x01, 
    /*0x85,  MODULE_ID_LByte       offset 9   */  0x01, 
    /*0x86,  SERRIAL_NO_HByte      offset 10  */  0x01, 
    /*0x87,  SERRIAL_NO_LByte      offset 11  */  0x01, 
    /*0x88,  CHIP_ID               offset 12  */  0x01, 
    /*0x89,  HWVER                 offset 13  */  0x01, 
    /*0x8a,  FWVER_HByte           offset 14  */  0x01, 
    /*0x8b,  FWVER_LByte           offset 15  */  0x01, 
    /*0x8c,  Reserverd             offset 16  */  0x01, 
    /*0x8d,  ADP_B_TYPE1           offset 17  */  0x01, 
    /*0x8e,  FACTORY_ID            offset 18  */  0x01, 
    /*0x8f,  SEG_NUM               offset 19  */  0x01, 
    /*0x90,  MAX_PWR               offset 20  */  0x01, 
    /*0x91,  CNT_PWR               offset 21  */  0x01, 
    /*0x92,  MIN_VOUT              offset 22  */  0x01, 
    /*0x93,  MAX_VOUT              offset 23  */  0x01, 
    /*0x94,  MIN_IOUT              offset 24  */  0x01, 
    /*0x95,  MAX_IOUT              offset 25  */  0x01, 
    /*0x96,  VSTEP                 offset 26  */  0x01, 
    /*0x97,  ISTEP                 offset 27  */  0x01, 
    /*0x98,  MAX_VERR              offset 28  */  0x01, 
    /*0x99,  MAX_IEER              offset 29  */  0x01, 
    /*0x9a,  MAX_STTIME            offset 30  */  0x01, 
    /*0x9b,  MAX_RSPTIME           offset 31  */  0x01, 
    /*0x9c,  MAX_IOUT_EXTEND       offset 32  */  0x01, 
    /*0x9d,  Reserved              offset 33  */  0x01, 
    /*0x9e,  Reserved              offset 34  */  0x01, 
    /*0x9f,  Reserved              offset 35  */  0x01, 
    /*0xa0,  CTRL_BYTE0            offset 36  */  0x07, 
    /*0xa1,  CTRL_BYTE1            offset 37  */  0x03, 
    /*0xa2,  STATUS_BYTE0          offset 38  */  0x81, 
    /*0xa3,  STATUS_BYTE1          offset 39  */  0x81, 
    /*0xa4,  STATUS_BYTE2          offset 40  */  0x81, 
    /*0xa5,  SSTS                  offset 41  */  0x01, 
    /*0xa6,  INSID_TMP             offset 42  */  0x01, 
    /*0xa7,  PORT_TMP              offset 43  */  0x01, 
    /*0xa8,  READ_VOUT_HByte       offset 44  */  0x01, 
    /*0xa9,  READ_VOUT_LByte       offset 45  */  0x01, 
    /*0xaa,  READ_IOUT_HByte       offset 46  */  0x01, 
    /*0xab,  READ_IOUT_LByte       offset 47  */  0x01, 
    /*0xac,  DAC_VSET_HByte        offset 48  */  0x01, 
    /*0xad,  DAC_VSET_LByte        offset 49  */  0x01, 
    /*0xae,  DAC_ISET_HByte        offset 50  */  0x01, 
    /*0xaf,  DAC_ISET_LByte        offset 51  */  0x01, 
    /*0xb0,  VSET_BOUNDARY_HByte   offset 52  */  0x03, 
    /*0xb1,  VSET_BOUNDARY_LByte   offset 53  */  0x03, 
    /*0xb2,  ISET_BOUNDARY_HByte   offset 54  */  0x03, 
    /*0xb3,  ISET_BOUNDARY_LByte   offset 55  */  0x03, 
    /*0xb4,  MAX_VSET_OFFSET       offset 56  */  0x03, 
    /*0xb5,  MAX_ISET_OFFSET       offset 57  */  0x03, 
    /*0xb6,  Reserved              offset 58  */  0x01, 
    /*0xb7,  Reserved              offset 59  */  0x01, 
    /*0xb8,  VSET_HByte            offset 60  */  0x03, 
    /*0xb9,  VSET_LByte            offset 61  */  0x03, 
    /*0xba,  ISET_HByte            offset 62  */  0x03, 
    /*0xbb,  ISET_LByte            offset 63  */  0x03, 
    /*0xbc,  VSET_OFFSET_HByte     offset 64  */  0x83, 
    /*0xbd,  VSET_OFFSET_LByte     offset 65  */  0x83, 
    /*0xbe,  ISET_OFFSET_HByte     offset 66  */  0x83, 
    /*0xbf,  ISET_OFFSET_LByte     offset 67  */  0x83, 
    /*0xc0,  Reserved              offset 68  */  0x03, 
    /*0xc1,  Reserved              offset 69  */  0x03, 
    /*0xc2,  Reserved              offset 70  */  0x03, 
    /*0xc3,  Reserved              offset 71  */  0x03, 
    /*0xc4,  Reserved              offset 72  */  0x03, 
    /*0xc5,  Reserved              offset 73  */  0x03, 
    /*0xc6,  Reserved              offset 74  */  0x03, 
    /*0xc7,  Reserved              offset 75  */  0x03, 
    /*0xc8,  SREAD_VOUT            offset 76  */  0x01, 
    /*0xc9,  SREAD_IOUT            offset 77  */  0x01, 
    /*0xca,  VSSET                 offset 78  */  0x03, 
    /*0xcb,  ISSET                 offset 79  */  0x03, 
    /*0xcc,  STEP_VSET_OFFSET      offset 80  */  0x83, 
    /*0xcd,  STEP_ISET_OFFSET      offset 81  */  0x83, 
    /*0xce,  ANTI_FAKE             offset 82  */  0x07, 
    /*0xcf,  ANTI_FAKE             offset 83  */  0x07, 
#ifdef SCP_FULL_MAP
    /*0xd0,  VOUT_SEG1             offset 84   */ 0x01, 
    /*0xd1,  IOUT_SEG1             offset 85   */ 0x01,
    /*0xd2,  VOUT_SEG2             offset 86   */ 0x01,
    /*0xd3,  IOUT_SEG2             offset 87   */ 0x01,
    /*0xd4,  IOUT_SEG3             offset 88   */ 0x01,
    /*0xd5,  IOUT_SEG3             offset 89   */ 0x01,
    /*0xd6,  IOUT_SEG4             offset 90   */ 0x01,
    /*0xd7,  IOUT_SEG4             offset 91   */ 0x01,
    /*0xd8,  IOUT_SEG5             offset 92   */ 0x01,
    /*0xd9,  IOUT_SEG5             offset 93   */ 0x01,
    /*0xda,  IOUT_SEG6             offset 94   */ 0x01,
    /*0xdb,  IOUT_SEG6             offset 95   */ 0x01,
    /*0xdc,  IOUT_SEG7             offset 96   */ 0x01,
    /*0xdd,  IOUT_SEG7             offset 97   */ 0x01,
    /*0xde,  IOUT_SEG8             offset 98   */ 0x01,
    /*0xdf,  IOUT_SEG8             offset 99   */ 0x01,
    /*0xe0,  IOUT_SEG9             offset 100  */ 0x01,
    /*0xe1,  IOUT_SEG9             offset 101  */ 0x01,
    /*0xe2,  IOUT_SEG10            offset 102  */ 0x01,
    /*0xe3,  IOUT_SEG10            offset 103  */ 0x01,
    /*0xe4,  IOUT_SEG11            offset 104  */ 0x01,
    /*0xe5,  IOUT_SEG11            offset 105  */ 0x01,
    /*0xe6,  IOUT_SEG12            offset 106  */ 0x01,
    /*0xe7,  IOUT_SEG12            offset 107  */ 0x01,
    /*0xe8,  IOUT_SEG13            offset 108  */ 0x01,
    /*0xe9,  IOUT_SEG13            offset 109  */ 0x01,
    /*0xea,  IOUT_SEG14            offset 110  */ 0x01,
    /*0xeb,  IOUT_SEG14            offset 111  */ 0x01,
    /*0xec,  IOUT_SEG15            offset 112  */ 0x01,
    /*0xed,  IOUT_SEG15            offset 113  */ 0x01,
    /*0xee,  Reserved              offset 114  */ 0x01,
    /*0xef,  Reserved              offset 115  */ 0x01,
#endif
};

// -------------------- data
// 3.4~5.5V, 5A
const uint8_t scp_5v_reg_default[] = {
    /*0x7c,   COMPILIEDVER_HByte   offset 0   */  SCP_VER_H, 
    /*0x7d,   COMPILIEDVER_LByte   offset 1   */  SCP_VER_L, 
    /*0x7e,   ADP_TYPE0            offset 2   */  0xB0,       // (TypeA-0xB0,TypeC-0xB1)
    /*0x7f,   Reserverd            offset 3   */  0x00,      
    /*0x80,   ADP_TYPE1            offset 4   */  0x90,       // (TypeA-0x90,TypeC-0x91)
    /*0x81,   B_ADP_TYPE           offset 5   */  0x10,      
    /*0x82,   VENDER_ID_HByte      offset 6   */  0x00,      
    /*0x83,   VENDER_ID_LByte      offset 7   */  0xB1,      
    /*0x84,   MODULE_ID_HByte      offset 8   */  0x01,      
    /*0x85,   MODULE_ID_LByte      offset 9   */  0x00,      
    /*0x86,   SERRIAL_NO_HByte     offset 10  */  0x04,      
    /*0x87,   SERRIAL_NO_LByte     offset 11  */  0x05,      
    /*0x88,   CHIP_ID              offset 12  */  0x00,      
    /*0x89,   HWVER                offset 13  */  0x02,      
    /*0x8a,   FWVER_HByte          offset 14  */  0x01,      
    /*0x8b,   FWVER_LByte          offset 15  */  0x30,      
    /*0x8c,   Reserverd            offset 16  */  0x00,      
    /*0x8d,   ADP_B_TYPE1          offset 17  */  0x03,      
    /*0x8e,   FACTORY_ID           offset 18  */  0x0B,      
    /*0x8f,   Reserved             offset 19  */  0x00,      
    /*0x90,   MAX_PWR              offset 20  */  0x99,       // (25W)
    /*0x91,   CNT_PWR              offset 21  */  0x00,     
    /*0x92,   MIN_VOUT             offset 22  */  0xA2,       // (3.4V)
    /*0x93,   MAX_VOUT             offset 23  */  0xB7,       // (5.5V)
    /*0x94,   MIN_IOUT             offset 24  */  0x85,       // (500mA)
    /*0x95,   MAX_IOUT             offset 25  */  0xB2,       // (5000mA)
    /*0x96,   VSTEP                offset 26  */  0x14,       // (20mV)
    /*0x97,   ISTEP                offset 27  */  0x32,       // (50mA)
    /*0x98,   MAX_VERR             offset 28  */  0x94,       // (200mV)
    /*0x99,   MAX_IEER             offset 29  */  0x94,       // (200mA)
    /*0x9a,   MAX_STTIME           offset 30  */  0x32,       // (50ms)
    /*0x9b,   MAX_RSPTIME          offset 31  */  0x14,       // (20ms)
    /*0x9c,   Reserved             offset 32  */  0x00,      
    /*0x9d,   Reserved             offset 33  */  0x00,      
    /*0x9e,   Reserved             offset 34  */  0x00,      
    /*0x9f,   Reserved             offset 35  */  0x00,      
    /*0xa0,   CTRL_BYTE0           offset 36  */  0x80,      
    /*0xa1,   CTRL_BYTE1           offset 37  */  0x02,      
    /*0xa2,   STATUS_BYTE0         offset 38  */  0x40,      
    /*0xa3,   STATUS_BYTE1         offset 39  */  0x00,      
    /*0xa4,   STATUS_BYTE2         offset 40  */  0x80,      
    /*0xa5,   SSTS                 offset 41  */  0x00,      
    /*0xa6,   INSID_TMP            offset 42  */  0x28,      // 40℃
    /*0xa7,   PORT_TMP             offset 43  */  0x28,      // 40℃
    /*0xa8,   READ_VOUT_HByte      offset 44  */  0x00,      
    /*0xa9,   READ_VOUT_LByte      offset 45  */  0x00,      
    /*0xaa,   READ_IOUT_HByte      offset 46  */  0x00,      
    /*0xab,   READ_IOUT_LByte      offset 47  */  0x00,      
    /*0xac,   DAC_VSET_HByte       offset 48  */  0x14,      
    /*0xad,   DAC_VSET_LByte       offset 49  */  0x82,       // (5250mV)
    /*0xae,   DAC_ISET_HByte       offset 50  */  0x08,      
    /*0xaf,   DAC_ISET_LByte       offset 51  */  0x98,       // (2200mA)
    /*0xb0,   VSET_BOUNDARY_HByte  offset 52  */  0x15,      
    /*0xb1,   VSET_BOUNDARY_LByte  offset 53  */  0x7C,       // (5500mV)
    /*0xb2,   ISET_BOUNDARY_HByte  offset 54  */  0x09,      
    /*0xb3,   ISET_BOUNDARY_LByte  offset 55  */  0xC4,       // (2500mA)
    /*0xb4,   MAX_VSET_OFFSET      offset 56  */  0x32,       // (50mV)
    /*0xb5,   MAX_ISET_OFFSET      offset 57  */  0x72,       // (500mA)
    /*0xb6,   Reserved             offset 58  */  0x00,      
    /*0xb7,   Reserved             offset 59  */  0x00,      
    /*0xb8,   VSET_HByte           offset 60  */  0x14,      
    /*0xb9,   VSET_LByte           offset 61  */  0x82,       // (5250mV)
    /*0xba,   ISET_HByte           offset 62  */  0x07,      
    /*0xbb,   ISET_LByte           offset 63  */  0xD0,       // (2000mA)
    /*0xbc,   VSET_OFFSET_HByte    offset 64  */  0x00,      
    /*0xbd,   VSET_OFFSET_LByte    offset 65  */  0x00,      
    /*0xbe,   ISET_OFFSET_HByte    offset 66  */  0x00,      
    /*0xbf,   ISET_OFFSET_LByte    offset 67  */  0x00,      
    /*0xc0,   Reserved             offset 68  */  0x00,      
    /*0xc1,   Reserved             offset 69  */  0x00,      
    /*0xc2,   Reserved             offset 70  */  0x00,      
    /*0xc3,   Reserved             offset 71  */  0x00,      
    /*0xc4,   Reserved             offset 72  */  0x00,      
    /*0xc5,   Reserved             offset 73  */  0x00,      
    /*0xc6,   Reserved             offset 74  */  0x00,      
    /*0xc7,   Reserved             offset 75  */  0x00,      
    /*0xc8,   SREAD_VOUT           offset 76  */  0x00,      
    /*0xc9,   SREAD_IOUT           offset 77  */  0x00,      
    /*0xca,   VSSET                offset 78  */  0xE1,       // (5250mV)
    /*0xcb,   ISSET                offset 79  */  0x28,       // (2000mA)
    /*0xcc,   STEP_VSET_OFFSET     offset 80  */  0x00,      
    /*0xcd,   STEP_ISET_OFFSET     offset 81  */  0x00,      
    /*0xce,   ANTI-FAKE            offset 82  */  0x00,      
    /*0xcf,   ANTI-FAKE            offset 83  */  0x80,      
#ifdef SCP_FULL_MAP
    /*0xd0,   VOUT_SEG1            offset 84  */  0x15,
    /*0xd1,   IOUT_SEG1            offset 85  */  0x28,
    /*0xd2,   VOUT_SEG2            offset 86  */  0x16,
    /*0xd3,   IOUT_SEG2            offset 87  */  0x1E,
    /*0xd4,   IOUT_SEG3            offset 88  */  0x18,
    /*0xd5,   IOUT_SEG3            offset 89  */  0x19,
    /*0xd6,   IOUT_SEG4            offset 90  */  0x00,
    /*0xd7,   IOUT_SEG4            offset 91  */  0x29,
    /*0xd8,   IOUT_SEG5            offset 92  */  0x14,
    /*0xd9,   IOUT_SEG5            offset 93  */  0x00,
    /*0xda,   IOUT_SEG6            offset 94  */  0x00,
    /*0xdb,   IOUT_SEG6            offset 95  */  0x00,
    /*0xdc,   IOUT_SEG7            offset 96  */  0x00,
    /*0xdd,   IOUT_SEG7            offset 97  */  0x00,
    /*0xde,   IOUT_SEG8            offset 98  */  0x00,
    /*0xdf,   IOUT_SEG8            offset 99  */  0x00,
    /*0xe0,   IOUT_SEG9            offset 100 */  0x00,
    /*0xe1,   IOUT_SEG9            offset 101 */  0x00,
    /*0xe2,   IOUT_SEG10           offset 102 */  0x00,
    /*0xe3,   IOUT_SEG10           offset 103 */  0x00,
    /*0xe4,   IOUT_SEG11           offset 104 */  0x00,
    /*0xe5,   IOUT_SEG11           offset 105 */  0x00,
    /*0xe6,   IOUT_SEG12           offset 106 */  0x00,
    /*0xe7,   IOUT_SEG12           offset 107 */  0x00,
    /*0xe8,   IOUT_SEG13           offset 108 */  0x00,
    /*0xe9,   IOUT_SEG13           offset 109 */  0x00,
    /*0xea,   IOUT_SEG14           offset 110 */  0x00,
    /*0xeb,   IOUT_SEG14           offset 111 */  0x00,
    /*0xec,   IOUT_SEG15           offset 112 */  0x00,
    /*0xed,   IOUT_SEG15           offset 113 */  0x00,
    /*0xee,   Reserved             offset 114 */  0x00,
    /*0xef,   Reserved             offset 115 */  0x00,
#endif
};

// 5.5~10V, 2A
const uint8_t scp_10v_reg_default[] = {
    /*0x7c,   COMPILIEDVER_HByte   offset 0   */   SCP_VER_H, 
    /*0x7d,   COMPILIEDVER_LByte   offset 1   */   SCP_VER_L,
    /*0x7e,   ADP_TYPE0            offset 2   */   0xBC,       // (TypeA-0xBC,TypeC-0xBD)
    /*0x7f,   Reserverd            offset 3   */   0x00,     
    /*0x80,   ADP_TYPE1            offset 4   */   0x90,       // (TypeA-0x90,TypeC-0x91)
    /*0x81,   B_ADP_TYPE           offset 5   */   0x10,     
    /*0x82,   VENDER_ID_HByte      offset 6   */   0x00,     
    /*0x83,   VENDER_ID_LByte      offset 7   */   0xB1,     
    /*0x84,   MODULE_ID_HByte      offset 8   */   0x01,     
    /*0x85,   MODULE_ID_LByte      offset 9   */   0x00,     
    /*0x86,   SERRIAL_NO_HByte     offset 10  */   0x04,     
    /*0x87,   SERRIAL_NO_LByte     offset 11  */   0x05,     
    /*0x88,   CHIP_ID              offset 12  */   0x00,     
    /*0x89,   HWVER                offset 13  */   0x02,     
    /*0x8a,   FWVER_HByte          offset 14  */   0x01,     
    /*0x8b,   FWVER_LByte          offset 15  */   0x30,     
    /*0x8c,   Reserverd            offset 16  */   0x00,     
    /*0x8d,   ADP_B_TYPE1          offset 17  */   0x0A,     
    /*0x8e,   FACTORY_ID           offset 18  */   0x0B,     
    /*0x8f,   Reserved             offset 19  */   0x06,     
    /*0x90,   MAX_PWR              offset 20  */   0x96,       // (22W)
    /*0x91,   CNT_PWR              offset 21  */   0x96,       // (22W)
    /*0x92,   MIN_VOUT             offset 22  */   0xB7,       // (5.5V)
    /*0x93,   MAX_VOUT             offset 23  */   0xCA,       // (10V)
    /*0x94,   MIN_IOUT             offset 24  */   0x5E,       // (300mA)
    /*0x95,   MAX_IOUT             offset 25  */   0x96,       // (2200mA)
    /*0x96,   VSTEP                offset 26  */   0x14,       // (20mV)
    /*0x97,   ISTEP                offset 27  */   0x32,       // (50mA)
    /*0x98,   MAX_VERR             offset 28  */   0x94,       // (200mV)
    /*0x99,   MAX_IEER             offset 29  */   0x94,       // (200mA)
    /*0x9a,   MAX_STTIME           offset 30  */   0x32,       // (50ms)
    /*0x9b,   MAX_RSPTIME          offset 31  */   0x14,       // (20ms)
    /*0x9c,   Reserved             offset 32  */   0x00,     
    /*0x9d,   Reserved             offset 33  */   0x00,     
    /*0x9e,   Reserved             offset 34  */   0x00,     
    /*0x9f,   Reserved             offset 35  */   0x00,     
    /*0xa0,   CTRL_BYTE0           offset 36  */   0x80,     
    /*0xa1,   CTRL_BYTE1           offset 37  */   0x02,     
    /*0xa2,   STATUS_BYTE0         offset 38  */   0x40,     
    /*0xa3,   STATUS_BYTE1         offset 39  */   0x00,     
    /*0xa4,   STATUS_BYTE2         offset 40  */   0x00,     
    /*0xa5,   SSTS                 offset 41  */   0x00,     
    /*0xa6,   INSID_TMP            offset 42  */   0x19,       // (25°)
    /*0xa7,   PORT_TMP             offset 43  */   0x19,       // (25°)
    /*0xa8,   READ_VOUT_HByte      offset 44  */   0x00,     
    /*0xa9,   READ_VOUT_LByte      offset 45  */   0x00,     
    /*0xaa,   READ_IOUT_HByte      offset 46  */   0x00,     
    /*0xab,   READ_IOUT_LByte      offset 47  */   0x00,     
    /*0xac,   DAC_VSET_HByte       offset 48  */   0x14,     
    /*0xad,   DAC_VSET_LByte       offset 49  */   0x82,       // (5250mV)
    /*0xae,   DAC_ISET_HByte       offset 50  */   0x08,   
    /*0xaf,   DAC_ISET_LByte       offset 51  */   0x98,       // (2200mA)
    /*0xb0,   VSET_BOUNDARY_HByte  offset 52  */   0x27,    
    /*0xb1,   VSET_BOUNDARY_LByte  offset 53  */   0x10,       // (10000mV)
    /*0xb2,   ISET_BOUNDARY_HByte  offset 54  */   0x07,  
    /*0xb3,   ISET_BOUNDARY_LByte  offset 55  */   0xD0,       // (2000mA)
    /*0xb4,   MAX_VSET_OFFSET      offset 56  */   0x32,       // (50mV)
    /*0xb5,   MAX_ISET_OFFSET      offset 57  */   0x72,       // (500mA)
    /*0xb6,   Reserved             offset 58  */   0x00,    
    /*0xb7,   Reserved             offset 59  */   0x00,   
    /*0xb8,   VSET_HByte           offset 60  */   0x14,    
    /*0xb9,   VSET_LByte           offset 61  */   0x82,       // (5250mV)
    /*0xba,   ISET_HByte           offset 62  */   0x07,    
    /*0xbb,   ISET_LByte           offset 63  */   0xD0,       // (2000mA)
    /*0xbc,   VSET_OFFSET_HByte    offset 64  */   0x00,     
    /*0xbd,   VSET_OFFSET_LByte    offset 65  */   0x00,     
    /*0xbe,   ISET_OFFSET_HByte    offset 66  */   0x00,     
    /*0xbf,   ISET_OFFSET_LByte    offset 67  */   0x00,     
    /*0xc0,   Reserved             offset 68  */   0x00,     
    /*0xc1,   Reserved             offset 69  */   0x00,     
    /*0xc2,   Reserved             offset 70  */   0x00,     
    /*0xc3,   Reserved             offset 71  */   0x00,     
    /*0xc4,   Reserved             offset 72  */   0x00,     
    /*0xc5,   Reserved             offset 73  */   0x00,     
    /*0xc6,   Reserved             offset 74  */   0x00,     
    /*0xc7,   Reserved             offset 75  */   0x00,     
    /*0xc8,   SREAD_VOUT           offset 76  */   0x00,     
    /*0xc9,   SREAD_IOUT           offset 77  */   0x00,     
    /*0xca,   VSSET                offset 78  */   0xE1,       // (5250mV)
    /*0xcb,   ISSET                offset 79  */   0x28,       // (2000mA)
    /*0xcc,   STEP_VSET_OFFSET     offset 80  */   0x00,     
    /*0xcd,   STEP_ISET_OFFSET     offset 81  */   0x00,     
    /*0xce,   ANTI-FAKE            offset 82  */   0x00,     
    /*0xcf,   ANTI-FAKE            offset 83  */   0x80,     
#ifdef SCP_FULL_MAP
    /*0xd0,   VOUT_SEG1            offset 84  */   0x09,
    /*0xd1,   IOUT_SEG1            offset 85  */   0x32,
    /*0xd2,   VOUT_SEG2            offset 86  */   0x0A,
    /*0xd3,   IOUT_SEG2            offset 87  */   0x2D,
    /*0xd4,   IOUT_SEG3            offset 88  */   0x0B,
    /*0xd5,   IOUT_SEG3            offset 89  */   0x28,
    /*0xd6,   IOUT_SEG4            offset 90  */   0x14,
    /*0xd7,   IOUT_SEG4            offset 91  */   0x16,
    /*0xd8,   IOUT_SEG5            offset 92  */   0x16,
    /*0xd9,   IOUT_SEG5            offset 93  */   0x14,
    /*0xda,   IOUT_SEG6            offset 94  */   0x18,
    /*0xdb,   IOUT_SEG6            offset 95  */   0x12,
    /*0xdc,   IOUT_SEG7            offset 96  */   0x00,
    /*0xdd,   IOUT_SEG7            offset 97  */   0x00,
    /*0xde,   IOUT_SEG8            offset 98  */   0x00,
    /*0xdf,   IOUT_SEG8            offset 99  */   0x00,
    /*0xe0,   IOUT_SEG9            offset 100 */   0x00,
    /*0xe1,   IOUT_SEG9            offset 101 */   0x00,
    /*0xe2,   IOUT_SEG10           offset 102 */   0x00,
    /*0xe3,   IOUT_SEG10           offset 103 */   0x00,
    /*0xe4,   IOUT_SEG11           offset 104 */   0x00,
    /*0xe5,   IOUT_SEG11           offset 105 */   0x00,
    /*0xe6,   IOUT_SEG12           offset 106 */   0x00,
    /*0xe7,   IOUT_SEG12           offset 107 */   0x00,
    /*0xe8,   IOUT_SEG13           offset 108 */   0x00,
    /*0xe9,   IOUT_SEG13           offset 109 */   0x00,
    /*0xea,   IOUT_SEG14           offset 110 */   0x00,
    /*0xeb,   IOUT_SEG14           offset 111 */   0x00,
    /*0xec,   IOUT_SEG15           offset 112 */   0x00,
    /*0xed,   IOUT_SEG15           offset 113 */   0x00,
    /*0xee,   Reserved             offset 114 */   0x00,
    /*0xef,   Reserved             offset 115 */   0x00,
#endif
};

// 3.4~12V, 4A
const uint8_t scp_12v_reg_default[] = {
    /*0x7c,   COMPILIEDVER_HByte   offset 0  */  SCP_VER_H, 
    /*0x7d,   COMPILIEDVER_LByte   offset 1  */  SCP_VER_L, 
    /*0x7e,   ADP_TYPE0            offset 2  */  0xB8,        // (TypeA-0xB8,TypeC-0xB9)
    /*0x7f,   Reserverd            offset 3  */  0x00,      
    /*0x80,   ADP_TYPE1            offset 4  */  0x90,        // (TypeA-0x90,TypeC-0x91)
    /*0x81,   B_ADP_TYPE           offset 5  */  0x10,      
    /*0x82,   VENDER_ID_HByte      offset 6  */  0x00,      
    /*0x83,   VENDER_ID_LByte      offset 7  */  0xB1,      
    /*0x84,   MODULE_ID_HByte      offset 8  */  0x01,      
    /*0x85,   MODULE_ID_LByte      offset 9  */  0x00,      
    /*0x86,   SERRIAL_NO_HByte     offset 10 */  0x04,      
    /*0x87,   SERRIAL_NO_LByte     offset 11 */  0x05,      
    /*0x88,   CHIP_ID              offset 12 */  0x00,      
    /*0x89,   HWVER                offset 13 */  0x02,      
    /*0x8a,   FWVER_HByte          offset 14 */  0x01,      
    /*0x8b,   FWVER_LByte          offset 15 */  0x30,      
    /*0x8c,   Reserverd            offset 16 */  0x00,      
    /*0x8d,   ADP_B_TYPE1          offset 17 */  0x0A,      
    /*0x8e,   FACTORY_ID           offset 18 */  0x0B,      
    /*0x8f,   Reserved             offset 19 */  0x06,        // 曲线挡位的数量
    /*0x90,   MAX_PWR              offset 20 */  0x96,        // (22W)
    /*0x91,   CNT_PWR              offset 21 */  0x96,        // (22W)
    /*0x92,   MIN_VOUT             offset 22 */  0xA2,        // (3.4V)
    /*0x93,   MAX_VOUT             offset 23 */  0xCC,        // (12V)
    /*0x94,   MIN_IOUT             offset 24 */  0x5E,        // (300mA)
    /*0x95,   MAX_IOUT             offset 25 */  0xA8,        // (4000mA)
    /*0x96,   VSTEP                offset 26 */  0x14,        // (20mV)
    /*0x97,   ISTEP                offset 27 */  0x32,        // (50mA)
    /*0x98,   MAX_VERR             offset 28 */  0x94,        // (200mV)
    /*0x99,   MAX_IEER             offset 29 */  0x94,        // (200mA)
    /*0x9a,   MAX_STTIME           offset 30 */  0x32,        // (50ms)
    /*0x9b,   MAX_RSPTIME          offset 31 */  0x14,        // (20ms)
    /*0x9c,   Reserved             offset 32 */  0x00,      
    /*0x9d,   Reserved             offset 33 */  0x00,      
    /*0x9e,   Reserved             offset 34 */  0x00,      
    /*0x9f,   Reserved             offset 35 */  0x00,      
    /*0xa0,   CTRL_BYTE0           offset 36 */  0x80,      
    /*0xa1,   CTRL_BYTE1           offset 37 */  0x02,      
    /*0xa2,   STATUS_BYTE0         offset 38 */  0x40,      
    /*0xa3,   STATUS_BYTE1         offset 39 */  0x00,      
    /*0xa4,   STATUS_BYTE2         offset 40 */  0x00,      
    /*0xa5,   SSTS                 offset 41 */  0x00,      
    /*0xa6,   INSID_TMP            offset 42 */  0x32,        // (50°)
    /*0xa7,   PORT_TMP             offset 43 */  0x32,        // (50°)
    /*0xa8,   READ_VOUT_HByte      offset 44 */  0x00,      
    /*0xa9,   READ_VOUT_LByte      offset 45 */  0x00,      
    /*0xaa,   READ_IOUT_HByte      offset 46 */  0x00,      
    /*0xab,   READ_IOUT_LByte      offset 47 */  0x00,      
    /*0xac,   DAC_VSET_HByte       offset 48 */  0x14,      
    /*0xad,   DAC_VSET_LByte       offset 49 */  0x82,        // (5250mV)
    /*0xae,   DAC_ISET_HByte       offset 50 */  0x08,      
    /*0xaf,   DAC_ISET_LByte       offset 51 */  0x98,        // (2200mA)
    /*0xb0,   VSET_BOUNDARY_HByte  offset 52 */  0x2E,      
    /*0xb1,   VSET_BOUNDARY_LByte  offset 53 */  0xE0,        // (12000mV)
    /*0xb2,   ISET_BOUNDARY_HByte  offset 54 */  0x0F,      
    /*0xb3,   ISET_BOUNDARY_LByte  offset 55 */  0xA0,        // (4000mA)
    /*0xb4,   MAX_VSET_OFFSET      offset 56 */  0x32,        // (50mV)
    /*0xb5,   MAX_ISET_OFFSET      offset 57 */  0x72,        // (500mA)
    /*0xb6,   Reserved             offset 58 */  0x00,      
    /*0xb7,   Reserved             offset 59 */  0x00,      
    /*0xb8,   VSET_HByte           offset 60 */  0x14,      
    /*0xb9,   VSET_LByte           offset 61 */  0x82,        // (5250mV)
    /*0xba,   ISET_HByte           offset 62 */  0x07,      
    /*0xbb,   ISET_LByte           offset 63 */  0xD0,        // (2000mA)
    /*0xbc,   VSET_OFFSET_HByte    offset 64 */  0x00,      
    /*0xbd,   VSET_OFFSET_LByte    offset 65 */  0x00,      
    /*0xbe,   ISET_OFFSET_HByte    offset 66 */  0x00,      
    /*0xbf,   ISET_OFFSET_LByte    offset 67 */  0x00,      
    /*0xc0,   Reserved             offset 68 */  0x00,      
    /*0xc1,   Reserved             offset 69 */  0x00,      
    /*0xc2,   Reserved             offset 70 */  0x00,      
    /*0xc3,   Reserved             offset 71 */  0x00,      
    /*0xc4,   Reserved             offset 72 */  0x00,      
    /*0xc5,   Reserved             offset 73 */  0x00,      
    /*0xc6,   Reserved             offset 74 */  0x00,      
    /*0xc7,   Reserved             offset 75 */  0x00,      
    /*0xc8,   SREAD_VOUT           offset 76 */  0x00,      
    /*0xc9,   SREAD_IOUT           offset 77 */  0x00,      
    /*0xca,   VSSET                offset 78 */  0xE1,        // (5250mV)
    /*0xcb,   ISSET                offset 79 */  0x28,        // (2000mA)
    /*0xcc,   STEP_VSET_OFFSET     offset 80 */  0x00,      
    /*0xcd,   STEP_ISET_OFFSET     offset 81 */  0x00,      
    /*0xce,   ANTI-FAKE            offset 82 */  0x00,      
    /*0xcf,   ANTI-FAKE            offset 83 */  0x80,      
#ifdef SCP_FULL_MAP
    /*0xd0,   VOUT_SEG1            offset 84  */ 0x09,        // vol / 500
    /*0xd1,   IOUT_SEG1            offset 85  */ 0x32,        // curr / 10
    /*0xd2,   VOUT_SEG2            offset 86  */ 0x0A,        
    /*0xd3,   IOUT_SEG2            offset 87  */ 0x2D,        
    /*0xd4,   IOUT_SEG3            offset 88  */ 0x0B,        
    /*0xd5,   IOUT_SEG3            offset 89  */ 0x28,        
    /*0xd6,   IOUT_SEG4            offset 90  */ 0x14,        
    /*0xd7,   IOUT_SEG4            offset 91  */ 0x16,        
    /*0xd8,   IOUT_SEG5            offset 92  */ 0x16,        
    /*0xd9,   IOUT_SEG5            offset 93  */ 0x14,        
    /*0xda,   IOUT_SEG6            offset 94  */ 0x18,        
    /*0xdb,   IOUT_SEG6            offset 95  */ 0x12,        
    /*0xdc,   IOUT_SEG7            offset 96  */ 0x00,        
    /*0xdd,   IOUT_SEG7            offset 97  */ 0x00,        
    /*0xde,   IOUT_SEG8            offset 98  */ 0x00,        
    /*0xdf,   IOUT_SEG8            offset 99  */ 0x00,        
    /*0xe0,   IOUT_SEG9            offset 100 */ 0x00,        
    /*0xe1,   IOUT_SEG9            offset 101 */ 0x00,        
    /*0xe2,   IOUT_SEG10           offset 102 */ 0x00,        
    /*0xe3,   IOUT_SEG10           offset 103 */ 0x00,        
    /*0xe4,   IOUT_SEG11           offset 104 */ 0x00,        
    /*0xe5,   IOUT_SEG11           offset 105 */ 0x00,        
    /*0xe6,   IOUT_SEG12           offset 106 */ 0x00,        
    /*0xe7,   IOUT_SEG12           offset 107 */ 0x00,        
    /*0xe8,   IOUT_SEG13           offset 108 */ 0x00,        
    /*0xe9,   IOUT_SEG13           offset 109 */ 0x00,        
    /*0xea,   IOUT_SEG14           offset 110 */ 0x00,        
    /*0xeb,   IOUT_SEG14           offset 111 */ 0x00,        
    /*0xec,   IOUT_SEG15           offset 112 */ 0x00,        
    /*0xed,   IOUT_SEG15           offset 113 */ 0x00,        
    /*0xee,   Reserved             offset 114 */ 0x00,        
    /*0xef,   Reserved             offset 115 */ 0x00,        
#endif
};


const struct scp_vboundary_s scp_range[AFCP_PORT_NUM] = {
	[0] = {
		.max_vbus_mv = SCP_10V_MAX_VBUS_MV,
		.min_vbus_mv = SCP_10V_MIN_VBUS_MV,
		.max_ibus_ma = SCP_10V_MAX_IBUS_MA,
		.min_ibus_ma = SCP_10V_MIN_IBUS_MA,
		.vin_vboundary_mv = SCP_10V_MAX_VBUS_MV,
		.vin_iboundary_ma = SCP_10V_MAX_IBUS_MA,
		.vboundary_mv = SCP_10V_MAX_VBUS_MV,
		.iboundary_ma = SCP_10V_MAX_IBUS_MA,
	},
	[1] = {
		.max_vbus_mv = SCP_10V_MAX_VBUS_MV,
		.min_vbus_mv = SCP_10V_MIN_VBUS_MV,
		.max_ibus_ma = SCP_10V_MAX_IBUS_MA,
		.min_ibus_ma = SCP_10V_MIN_IBUS_MA,
		.vin_vboundary_mv = SCP_10V_MAX_VBUS_MV,
		.vin_iboundary_ma = SCP_10V_MAX_IBUS_MA,
		.vboundary_mv = SCP_10V_MAX_VBUS_MV,
		.iboundary_ma = SCP_10V_MAX_IBUS_MA,
	},

};
		 
struct scp_vboundary_s *scp_vboundary_default(uint8_t id) {
    return (struct scp_vboundary_s *)&scp_range[id];
}

const uint8_t* scp_get_reg_map_base(uint8_t id, uint8_t scp_type, uint8_t pwr_type) {
    if (scp_type == SCP_A) {
        return fcp_reg_default;
    } else { //SCP_B
        if (pwr_type == SCP_LV) {
            return scp_5v_reg_default;
        } else if (pwr_type == SCP_HV) {
            return scp_10v_reg_default;
        } else {
            return scp_12v_reg_default;
        }
    }
}

