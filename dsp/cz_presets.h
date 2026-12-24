/* SPDX-License-Identifier: MPL-2.0 */
/* CZ-PHASE 64 Factory Presets (C00 .. C63) — Rewritten for CZ-LYRA.
 * Every single preset locks immediately to stable pitch (pit_depth=0, pit_time=0, glide=0):
 * zero pitch scoops or glides into pitch, tuned for expressive live performance.
 *
 * Banks:
 *   C00-C07 : Classic CZ Brass & Poly Leads
 *   C08-C15 : Electric Pianos & Vintage Keys
 *   C16-C23 : Pipe, Jazz, Gospel & Combo Organs
 *   C24-C31 : Punchy Live CZ Basses
 *   C32-C39 : Bells, Mallets & Plucks
 *   C40-C47 : Strings, Choirs & Lush Pads
 *   C48-C55 : Woodwinds, Bowed & Breath
 *   C56-C63 : Live Plucks, Leads, Chords & Init */
#pragma once
#include "cz_dsp.h"

/* Compact readable initializer macro matching cz_preset_t field order:
 * CZP(name, line, w1a, w1b, w2a, w2b, semi2, detune, mix2,
 *     dcw_base, dcw_env, dcw_atk, dcw_dec, dcw_sus, dcw_rel, dcw_vel, dcw_kbd,
 *     dca_atk, dca_dec, dca_sus, dca_rel, dca_vel,
 *     pit_depth, pit_time,
 *     vib_wave, vib_rate, vib_depth, vib_delay,
 *     vmode, glide, chorus, dly_mix, dly_time, dly_fb, rev_mix, rev_size, spread) */
#define CZP(nm, lm, w1a, w1b, w2a, w2b, s2, dt, mx, \
            db, de, da, dd, ds, dr, dv, dk, \
            aa, ad, as, ar, av, \
            pd, pt, \
            vw, vr, vd, vdl, \
            vm, gl, ch, dm, dtm, dfb, rm, rs, sp) \
    { nm, lm, w1a, w1b, w2a, w2b, s2, dt, mx, \
      db, de, da, dd, ds, dr, dv, dk, \
      aa, ad, as, ar, av, \
      pd, pt, \
      vw, vr, vd, vdl, \
      vm, gl, ch, dm, dtm, dfb, rm, rs, sp }

