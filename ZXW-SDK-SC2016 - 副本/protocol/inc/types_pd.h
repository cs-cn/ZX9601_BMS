#ifndef __TYPES_PD_H__
#define __TYPES_PD_H__

#include "types.h"

#define REVISION_MAJOR                  0x03
#define REVISION_MINOR                  0x02
#define VERSION_MAJOR                   0x01
#define VERSION_MINOR                   0x01

// USB PD Message object pos
#define pos_PDHD_EXTENDED               15
#define pos_PDHD_OBJ_NUM                12
#define pos_PDHD_MSG_ID                 9
#define pos_PDHD_POWER_ROLE             8
#define pos_PDHD_REVISION               6
#define pos_PDHD_DATA_ROLE              5
#define pos_PDHD_MSG_TYPE               0

// header decode
#define PD_HEADER_EXT(header)   (((header) >> pos_PDHD_EXTENDED) & 1)  /* pd30 */
#define PD_HEADER_REV(header)   (((header) >> pos_PDHD_REVISION) & 3)
#define PD_HEADER_CNT(header)   (((header) >> pos_PDHD_OBJ_NUM) & 7)
#define PD_HEADER_TYPE(header)  ((header) & 0x1F)
#define PD_HEADER_ID(header)    (((header) >> pos_PDHD_MSG_ID) & 7)
#define PD_HEADER_PR(header)    (((header) >> pos_PDHD_POWER_ROLE) & 1)
#define PD_HEADER_DR(header)    (((header) >> pos_PDHD_DATA_ROLE) & 1)

// header encode
#define PD_HEADER_ROLE(prole, drole) \
        (((drole) << 5) | ((prole) << 8))

#define PD_HEADER_COMMON(msg_type, rev, id, cnt, ext) \
        ((msg_type) | (rev << 6) | \
        ((id) << 9) | ((cnt) << 12) | ((ext) << 15))

#define PD_HEADER_SOP(msg_type, rev, prole, drole, id, cnt, ext) \
        ((msg_type) | (rev << 6) | \
        ((drole) << 5) | ((prole) << 8) | \
        ((id) << 9) | ((cnt) << 12) | ((ext) << 15))

#define PD_HEADER_SOP_PRIME(msg_type, rev, cable_plug, id, cnt, ext) \
        ((msg_type) | (rev << 6) | \
        ((cable_plug) << 8) | \
        ((id) << 9) | ((cnt) << 12) | ((ext) << 15))

#define PD_HEADER_OBJ_NUM(cnt) \
        ((cnt) << 12)
        
//Extended Header pos
#define pos_ExtH_chunked                15 //bits:1
#define pos_ExtH_chunk_number           11 //bits:4
#define pos_ExtH_request_chunk          10 //bits:1
#define pos_ExtH_data_size              0  //bits:9
#define PD_EXT_HEADER_PAYLOAD_INDEX     2

//Extended Header decode
#define PD_EXT_HEADER_CHUNKED(header)	(((header) >> 15) & 1)
#define PD_EXT_HEADER_CHUNK_NR(header)	(((header) >> 11) & 0xF)
#define PD_EXT_HEADER_REQUEST(header)	(((header) >> 10) & 1)
#define PD_EXT_HEADER_DATA_SIZE(header)	(((header) >> 0) & 0x1FF)

#define PD_EXT_HEADER_CK(data_size, req, chunk_nr, chunked)	\
		((data_size) | (req << 10) | \
		 ((chunk_nr) << 11) | (chunked << 15))

//Fixed Source PDO
#define pos_PDO_power_type              30 //bits:2
#define pos_PDO_dual_role_power         29
#define pos_PDO_unconstrained_power     27
#define pos_PDO_dual_role_data          25
#define pos_PDO_unchunked_supported     24
#define pos_PDO_epr_mode_capable        23
#define pos_PDO_peak_current            20 //bits:2
#define pos_PDO_voltage                 10 //bits:10 unit:50mV
#define pos_PDO_max_current             0  //bits:10 unit:10mA
//Programmable Power Supply APDO
#define pos_APDO_supply_type            28 //bits:2
#define pos_APDO_pps_power_limited      27 //bits:1
#define pos_APDO_max_voltage            17 //bits:8 bit17~24 unit:100mV
#define pos_APDO_min_voltage            8  //bits:8 bit8~15 unit:100mV
#define pos_APDO_max_current            0  //bits:7 bit0~6 unit:50mA

// Adjustable Voltage Supply APDO
#define pos_APDO_augmented_power_data_object     30
#define pos_APDO_adjusted_voltage_supply         28
#define pos_APDO_peak_current                    26
#define pos_APDO_PDP                             0

//Fiexed Sink PDO
#define pos_SPDO_dual_role_power        29
#define pos_SPDO_higher_capability      28
#define pos_SPDO_unconstrained_power    27
#define pos_SPDO_dual_role_data         25
#define pos_SPDO_fast_role_swap_current 23 //bits:2
#define pos_SPDO_voltage                10 //bits:10
#define pos_SPDO_op_current             0  //bits:10
//Structured VDM Header
#define pos_SVDMH_svid                  16 //bits:16
#define pos_SVDMH_vdm_type              15 //bits:1
#define pos_SVDMH_svdm_version          13 //bits:2
#define pos_SVDMH_obj_position          8  //bits:3
#define pos_SVDMH_command_type          6  //bits:2
#define pos_SVDMH_command               0  //bits:5
//Structured VDM Data
#define pos_SVDMH_VDM_Type_Value              0x8000
#define pos_SVDMH_Command_Discovery_Identity  1
#define pos_SVDMH_Command_Discovery_SVIDs     2
#define pos_SVDMH_Command_Discovery_Modes     3
#define pos_SVDMH_Command_Enter_Mode          4
#define pos_SVDMH_Command_Exit_Mode           5
#define pos_SVDMH_Command_Attention           6

