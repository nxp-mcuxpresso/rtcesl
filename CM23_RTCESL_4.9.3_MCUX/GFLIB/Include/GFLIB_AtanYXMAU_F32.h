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
* @brief  Arcus tangent function based on the provided x,y coordinates as arguments
*        using division and piece-wise polynomial approximation
* 
*******************************************************************************/
#ifndef _GFLIB_ATANYXMAU_F32_H_
#define _GFLIB_ATANYXMAU_F32_H_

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
#define GFLIB_AtanYXMAU_F16_Ci(fltY, fltX, pbErrFlag, u8ResReg)  GFLIB_AtanYXMAU_F16_FCi(fltY, fltX, pbErrFlag, u8ResReg)

/****************************************************************************
* Inline functions 
****************************************************************************/ 
            
/***************************************************************************//*!
*
* @brief     The GFLIB_AtanYX function computes the AtanYX(fltY,fltX)
*            using piece-wise polynomial approximation.
*
* @param     ptr r2 - *pbErrFlag - The pointed variable is 1, if the inputs were 0, 0
*                              otherwise it is 0.
*
* @param     in  r0 - fltY in the range of [-1,1).
*                r1 - fltX in the range of [-1,1).
*                r2 - uint8_t u8ResReg - MAU result register. Valid parameter values are {1, 2, 3, 4}. 
*                                        Any value outside this range will trigger a CPU HardFault exception.
*
* @return    The function returns The output data value
*            is in range [-0.25, 0.25), which corresponds to the angle
*            in the range of [-pi/4,pi/4).
*
* @remarks   The GFLIB_Atan function computes the atan(x)/pi
*            using MAU module.
*
*            In case of the inputs 0, 0 the error flag is set to 1 and the output
*            of the function is 0.
*******************************************************************************/
RTCESL_INLINE static inline frac16_t GFLIB_AtanYXMAU_F16_FCi(frac16_t f16Y,frac16_t f16X, bool_t *pbErrFlag, register uint8_t u8ResReg)
{
    frac16_t f16Ang1;
    frac16_t f16O1Tan;
    frac16_t f16Y2;
    uint16_t u16Norm;    
    register acc32_t a32Ang1;
    register acc32_t a32Ang2;
    acc32_t a32Y;
    acc32_t a32X;
    acc32_t a32Y2;

    *pbErrFlag = 0;
    if( (f16Y | f16X) == 0)     
    {                                    /*  y=0, x=0      return  0 */
      *pbErrFlag = (int16_t)1;
      return((frac16_t)0);      
    }                           

    if(f16Y == (frac16_t)0)              /*  y=0, x>0      return  0 */
    {
      if(f16X > (frac16_t)0)
      {
        return((frac16_t)0);
      }
      else
      {
        return((frac16_t)INT16_MAX);    /*  y=0, x<0      return  pi */
      }
    }

    if(f16X == (frac16_t)0)     
    {                           
      if(f16Y > (frac16_t)0)    
      {                           /* x=0, y>0      return  pi/2 */
        return((frac16_t) 0x4000);     
      }                         
      else
      {                         
        return(-((frac16_t) 0x4000));      /* x=0, y<0      return -pi/2 */   
      }                         
    }   
    /************************* inputs without zero value  *********************/
    f16Ang1 = (frac16_t)0;
    if( f16Y < (frac16_t)0 )
    {
      if( f16X < (frac16_t)0 ) 
      {
        f16Ang1 = (frac16_t)(INT16_MIN);
        f16Y = (f16Y == INT16_MIN) ? INT16_MAX : -f16Y;  /* f16Y = NegSat(f16Y) */ 
        f16X = (f16X == INT16_MIN) ? INT16_MAX : -f16X;  /* f16X = NegSat(f16X) */ 
      }
      else
      {
        f16Ang1 = (-((frac16_t) 0x4000));
        f16Y2 = f16Y;
        f16Y = f16X;
        f16X = MLIB_NegSat_F16(f16Y2);      
      }
    }
    else
    {
      if( f16X < (frac16_t)0 )
      {
        f16Ang1 = ((frac16_t) 0x4000);
        f16Y2 = f16Y;
        f16Y = (f16X == INT16_MIN) ? INT16_MAX : -f16X; /* f16Y = NegSat(f16X) */ 
        f16X = f16Y2;
      }
    }   
       a32Y = (acc32_t)f16Y;
       a32X = (acc32_t)f16X;
    if (((uint16_t) a32Y) > ((uint16_t) a32X))
    {
      f16Ang1 = MLIB_Add_F16(f16Ang1, ((frac16_t) 0x2000));
      a32Y2 = a32Y;
      a32Y = a32Y - a32X;
      a32X = a32X + a32Y2;
      
      u16Norm = (a32X < 0) ? 0U : MLIB_Clb_U16s((frac16_t)a32X);    /* f16InX needs to be treated as unsigned number */
      a32Y = a32Y << u16Norm;
      a32X = a32X << u16Norm;
      a32Y = (acc32_t)(((uint32_t)a32Y)>>1U);
      a32X = (acc32_t)(((uint32_t)a32X)>>1U);     
      f16O1Tan = (int16_t)((a32Y<<(uint16_t)15)/a32X);  /* f16O1Tan = Div(f16Y, f16X) */
    }
    else
    {
      if (((uint16_t) a32Y) == ((uint16_t) a32X))
      {
        f16Ang1 = MLIB_Add_F16(f16Ang1, (frac16_t) 0x2000);
        f16O1Tan = (frac16_t)0;
      }
      else
      {
        f16O1Tan = (int16_t)((a32Y<<(uint16_t)15)/a32X);  /* f16O1Tan = Div(f16Y, f16X) */
      }
    }
    a32Ang2 = (acc32_t)GFLIB_AtanMAU_F16_FCi(f16O1Tan, u8ResReg);
    a32Ang1 = (acc32_t)f16Ang1 + a32Ang2;
    a32Ang1 = (-32768 > a32Ang1) ? -32768 : a32Ang1;
    a32Ang1 = ( 32767 < a32Ang1) ?  32767 : a32Ang1;
    return((frac16_t)a32Ang1);
}  
        
#if defined(__cplusplus)
}
#endif

#endif /* _GFLIB_ATANYXMAU_F32_H_ */
