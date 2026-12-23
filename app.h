/* SPDX-License-Identifier: MPL-2.0 */
/* CZ-LYRA: Dual-Engine CZ-PHASE (Casio Phase Distortion) + LYRA-KS (Karplus-Strong) for FM-1. */
#pragma once
#include <stdint.h>
#include "plat.h"

#define APP_NAME "CZ-LYRA"
#define APP_SPLASH_RGB RGB(142, 186, 118)  /* vintage Casio LCD green */
#define APP_BLOCK 256u                     /* 5.8 ms audio block at 44.1 kHz */
#define APP_TOUCH                          /* velocity + polyphonic aftertouch */
#define APP_BLE_AT_BOOT (!czl_ble_off())
int czl_ble_off(void);

/* Flash store layout (5 objects, each <= 3840 bytes):
 *   OBJ_SETTINGS  : global config (active engine, cz_slot, lyra_slot, octave, MIDI, etc.)
 *   OBJ_PANEL     : FM-1 key velocity/pressure calibration
 *   OBJ_BLE       : own BLE stack address & pairing bonds
 *   OBJ_CZ_USER   : 64 CZ-PHASE user slots (64 x 48 B + 16 B = 3088 B <= 3840 B)
 *   OBJ_LYRA_USER : 64 LYRA-KS user slots  (64 x 40 B + 16 B = 2576 B <= 3840 B) */
enum {
    OBJ_SETTINGS,
    OBJ_PANEL,
    OBJ_BLE,
    OBJ_CZ_USER,
    OBJ_LYRA_USER,
    OBJ_NOBJ
};
#define APP_STORE_MAP {0xFC000u, 0xDC000u, 0xDE000u, 0xD8000u, 0xDA000u}

#define APP_FILE_OBJS { \
    {OBJ_SETTINGS,  PLAT_FK_SETTINGS, PLAT_FF_READ | PLAT_FF_WRITE, "settings"}, \
    {OBJ_CZ_USER,   PLAT_FK_BANK,     PLAT_FF_READ | PLAT_FF_WRITE, "cz_user"}, \
    {OBJ_LYRA_USER, PLAT_FK_BANK,     PLAT_FF_READ | PLAT_FF_WRITE, "lyra_user"} \
}
int app_file_busy(void);
void app_file_changed(uint32_t obj);

void app_init(void);
void app_render(int32_t *lr, uint32_t n, uint32_t master_q12);
void app_panic(void);
void app_ui_init(void);
void app_frame(void);
void app_input_only(void);
void app_say(const char *a, const char *b);

#define APP_HOST_EXPECT
int app_expect(const char *what, int *got);