#define VDO_SVDM_TYPE                   (1 << 15)
#define VDO_SVDM_VERS_MAJ(x)            (x << 13)
#define VDO_SVDM_VERS_MIN(x)            (x << 11)
#define VDO_OPOS(x)                     (x << 8)
#define VDO_CMDT(x)                     (x << 6)
#define PD_VDO_VID(vdo)                 ((vdo) >> 16)
#define PD_VDO_SVDM(vdo)                (((vdo) >> 15) & 1)
#define PD_VDO_OPOS(vdo)                (((vdo) >> 8) & 0x7)
#define PD_VDO_CMD(vdo)                 ((vdo) & 0x1f)
#define PD_VDO_CMDT(vdo)                (((vdo) >> 6) & 0x3)

//Fixed Request Data Object
#define pos_FRDO_obj_position           28 //bits:4
#define pos_FRDO_mismatch               26 //bits:1
#define pos_FRDD_epr_mode_capable       22 //bits:1
#define pos_FRDO_op_current             10 //bits:10
#define pos_FRDO_max_current            0  //bits:10
//Programmable Request Data Object
#define pos_PRDO_obj_position           28 //bits:3
#define pos_PRDO_mismatch               26 //bits:1
#define pos_PRDO_output_voltage         9  //bits:12 bit9~20 unit:20mV
#define pos_PRDO_op_current             0  //bits:7 bit0~6 unit:50mA
//EPR Data Mode Object
#define pos_EPR_action                  24 //bits:8
#define pos_EPR_Data                    16
//BIST Data Object
#define pos_BIST_state                  28 //bits:4
//Alert Data Object
#define pos_ALERT_type                  24 //bits:8
#define pos_ALERT_Battery_Status_Changes_Event  25
#define PD_ALERT_TYPE_VAL(ADO)          ((ADO >> 24) & 0xff)
#define PD_ALERT_Battery_Status_Change(ADO)  ((ADO >> 25) & 0x1)

// USB PD Control message types
#define CMTGoodCRC                      1
#define CMTGotoMin                      2
#define CMTAccept                       3
#define CMTReject                       4
#define CMTPing                         5
#define CMTPS_RDY                       6
#define CMTGetSourceCap                 7
#define CMTGetSinkCap                   8
#define CMTDR_Swap                      9
#define CMTPR_Swap                      10
#define CMTVCONN_Swap                   11
#define CMTWait                         12
#define CMTSoftReset                    13
#define CMTData_Reset                   14
#define CMTData_Reset_Complete          15
#define CMTNotSupported                 16
#define CMTGetSourceCapExtended         17
#define CMTGetStatus                    18
#define CMTFRSwap                       19
#define CMTGetPPSStatus                 20
#define CMTGetCountryCodes              21
#define CMTGetSinkCapExtended           22
#define CMTGet_Source_Info              23
#define CMTGet_Revision                 24

// USB PD Data message types
#define DMTSourceCapabilities           1
#define DMTRequest                      2
#define DMTBIST                         3
#define DMTSinkCapabilities             4
#define DMTBatteryStatus                5
#define DMTAlert                        6
#define DMTGetCountryInfo               7
#define DMTEnterUSB                     8
#define DMTEPR_Request                  9
#define DMTEPR_Mode                     10
#define DMTSource_Info                  11
#define DMTRevision                     12
#define DMTVendorDefined                15

// USB PD Extended message types
#define EMTSourceCapabilitiesExtended   1
#define EMTStatus                       2
#define EMTGetBatteryCap                3
#define EMTGetBatteryStatus             4
#define EMTBatteryCapabilities          5
#define EMTGetManufacturerInfo          6
#define EMTManufacturerInfo             7
#define EMTSecurityRequest              8
#define EMTSecurityResponse             9
#define EMTFirmwareUpdataRequest        10
#define EMTFirmwareUpdataResponse       11
#define EMTPPSStatus                    12
#define EMTCountryInfo                  13
#define EMTCountryCodes                 14
#define EMTSinkCapabilitiesExtended     15
#define EMTExtended_Control             16
#define EMTEPR_Source_Capabilities      17
#define EMTEPR_Sink_Capabilities        18
#define EMTVendor_Defined_Extended      30

//for Extended control message
#define EPR_Get_Source_Cap              1
#define EPR_Get_Sink_Cap                2
#define EPR_KeepAlive                   3
#define EPR_KeepAlive_Ack               4

//for EPR Mode
#define EPR_Mode_Enter                  1
#define EPR_Mode_Enter_Acknowledged     2
#define EPR_Mode_Enter_Succeeded        3
#define EPR_Mode_Enter_Failed           4
#define EPR_Mode_Exit                   5

//for BIST state
#define BIST_Carrier_Mode               5
#define BIST_Test_Mode                  8
#define BIST_Shared_Test_Mode_Entry     9
#define BIST_Shared_Test_MOde_Exit      10
#define BIST_MODE_VAL(BDO)              ((BDO >> 28) & 0xf)

