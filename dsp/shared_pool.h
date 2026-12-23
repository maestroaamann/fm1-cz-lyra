/* SPDX-License-Identifier: MPL-2.0 */
/* Shared PLAT_POOL FX buffers for CZ-PHASE and LYRA-KS (never active simultaneously). */
#pragma once
#include <stdint.h>
#include "plat.h"

#define FX_CHR_MAX   2048u
#define FX_DLY_MAX   32768u
#define FX_RV_AP1    139u
#define FX_RV_AP2    103u
#define FX_RV_AP3    359u
#define FX_RV_AP4    263u
#define FX_RV_LA1    607u
#define FX_RV_LD1    1553u
#define FX_RV_LA2    769u
#define FX_RV_LD2    1277u
#define FX_RV_RA1    659u
#define FX_RV_RD1    1481u
#define FX_RV_RA2    823u
#define FX_RV_RD2    1193u

extern float   sh_chr_l[FX_CHR_MAX];
extern float   sh_chr_r[FX_CHR_MAX];
extern int16_t sh_dly_l[FX_DLY_MAX];
extern int16_t sh_dly_r[FX_DLY_MAX];

extern float sh_rv_ap1[FX_RV_AP1];
extern float sh_rv_ap2[FX_RV_AP2];
extern float sh_rv_ap3[FX_RV_AP3];
extern float sh_rv_ap4[FX_RV_AP4];
extern float sh_rv_la1[FX_RV_LA1];
extern float sh_rv_ld1[FX_RV_LD1];
extern float sh_rv_la2[FX_RV_LA2];
extern float sh_rv_ld2[FX_RV_LD2];
extern float sh_rv_ra1[FX_RV_RA1];
extern float sh_rv_rd1[FX_RV_RD1];
extern float sh_rv_ra2[FX_RV_RA2];
extern float sh_rv_rd2[FX_RV_RD2];
