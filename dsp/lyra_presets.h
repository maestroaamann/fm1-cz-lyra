/* SPDX-License-Identifier: MPL-2.0 */
/* 64 distinct factory presets for LYRA-KS in CZ-LYRA (L00..L63; plus U00..U63 user slots).
 * Covers guitars, harps, world strings, mallets, keys, bowed strings, basses, and lush pads. */
#pragma once
#include "lyra_dsp.h"

/* Compact readable macro:
 * LP(name, cat, exc,pos,etone,dec,dmp,stf,body,rel,  vm,vr,vd,spr,vt,
 *    cm,cd,cr,cx,  dt,df,dn,dx,  rs,rd,rm,rx) */
#define LP(nm, ct, ex,po,et,dc,dm,st,bd,rl, vm,vr,vd,sp,vt, \
           cm,cd,cr,cx, dt,df,dn,dx, rs,rd,rm,rx) \
    { nm, ct, ex,po,et,dc,dm,st,bd,rl, vm,vr,vd,sp,vt, \
      cm,cd,cr,cx, dt,df,dn,dx, rs,rd,rm,rx, {0, 0} }

static const lyra_preset_t LYRA_FACTORY[LYRA_NFACTORY] = {
    /* ================= L00 - L34: CLASSIC LYRA-KS COLLECTION ================= */
    LP("NYLON HARP",  KS_CAT_HARP,
       KS_EXC_FINGER, 42, 68, 72, 34,  6, 52, 92,   KS_MODE_POLY6, 38,  0, 60, 75,
       KS_CHR_SILK,   52, 26, 46,   36, 22, 62, 16,   64, 38, 42, 46),

    LP("12-STR FOLK", KS_CAT_PLUCK,
       KS_EXC_PICK,   22, 82, 66, 26, 12, 58, 68,   KS_MODE_12STR, 40,  0, 70, 80,
       KS_CHR_JUNO,   56, 34, 48,   28, 18, 68, 12,   48, 44, 30, 32),

    LP("SILK CLOUD",  KS_CAT_PAD,
       KS_EXC_FINGER, 52, 56, 84, 40, 14, 48, 96,   KS_MODE_POLY6, 28, 12, 85, 65,
       KS_CHR_HALO,   78, 22, 76,   58, 48, 46, 42,   88, 34, 78, 72),

    LP("KALIMBA DLY", KS_CAT_MALLET,
       KS_EXC_MALLET, 58, 72, 54, 42, 26, 76, 88,   KS_MODE_POLY6, 40,  0, 55, 78,
       KS_CHR_SILK,   36, 24, 28,   44, 44, 58, 38,   54, 42, 36, 34),

    LP("BOWED CELLO", KS_CAT_BOWED,
       KS_EXC_BOW,    26, 54, 78, 46,  8, 72, 42,   KS_MODE_POLY6, 48, 26, 40, 65,
       KS_CHR_SILK,   44, 28, 36,   30, 16, 52, 10,   68, 46, 38, 48),

    LP("KOTO SILK",   KS_CAT_WORLD,
       KS_EXC_METAL,  14, 88, 62, 22, 44, 44, 82,   KS_MODE_POLY6, 44, 10, 65, 85,
       KS_CHR_SILK,   40, 22, 30,   42, 28, 66, 22,   58, 32, 34, 38),

    LP("JAZZ GUITAR", KS_CAT_PLUCK,
       KS_EXC_FINGER, 56, 48, 58, 56,  4, 78, 44,   KS_MODE_POLY6, 42,  0, 35, 82,
       KS_CHR_JUNO,   42, 28, 34,   34, 20, 44, 16,   44, 58, 24, 32),

    LP("HARPSICHORD", KS_CAT_KEYS,
       KS_EXC_METAL,  10, 96, 58, 12, 24, 36, 22,   KS_MODE_POLY6, 40,  0, 50, 35,
       KS_CHR_SILK,   24, 20, 16,   20, 10, 72,  0,   46, 34, 20, 28),

    LP("UPRIGHT BS",  KS_CAT_BASS,
       KS_EXC_FINGER, 50, 42, 54, 64,  4, 88, 28,   KS_MODE_MONO,  36,  0,  0, 75,
       KS_CHR_SILK,   20, 20,  0,   24, 12, 40,  0,   34, 68, 12, 18),

    LP("SANTOOR DLY", KS_CAT_WORLD,
       KS_EXC_MALLET, 24, 86, 68, 20, 32, 50, 92,   KS_MODE_12STR, 40,  0, 75, 85,
       KS_CHR_SILK,   48, 26, 36,   48, 52, 58, 46,   64, 36, 40, 42),

    LP("AEOLIAN PAD", KS_CAT_PAD,
       KS_EXC_BREATH, 48, 62, 88, 36, 18, 42, 92,   KS_MODE_POLY6, 24, 18, 90, 55,
       KS_CHR_HALO,   84, 18, 82,   66, 54, 44, 38,   92, 28, 84, 78),

    LP("MARIMBA WOD", KS_CAT_MALLET,
       KS_EXC_MALLET, 64, 52, 40, 62, 16, 86, 74,   KS_MODE_POLY6, 40,  0, 50, 84,
       KS_CHR_SILK,   30, 22, 18,   32, 20, 50, 14,   48, 54, 24, 30),

    LP("SITAR DRONE", KS_CAT_WORLD,
       KS_EXC_METAL,   6, 92, 76, 18, 72, 46, 88,   KS_MODE_12STR, 46, 18, 65, 80,
       KS_CHR_ENSEM,  54, 30, 42,   54, 40, 54, 28,   66, 36, 48, 44),

    LP("CLAVICHORD",  KS_CAT_KEYS,
       KS_EXC_PICK,   14, 84, 48, 28, 34, 48, 18,   KS_MODE_POLY6, 40,  0, 40, 95,
       KS_CHR_JUNO,   46, 42, 32,   26, 18, 64, 10,   36, 46, 20, 22),

    LP("CRYSTAL BEL", KS_CAT_MALLET,
       KS_EXC_METAL,  18, 94, 80, 10, 86, 24, 98,   KS_MODE_POLY6, 34,  0, 80, 80,
       KS_CHR_HALO,   72, 24, 62,   52, 44, 68, 36,   84, 20, 68, 62),

    LP("SOLO VIOLIN", KS_CAT_BOWED,
       KS_EXC_BOW,    20, 74, 72, 32, 10, 56, 36,   KS_MODE_MONO,  58, 36, 20, 72,
       KS_CHR_SILK,   36, 26, 28,   36, 18, 56, 12,   66, 40, 34, 48),

    LP("MANDOLIN",    KS_CAT_WORLD,
       KS_EXC_PICK,   16, 90, 52, 24, 20, 54, 64,   KS_MODE_12STR, 44,  0, 60, 82,
       KS_CHR_SILK,   34, 28, 24,   22, 26, 66, 24,   48, 40, 26, 34),

    LP("DUB GUITAR",  KS_CAT_PLUCK,
       KS_EXC_FINGER, 34, 64, 36, 52,  8, 62, 16,   KS_MODE_POLY6, 40,  0, 55, 80,
       KS_CHR_JUNO,   50, 32, 38,   64, 72, 34, 62,   60, 56, 44, 36),

    LP("DREAM HARP",  KS_CAT_HARP,
       KS_EXC_FINGER, 46, 74, 82, 26, 10, 48, 98,   KS_MODE_POLY6, 32,  6, 85, 76,
       KS_CHR_ENSEM,  76, 28, 74,   48, 36, 58, 28,   86, 30, 72, 68),

    LP("SLAP PLUCK",  KS_CAT_BASS,
       KS_EXC_PICK,   18, 86, 46, 40, 18, 64, 24,   KS_MODE_MONO,  40,  0,  0, 94,
       KS_CHR_JUNO,   34, 36, 22,   24, 16, 58,  0,   32, 54, 16, 18),

    LP("CELESTA BOX", KS_CAT_KEYS,
       KS_EXC_MALLET, 30, 88, 64, 18, 62, 32, 94,   KS_MODE_POLY6, 36,  0, 70, 74,
       KS_CHR_SILK,   58, 24, 48,   40, 32, 64, 26,   72, 28, 52, 52),

    LP("AMBIENT BOW", KS_CAT_PAD,
       KS_EXC_BOW,    38, 58, 90, 42, 12, 60, 84,   KS_MODE_POLY6, 30, 20, 85, 50,
       KS_CHR_ENSEM,  82, 24, 78,   60, 46, 42, 34,   90, 36, 80, 74),

    LP("BANJO TWANG", KS_CAT_WORLD,
       KS_EXC_PICK,    8, 94, 44, 20, 38, 42, 48,   KS_MODE_POLY6, 40,  0, 45, 86,
       KS_CHR_SILK,   20, 20, 10,   20, 12, 68,  0,   36, 44, 18, 22),

    LP("VIBRAPHONE",  KS_CAT_MALLET,
       KS_EXC_MALLET, 52, 66, 74, 36, 46, 44, 88,   KS_MODE_POLY6, 56, 32, 65, 78,
       KS_CHR_SILK,   54, 32, 44,   38, 24, 60, 18,   62, 36, 42, 46),

    LP("LUTE 1600",   KS_CAT_WORLD,
       KS_EXC_FINGER, 38, 60, 56, 46,  8, 74, 62,   KS_MODE_12STR, 40,  0, 50, 76,
       KS_CHR_SILK,   28, 22, 18,   26, 16, 50,  8,   56, 50, 26, 38),

    LP("ICE PIZZ",    KS_CAT_HARP,
       KS_EXC_METAL,  28, 90, 62, 14, 78, 22, 92,   KS_MODE_POLY6, 36,  0, 80, 82,
       KS_CHR_HALO,   76, 26, 68,   56, 50, 64, 42,   84, 22, 74, 64),

    LP("80S CLEAN",   KS_CAT_PLUCK,
       KS_EXC_PICK,   26, 78, 68, 30, 10, 54, 62,   KS_MODE_POLY6, 40,  0, 75, 82,
       KS_CHR_JUNO,   76, 38, 72,   46, 40, 56, 36,   64, 40, 46, 44),

    LP("ERHU SONG",   KS_CAT_BOWED,
       KS_EXC_BOW,    16, 80, 74, 26, 22, 46, 34,   KS_MODE_MONO,  62, 44, 15, 75,
       KS_CHR_SILK,   40, 28, 30,   44, 30, 54, 22,   70, 38, 42, 50),

    LP("STEEL DRUM",  KS_CAT_MALLET,
       KS_EXC_METAL,  34, 86, 52, 26, 82, 50, 80,   KS_MODE_POLY6, 44, 12, 65, 88,
       KS_CHR_SILK,   44, 30, 34,   34, 28, 64, 22,   54, 36, 32, 36),

    LP("SPACE ZITHR", KS_CAT_PAD,
       KS_EXC_METAL,  20, 84, 82, 24, 54, 36, 96,   KS_MODE_12STR, 32, 14, 90, 75,
       KS_CHR_HALO,   88, 20, 82,   68, 64, 52, 54,   90, 26, 82, 72),

    LP("UKULELE",     KS_CAT_PLUCK,
       KS_EXC_FINGER, 46, 74, 46, 38, 10, 68, 56,   KS_MODE_POLY6, 40,  0, 45, 78,
       KS_CHR_SILK,   30, 24, 20,   24, 14, 62,  8,   40, 48, 22, 26),

    LP("MUTED FUNK",  KS_CAT_PLUCK,
       KS_EXC_PICK,   20, 78, 28, 58, 12, 56, 10,   KS_MODE_POLY6, 40,  0, 40, 92,
       KS_CHR_JUNO,   48, 36, 36,   30, 22, 58, 18,   34, 52, 20, 20),

    LP("GLASS BOW",   KS_CAT_BOWED,
       KS_EXC_BOW,    44, 72, 88, 20, 68, 30, 90,   KS_MODE_POLY6, 30, 16, 85, 60,
       KS_CHR_HALO,   74, 22, 70,   54, 44, 56, 34,   88, 24, 76, 70),

    LP("SUB PLUCK",   KS_CAT_BASS,
       KS_EXC_MALLET, 56, 34, 66, 68,  2, 92, 40,   KS_MODE_MONO,  30,  0,  0, 70,
       KS_CHR_SILK,   24, 20, 12,   30, 14, 38,  0,   38, 70, 14, 20),

    LP("ANGEL CHOIR", KS_CAT_PAD,
       KS_EXC_BREATH, 54, 66, 92, 34, 14, 54, 94,   KS_MODE_POLY6, 28, 22, 95, 50,
       KS_CHR_ENSEM,  86, 26, 84,   56, 40, 46, 30,   94, 30, 86, 80),

    /* ================= L35 - L63: EXPANDED 29 NEW STUDIO & WORLD PRESETS ================= */

    /* L35: Intimate Concert Classical Nylon Guitar */
    LP("CLASSICAL G", KS_CAT_PLUCK,
       KS_EXC_FINGER, 44, 64, 66, 42,  6, 76, 64,   KS_MODE_POLY6, 38,  0, 48, 84,
       KS_CHR_SILK,   24, 20, 12,   26, 14, 54,  0,   46, 52, 20, 24),

    /* L36: Rich Steel-String Acoustic Dreadnought */
    LP("STEEL DREAD", KS_CAT_PLUCK,
       KS_EXC_PICK,   28, 84, 68, 28, 12, 68, 66,   KS_MODE_POLY6, 40,  0, 52, 86,
       KS_CHR_SILK,   28, 22, 16,   24, 14, 62,  0,   44, 46, 20, 22),

    /* L37: Bright Bridge-Plucked Spanish Flamenco Guitar */
    LP("FLAMENCO GT", KS_CAT_PLUCK,
       KS_EXC_PICK,   14, 90, 56, 32, 16, 66, 54,   KS_MODE_POLY6, 40,  0, 44, 90,
       KS_CHR_SILK,   22, 20,  8,   22, 12, 64,  0,   42, 48, 18, 22),

    /* L38: Sparkling Clean Studio Strat Guitar */
    LP("CLEAN STRAT", KS_CAT_PLUCK,
       KS_EXC_PICK,   24, 82, 64, 30, 10, 46, 58,   KS_MODE_POLY6, 40,  0, 54, 86,
       KS_CHR_JUNO,   42, 30, 26,   32, 20, 58, 12,   48, 42, 24, 26),

    /* L39: Vintage Twangy Surf Spring Guitar */
    LP("SURF SPRING", KS_CAT_PLUCK,
       KS_EXC_PICK,   12, 92, 62, 22, 18, 44, 56,   KS_MODE_POLY6, 42,  8, 56, 88,
       KS_CHR_SILK,   24, 20,  0,   28, 18, 68, 10,   64, 28, 36, 54),

    /* L40: Crystalline Celtic Lever Harp */
    LP("CELTIC HARP", KS_CAT_HARP,
       KS_EXC_FINGER, 36, 76, 78, 28, 10, 56, 94,   KS_MODE_POLY6, 36,  0, 68, 80,
       KS_CHR_SILK,   44, 24, 34,   34, 20, 60, 10,   60, 38, 34, 36),

    /* L41: Bright Folk Paraguayan Harp */
    LP("PARAGUAY HP", KS_CAT_HARP,
       KS_EXC_PICK,   30, 84, 74, 24, 14, 52, 90,   KS_MODE_POLY6, 38,  0, 66, 82,
       KS_CHR_SILK,   36, 22, 24,   36, 24, 62, 18,   52, 40, 28, 30),

    /* L42: Greek Double-Course Bouzouki */
    LP("BOUZOUKI",    KS_CAT_WORLD,
       KS_EXC_METAL,  18, 90, 64, 22, 26, 54, 72,   KS_MODE_12STR, 42,  0, 64, 86,
       KS_CHR_SILK,   30, 24, 18,   28, 18, 66, 12,   48, 40, 24, 26),

    /* L43: Warm Dark Fretless Middle-Eastern Oud */
    LP("OUD ARABIC",  KS_CAT_WORLD,
       KS_EXC_FINGER, 48, 56, 58, 52,  6, 84, 58,   KS_MODE_12STR, 38,  0, 46, 84,
       KS_CHR_SILK,   22, 20,  8,   24, 14, 46,  0,   46, 56, 20, 26),

    /* L44: Lively High-Register Andean Charango */
    LP("CHARANGO",    KS_CAT_WORLD,
       KS_EXC_PICK,   20, 88, 52, 28, 18, 62, 64,   KS_MODE_12STR, 44,  0, 62, 84,
       KS_CHR_SILK,   28, 22, 16,   26, 16, 66, 10,   44, 44, 22, 26),

    /* L45: Snappy Percussive Japanese Shamisen */
    LP("SHAMISEN",    KS_CAT_WORLD,
       KS_EXC_PICK,   10, 94, 42, 34, 32, 58, 36,   KS_MODE_POLY6, 40,  0, 38, 92,
       KS_CHR_SILK,   18, 20,  0,   20, 12, 64,  0,   36, 48, 14, 18),

    /* L46: Sweeping Chinese Guzheng Zither */
    LP("GUZHENG",     KS_CAT_WORLD,
       KS_EXC_METAL,  22, 86, 76, 20, 36, 52, 92,   KS_MODE_POLY6, 42,  8, 72, 84,
       KS_CHR_SILK,   42, 22, 28,   38, 24, 62, 16,   58, 36, 32, 34),

    /* L47: Crisp Folk Balalaika */
    LP("BALALAIKA",   KS_CAT_WORLD,
       KS_EXC_PICK,   16, 88, 48, 30, 22, 60, 50,   KS_MODE_POLY6, 40,  0, 48, 86,
       KS_CHR_SILK,   24, 22, 12,   24, 14, 64,  0,   40, 46, 18, 22),

    /* L48: Eastern European Hammered Cimbalom */
    LP("CIMBALOM",    KS_CAT_WORLD,
       KS_EXC_MALLET, 26, 84, 72, 24, 28, 64, 90,   KS_MODE_12STR, 40,  0, 72, 86,
       KS_CHR_SILK,   36, 24, 22,   34, 22, 60, 14,   54, 40, 28, 30),

    /* L49: Dry Studio Concert Rosewood Marimba */
    LP("ROSEWOOD MB", KS_CAT_MALLET,
       KS_EXC_MALLET, 62, 56, 44, 58, 14, 88, 76,   KS_MODE_POLY6, 38,  0, 48, 86,
       KS_CHR_SILK,   20, 20,  0,   24, 12, 48,  0,   38, 56, 14, 16),

    /* L50: Crisp Orchestral Xylophone */
    LP("XYLOPHONE",   KS_CAT_MALLET,
       KS_EXC_MALLET, 32, 92, 30, 44, 28, 70, 62,   KS_MODE_POLY6, 40,  0, 46, 90,
       KS_CHR_SILK,   18, 20,  0,   20, 10, 66,  0,   34, 48, 12, 16),

    /* L51: Intimate Dry African Mbira Thumb Piano */
    LP("MBIRA THUMB", KS_CAT_MALLET,
       KS_EXC_MALLET, 52, 74, 56, 38, 30, 78, 84,   KS_MODE_POLY6, 38,  0, 50, 84,
       KS_CHR_SILK,   24, 22, 12,   26, 14, 58,  0,   40, 48, 18, 20),

    /* L52: Orchestral Tubular Chime Bell */
    LP("TUBULAR CHM", KS_CAT_MALLET,
       KS_EXC_METAL,  20, 92, 84, 12, 84, 28, 96,   KS_MODE_POLY6, 34,  0, 76, 82,
       KS_CHR_SILK,   48, 22, 32,   40, 26, 66, 14,   72, 26, 48, 44),

    /* L53: Delicate Antique Steel-Comb Music Box */
    LP("MUSIC BOX",   KS_CAT_KEYS,
       KS_EXC_METAL,  24, 96, 66, 14, 68, 24, 96,   KS_MODE_POLY6, 36,  0, 64, 72,
       KS_CHR_SILK,   42, 22, 26,   34, 22, 68, 12,   62, 28, 38, 36),

    /* L54: Felt-Hammered Piano-Harp Hybrid */
    LP("PIANO HARP",  KS_CAT_KEYS,
       KS_EXC_MALLET, 40, 72, 74, 34, 18, 66, 62,   KS_MODE_POLY6, 38,  0, 56, 88,
       KS_CHR_SILK,   32, 22, 20,   28, 16, 56,  0,   50, 44, 24, 26),

    /* L55: Crisp Baroque Spinet Harpsichord */
    LP("SPINET KEYS", KS_CAT_KEYS,
       KS_EXC_METAL,  14, 92, 52, 18, 26, 46, 20,   KS_MODE_POLY6, 40,  0, 46, 42,
       KS_CHR_SILK,   20, 20,  8,   22, 10, 68,  0,   40, 38, 16, 22),

    /* L56: Funky Muted Karplus-Strong Clavinet */
    LP("CLAVINET KS", KS_CAT_KEYS,
       KS_EXC_PICK,   12, 90, 44, 32, 30, 50, 14,   KS_MODE_POLY6, 40,  0, 36, 96,
       KS_CHR_JUNO,   34, 34, 16,   22, 14, 64,  0,   30, 50, 14, 12),

    /* L57: Tight Woody Double-Bass Jazz Pizzicato */
    LP("JAZZ PIZZ",   KS_CAT_BASS,
       KS_EXC_FINGER, 54, 46, 46, 60,  4, 90, 24,   KS_MODE_POLY6, 36,  0, 20, 86,
       KS_CHR_SILK,   18, 20,  0,   20, 10, 40,  0,   30, 66, 10, 14),

    /* L58: Warm Singing Fretless Finger Bass */
    LP("FRETLESS BS", KS_CAT_BASS,
       KS_EXC_FINGER, 46, 54, 72, 54,  6, 82, 46,   KS_MODE_MONO,  46, 16, 10, 80,
       KS_CHR_JUNO,   44, 28, 28,   28, 14, 48,  0,   40, 56, 20, 20),

    /* L59: Expressive Chamber Bowed Viola */
    LP("CHAMBER VLA", KS_CAT_BOWED,
       KS_EXC_BOW,    24, 64, 76, 40, 10, 68, 40,   KS_MODE_POLY6, 50, 28, 44, 70,
       KS_CHR_SILK,   38, 26, 28,   30, 14, 52,  0,   60, 44, 30, 36),

    /* L60: Continuous Bowed Concert Harp Texture */
    LP("BOWED HARP",  KS_CAT_BOWED,
       KS_EXC_BOW,    42, 68, 86, 32, 16, 56, 82,   KS_MODE_POLY6, 34, 16, 78, 62,
       KS_CHR_ENSEM,  66, 24, 58,   48, 34, 50, 22,   78, 34, 60, 54),

    /* L61: Airy Wooden Breath Flute-String Hybrid */
    LP("BREATH FLUT", KS_CAT_BOWED,
       KS_EXC_BREATH, 50, 62, 74, 44,  8, 66, 48,   KS_MODE_POLY6, 44, 18, 52, 68,
       KS_CHR_SILK,   36, 24, 24,   34, 20, 52, 12,   58, 42, 30, 36),

    /* L62: Celestial Starlight Halo String Pad */
    LP("STARLIGHT",   KS_CAT_PAD,
       KS_EXC_FINGER, 44, 70, 88, 28, 26, 44, 96,   KS_MODE_12STR, 28, 12, 92, 66,
       KS_CHR_HALO,   84, 20, 78,   62, 48, 54, 36,   90, 26, 82, 72),

    /* L63: Clean Neutral Acoustic Karplus-Strong Starting Point */
    LP("INIT PLUCK",  KS_CAT_PLUCK,
       KS_EXC_PICK,   30, 78, 62, 28,  0, 40, 72,   KS_MODE_POLY6, 40,  0, 40, 75,
       KS_CHR_SILK,   40, 25,  0,   40, 30, 60,  0,   50, 40, 30,  0)
};

#undef LP