#define tSwapSourceStart                40//100  //at least 20ms
#define tFirstSourceCap                 50  //0-250ms
#define tEprFirstSourceCap              20   //0-250ms
#define tSenderResponsePD20             26   //PD20: 24-30ms PD30: 27-33ms
#define tSenderResponsePD30             29   //PD30: 24-30ms PD30: 27-33ms
#define tSenderResponse                 ((pd_ctrl[id].pd_rev == REV_PD20) ? (tSenderResponsePD20) : (tSenderResponsePD30))
#define tTypeCSendSourceCap             152  //100-200ms
#define tHardResetComplete              4    //4-5ms
#define tPSHardReset                    28   //25-35ms
#define tSrcRecover                     800  //0.66-1s
#define tSrcRecoverEPR                  1200 //1.085 1.425s
#define tSrcRecoverMax                  1400 //1.4s(must above 1000ms+275ms)
#define tNoResponse                     5000 //4.5-5.5s
#define tSrcTransition                  28   //25-35ms
#define tSrcReadySPR                    285  // <285ms for SPR  voltage transitions
#define tSrcReadyEPR                    720  // <720ms for EPR
#define tSrcTransReqSPR                 325  // 325ms max  Accept goodcrc to start of PS_RDY
#define tSrcTransReqEPR                 760  // 760ms max
#define tPSTransitionSPR                500  //450-550ms   Accept goodcrc to PS_RDY goodcrc
#define tPSTransitionEPR                925  //830-1020ms
#define tPpsSrcTransition               15   //0-25ms
#define tBISTContMode                   50   //30-60ms
#define tSinkWaitCap                    550//400  //310-620ms
#define tSinkRequest                    120  //above 100ms
#define tChunkSenderResponse            24   //24-30ms
#define tChunkSenderRequest             24   //24-30ms
#define tPRSwapWait                     100  //>100ms
#define tPSSourceOn                     420  //390-480ms
#define tPSSourceOff                    800  //750-920ms
#define tPSSourceOffEPR                 1200 //1120-1400ms
#define tVconnOnPD                      70   //max is 100ms
#define tVDMSenderResponse              27   //24-30ms
#define tVDMWaitModeEntry               42   //40-50ms
#define tVDMWaitModeExit                42   //40-50ms
#define tChunkingNotSupported           8   //40-50ms  tReceiverResponse
#define tChunkReceiverResponse          12   //max is 15ms
#define tPPSRequest                     5000 //max is 10s
#define tPpsSrcTransLarge               275  //max is 275ms
#define tPpsSrcTransSmall               25   //max is 25ms
#define tPpsTransient                   4    //max is 5ms
#define tAvsSrcTransLarge               700  //max is 700ms
#define tAvsSrcTransSmall               50   //max is 50ms
#define tAvsTransient                   4    //max is 5ms
#define tVCONNSourceTimeout             150  //100 ~ 200 ms
#define tReceiverResponse               15   //max is 15 ms
#define tEnterEPR                       500  //450 ~ 550ms
#define tSinkDelay                      4    //<5ms
#define tSinkTX                         18   //16-20ms
#define tPPSTimeout                     13500//max 15s
#define tWaitNgateOn                    20   //wait a time for ngate on operation
#define tSafe5V                         40   // <= 275ms
#define tProtErrSoftReset               12   //max 15ms

#define tSourceEPRKeepAlive             875  //750-1000ms
#define tSinkEPRKeepAlive               375  //250-500ms

#define tAMSWait                        40  // ms PS_READY状态下需要等待一段时间才能主动触发AMS
#define tVCSSendPsRdyWait               10  // ms
#define tPDModeDetectDeglitch           20  // ms
#define tPDVbusDeglith                  30  // ms
#define tPpsVbusProtectDeglith          30  // ms

#define vPpsSmallStep                   500  //mv
#define vAvsSmallStep                   1000 //mv

#define nHardResetCount                 2
#define nCapsCount                      50

#define bitPDOType                      (BIT(30)|BIT(31))
#define bitAPDO                         (0xC0000000)
#define bitFixedPDO                     (0x00000000)

#define REV_PD20                1
#define REV_PD30                2
#define PD20_RETRY_CNT          3
#define PD30_RETRY_CNT          2

#define PDO_ENABLE_9V           0x01
#define PDO_ENABLE_12V          0x02
#define PDO_ENABLE_15V          0x04
#define PDO_ENABLE_20V          0x08
#define PDO_ENABLE_PPS1         0x10
#define PDO_ENABLE_PPS2         0x20
#define PDO_ENABLE_PPS3         0x40
#define PDO_ENABLE_28V          0x100
#define PDO_ENABLE_36V          0x200
#define PDO_ENABLE_48V          0x400
#define PDO_ENABLE_AVS28V       0x800
#define PDO_ENABLE_AVS36V       0x1000
#define PDO_ENABLE_AVS48V       0x2000

#define SPR_FIX_5V_VOLTAGE      5000
#define SPR_FIX_9V_VOLTAGE      9000
#define SPR_FIX_12V_VOLTAGE     12000
#define SPR_FIX_15V_VOLTAGE     15000
#define SPR_FIX_20V_VOLTAGE     20000
#define EPR_FIX_28V_VOLTAGE     28000
#define EPR_FIX_36V_VOLTAGE     36000
#define EPR_FIX_48V_VOLTAGE     48000

#define CHUNK_MSG_MAX_SIZE      26

#if 1

/* PDO : Power Data Object */
/*
 * 1. The vSafe5V Fixed Supply Object shall always be the first object.
 * 2. The remaining Fixed Supply Objects,
 *    if present, shall be sent in voltage order; lowest to highest.
 * 3. The Battery Supply Objects,
 *    if present shall be sent in Minimum Voltage order; lowest to highest.
 * 4. The Variable Supply (non battery) Objects,
 *    if present, shall be sent in Minimum Voltage order; lowest to highest.
 */
#define PDO_SUPPLY_TYPE_FIXED    (0 << 30)
#define PD0_SUPPLY_TYPE_BATTERY  (1 << 30)
#define PDO_SUPPLY_TYPE_VARIABLE (2UL << 30)
#define PDO_SUPPLY_TYPE_APDO     (3UL << 30)

#define PDO_TYPE_MASK     (3UL << 30)

/* Fixed Supply Power Data Object */
#define PDO_FIXED_DUAL_ROLE (1 << 29) /* Dual role device */
#define PDO_FIXED_SUSPEND   (1 << 28) /* USB Suspend supported (SRC)*/
#define PDO_FIXED_HIGH_CAP	(1 << 28) /* Higher Capability (SNK )*/
#define PDO_FIXED_EXTERNAL  (1 << 27) /* Externally powered */
#define PDO_FIXED_COMM_CAP  (1 << 26) /* USB Communications Capable */
#define PDO_FIXED_DATA_SWAP (1 << 25) /* Data role swap command supported */
#define PDO_FIXED_EPR_CAP   (1 << 23)

#if 1
#define PDO_FIXED_SINK_Higher_Capability  (1 << 28)
#endif

#define PDO_FIXED_PEAK_CURR(i) \
	((i & 0x03) << 20) /* [21..20] Peak current */
#define PDO_FIXED_VOLT(mv)  \
	((((mv)/50) & 0x3ff) << 10) /* Voltage in 50mV units */
#define PDO_FIXED_CURR(ma)  \
	((((ma)/10) & 0x3ff) << 0)  /* Max current in 10mA units */

#define PDO_TYPE(raw)	(raw & PDO_TYPE_MASK)
#define PDO_TYPE_VAL(raw)	(PDO_TYPE(raw) >> 30)

