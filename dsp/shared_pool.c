/* SPDX-License-Identifier: MPL-2.0 */
/* Shared PLAT_POOL FX buffers (~179 KB total) reused cleanly by CZ-PHASE and LYRA-KS. */
#include "shared_pool.h"

float   sh_chr_l[FX_CHR_MAX] PLAT_POOL;
float   sh_chr_r[FX_CHR_MAX] PLAT_POOL;
int16_t sh_dly_l[FX_DLY_MAX] PLAT_POOL;
int16_t sh_dly_r[FX_DLY_MAX] PLAT_POOL;

float sh_rv_ap1[FX_RV_AP1] PLAT_POOL;
float sh_rv_ap2[FX_RV_AP2] PLAT_POOL;
float sh_rv_ap3[FX_RV_AP3] PLAT_POOL;
float sh_rv_ap4[FX_RV_AP4] PLAT_POOL;
float sh_rv_la1[FX_RV_LA1] PLAT_POOL;
float sh_rv_ld1[FX_RV_LD1] PLAT_POOL;
float sh_rv_la2[FX_RV_LA2] PLAT_POOL;
float sh_rv_ld2[FX_RV_LD2] PLAT_POOL;
float sh_rv_ra1[FX_RV_RA1] PLAT_POOL;
float sh_rv_rd1[FX_RV_RD1] PLAT_POOL;
float sh_rv_ra2[FX_RV_RA2] PLAT_POOL;
float sh_rv_rd2[FX_RV_RD2] PLAT_POOL;
