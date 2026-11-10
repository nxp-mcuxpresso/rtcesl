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
* @brief  Inverse tangent 
* 
*******************************************************************************/
#ifndef _GFLIB_ATANMAU_F32_H_
#define _GFLIB_ATANMAU_F32_H_

#if defined(__cplusplus)
extern "C" {
#endif

/******************************************************************************
* Includes
******************************************************************************/
#include "mlib.h" 

/*******************************************************************************
* Global variables
*******************************************************************************/

/******************************************************************************
* Macros 
******************************************************************************/                         
#define GFLIB_AtanMAU_F16_Ci(fltVal, u8ResReg)   GFLIB_AtanMAU_F16_FCi(fltVal, u8ResReg)

/****************************************************************************
* Inline functions 
****************************************************************************/ 
            
/***************************************************************************//*!
*
* @brief    The GFLIB_Atan function computes the Atan(x)
*           using piece-wise polynomial approximation.          
*
* @param    ptr  *psParam - Pointer to the table
*
* @param    in   frac16_t f16tVal - The input data value in the range of [-1,1)..
*                uint8_t u8ResReg - MAU result register. Valid parameter values are {1, 2, 3, 4}. 
*                                   Any value outside this range will trigger a CPU HardFault exception.
*
* @return    The function returns
*                r0 - AtanYX(f16Y,f16X).The output data value
*            is in range [-0.25, 0.25), which corresponds to the angle
*            in the range of [-pi/4,pi/4).              
*       
* @remarks  The GFLIB_Atan function computes the atan(x)/pi using MAU module.
*
*******************************************************************************/
RTCESL_INLINE static inline frac16_t GFLIB_AtanMAU_F16_FCi(register frac16_t f16Val, register uint8_t u8ResReg)
{
    #if defined(__GNUC__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wstrict-aliasing"
    #endif

    register uint32_t addr = RTCESL_MAU_IND_ADDR((uint32_t)RTCESL_MAU_BASE_PTR, RTCESL_MAU_DT_Q1X, u8ResReg, RTCESL_MAU_MOPC_ATAN);
    RTCESL_MAU_REG_Q15(addr) = f16Val;
    return ((*(volatile uint32_t*)(rtcesl_mau_res_table[u8ResReg].res_addr)))>>0;
    
    #if defined(__GNUC__)
    #pragma GCC diagnostic pop
    #endif
}    
        
#if defined(__cplusplus)
}
#endif

#endif /* _GFLIB_ATANMAU_F32_H_ */