// FIXED pdo decode
#define PDO_FIXED_EXTRACT_VOLT_RAW(raw)	(((raw) >> 10) & 0x3ff)
#define PDO_FIXED_EXTRACT_CURR_RAW(raw)	(((raw) >> 0) & 0x3ff)
#define PDO_FIXED_EXTRACT_VOLT(raw)	(PDO_FIXED_EXTRACT_VOLT_RAW(raw) * 50)
#define PDO_FIXED_EXTRACT_CURR(raw)	(PDO_FIXED_EXTRACT_CURR_RAW(raw) * 10)
#define PDO_FIXED_RESET_CURR(raw, ma) ((raw & ~0x3ff) | PDO_FIXED_CURR(ma))

// FIXED pdo encode
#define PDO_FIXED(mv, ma, flags) (PDO_FIXED_VOLT(mv) | PDO_FIXED_CURR(ma) | (flags))

/* Variable Supply (non-Battery) Power Data Object */

// VAR pdo encode
#define PDO_VAR_MAX_VOLT(mv) ((((mv) / 50) & 0x3FF) << 20)
#define PDO_VAR_MIN_VOLT(mv) ((((mv) / 50) & 0x3FF) << 10)
#define PDO_VAR_OP_CURR(ma)  ((((ma) / 10) & 0x3FF) << 0)
// VAR pdo decode
#define PDO_VAR_EXTRACT_MAX_VOLT_RAW(raw)	(((raw) >> 20) & 0x3ff)
#define PDO_VAR_EXTRACT_MIN_VOLT_RAW(raw)	(((raw) >> 10) & 0x3ff)
#define PDO_VAR_EXTRACT_CURR_RAW(raw)		(((raw) >> 0) & 0x3ff)

#define PDO_VAR_EXTRACT_MAX_VOLT(raw)	(PDO_VAR_EXTRACT_MAX_VOLT_RAW(raw) * 50)
#define PDO_VAR_EXTRACT_MIN_VOLT(raw)	(PDO_VAR_EXTRACT_MIN_VOLT_RAW(raw) * 50)
#define PDO_VAR_EXTRACT_CURR(raw)	(PDO_VAR_EXTRACT_CURR_RAW(raw) * 10)

// VAR pdo encode
#define PDO_VAR_RESET_CURR(raw, ma)	\
	((raw & ~0x3ff) | PDO_VAR_OP_CURR(ma))

#define PDO_VAR(min_mv, max_mv, op_ma) \
				(PDO_VAR_MIN_VOLT(min_mv) | \
				 PDO_VAR_MAX_VOLT(max_mv) | \
				 PDO_VAR_OP_CURR(op_ma)   | \
				 PDO_TYPE_VARIABLE)

/* Battery Supply Power Data Object */

// BATT pdo encode
#define PDO_BATT_MAX_VOLT(mv) ((((mv) / 50) & 0x3FF) << 20)
#define PDO_BATT_MIN_VOLT(mv) ((((mv) / 50) & 0x3FF) << 10)
#define PDO_BATT_OP_POWER(mw) ((((mw) / 250) & 0x3FF) << 0)
// BATT pdo decode
#define PDO_BATT_EXTRACT_MAX_VOLT_RAW(raw)	(((raw) >> 20) & 0x3ff)
#define PDO_BATT_EXTRACT_MIN_VOLT_RAW(raw)	(((raw) >> 10) & 0x3ff)
#define PDO_BATT_EXTRACT_OP_POWER_RAW(raw)	(((raw) >> 0) & 0x3ff)
#define PDO_BATT_EXTRACT_MAX_VOLT(raw)  (PDO_BATT_EXTRACT_MAX_VOLT_RAW(raw) * 50)
#define PDO_BATT_EXTRACT_MIN_VOLT(raw)  (PDO_BATT_EXTRACT_MIN_VOLT_RAW(raw) * 50)
#define PDO_BATT_EXTRACT_OP_POWER(raw)  (PDO_BATT_EXTRACT_OP_POWER_RAW(raw) * 250)

// BATT pdo encode
#define PDO_BATT(min_mv, max_mv, op_mw) \
				(PDO_BATT_MIN_VOLT(min_mv) | \
				 PDO_BATT_MAX_VOLT(max_mv) | \
				 PDO_BATT_OP_POWER(op_mw) | \
				 PD0_SUPPLY_TYPE_BATTERY)

/* Augmented Power Data Object */
#define APDO_TYPE_MASK		(3 << 28)
#define APDO_TYPE_PPS		(0 << 28)
#define APDO_TYPE_EPR_AVS   (1 << 28)
#define APDO_TYPE_SPR_AVS   (2 << 28)

#define APDO_TYPE(raw)      (raw & APDO_TYPE_MASK)
#define APDO_TYPE_VAL(raw)	(APDO_TYPE(raw) >> 28)

// PPS encode
#define APDO_PPS_CURR_FOLDBACK	(1<<26)
#define APDO_PPS_MAX_VOLT(mv) ((((mv) / 100) & 0xff) << 17)
#define APDO_PPS_MIN_VOLT(mv) ((((mv) / 100) & 0xff) << 8)
#define APDO_PPS_MAX_CURR(ma) ((((ma) / 50) & 0x7f) << 0)
// PPS decode
#define APDO_PPS_EXTRACT_MAX_VOLT_RAW(raw)	(((raw) >> 17) & 0xff)
#define APDO_PPS_EXTRACT_MIN_VOLT_RAW(raw)	(((raw) >> 8) & 0Xff)
#define APDO_PPS_EXTRACT_CURR_RAW(raw)  (((raw) >> 0) & 0x7f)

