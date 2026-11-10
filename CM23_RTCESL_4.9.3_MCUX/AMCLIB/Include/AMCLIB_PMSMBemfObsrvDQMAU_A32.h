/*******************************************************************************
*
* Copyright 2026 NXP
*
* NXP Proprietary. This software is owned or controlled by NXP and may
* only be used strictly in accordance with the applicable license terms. 
* By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that
* you have read, and that you agree to comply with and are bound by,
* such license terms.  If you do not agree to be bound by the applicable
* license terms, then you may not retain, install, activate or otherwise
* use the software.
* 
*
****************************************************************************//*!
*
* @brief  Algorithm of PMSM Back Electromotive Force observer in rotating 
*         reference frame     
* 
*******************************************************************************/
#ifndef _AMCLIB_PMSM_BEMF_OBSRVMAU_A32_DQ_H_
#define _AMCLIB_PMSM_BEMF_OBSRVMAU_A32_DQ_H_

#if defined(__cplusplus) 
extern "C" {
#endif

/*******************************************************************************
* Includes
*******************************************************************************/
#include "gflib.h"

/*******************************************************************************
* Macros 
*******************************************************************************/    
#define AMCLIB_PMSMBemfObsrvDQMAU_F16_Ci(psIDQ, psUDQ, f16Speed, psCtrl)       \
        AMCLIB_PMSMBemfObsrvDQMAU_F16_FCi(psIDQ, psUDQ, f16Speed, psCtrl)
        
/*******************************************************************************
* Types
*******************************************************************************/
   
/*******************************************************************************
* Exported function prototypes
*******************************************************************************/
												   
												
/******************************************************************************
* Inline functions
******************************************************************************/
RTCESL_INLINE static inline frac16_t AMCLIB_PMSMBemfObsrvDQMAU_F16_FCi(const GMCLIB_2COOR_DQ_T_F16 *psIDQ,
                                                                       const GMCLIB_2COOR_DQ_T_F16 *psUDQ,
                                                                       frac16_t f16Speed,
                                                                       AMCLIB_BEMF_OBSRV_DQ_T_A32 *psCtrl)
{    
    register frac32_t f32TmpEObsrvD;
    register frac32_t f32TmpEObsrvQ;
    register uint16_t u16tempD; 
    register uint16_t u16tempQ; 
    bool_t bErrFlag;
    
    AMCLIB_PMSMBemfObsrvDQNoAtan_F16_FAsm(psIDQ, psUDQ, f16Speed, psCtrl);
    
    f32TmpEObsrvD = psCtrl->sEObsrv.f32D >> 1;
    f32TmpEObsrvQ = psCtrl->sEObsrv.f32Q >> 1;

    /* BEMF determination according to speed sign */
    if (f16Speed < 0)
    {   f32TmpEObsrvD = -f32TmpEObsrvD;
    }
    else
    {   f32TmpEObsrvQ = -f32TmpEObsrvQ;
    }
    
    u16tempD = MLIB_Clb_U16l (f32TmpEObsrvD);
    u16tempQ = MLIB_Clb_U16l (f32TmpEObsrvQ);
    if (u16tempD >= u16tempQ )
    {
        f32TmpEObsrvD = f32TmpEObsrvD << u16tempQ;   
        f32TmpEObsrvQ = f32TmpEObsrvQ << u16tempQ; 
    }
    else 
    {
        f32TmpEObsrvD = f32TmpEObsrvD << u16tempD;   
        f32TmpEObsrvQ = f32TmpEObsrvQ << u16tempD; 
    }

    /* Error BEMF calculation in gamma/delta coordinates */
    psCtrl->f16Error = GFLIB_AtanYXMAU_F16_FCi(f32TmpEObsrvD>>16, f32TmpEObsrvQ>>16, &bErrFlag, RTCESL_MAU_DT_RES2); 
    
    return((frac16_t)psCtrl->f16Error);
} 																							

#if defined(__cplusplus) 
}
#endif

#endif /* _AMCLIB_PMSM_BEMF_OBSRVMAU_A32_DQ_H_ */       