static const cz_preset_t CZ_FACTORY[CZ_NFACTORY] = {
    /* ================= C00 - C07: CLASSIC CZ BRASS & POLY LEADS ================= */

    /* C00: Iconic CZ-101 Brass Ensemble — instant locked pitch, warm swell */
    CZP("BRASS ENS 1", CZ_LINE_11, CZ_W_SAW, CZ_W_SAW, CZ_W_SAW, CZ_W_SAW,   0,  8, 60,
        16, 76, 14, 42, 60, 32, 68, 30,
         6, 28, 84, 30, 58,
         0,  0,
        CZ_VIB_TRI, 42,  4, 60,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    0, 44, 20, 20, 46, 46),

    /* C01: Big Dual-Line Detuned Syn Brass */
    CZP("SYN BRASS 2", CZ_LINE_12, CZ_W_SAW, CZ_W_SPL, CZ_W_RSW, CZ_W_SAW,   0, -9, 58,
        20, 78, 10, 36, 64, 28, 74, 28,
         4, 24, 86, 28, 60,
         0,  0,
        CZ_VIB_TRI, 44,  3, 62,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,   0, 42, 20, 18, 44, 56),

    /* C02: Warm Concert French Horn */
    CZP("FRENCH HORN", CZ_LINE_12, CZ_W_RTR, CZ_W_SAW, CZ_W_SAW, CZ_W_RTR,   0,  5, 42,
        12, 54, 26, 46, 68, 38, 64, 45,
        18, 32, 86, 38, 68,
         0,  0,
        CZ_VIB_TRI, 38,  6, 68,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 40, 18, 28, 56, 34),

    /* C03: Crisp Solo Jazz Trumpet */
    CZP("SOLO TRUMPT", CZ_LINE_1,  CZ_W_SAW, CZ_W_PLS, CZ_W_SAW, CZ_W_SAW,   0,  0, 50,
        24, 66, 14, 34, 74, 22, 76, 35,
         8, 20, 88, 20, 72,
         0,  0,
        CZ_VIB_TRI, 48, 10, 66,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  8, 42, 20, 24, 48, 22),

    /* C04: 80s CZ Poly Lead */
    CZP("CZ POLY LED", CZ_LINE_12, CZ_W_SPL, CZ_W_SAW, CZ_W_PLS, CZ_W_SQR,  12,  6, 36,
        28, 64,  2, 40, 70, 26, 58, 25,
         0, 22, 88, 26, 50,
         0,  0,
        CZ_VIB_TRI, 48,  8, 58,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,  16, 48, 32, 18, 44, 52),

    /* C05: Resonant Trapezoid Funk Sync Lead */
    CZP("FUNK SYNC",   CZ_LINE_11, CZ_W_RTP, CZ_W_RSW, CZ_W_RTP, CZ_W_RTP,   0,  9, 55,
        26, 74,  0, 32, 46, 20, 82, 22,
         0, 26, 84, 20, 56,
         0,  0,
        CZ_VIB_TRI, 50,  6, 55,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,   12, 38, 26, 14, 38, 44),

    /* C06: Cutting Vintage Retro Synth Lead */
    CZP("RETRO LEAD",  CZ_LINE_12, CZ_W_RSW, CZ_W_SAW, CZ_W_SQR, CZ_W_PLS,   0,  7, 48,
        24, 72,  0, 30, 58, 20, 78, 24,
         0, 24, 88, 20, 56,
         0,  0,
        CZ_VIB_TRI, 46,  8, 62,
        CZ_VMODE_MONO,   0, CZ_CHR_I,   14, 44, 28, 16, 40, 28),

    /* C07: Massive 4-Voice Unison Stack Lead */
    CZP("UNISON STAK", CZ_LINE_12, CZ_W_SAW, CZ_W_SQR, CZ_W_RSW, CZ_W_SAW,   0, 12, 62,
        32, 64,  2, 38, 74, 24, 62, 24,
         0, 20, 92, 24, 48,
         0,  0,
        CZ_VIB_TRI, 46,  6, 62,
        CZ_VMODE_UNI4,   0, CZ_CHR_II,  14, 46, 28, 18, 46, 68),

    /* ================= C08 - C15: ELECTRIC PIANOS & VINTAGE KEYS ================= */

    /* C08: Signature Casio CZ Electric Piano */
    CZP("CZ E.PIANO",  CZ_LINE_12, CZ_W_DBL, CZ_W_DBL, CZ_W_SAW, CZ_W_DBL,  12,  4, 28,
        14, 72,  0, 48, 18, 30, 84, 40,
         0, 68, 16, 34, 80,
         0,  0,
        CZ_VIB_TRI, 38,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    0, 50, 22, 22, 48, 48),

    /* C09: Sparkling Glass Tine EP */
    CZP("GLASS TINES", CZ_LINE_12, CZ_W_DBL, CZ_W_RTR, CZ_W_RTR, CZ_W_DBL,  12, -5, 42,
        18, 80,  0, 42, 12, 32, 88, 42,
         0, 66, 18, 38, 82,
         0,  0,
        CZ_VIB_TRI, 36,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,  12, 52, 26, 26, 54, 58),

    /* C10: 1980s Dyno Crystal CZ EP */
    CZP("DYNO CZ EP",  CZ_LINE_12, CZ_W_DBL, CZ_W_RTR, CZ_W_DBL, CZ_W_SPL,  12,  5, 46,
        20, 76,  0, 38, 16, 28, 90, 38,
         0, 64, 20, 34, 84,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,   8, 48, 22, 20, 48, 62),

    /* C11: Warm Suitcase Studio EP */
    CZP("WARM SUITCS", CZ_LINE_11, CZ_W_DBL, CZ_W_DBL, CZ_W_DBL, CZ_W_DBL,   0,  5, 52,
        10, 60,  0, 52, 22, 34, 86, 46,
         0, 72, 20, 38, 82,
         0,  0,
        CZ_VIB_TRI, 36,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    0, 44, 20, 18, 44, 50),

    /* C12: Funky Dry CZ Clavinet */
    CZP("CLAVINET PD", CZ_LINE_12, CZ_W_PLS, CZ_W_SPL, CZ_W_SAW, CZ_W_PLS,   0,  2, 48,
        26, 72,  0, 26, 14, 14, 92, 28,
         0, 38,  8, 12, 86,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 36, 18,  8, 30, 38),

    /* C13: Baroque Crisp Harpsichord */
    CZP("HARPSICHORD", CZ_LINE_12, CZ_W_SAW, CZ_W_PLS, CZ_W_PLS, CZ_W_SAW,  12,  3, 44,
        34, 62,  0, 32, 24, 16, 52, 24,
         0, 44,  6, 16, 44,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 40, 18, 22, 46, 44),

    /* C14: Delicate Bell Celesta */
    CZP("CELESTA PD",  CZ_LINE_12, CZ_W_DBL, CZ_W_DBL, CZ_W_RTR, CZ_W_DBL,  12,  2, 44,
        14, 72,  0, 34,  8, 34, 80, 44,
         0, 58,  8, 38, 76,
         0,  0,
        CZ_VIB_TRI, 38,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    8, 46, 22, 26, 54, 52),

    /* C15: Punchy Reedy Wurlitzer PD */
    CZP("WURLI PD",    CZ_LINE_12, CZ_W_SQR, CZ_W_DBL, CZ_W_DBL, CZ_W_SPL,   0,  3, 40,
        18, 66,  0, 38, 20, 22, 92, 36,
         0, 54, 14, 22, 84,
         0,  0,
        CZ_VIB_TRI, 52,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 40, 18, 12, 34, 34),

    /* ================= C16 - C23: PIPE, JAZZ, GOSPEL & COMBO ORGANS ================= */

    /* C16: Classic Pipe Organ */
    CZP("PIPE ORGAN",  CZ_LINE_12, CZ_W_SQR, CZ_W_DBL, CZ_W_DBL, CZ_W_SQR,  12,  4, 56,
        36, 22,  2, 24, 88, 26, 25, 34,
         2, 20, 96, 28, 20,
         0,  0,
        CZ_VIB_TRI, 34,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    0, 42, 20, 34, 68, 54),

    /* C17: Warm Jazz Tonewheel Organ */
    CZP("JAZZ ORGAN",  CZ_LINE_12, CZ_W_SQR, CZ_W_DBL, CZ_W_DBL, CZ_W_SQR,  19,  3, 34,
        24, 34,  0, 14, 72, 14, 35, 38,
         0, 18, 94, 14, 24,
         0,  0,
        CZ_VIB_TRI, 62,  6, 25,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,   0, 38, 18, 16, 40, 46),

    /* C18: Full Gospel Drawbar Organ */
    CZP("GOSPEL ORG",  CZ_LINE_12, CZ_W_SQR, CZ_W_SPL, CZ_W_DBL, CZ_W_SQR,  12,  6, 52,
        32, 26,  0, 18, 86, 16, 30, 32,
         0, 16, 96, 16, 24,
         0,  0,
        CZ_VIB_TRI, 68,  8, 20,
        CZ_VMODE_POLY8,  0, CZ_CHR_ENS,  0, 40, 18, 22, 48, 58),

    /* C19: Vintage Harmonium / Reed Organ */
    CZP("REED ORGAN",  CZ_LINE_11, CZ_W_PLS, CZ_W_SPL, CZ_W_PLS, CZ_W_PLS,   0,  6, 54,
        30, 26,  8, 26, 84, 20, 45, 34,
         6, 22, 92, 20, 42,
         0,  0,
        CZ_VIB_TRI, 42,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 40, 18, 22, 48, 40),

    /* C20: Parisian Musette Accordion */
    CZP("ACCORDION",   CZ_LINE_11, CZ_W_SAW, CZ_W_PLS, CZ_W_SAW, CZ_W_SAW,   0, 14, 62,
        34, 30,  6, 24, 86, 18, 50, 32,
         6, 20, 92, 18, 48,
         0,  0,
        CZ_VIB_TRI, 46,  4, 60,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    0, 38, 18, 18, 42, 44),

    /* C21: 1960s Farfisa / Vox Combo Organ */
    CZP("COMBO ORGAN", CZ_LINE_12, CZ_W_PLS, CZ_W_SQR, CZ_W_PLS, CZ_W_SAW,  12,  4, 48,
        42, 18,  0, 16, 90, 14, 24, 26,
         0, 16, 94, 14, 22,
         0,  0,
        CZ_VIB_TRI, 60,  8, 30,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 38, 18, 16, 40, 36),

    /* C22: Classic 90s House Bass Organ */
    CZP("HOUSE ORGAN", CZ_LINE_12, CZ_W_DBL, CZ_W_SQR, CZ_W_SQR, CZ_W_DBL,   7,  3, 52,
        22, 56,  0, 20, 34, 16, 65, 36,
         0, 30, 54, 16, 58,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    8, 42, 20, 14, 38, 40),

    /* C23: Grand Cathedral Organ */
    CZP("CATHEDRAL",   CZ_LINE_12, CZ_W_SQR, CZ_W_SAW, CZ_W_DBL, CZ_W_SQR, -12,  5, 58,
        34, 24,  4, 28, 86, 32, 22, 34,
         4, 24, 94, 34, 22,
         0,  0,
        CZ_VIB_TRI, 34,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,   0, 44, 20, 40, 74, 62),

    /* ================= C24 - C31: PUNCHY LIVE CZ BASSES ================= */

    /* C24: Resonant CZ Slap/Synth Bass */
    CZP("RESO BASS",   CZ_LINE_11, CZ_W_RSW, CZ_W_SAW, CZ_W_RSW, CZ_W_RSW,   0,  6, 46,
        14, 80,  0, 26, 20, 16, 86, 24,
         0, 42, 48, 16, 64,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_MONO,   0, CZ_CHR_OFF,  0, 36, 16,  6, 28, 16),

    /* C25: Iconic Casio CZ Rubber Bass */
    CZP("RUBBER BASS", CZ_LINE_12, CZ_W_DBL, CZ_W_SQR, CZ_W_SQR, CZ_W_DBL, -12,  4, 48,
        12, 74,  0, 24, 18, 16, 84, 30,
         0, 40, 52, 16, 68,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_MONO,   0, CZ_CHR_OFF,  0, 36, 16,  6, 26, 14),

    /* C26: Percussive Funk Slap Bass */
    CZP("SLAP BASS",   CZ_LINE_12, CZ_W_PLS, CZ_W_SPL, CZ_W_DBL, CZ_W_PLS,   0, -4, 44,
        18, 82,  0, 22, 12, 14, 92, 24,
         0, 36, 38, 14, 76,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_MONO,   0, CZ_CHR_OFF,  0, 34, 16,  6, 28, 18),

    /* C27: Deep Round Sub PD Bass */
    CZP("SUB PD BASS", CZ_LINE_12, CZ_W_DBL, CZ_W_DBL, CZ_W_SQR, CZ_W_SQR, -12,  3, 62,
         8, 42,  0, 28, 16, 18, 66, 36,
         0, 48, 68, 18, 56,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_MONO,   0, CZ_CHR_OFF,  0, 36, 16,  4, 24, 10),

    /* C28: Classic 1984 Synth Bass 1 */
    CZP("SYNTH BASS1", CZ_LINE_11, CZ_W_SAW, CZ_W_SAW, CZ_W_SAW, CZ_W_SAW,   0,  7, 52,
        16, 74,  0, 28, 24, 16, 80, 26,
         0, 44, 54, 16, 62,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    0, 38, 18,  8, 30, 24),

    /* C29: Punchy Italo-Disco Octave Bass */
    CZP("ITALO BASS",  CZ_LINE_12, CZ_W_SAW, CZ_W_RSW, CZ_W_SAW, CZ_W_PLS, -12,  6, 56,
        20, 78,  0, 22, 22, 14, 82, 24,
         0, 38, 50, 14, 60,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_MONO,   0, CZ_CHR_I,   10, 40, 22,  8, 30, 26),

    /* C30: Fat Warm Moogy PD Bass */
    CZP("MOOGY PD BS", CZ_LINE_12, CZ_W_SAW, CZ_W_SQR, CZ_W_SQR, CZ_W_SAW, -12,  8, 54,
        14, 68,  0, 30, 32, 18, 76, 30,
         0, 42, 66, 18, 62,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_MONO,   0, CZ_CHR_OFF,  0, 36, 16,  6, 26, 16),

    /* C31: Snappy Octave Funk Bass */
    CZP("FUNK OCT BS", CZ_LINE_12, CZ_W_RTP, CZ_W_SAW, CZ_W_DBL, CZ_W_SQR, -12,  4, 50,
        18, 80,  0, 24, 16, 14, 90, 24,
         0, 36, 46, 14, 72,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 36, 16,  6, 28, 20),

    /* ================= C32 - C39: BELLS, MALLETS & PLUCKS ================= */

    /* C32: Iconic CZ Fairy Tale Bell */
    CZP("FAIRY TALE",  CZ_LINE_12, CZ_W_DBL, CZ_W_RTR, CZ_W_RTR, CZ_W_DBL,  12,  5, 52,
        16, 78,  0, 44, 14, 42, 76, 36,
         0, 68, 12, 46, 70,
         0,  0,
        CZ_VIB_TRI, 38,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,  16, 52, 28, 30, 60, 64),

    /* C33: Shimmering Ring-Mod Fantasy Bell */
    CZP("FANTASY BEL", CZ_LINE_RING, CZ_W_DBL, CZ_W_SPL, CZ_W_RTR, CZ_W_DBL, 12,  6, 44,
        18, 76,  0, 40, 12, 44, 78, 36,
         0, 66, 10, 46, 72,
         0,  0,
        CZ_VIB_TRI, 36,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,   14, 54, 28, 32, 64, 62),

    /* C34: Pure Crystal Ring Bell */
    CZP("CRYSTAL BEL", CZ_LINE_RING, CZ_W_DBL, CZ_W_RTR, CZ_W_SAW, CZ_W_DBL, 19, 10, 64,
        20, 78,  0, 46, 10, 48, 76, 32,
         0, 72,  8, 52, 74,
         0,  0,
        CZ_VIB_TRI, 36,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,   12, 50, 26, 34, 66, 66),

    /* C35: Orchestral Tubular Bells */
    CZP("TUBULAR BEL", CZ_LINE_RING, CZ_W_SQR, CZ_W_DBL, CZ_W_RTR, CZ_W_SQR, 14, 14, 62,
        18, 76,  0, 50, 12, 50, 80, 34,
         0, 74,  8, 54, 78,
         0,  0,
        CZ_VIB_TRI, 36,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  8, 48, 22, 34, 66, 58),

    /* C36: Studio Vibraphone */
    CZP("VIBRAPHONE",  CZ_LINE_12, CZ_W_DBL, CZ_W_DBL, CZ_W_RTR, CZ_W_DBL,  12,  2, 26,
        10, 64,  0, 40, 12, 38, 82, 42,
         0, 64, 10, 44, 80,
         0,  0,
        CZ_VIB_TRI, 52,  6, 20,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    0, 44, 20, 22, 50, 54),

    /* C37: Crisp Rosewood Marimba */
    CZP("MARIMBA PD",  CZ_LINE_12, CZ_W_SQR, CZ_W_DBL, CZ_W_RTR, CZ_W_SQR,  12,  0, 22,
        12, 68,  0, 20,  4, 18, 86, 38,
         0, 34,  4, 20, 84,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 40, 18, 16, 40, 44),

    /* C38: Intimate Thumb Kalimba */
    CZP("KALIMBA PD",  CZ_LINE_RING, CZ_W_DBL, CZ_W_DBL, CZ_W_RTR, CZ_W_DBL, 19,  4, 28,
        12, 70,  0, 24,  6, 24, 86, 40,
         0, 46,  6, 26, 82,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,   10, 44, 24, 18, 44, 52),

    /* C39: Concert Pluck Harp */
    CZP("CONCERT HRP", CZ_LINE_12, CZ_W_SAW, CZ_W_DBL, CZ_W_DBL, CZ_W_SAW,   0,  4, 48,
        14, 72,  0, 38, 10, 38, 84, 38,
         0, 62,  8, 44, 80,
         0,  0,
        CZ_VIB_TRI, 38,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,   10, 48, 22, 28, 56, 58),

    /* ================= C40 - C47: STRINGS, CHOIRS & LUSH PADS ================= */

    /* C40: Classic CZ Synth Strings */
    CZP("SYN STRINGS", CZ_LINE_11, CZ_W_SAW, CZ_W_PLS, CZ_W_SAW, CZ_W_SAW,   0, 10, 62,
        24, 48, 32, 46, 74, 44, 50, 34,
        26, 34, 88, 48, 48,
         0,  0,
        CZ_VIB_TRI, 42,  6, 56,
        CZ_VMODE_POLY8,  0, CZ_CHR_ENS,  0, 46, 22, 32, 62, 68),

    /* C41: Lush Slow Octave Strings */
    CZP("SLOW STRING", CZ_LINE_12, CZ_W_SAW, CZ_W_SAW, CZ_W_SAW, CZ_W_PLS,  12, -8, 44,
        18, 52, 44, 50, 72, 52, 48, 36,
        42, 40, 86, 56, 46,
         0,  0,
        CZ_VIB_TRI, 38,  6, 62,
        CZ_VMODE_POLY8,  0, CZ_CHR_ENS,  8, 50, 24, 38, 68, 72),

    /* C42: Warm Velvet Resonant Pad */
    CZP("VELVET PAD",  CZ_LINE_12, CZ_W_RTR, CZ_W_DBL, CZ_W_DBL, CZ_W_RTR,   0,  8, 56,
        16, 54, 42, 54, 68, 52, 52, 42,
        38, 42, 86, 56, 48,
         0,  0,
        CZ_VIB_TRI, 34,  4, 66,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,  12, 54, 26, 38, 70, 70),

    /* C43: Expressive Formant Vocal Choir */
    CZP("VOCAL CHOIR", CZ_LINE_12, CZ_W_RTR, CZ_W_RSW, CZ_W_RTR, CZ_W_DBL,   0,  9, 58,
        24, 46, 38, 50, 76, 48, 48, 44,
        34, 38, 88, 52, 48,
         0,  0,
        CZ_VIB_TRI, 44,  8, 58,
        CZ_VMODE_POLY8,  0, CZ_CHR_ENS,  8, 52, 24, 40, 72, 68),

    /* C44: Crystalline Glass Pad */
    CZP("GLASS PAD",   CZ_LINE_12, CZ_W_DBL, CZ_W_RTR, CZ_W_RTR, CZ_W_DBL,  12,  7, 54,
        18, 62, 36, 52, 64, 54, 54, 40,
        34, 44, 84, 58, 50,
         0,  0,
        CZ_VIB_TRI, 36,  4, 64,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,  16, 56, 30, 42, 74, 74),

    /* C45: Airy Angelic Shimmer Pad */
    CZP("ANGELIC PAD", CZ_LINE_12, CZ_W_DBL, CZ_W_RTR, CZ_W_DBL, CZ_W_RTR,  19,  6, 42,
        14, 58, 46, 56, 62, 56, 52, 42,
        44, 46, 82, 60, 48,
         0,  0,
        CZ_VIB_TRI, 34,  4, 68,
        CZ_VMODE_POLY8,  0, CZ_CHR_ENS, 16, 58, 30, 44, 76, 76),

    /* C46: Sweeping Resonant Pad */
    CZP("SWEEP PAD",   CZ_LINE_11, CZ_W_RSW, CZ_W_RTP, CZ_W_RSW, CZ_W_RSW,   0, 11, 60,
        14, 72, 48, 60, 56, 50, 54, 36,
        32, 42, 86, 54, 48,
         0,  0,
        CZ_VIB_TRI, 36,  4, 66,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,  14, 54, 28, 38, 70, 72),

    /* C47: Warm Fifths Chord Pad */
    CZP("WARM FIFTHS", CZ_LINE_12, CZ_W_SAW, CZ_W_SQR, CZ_W_SAW, CZ_W_DBL,   7,  6, 52,
        18, 52, 34, 48, 70, 46, 50, 38,
        28, 38, 86, 50, 48,
         0,  0,
        CZ_VIB_TRI, 38,  4, 64,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,  12, 50, 26, 34, 64, 68),

    /* ================= C48 - C55: WOODWINDS, BOWED & BREATH ================= */

    /* C48: Airy Breathy Concert Flute */
    CZP("BREATH FLUT", CZ_LINE_NOISE, CZ_W_DBL, CZ_W_DBL, CZ_W_DBL, CZ_W_DBL, 0,  0, 14,
        14, 38, 18, 36, 72, 26, 62, 46,
        14, 28, 86, 28, 66,
         0,  0,
        CZ_VIB_TRI, 46,  8, 56,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  8, 46, 20, 28, 56, 32),

    /* C49: Andean Pan Flute */
    CZP("PAN FLUTE",   CZ_LINE_NOISE, CZ_W_SQR, CZ_W_DBL, CZ_W_DBL, CZ_W_DBL, 0,  0, 24,
        16, 44, 16, 34, 68, 28, 68, 44,
        12, 26, 84, 30, 68,
         0,  0,
        CZ_VIB_TRI, 44,  6, 60,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF, 14, 50, 24, 32, 60, 38),

    /* C50: Expressive Chamber Oboe */
    CZP("OBOE REED",   CZ_LINE_12, CZ_W_PLS, CZ_W_RTR, CZ_W_PLS, CZ_W_SAW,   0,  3, 38,
        32, 46, 16, 34, 78, 22, 64, 36,
        12, 24, 88, 22, 66,
         0,  0,
        CZ_VIB_TRI, 48, 10, 58,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 40, 18, 24, 50, 28),

    /* C51: Warm Woody Clarinet */
    CZP("CLARINET",    CZ_LINE_1,  CZ_W_SQR, CZ_W_SQR, CZ_W_SQR, CZ_W_SQR,   0,  0, 50,
        18, 48, 14, 32, 74, 22, 66, 42,
        10, 24, 88, 22, 68,
         0,  0,
        CZ_VIB_TRI, 44,  6, 62,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 40, 18, 22, 48, 24),

    /* C52: Warm Solo Chamber Cello */
    CZP("SOLO CELLO",  CZ_LINE_12, CZ_W_SAW, CZ_W_RSW, CZ_W_SAW, CZ_W_SAW,   0,  6, 44,
        24, 50, 24, 38, 78, 30, 64, 38,
        20, 28, 88, 32, 66,
         0,  0,
        CZ_VIB_TRI, 46, 10, 56,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    0, 42, 18, 28, 56, 36),

    /* C53: Singing Synth Violin */
    CZP("SYNTH VIOLN", CZ_LINE_12, CZ_W_SPL, CZ_W_SAW, CZ_W_SAW, CZ_W_PLS,   0,  7, 46,
        28, 52, 22, 36, 80, 28, 66, 36,
        18, 26, 88, 30, 64,
         0,  0,
        CZ_VIB_TRI, 52, 12, 52,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    0, 42, 18, 28, 56, 38),

    /* C54: Expressive Blues Harmonica */
    CZP("HARMONICA",   CZ_LINE_12, CZ_W_SPL, CZ_W_PLS, CZ_W_PLS, CZ_W_SPL,   0,  5, 48,
        30, 52, 12, 30, 82, 18, 72, 34,
         8, 22, 90, 18, 70,
         0,  0,
        CZ_VIB_TRI, 50, 10, 54,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 38, 18, 18, 42, 30),

    /* C55: Pure Silver Flute */
    CZP("SILVER FLUT", CZ_LINE_12, CZ_W_DBL, CZ_W_DBL, CZ_W_SQR, CZ_W_DBL,  12,  2, 20,
        12, 40, 16, 34, 70, 26, 60, 48,
        12, 26, 86, 28, 64,
         0,  0,
        CZ_VIB_TRI, 46,  8, 58,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    8, 44, 20, 26, 52, 36),

    /* ================= C56 - C63: LIVE PLUCKS, LEADS, CHORDS & INIT ================= */

    /* C56: Crisp Japanese Synth Koto */
    CZP("SYNTH KOTO",  CZ_LINE_12, CZ_W_RSW, CZ_W_PLS, CZ_W_SAW, CZ_W_PLS,  12,  4, 34,
        18, 76,  0, 24,  8, 22, 88, 32,
         0, 42,  6, 24, 84,
         0,  0,
        CZ_VIB_TRI, 42,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF, 10, 42, 22, 20, 44, 46),

    /* C57: Clean Acoustic Guitar PD */
    CZP("ACOUSTIC GT", CZ_LINE_12, CZ_W_SPL, CZ_W_DBL, CZ_W_SAW, CZ_W_DBL,   0,  3, 40,
        16, 72,  0, 30, 10, 24, 86, 36,
         0, 50,  8, 26, 82,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,    0, 40, 18, 18, 42, 46),

    /* C58: Punchy 80s Poly Pluck Chord */
    CZP("PLUCK CHORD", CZ_LINE_11, CZ_W_SAW, CZ_W_RSW, CZ_W_SAW, CZ_W_SAW,   0,  9, 58,
        16, 78,  0, 26, 16, 22, 86, 30,
         0, 44, 14, 24, 78,
         0,  0,
        CZ_VIB_TRI, 40,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,  16, 46, 28, 20, 46, 56),

    /* C59: Cutting Live Stage Lead */
    CZP("STAGE LEAD",  CZ_LINE_12, CZ_W_SAW, CZ_W_PLS, CZ_W_SPL, CZ_W_SAW,   0,  8, 56,
        30, 66,  0, 34, 74, 22, 72, 26,
         0, 22, 90, 22, 58,
         0,  0,
        CZ_VIB_TRI, 48, 10, 56,
        CZ_VMODE_POLY8,  0, CZ_CHR_I,   14, 44, 26, 18, 44, 42),

    /* C60: Sparkling Synth Harp */
    CZP("SYNTH HARP",  CZ_LINE_12, CZ_W_DBL, CZ_W_SPL, CZ_W_RTR, CZ_W_DBL,  12,  5, 44,
        16, 76,  0, 36, 12, 36, 84, 38,
         0, 60, 10, 40, 78,
         0,  0,
        CZ_VIB_TRI, 38,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,  14, 48, 26, 26, 54, 60),

    /* C61: Warm Analog-Style Poly Chords */
    CZP("WARM CHORD",  CZ_LINE_11, CZ_W_SAW, CZ_W_DBL, CZ_W_SAW, CZ_W_SAW,   0,  9, 56,
        18, 56,  8, 44, 62, 36, 68, 36,
         8, 34, 84, 38, 60,
         0,  0,
        CZ_VIB_TRI, 40,  4, 64,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,   8, 46, 22, 24, 52, 58),

    /* C62: Classic 1984 Retro Pop Keys */
    CZP("RETRO POP",   CZ_LINE_12, CZ_W_SPL, CZ_W_DBL, CZ_W_SQR, CZ_W_DBL,  12,  6, 40,
        22, 68,  0, 32, 30, 24, 80, 32,
         0, 52, 32, 26, 74,
         0,  0,
        CZ_VIB_TRI, 42,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_II,  12, 46, 24, 18, 44, 54),

    /* C63: Clean Neutral CZ Phase Distortion Init */
    CZP("INIT CZ PD",  CZ_LINE_1,  CZ_W_SAW, CZ_W_SAW, CZ_W_SAW, CZ_W_SAW,   0,  0, 50,
        35, 45,  0, 40, 50, 25, 50, 30,
         0, 30, 85, 25, 60,
         0,  0,
        CZ_VIB_TRI, 42,  0, 50,
        CZ_VMODE_POLY8,  0, CZ_CHR_OFF,  0, 45, 25,  0, 40, 30)
};

#undef CZP