#define APDO_PPS_EXTRACT_PWR_LIMIT(raw) ((raw >> 27) & 0x1)
#define APDO_PPS_EXTRACT_MAX_VOLT(raw)  (APDO_PPS_EXTRACT_MAX_VOLT_RAW(raw) * 100)
#define APDO_PPS_EXTRACT_MIN_VOLT(raw)  (APDO_PPS_EXTRACT_MIN_VOLT_RAW(raw) * 100)
#define APDO_PPS_EXTRACT_CURR(raw)  (APDO_PPS_EXTRACT_CURR_RAW(raw) * 50)
// AVS decode
#define APDO_AVS_EXTRACT_MAX_VOLT_RAW(raw)  (((raw) >> 17) & 0x1ff)
#define APDO_AVS_EXTRACT_MIN_VOLT_RAW(raw)  (((raw) >> 8) & 0xff)
#define APDO_AVS_EXTRACT_MAX_VOLT(raw)  (APDO_AVS_EXTRACT_MAX_VOLT_RAW(raw) * 100)
#define APDO_AVS_EXTRACT_MIN_VOLT(raw)  (APDO_AVS_EXTRACT_MIN_VOLT_RAW(raw) * 100)

// SPR pps encode
#define APDO_SPR_PPS(min_mv, max_mv, ma, flags)	\
	(APDO_PPS_MIN_VOLT(min_mv)	 | \
	APDO_PPS_MAX_VOLT(max_mv) | \
	APDO_PPS_MAX_CURR(ma) | \
	flags | PDO_SUPPLY_TYPE_APDO | APDO_TYPE_PPS)

// EPR AVS decode
#define APDO_EPR_AVS_MAX_VOLT(max_volt) ((((max_volt) / 100) & 0x1ff) << 17)
#define APDO_EPR_AVS_MIN_VOLT(min_volt) ((((min_volt) / 100) & 0xff) << 8)

#define APDO_EPR_AVS_PEAK_CURR(i) ((i & 0x03) << 26)

// EPR AVS encode
#define APDO_EPR_AVS(min_mv, max_mv, pdp, peak_ma)	\
	(pdp	 | \
    APDO_EPR_AVS_MAX_VOLT(max_mv) | \
	APDO_EPR_AVS_MIN_VOLT(min_mv) | \
	APDO_EPR_AVS_PEAK_CURR(peak_ma) | \
	PDO_SUPPLY_TYPE_APDO | APDO_TYPE_EPR_AVS)

// EPR pdo decode
#define APDO_EPR_EXTRACT_MIN_VOLT_RAW(raw) (((raw) >> 8) & 0xff)
#define APDO_EPR_EXTRACT_MAX_VOLT_RAW(raw) (((raw) >> 17) & 0x1ff)
#define APDO_EPR_EXTRACT_MAX_VOLT(raw)  (APDO_EPR_EXTRACT_MAX_VOLT_RAW(raw) * 100)
#define APDO_EPR_EXTRACT_MIN_VOLT(raw)  (APDO_EPR_EXTRACT_MIN_VOLT_RAW(raw) * 100)
#define APDO_EPR_EXTRACT_PDP(apdo) (((apdo) >> 0) & 0xff)

// SPR avs cur encode
#define APDO_SPR_AVS_MAX_CURR_15V(max_ma_15v) ((((max_ma_15v) / 10) & 0x3ff) << 10)
#define APDO_SPR_AVS_MAX_CURR_20V(max_ma_20v) ((((max_ma_20v) / 10) & 0x3ff) << 0)

// SPR avs pdo decode
#define APDO_SPR_AVS_EXTRACT_15V_CURR_RAW(raw) (((raw) >> 10) & 0x3ff)
#define APDO_SPR_AVS_EXTRACT_20V_CURR_RAW(raw) (((raw) >> 0) & 0x3ff)
#define APDO_SPR_AVS_EXTRACT_15V_CURR(raw)  (APDO_SPR_AVS_EXTRACT_15V_CURR_RAW(raw) * 10)
#define APDO_SPR_AVS_EXTRACT_20V_CURR(raw)  (APDO_SPR_AVS_EXTRACT_20V_CURR_RAW(raw) * 10)

#define APDO_SPR_AVS_PEAK_CURR(i) ((i & 0x03) << 26)

// SPR avs pdo encode
#define APDO_SPR_AVS(max_ma_15v, max_ma_20v, peak_ma)	\
	(APDO_SPR_AVS_MAX_CURR_15V(max_ma_15v)	 | \
	APDO_SPR_AVS_MAX_CURR_20V(max_ma_20v) | \
	APDO_SPR_AVS_PEAK_CURR(peak_ma) | \
	PDO_SUPPLY_TYPE_APDO  | APDO_TYPE_SPR_AVS)




/* RDO : Request Data Object */
#define RDO_OBJ_POS(n)          (((n) & 0xf) << 28)
#define RDO_POS(rdo)            (((rdo) >> 28) & 0xf)
#define RDO_GIVE_BACK           (1 << 27)
#define RDO_CAP_MISMATCH        (1 << 26)
#define RDO_COMM_CAP            (1 << 25)
#define RDO_NO_SUSPEND          (1 << 24)
#define RDO_EXTEND_MESSAGE      (1 << 23)
#define RDO_EPR_CAP             (1 << 22)

//request pdo encode
#define RDO_FIXED_VAR_OP_CURR(ma)  ((((ma) / 10) & 0x3FF) << 10)
#define RDO_FIXED_VAR_MAX_CURR(ma) ((((ma) / 10) & 0x3FF) << 0)

#define RDO_BATT_OP_POWER(mw)      ((((mw) / 250) & 0x3FF) << 10)
#define RDO_BATT_MAX_POWER(mw)     ((((mw) / 250) & 0x3FF) << 0)

#define RDO_APDO_OP_MV(mv)         ((((mv) / 20) & 0x7FF) << 9)
#define RDO_APDO_OP_MA(ma)         ((((ma) / 50) & 0x7F) << 0)

//request pdo decode
#define RDO_FIXED_VAR_EXTRACT_OP_CURR(raw)	(((raw >> 10 & 0x3ff)) * 10)
#define RDO_FIXED_VAR_EXTRACT_MAX_CURR(raw)	(((raw >> 0 & 0x3ff)) * 10)

#define RDO_BATT_EXTRACT_OP_POWER(raw)	(((raw >> 10 & 0x3ff)) * 250)
#define RDO_BATT_EXTRACT_MAX_POWER(raw)	(((raw >> 0 & 0x3ff)) * 250)

#define RDO_APDO_EXTRACT_OP_MV(raw)	(((raw >> 9 & 0xFFF)) * 20)
#define RDO_APDO_EXTRACT_OP_MA(raw)	(((raw >> 0 & 0x7F)) * 50)

