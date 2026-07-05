#ifndef __PROTOCOL_H__
#define __PROTOCOL_H__

#include "types.h"
#include "types_cc.h"
#include "types_pd.h"
#include "types_dpdm.h"
#include "types_wpc.h"

#include "typec_api.h"
#include "pd_api.h"
#include "dpdm_api.h"

#if (UFCS_OUT || UFCS_IN)
#include "ufcs_api.h"
#endif
#if (AFCP_OUT || AFCP_IN)
#include "afcp_api.h"
#endif
#if VOOC_OUT
#include "vooc_api.h"
#endif

#endif