#define RDO_AVS_EXTRACT_OP_MA(raw)  (((raw >> 0 & 0x7F)) * 50)
#define RDO_AVS_EXTRACT_OP_MV(raw)  (((raw >> 9 & 0xFFF)) * 25)

//request pdo encode
#define RDO_FIXED_VAR(n, op_ma, max_ma, flags) \
				(RDO_OBJ_POS(n) | (flags) | \
				RDO_FIXED_VAR_OP_CURR(op_ma) | \
				RDO_FIXED_VAR_MAX_CURR(max_ma))

#define RDO_BATT(n, op_mw, max_mw, flags) \
				(RDO_OBJ_POS(n) | (flags) | \
				RDO_BATT_OP_POWER(op_mw) | \
				RDO_BATT_MAX_POWER(max_mw))

#define RDO_PPS(n, op_mv, op_ma, flags)	\
				(RDO_OBJ_POS(n) | (flags) | \
				RDO_APDO_OP_MV(op_mv) | \
				RDO_APDO_OP_MA(op_ma))

#define RDO_AVS(n, op_mv, op_ma, flags) \
                (RDO_OBJ_POS(n) | (flags) |\
                RDO_AVS_OP_MV(op_mv) |\
                RDO_AVS_OP_MA(op_ma))

#define RDO_EPR_CAP_VAL(rdo)        ((rdo >> 22) & 0x1)
#define RDO_CAP_MISMATCH_VAL(rdo)   ((rdo >> 26) & 0x1)

#define ECDB(type, data)            ((type) | (data << 8))

/*
 * Battery Status Data Object (BSDO)
 * ----------
 * <31:16>  :: Battery Present Capacity (1/10 WH, 0xFFFF = SOC unknown)
 * <15:8>     :: Battery Info
 * <7:0>    :: Reserved and Shall be set to zero
 */

#define BSDO(cap, info)	(((cap) << 16) | ((info) << 8))
#define BSDO_BAT_INFO(x)		((x>>8) & 0xff)
#define BSDO_BAT_INFO_INVALID_REF	(1<<0)
#define BSDO_BAT_INFO_PRESENT		(1<<1)
#define BSDO_BAT_INFO_CHARGING	    ((0<<2) | BSDO_BAT_INFO_PRESENT)
#define BSDO_BAT_INFO_DISCHARGING	((1<<2) | BSDO_BAT_INFO_PRESENT)
#define BSDO_BAT_INFO_IDLE			((2<<2) | BSDO_BAT_INFO_PRESENT)

#define BSDO_BAT_CAP_UNKNOWN		(0xffffUL)


/*
 * VDO : Vendor Defined Message Object
 * VDM object is minimum of VDM header + 6 additional data objects.
 */

/*
 * VDM header
 * ----------
 * <31:16>  :: SVID
 * <15>     :: VDM type ( 1b == structured, 0b == unstructured )
 * <14:13>  :: Structured VDM version (can only be 00 == 1.0 currently)
 * <12:11>  :: reserved
 * <10:8>   :: object position (1-7 valid ... used for enter/exit mode only)
 * <7:6>    :: command type (SVDM only?)
 * <5>      :: reserved (SVDM), command type (UVDM)
 * <4:0>    :: command
 */
#define SVDM_REV10	0
#define SVDM_REV20	1

 #define VDO(vid, type, custom)				\
 (((vid) << 16) |				\
  ((type) << 15) |				\
  ((custom) & 0x7FFF))

#define SVDM_HDR(svid, ver_maj, ver_min, pos, cmd_type, cmd)	\
 VDO(svid, 1, VDO_SVDM_VERS_MAJ(ver_maj) | VDO_SVDM_VERS_MIN(ver_min) |\
        VDO_OPOS(pos) | VDO_CMDT(cmd_type) | cmd)

/*
#define VDO_REPLY(ver_maj, ver_min, cmd_type, request_vdo)
 (VDO_SVDM_VERS_MAJ(ver_maj) | VDO_SVDM_VERS_MIN(ver_min) | VDO_CMDT(cmd_type)
 | ((request_vdo) & (~0x60C0)))
*/


#define CMDT_INIT     0
#define CMDT_RSP_ACK  1
#define CMDT_RSP_NAK  2
#define CMDT_RSP_BUSY 3

#define CMD_DP_STATUS      16
#define CMD_DP_CONFIG      17

#define PD_VDO_VID(vdo)  ((vdo) >> 16)
#define PD_VDO_SVDM(vdo) (((vdo) >> 15) & 1)

#define PD_VDO_OPOS(vdo) (((vdo) >> 8) & 0x7)
#define PD_VDO_CMDT(vdo) (((vdo) >> 6) & 0x3)
#define PD_VDO_CMD(vdo)  ((vdo) & 0x1f)

/*
* SVDM Identity request -> response
*
* Request is simply properly formatted SVDM header
*
* Response is 4 data objects:
* [0] :: SVDM header
* [1] :: Identitiy header
* [2] :: Cert Stat VDO
* [3] :: Product VDO
* [4] :: Cable / AMA VDO
*
*/

#define VDO_INDEX_HDR     0
#define VDO_INDEX_IDH     1
#define VDO_INDEX_CSTAT   2
#define VDO_INDEX_PRODUCT 3
#define VDO_INDEX_CABLE   4
#define VDO_INDEX_AMA     4
#define VDO_I(name) VDO_INDEX_##name

/*
* SVDM Identity Header
* --------------------
* <31>     :: data capable as a USB host
* <30>     :: data capable as a USB device
* <29:27>  :: product type for UFP/Cable
* <26>     :: modal operation supported (1b == yes)
* <25:23>  :: product type for DFP
* <22:16>  :: SBZ
* <15:0>   :: USB-IF assigned VID for this cable vendor
*/

#define IDH_PTYPE_UNDEF  0
#define IDH_PTYPE_HUB    1
#define IDH_PTYPE_PERIPH 2
#define IDH_PTYPE_PCABLE 3
#define IDH_PTYPE_ACABLE 4
#define IDH_PTYPE_AMA    5

#define IDH_PTYPE_DFP_UNDEF 0
#define IDH_PTYPE_DFP_HUB 1
#define IDH_PTYPE_DFP_HOST 2
#define IDH_PTYPE_DFP_PB 3
#define IDH_PTYPE_DFP_AMC 4

#define VDO_IDH(usbh, usbd, ptype, is_modal, ptype_dfp, conn_type, vid)		\
 ((usbh) << 31 | (usbd) << 30 | ((ptype) & 0x7) << 27	\
 | (is_modal) << 26 | ((ptype_dfp) & 0x07) << 23 \
 | (conn_type << 21) | ((vid) & 0xffff))

#define VDO_IDH_PD20(idh)	(idh & (~(0x1f << 21)))

#define PD_IDH_PTYPE(vdo) (((vdo) >> 27) & 0x7)
#define PD_IDH_PTYPE_DFP(vdo) (((vdo) >> 23) & 0x7)
#define PD_IDH_VID(vdo)   ((vdo) & 0xffff)

#define PD_IDH_VID_MASK		(0xffff)

#define PD_IDH_MODAL_SUPPORT	(1<<26)

/*
* Cert Stat VDO
* -------------
* <31:20> : SBZ
* <19:0>  : USB-IF assigned TID for this cable
*/
#define VDO_CSTAT(tid)    ((tid) & 0xfffff)
#define PD_CSTAT_TID(vdo) ((vdo) & 0xfffff)

/*
* Product VDO
* -----------
* <31:16> : USB Product ID
* <15:0>  : USB bcdDevice
*/
#define VDO_PRODUCT(pid, bcd) (((pid) & 0xffff) << 16 | ((bcd) & 0xffff))
#define PD_PRODUCT_BCD(vdo) ((vdo) & 0xffff)
#define PD_PRODUCT_PID(vdo) (((vdo) >> 16) & 0xffff)

/*
* Cable VDO
* ---------
* <31:28> :: Cable HW version
* <27:24> :: Cable FW version
* <23:20> :: SBZ
* <19:18> :: type-C to Type-A/B/C (00b == A, 01 == B, 10 == C)
* <17>    :: Type-C to Plug/Receptacle (0b == plug, 1b == receptacle)
* <16:13> :: cable latency (0001 == <10ns(~1m length))
* <12:11> :: cable termination type (11b == both ends active VCONN req)
* <10>    :: SSTX1 Directionality support (0b == fixed, 1b == cfgable)
* <9>     :: SSTX2 Directionality support
* <8>     :: SSRX1 Directionality support
* <7>     :: SSRX2 Directionality support
* <6:5>   :: Vbus current handling capability
* <4>     :: Vbus through cable (0b == no, 1b == yes)
* <3>     :: SOP" controller present? (0b == no, 1b == yes)
* <2:0>   :: USB SS Signaling support
*/
#define CABLE_ATYPE 0
#define CABLE_BTYPE 1
#define CABLE_CTYPE 2
#define CABLE_PLUG       0
#define CABLE_RECEPTACLE 1
#define CABLE_CURR_1A5   0
#define CABLE_CURR_3A    1
#define CABLE_CURR_5A    2
#define CABLE_USBSS_U2_ONLY  0
#define CABLE_USBSS_U31_GEN1 1
#define CABLE_USBSS_U31_GEN2 2
#define VDO_CABLE(hw, fw, cbl, gdr, lat, term, tx1d,\
         tx2d, rx1d, rx2d, cur, vps, sopp, usbss) \
        (((hw) & 0x7) << 28 | ((fw) & 0x7) << 24 | ((cbl) & 0x3) << 18	\
        | (gdr) << 17 | ((lat) & 0x7) << 13 | ((term) & 0x3) << 11	\
        | (tx1d) << 10 | (tx2d) << 9 | (rx1d) << 8 | (rx2d) << 7	\
        | ((cur) & 0x3) << 5 | (vps) << 4 | (sopp) << 3		\
        | ((usbss) & 0x7))

#define PD_VDO_CABLE_CURR(x)	(((x) >> 5) & 0x03)
#define PD_VDO_CABLE_VOLT(x)    (((x) >> 9) & 0x03)
#define PD_VDO_CABLE_VID(x)    ((x) & 0xFFFF)
#define PD_VDO_CABLE_IS_EPR(x)    (((x) >> 17) & 0x01)
//DFP VDO
#define DFP_VDO(ver, host_cap, Port_num) \
    ((ver << 29) | (host_cap << 24) | Port_num)


//SIDO
#define SIDO(port_src_power_type, pdp_max, pdp_persent, pdp_reported) \
        (((uint32_t)port_src_power_type << 31) | (pdp_max << 16) | (pdp_persent << 8) | (pdp_reported))

enum eprmdo_action {
    EPRMOD_ACTION_Reserved,
    EPRMOD_ACTION_Enter,
    EPRMOD_ACTION_Enter_Acknowledged,
    EPRMOD_ACTION_Enter_Succeeded,
    EPRMOD_ACTION_Enter_Failed,
    EPRMOD_ACTION_Exit,
};

enum eprmdo_action_failed_reason {
    EPRMDO_ACTION_FAILED_REASON_Unknown_cause,
    EPRMDO_ACTION_FAILED_REASON_Cable_not_EPR_Capable,
    EPRMDO_ACTION_FAILED_REASON_SRC_Failed_Become_Vconn_SRC,
    EPRMDO_ACTION_FAILED_REASON_EPR_CAP_NOT_SET_IN_RDO,
    EPRMDO_ACTION_FAILED_REASON_SRC_UNABLE_ENTER_EPR_MODE,
    EPRMDO_ACTION_FAILED_REASON_EPR_CAP_NOT_SET_IN_PDO,
};

#define EPRMDO_ACTION_MASK                  0xff
#define EPRMDO_ACTION_SHIFT                 24

#define EPRMDO_DATA_MASK                    0xff
#define EPRMDO_DATA_SHIFT           16
#define EPRMDO_ACTION(action)       (((action) & EPRMDO_ACTION_MASK) << EPRMDO_ACTION_SHIFT)
#define EPRMDO_DATA(data)                   (((data) & EPRMDO_DATA_MASK) << EPRMDO_DATA_SHIFT)

#define EPRMDO(action, data)                    \
        ((EPRMDO_ACTION(action)) | (EPRMDO_DATA(data)))


//FIXED
#define vSrcNewMax(volt) ((volt) * 105 / 100)
#define vsrcNewMin(volt) ((volt) * 95 / 100)

#define vSrcNew_IN_RANGE(meas_volt, pdo_volt) \
    IN_RANGE_U16((meas_volt), vsrcNewMin(pdo_volt) - 500, vSrcNewMax(pdo_volt) + 500)

#define vSrcValid_IN_RANGE(meas_volt, pdo_volt)\
    IN_RANGE_U16(meas_volt, ((vsrcNewMin(pdo_volt)) - 500), ((vSrcNewMax(pdo_volt)) + 500))

//PPS
#define vPpsNewMax(volt) ((volt) * 105 / 100)
#define vPpsNewMin(volt) ((volt) * 95 / 100)
#define vPpsNew_IN_RANGE(meas_volt, rdo_volt) \
    IN_RANGE_U16((meas_volt), (vPpsNewMin(rdo_volt)), (vPpsNewMax(rdo_volt)))

#define vPpsValid_IN_RANGE(meas_volt, rdo_volt) \
    IN_RANGE_U16(meas_volt, (vPpsNewMin(rdo_volt) - 100), (vPpsNewMax(rdo_volt) + 100))

#define iPpsCLMin         1000 //ma
#define iPpsCLNew_IN_RANGE_3A(meas_curr, oper_curr)\
    IN_RANGE_U16((meas_curr), (oper_curr) - 250, (oper_curr) + 250)

#define iPpsCLNew_IN_RANGE_5A(meas_curr, oper_curr)\
    IN_RANGE_U16((meas_curr), (oper_curr) * 95 / 100, (oper_curr) * 105 / 100)

//AVS
#define vAvsNewMax(volt) ((volt) * 105 / 100)
#define vAvsNewMin(volt) ((volt) * 95 / 100)

#define vAvsNew_IN_RANGE(meas_volt, rdo_volt) \
    IN_RANGE_U16((meas_volt), (vAvsNewMin(rdo_volt)), (vAvsNewMax(rdo_volt)))

#define vAvsValid_IN_RANGE(meas_volt, rdo_volt) \
    IN_RANGE_U16((meas_volt), (vAvsNewMin(rdo_volt) - 500), (vAvsNewMax(rdo_volt) + 500))
    
static inline unsigned int get_eprmdo_action(uint32_t eprmdo) {
    return ((eprmdo >> EPRMDO_ACTION_SHIFT) & EPRMDO_ACTION_MASK);
}

static inline unsigned int get_eprmdo_data(uint32_t eprmdo) {
    return ((eprmdo >> EPRMDO_DATA_SHIFT) & EPRMDO_DATA_MASK);
}
#endif

#define PDO_FIXED_EXTRACT_VOLT_MIN 28000
#define PDO_FIXED_EXTRACT_VOLT_MAX 48000

#if 0
enum alert_type {
    ALERT_TYPE_RESERVED,
    BATTERY_ST_CHANGE,
    OCP_EVENT,
    OTP_EVENT,
    OP_COND_CHANGE,
    SRC_INPUT_CHANGE,
    OVP_EVENT,
    EXT_ALERT_EVENT,
};
#endif

enum sop_type {
    SOP_TYPE_REV = 0,
    SOP_TYPE_SOP,
    SOP_TYPE_SOP1,
    SOP_TYPE_SOP2,
    SOP_TYPE_SOP1_DEBUG,
    SOP_TYPE_SOP2_DEBUG,
    SOP_TYPE_MAX,
};

enum sop_sel {
    SOP_ONLY = 0,
    SOP_ALL,
};

enum pd_msg_type {
    PD_MSG_NULL = 0,
    PD_MSG_SOP,
    PD_MSG_SOP1,
    PD_MSG_SOP2,
    PD_MSG_HARDRESET,
    PD_MSG_CABLERESET,
    PD_MSG_BIST
};

enum pdo_type {
    PDO_TYPE_FIXED = 0,
    PDO_TYPE_BATTERY,
    PDO_TYPE_VARIABLE,
    PDO_TYPE_APDO,
};

enum apdo_type {
    APDO_SPR_PPS,
    APDO_EPR_AVS,
    APDO_SPR_AVS,
    APDO_RESERVED,
};

enum pd_rdo_type {
    PDO_REQ_FIXED,
    PDO_REQ_SPR_PPS,
    PDO_REQ_EPR_AVS,
    PDO_REQ_SPR_AVS,
};

enum svdm_cmd_type {
    CMD_TYPE_REQ = 0,
    CMD_TYPE_ACK,
    CMD_TYPE_NAK,
    CMD_TYPE_BUSY,
};

enum svdm_cmd {
    CMD_DISCOVER_IDENTITY = 1,
    CMD_DISCOVER_SVIDS,
    CMD_DISCOVER_MODES,
    CMD_ENTER_MODE,
    CMD_EXIT_MODE,
    CMD_ATTENTION,
};

enum pe_powerstate {
    PE_DEFAULT = 0,
    IMPLICIT_CONTRACT,
    EXPLICIT_CONTRACT,
    TRANSITION,
    RISING_FALLING_TO_DEFAULT
};

enum epr_entry_fail {
    UNKNOW_CAUSE = 0,
    CABLE_NOT_EPR,
    SRC_FAILED_TO_VCONN_SRC,
    EPR_BIT_NOT_SET_IN_RDO,
    SRC_UNABLE_TO_ENTER_NOW,
    EPR_BIT_NOT_SET_IN_PDO,
};

enum data_role {
    DATA_ROLE_UFP = 0,
    DATA_ROLE_DFP
};

enum power_role {
    POWER_ROLE_SNK = 0,
    POWER_ROLE_SRC
};

enum cable_current {
    CURRENT_RESERVED = 0,
    CURRENT_3A,
    CURRENT_5A,
    CURRENT_RESERVED1
};

enum cable_voltage {
    VOLTAGE_20V = 0,
    VOLTAGE_30V,
    VOLTAGE_40V,
    VOLTAGE_50V
};

#endif
