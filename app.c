/* SPDX-License-Identifier: MPL-2.0 */
/* CZ-LYRA: Dual-Engine Synthesizer for M-VAVE FM-1 combining:
 *   - Engine 0: CZ-PHASE (1984 Casio CZ 8-voice Phase Distortion, 64 factory + 64 user slots)
 *   - Engine 1: LYRA-KS  (6-voice Karplus-Strong strings + lush Chorus/Delay/Reverb, 36 factory + 64 user slots)
 * Press SEQ at any time to switch engines instantaneously — complete with dedicated
 * Casio CZ sage-green LCD + live PD oscilloscope AND LYRA-KS espresso-and-gold 6-string harp UI! */

#include "fastmath.h"
#include "cz_dsp.h"
#include "cz_presets.h"
#include "lyra_dsp.h"
#include "lyra_presets.h"

/* ------------------------------------------- Engine 0: Casio CZ-101 Palette --- */
#define CZ_CHASSIS  RGB(20, 22, 26)
#define CZ_BEZEL    RGB(42, 46, 54)
#define CZ_CARD     RGB(30, 34, 40)
#define CZ_CARD_HI  RGB(46, 52, 62)
#define CZ_BORDER   RGB(66, 72, 82)
#define CZ_LCD_BG   RGB(142, 174, 118)
#define CZ_LCD_SH   RGB(116, 146, 94)
#define CZ_LCD_FG   RGB(14, 28, 14)
#define CZ_SCP_BG   RGB(14, 28, 18)
#define CZ_SCP_GRD  RGB(28, 52, 34)
#define CZ_SCP_WAV  RGB(148, 236, 134)
#define CZ_TEAL     RGB(44, 198, 188)
#define CZ_CORAL    RGB(238, 96, 68)
#define CZ_YELLOW   RGB(240, 204, 68)
#define CZ_SKY      RGB(92, 178, 244)
#define CZ_PINK     RGB(224, 112, 184)
#define CZ_SILVER   RGB(214, 222, 232)
#define CZ_MUTED    RGB(132, 140, 152)
#define CZ_DIM      RGB(76, 82, 94)

/* ------------------------------------------- Engine 1: LYRA-KS Acoustic Palette */
#define LY_BG       RGB(16, 13, 11)
#define LY_WELL     RGB(10, 8, 7)
#define LY_CARD     RGB(28, 23, 19)
#define LY_CARD_HI  RGB(48, 38, 26)
#define LY_BORDER   RGB(64, 52, 40)
#define LY_GOLD     RGB(246, 186, 72)
#define LY_AMBER    RGB(255, 138, 56)
#define LY_EMERALD  RGB(84, 228, 152)
#define LY_SKY      RGB(98, 196, 255)
#define LY_VIOLET   RGB(186, 138, 255)
#define LY_CREAM    RGB(245, 238, 224)
#define LY_MUTED    RGB(152, 138, 120)
#define LY_DIM      RGB(82, 72, 62)

/* -------------------------------------------------------- flash persistence --- */
#define ENG_CZ        0u
#define ENG_LYRA      1u

#define CZL_SET_MAGIC 0x434C3031u        /* "CL01" */
#define CZU_MAGIC     0x435A5532u        /* "CZU2" */
#define LYU_MAGIC     0x4C595532u        /* "LYU2" */

#define CZ_TOTAL      (CZ_NFACTORY + CZ_NUSER)     /* 64 + 64 = 128 slots */
#define LY_NUSER      64u
#define LY_TOTAL      (LYRA_NFACTORY + LY_NUSER)   /* 36 + 64 = 100 slots */

typedef struct {
    uint32_t magic;
    uint8_t  engine;                     /* 0=CZ-PHASE, 1=LYRA-KS */
    int8_t   octave;                     /* -2 .. +2 */
    uint8_t  cz_slot;                    /* 0..127 */
    uint8_t  ly_slot;                    /* 0..99 */
    uint8_t  midi_ch;                    /* 0=OMNI, 1..16 */
    uint8_t  vel_curve;                  /* 0=SOFT, 1=NORM, 2=HARD */
    uint8_t  bend_range;                 /* 1..12 */
    uint8_t  prs_dest;                   /* 0=OFF, 1=DCW, 2=VIB, 3=BOTH */
    uint8_t  ble_off;                    /* 0=ON, 1=OFF */
    uint8_t  rsv[3];
} czl_settings_t;

typedef struct {
    uint32_t    magic;
    uint32_t    version;
    uint32_t    count;
    uint32_t    rsv;
    cz_preset_t p[CZ_NUSER];             /* 64 x 48 B + 16 B = 3088 B <= 3840 B */
} cz_user_store_t;

typedef struct {
    uint32_t      magic;
    uint32_t      version;
    uint32_t      count;
    uint32_t      rsv;
    lyra_preset_t p[LY_NUSER];           /* 64 x 40 B + 16 B = 2576 B <= 3840 B */
} ly_user_store_t;

_Static_assert(sizeof(cz_user_store_t) <= PLAT_STORE_MAX, "cz_user_store_t fits in store object");
_Static_assert(sizeof(ly_user_store_t) <= PLAT_STORE_MAX, "ly_user_store_t fits in store object");

static czl_settings_t  set;
static cz_user_store_t cz_user PLAT_POOL;
static ly_user_store_t ly_user PLAT_POOL;

/* Active working presets & compare copies for BOTH engines */
static cz_preset_t   cz_edit, cz_saved;
static lyra_preset_t ly_edit, ly_saved;

static uint8_t dirty;
static uint8_t comparing;
static uint8_t save_mode;
static uint8_t save_slot;                /* 0..63 user slot in current engine */
static uint8_t save_name_idx;

/* ----------------------------------------------------- CZ-PHASE pages --- */
enum {
    CZP_HOME = 0, CZP_DCO1, CZP_DCO2, CZP_DCW1, CZP_DCW2,
    CZP_DCA1, CZP_DCA2, CZP_FX1, CZP_FX2, CZP_VIB, CZP_GLO, CZP_COUNT
};
static const char *const CZP_NAME[CZP_COUNT] = {
    "HOME", "DCO 1/2", "DCO 2/2", "DCW 1/2", "DCW 2/2",
    "DCA 1/2", "DCA 2/2", "EFX 1/2", "EFX 2/2", "VIBRATO", "GLOBAL"
};
static const char *const CZ_WAVE_STR[8]  = { "SAW", "SQR", "PLS", "DBL", "SPL", "RSW", "RTR", "RTP" };
static const char *const CZ_LINE_STR[5]  = { "1", "1+1'", "1+2'", "RING", "NOIS" };
static const char *const CZ_VIB_STR[4]   = { "TRI", "UP", "DOWN", "SQR" };
static const char *const CZ_VM_STR[3]    = { "POLY 8", "UNI 4", "MONO" };
static const char *const CZ_CHR_STR[4]   = { "OFF", "CHR I", "CHR II", "ENSEM" };
static const char *const CZ_PRS_STR[4]   = { "OFF", "DCW", "VIB", "BOTH" };
static const char *const CZ_UNAMES[13]   = {
    "(KEEP)", "USER BRASS", "USER EP", "USER BASS", "USER BELL",
    "USER PAD", "USER LEAD", "USER STRNG", "USER FLUTE", "USER RING",
    "USER ORGAN", "USER SYNTH", "CZ PATCH"
};

/* ----------------------------------------------------- LYRA-KS pages --- */
enum {
    LYP_HOME = 0, LYP_STR1, LYP_STR2, LYP_CHORUS, LYP_DELAY, LYP_REVERB, LYP_MOD, LYP_GLO, LYP_COUNT
};
static const char *const LYP_NAME[LYP_COUNT] = {
    "HOME", "STRING 1/2", "STRING 2/2", "CHORUS", "DELAY", "REVERB", "VOICE/MOD", "GLOBAL"
};
static const char *const LY_CAT_STR[8]   = { "PLUCK", "HARP", "WORLD", "MALLET", "BOWED", "KEYS", "BASS", "PAD" };
static const char *const LY_EXC_STR[6]   = { "PICK", "FINGER", "MALLET", "METAL", "BOW", "BREATH" };
static const char *const LY_VM_STR[3]    = { "POLY 6", "12-STR", "MONO" };
static const char *const LY_CHR_STR[4]   = { "SILK", "JUNO", "ENSEM", "HALO" };
static const char *const LY_UNAMES[13]   = {
    "(KEEP)", "USER PLUCK", "USER HARP", "USER GUITR", "USER PAD",
    "USER BOWED", "USER BELL", "USER BASS", "USER KEYS", "USER CLOUD",
    "USER ECHO", "USER DREAM", "LYRA PATCH"
};

static const char *const VCURVE_STR[3]   = { "SOFT", "NORM", "HARD" };

static struct {
    uint8_t  page;
    uint8_t  redraw;
    uint32_t keys, btn;
    uint8_t  vel[NKEYS], prs[NKEYS];
    int32_t  key_note[NKEYS];
    uint32_t rec_t;
    uint32_t turned_at[4];
    char     msg[2][24];
    uint32_t msg_until;
    uint32_t cpu_pct;
    uint32_t anim_tick;
} ui;

static volatile uint32_t midi_rx_cnt;
static volatile uint8_t  midi_pc_pending;
static volatile uint8_t  midi_pc_val;
static volatile uint8_t  midi_cc_dirty;

/* --------------------------------------------------------- string helpers --- */
static void s_cat(char *d, const char *s)
{
    while (*d) d++;
    while (*s) *d++ = *s++;
    *d = 0;
}

static void s_copy(char *d, const char *s, uint32_t max)
{
    uint32_t i;
    for (i = 0; i + 1u < max && s && s[i]; i++) d[i] = s[i];
    d[i] = 0;
}

static void s_int(int32_t v, char *b)
{
    char t[12];
    int n = 0;
    uint32_t u = (uint32_t)(v < 0 ? -v : v);
    do t[n++] = (char)('0' + u % 10u);
    while ((u /= 10u) && n < 11);
    if (v < 0) *b++ = '-';
    while (n) *b++ = t[--n];
    *b = 0;
}

static void s_signed(int32_t v, char *b)
{
    if (v > 0) { *b++ = '+'; s_int(v, b); }
    else s_int(v, b);
}

static void s_cz_tag(uint32_t slot, char *b)
{
    uint32_t n = (slot < CZ_NFACTORY) ? slot : (slot - CZ_NFACTORY);
    b[0] = (slot < CZ_NFACTORY) ? 'C' : 'U';
    b[1] = (char)('0' + (n / 10u) % 10u);
    b[2] = (char)('0' + n % 10u);
    b[3] = 0;
}

static void s_ly_tag(uint32_t slot, char *b)
{
    uint32_t n = (slot < LYRA_NFACTORY) ? slot : (slot - LYRA_NFACTORY);
    b[0] = (slot < LYRA_NFACTORY) ? 'L' : 'U';
    b[1] = (char)('0' + (n / 10u) % 10u);
    b[2] = (char)('0' + n % 10u);
    b[3] = 0;
}

/* ----------------------------------------------------- preset sanitization --- */
static void sanitize_cz(cz_preset_t *p)
{
    p->name[11] = 0;
    if (p->line_mode > 4u) p->line_mode = 0u;
    if (p->dco1_w1 > 7u)   p->dco1_w1 = 0u;
    if (p->dco1_w2 > 7u)   p->dco1_w2 = 0u;
    if (p->dco2_w1 > 7u)   p->dco2_w1 = 0u;
    if (p->dco2_w2 > 7u)   p->dco2_w2 = 0u;
    if (p->dco2_semi < -12) p->dco2_semi = -12;
    if (p->dco2_semi > 24)  p->dco2_semi = 24;
    if (p->dco2_detune < -50) p->dco2_detune = -50;
    if (p->dco2_detune > 50)  p->dco2_detune = 50;
    if (p->dco2_mix > 100u) p->dco2_mix = 50u;
    if (p->dcw_base > 100u) p->dcw_base = 20u;
    if (p->dcw_env > 100u)  p->dcw_env = 60u;
    if (p->dcw_atk > 100u)  p->dcw_atk = 10u;
    if (p->dcw_dec > 100u)  p->dcw_dec = 40u;
    if (p->dcw_sus > 100u)  p->dcw_sus = 50u;
    if (p->dcw_rel > 100u)  p->dcw_rel = 30u;
    if (p->dcw_vel > 100u)  p->dcw_vel = 50u;
    if (p->dcw_kbd > 100u)  p->dcw_kbd = 40u;
    if (p->dca_atk > 100u)  p->dca_atk = 5u;
    if (p->dca_dec > 100u)  p->dca_dec = 35u;
    if (p->dca_sus > 100u)  p->dca_sus = 80u;
    if (p->dca_rel > 100u)  p->dca_rel = 30u;
    if (p->dca_vel > 100u)  p->dca_vel = 70u;
    if (p->pit_depth < -24) p->pit_depth = -24;
    if (p->pit_depth > 24)  p->pit_depth = 24;
    if (p->pit_time > 100u) p->pit_time = 20u;
    if (p->vib_wave > 3u)   p->vib_wave = 0u;
    if (p->vib_rate > 100u) p->vib_rate = 40u;
    if (p->vib_depth > 100u) p->vib_depth = 0u;
    if (p->vib_delay > 100u) p->vib_delay = 20u;
    if (p->voice_mode > 2u) p->voice_mode = 0u;
    if (p->glide > 100u)    p->glide = 0u;
    if (p->chorus > 3u)     p->chorus = 0u;
    if (p->dly_mix > 100u)  p->dly_mix = 0u;
    if (p->dly_time > 100u) p->dly_time = 45u;
    if (p->dly_fb > 100u)   p->dly_fb = 30u;
    if (p->rev_mix > 100u)  p->rev_mix = 20u;
    if (p->rev_size > 100u) p->rev_size = 50u;
    if (p->spread > 100u)   p->spread = 50u;
}

static void sanitize_lyra(lyra_preset_t *p)
{
    p->name[11] = 0;
    if (p->cat > 7u) p->cat = 0u;
    if (p->exc_type > 5u) p->exc_type = 0u;
    if (p->pick_pos > 100u) p->pick_pos = 30u;
    if (p->exc_tone > 100u) p->exc_tone = 70u;
    if (p->decay > 100u) p->decay = 75u;
    if (p->damp > 100u) p->damp = 30u;
    if (p->stiff > 100u) p->stiff = 10u;
    if (p->body > 100u) p->body = 45u;
    if (p->release > 100u) p->release = 70u;
    if (p->voice_mode > 2u) p->voice_mode = 0u;
    if (p->vib_rate > 100u) p->vib_rate = 35u;
    if (p->vib_depth > 100u) p->vib_depth = 0u;
    if (p->spread > 100u) p->spread = 60u;
    if (p->vel_tone > 100u) p->vel_tone = 70u;
    if (p->chr_mode > 3u) p->chr_mode = 0u;
    if (p->chr_depth > 100u) p->chr_depth = 40u;
    if (p->chr_rate > 100u) p->chr_rate = 30u;
    if (p->chr_mix > 100u) p->chr_mix = 35u;
    if (p->dly_time > 100u) p->dly_time = 45u;
    if (p->dly_fb > 100u) p->dly_fb = 30u;
    if (p->dly_tone > 100u) p->dly_tone = 50u;
    if (p->dly_mix > 100u) p->dly_mix = 15u;
    if (p->rev_size > 100u) p->rev_size = 55u;
    if (p->rev_damp > 100u) p->rev_damp = 45u;
    if (p->rev_mod > 100u) p->rev_mod = 35u;
    if (p->rev_mix > 100u) p->rev_mix = 25u;
}

static void init_user_banks(void)
{
    uint32_t i;
    cz_user.magic = CZU_MAGIC; cz_user.version = 1u; cz_user.count = CZ_NUSER; cz_user.rsv = 0u;
    for (i = 0; i < CZ_NUSER; i++) {
        cz_user.p[i] = CZ_FACTORY[0];
        cz_user.p[i].name[0]='C'; cz_user.p[i].name[1]='Z'; cz_user.p[i].name[2]=' ';
        cz_user.p[i].name[3]='U'; cz_user.p[i].name[4]=(char)('0'+(i/10u)%10u);
        cz_user.p[i].name[5]=(char)('0'+i%10u); cz_user.p[i].name[6]=0;
    }
    ly_user.magic = LYU_MAGIC; ly_user.version = 1u; ly_user.count = LY_NUSER; ly_user.rsv = 0u;
    for (i = 0; i < LY_NUSER; i++) {
        ly_user.p[i] = LYRA_FACTORY[0];
        ly_user.p[i].name[0]='L'; ly_user.p[i].name[1]='Y'; ly_user.p[i].name[2]=' ';
        ly_user.p[i].name[3]='U'; ly_user.p[i].name[4]=(char)('0'+(i/10u)%10u);
        ly_user.p[i].name[5]=(char)('0'+i%10u); ly_user.p[i].name[6]=0;
    }
}

static void settings_defaults(void)
{
    set.magic = CZL_SET_MAGIC;
    set.engine = ENG_CZ;
    set.octave = 0;
    set.cz_slot = 0u;
    set.ly_slot = 0u;
    set.midi_ch = 0u;
    set.vel_curve = 1u;
    set.bend_range = 2u;
    set.prs_dest = 1u;
    set.ble_off = 0u;
    set.rsv[0] = set.rsv[1] = set.rsv[2] = 0u;
}

static void load_cz_slot(uint32_t slot)
{
    if (slot >= CZ_TOTAL) slot = 0u;
    set.cz_slot = (uint8_t)slot;
    cz_edit = (slot < CZ_NFACTORY) ? CZ_FACTORY[slot] : cz_user.p[slot - CZ_NFACTORY];
    sanitize_cz(&cz_edit);
    cz_saved = cz_edit;
    dirty = 0u; comparing = 0u; save_mode = 0u;
    cz_dsp_set_preset(&cz_edit);
    ui.redraw = 1u;
}

static void load_ly_slot(uint32_t slot)
{
    if (slot >= LY_TOTAL) slot = 0u;
    set.ly_slot = (uint8_t)slot;
    ly_edit = (slot < LYRA_NFACTORY) ? LYRA_FACTORY[slot] : ly_user.p[slot - LYRA_NFACTORY];
    sanitize_lyra(&ly_edit);
    ly_saved = ly_edit;
    dirty = 0u; comparing = 0u; save_mode = 0u;
    lyra_dsp_set_preset(&ly_edit);
    ui.redraw = 1u;
}

static void switch_engine(uint8_t new_eng, int announce)
{
    uint32_t i;
    new_eng = (new_eng == ENG_LYRA) ? ENG_LYRA : ENG_CZ;
    /* Cleanly silence both engines & clear shared FX pool so zero bleed or click occurs */
    cz_dsp_demo_toggle(0);
    lyra_dsp_demo_toggle(0);
    cz_dsp_panic();
    lyra_dsp_panic();
    for (i = 0; i < NKEYS; i++) ui.key_note[i] = -1;

    set.engine = new_eng;
    ui.page = 0u;
    save_mode = 0u;
    comparing = 0u;
    dirty = 0u;
    if (new_eng == ENG_CZ) {
        cz_dsp_set_preset(&cz_edit);
        if (announce) app_say("CZ-PHASE", cz_edit.name);
    } else {
        lyra_dsp_set_preset(&ly_edit);
        if (announce) app_say("LYRA-KS", ly_edit.name);
    }
    plat_store_save(OBJ_SETTINGS, &set, sizeof set);
    ui.redraw = 1u;
}

static void store_load_all(void)
{
    if (plat_store_load(OBJ_SETTINGS, &set, sizeof set) != (int)sizeof set || set.magic != CZL_SET_MAGIC
        || set.engine > 1u || set.octave < -2 || set.octave > 2
        || set.cz_slot >= CZ_TOTAL || set.ly_slot >= LY_TOTAL || set.midi_ch > 16u
        || set.vel_curve > 2u || set.bend_range < 1u || set.bend_range > 12u
        || set.prs_dest > 3u || set.ble_off > 1u) {
        settings_defaults();
    }
    init_user_banks();
    if (plat_store_load(OBJ_CZ_USER, &cz_user, sizeof cz_user) != (int)sizeof cz_user
        || cz_user.magic != CZU_MAGIC || cz_user.count != CZ_NUSER) {
        cz_user.magic = CZU_MAGIC; cz_user.version = 1u; cz_user.count = CZ_NUSER; cz_user.rsv = 0u;
    }
    if (plat_store_load(OBJ_LYRA_USER, &ly_user, sizeof ly_user) != (int)sizeof ly_user
        || ly_user.magic != LYU_MAGIC || ly_user.count != LY_NUSER) {
        ly_user.magic = LYU_MAGIC; ly_user.version = 1u; ly_user.count = LY_NUSER; ly_user.rsv = 0u;
    }
}

int czl_ble_off(void) { return set.ble_off; }

/* ------------------------------------------------------------- MIDI input --- */
static void midi_in_poll(void)
{
    uint32_t pkt;
    int port;
    while (plat_midi_in(&pkt, &port)) {
        uint32_t st = (pkt >> 8) & 0xFFu;
        uint32_t d1 = (pkt >> 16) & 0x7Fu;
        uint32_t d2 = (pkt >> 24) & 0x7Fu;
        uint32_t cmd = st & 0xF0u;
        uint32_t ch = (st & 0x0Fu) + 1u;
        (void)port;

        if (st >= 0xF8u) continue;
        if (set.midi_ch != 0u && ch != set.midi_ch) continue;
        midi_rx_cnt++;

        if (set.engine == ENG_CZ) {
            if (cmd == 0x90u && d2 > 0u)      cz_dsp_note_on((int32_t)d1, (uint8_t)d2);
            else if (cmd == 0x80u || (cmd == 0x90u && d2 == 0u)) cz_dsp_note_off((int32_t)d1);
            else if (cmd == 0xA0u)            cz_dsp_poly_pressure((int32_t)d1, (uint8_t)d2);
            else if (cmd == 0xD0u)            cz_dsp_channel_pressure((uint8_t)d1);
            else if (cmd == 0xE0u)            cz_dsp_pitch_bend((int32_t)(d1 | (d2 << 7)) - 8192);
            else if (cmd == 0xC0u)            { midi_pc_val = (uint8_t)(d1 % CZ_TOTAL); midi_pc_pending = 1u; }
            else if (cmd == 0xB0u) {
                if (d1 == 1u)                 cz_dsp_mod_wheel((uint8_t)d2);
                else if (d1 == 64u)           cz_dsp_sustain(d2 >= 64u ? 1u : 0u);
                else if (d1 == 120u || d1 == 123u) cz_dsp_all_notes_off();
                else if (d1 == 74u)           { cz_edit.dcw_base = (uint8_t)((d2 * 100u) / 127u); cz_dsp_set_preset(&cz_edit); midi_cc_dirty = 1u; }
                else if (d1 == 91u)           { cz_edit.rev_mix  = (uint8_t)((d2 * 100u) / 127u); cz_dsp_set_preset(&cz_edit); midi_cc_dirty = 1u; }
            }
        } else {
            if (cmd == 0x90u && d2 > 0u)      lyra_dsp_note_on((int32_t)d1, (uint8_t)d2);
            else if (cmd == 0x80u || (cmd == 0x90u && d2 == 0u)) lyra_dsp_note_off((int32_t)d1);
            else if (cmd == 0xA0u)            lyra_dsp_poly_pressure((int32_t)d1, (uint8_t)d2);
            else if (cmd == 0xD0u)            lyra_dsp_channel_pressure((uint8_t)d1);
            else if (cmd == 0xE0u)            lyra_dsp_pitch_bend((int32_t)(d1 | (d2 << 7)) - 8192);
            else if (cmd == 0xC0u)            { midi_pc_val = (uint8_t)(d1 % LY_TOTAL); midi_pc_pending = 1u; }
            else if (cmd == 0xB0u) {
                if (d1 == 1u)                 lyra_dsp_mod_wheel((uint8_t)d2);
                else if (d1 == 64u)           lyra_dsp_sustain(d2 >= 64u ? 1u : 0u);
                else if (d1 == 120u || d1 == 123u) lyra_dsp_all_notes_off();
                else if (d1 == 74u)           { ly_edit.damp    = (uint8_t)((d2 * 100u) / 127u); lyra_dsp_set_preset(&ly_edit); midi_cc_dirty = 1u; }
                else if (d1 == 91u)           { ly_edit.rev_mix = (uint8_t)((d2 * 100u) / 127u); lyra_dsp_set_preset(&ly_edit); midi_cc_dirty = 1u; }
            }
        }
    }
}

/* ----------------------------------------------------- lifecycle callbacks --- */
void app_init(void)
{
    uint32_t i;
    cz_dsp_init();
    lyra_dsp_init();
    store_load_all();
    cz_dsp_set_global(set.bend_range, set.vel_curve, set.prs_dest);
    lyra_dsp_set_global(set.bend_range, set.vel_curve);
    load_cz_slot(set.cz_slot);
    load_ly_slot(set.ly_slot);
    if (set.engine == ENG_CZ) cz_dsp_set_preset(&cz_edit);
    else                      lyra_dsp_set_preset(&ly_edit);
    for (i = 0; i < NKEYS; i++) ui.key_note[i] = -1;
}

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    midi_in_poll();
    if (set.engine == ENG_CZ) cz_dsp_render(lr, n, master_q12);
    else                      lyra_dsp_render(lr, n, master_q12);
}

void app_panic(void)
{
    uint32_t i;
    for (i = 0; i < NKEYS; i++) ui.key_note[i] = -1;
    cz_dsp_panic();
    lyra_dsp_panic();
}

void app_say(const char *a, const char *b)
{
    char t[48];
    s_copy(ui.msg[0], a ? a : "", 24u);
    s_copy(ui.msg[1], b ? b : "", 24u);
    ui.msg_until = plat_ms() + 1150u;
    ui.redraw = 1u;
    if (ann_on()) {
        t[0] = 0;
        s_cat(t, ui.msg[0]);
        if (ui.msg[1][0]) { s_cat(t, " "); s_cat(t, ui.msg[1]); }
        ann_say(t, 0, ANN_NOW);
    }
}

static void speak(void)
{
    if (ann_on() && ann_where()) {
        char t[96], tag[6];
        t[0] = 0;
        if (set.engine == ENG_CZ) {
            s_cz_tag(set.cz_slot, tag);
            s_cat(t, "CZ-PHASE "); s_cat(t, tag); s_cat(t, " "); s_cat(t, cz_edit.name);
        } else {
            s_ly_tag(set.ly_slot, tag);
            s_cat(t, "LYRA-KS "); s_cat(t, tag); s_cat(t, " "); s_cat(t, ly_edit.name);
        }
        ann_say(t, 0, ANN_NOW);
    }
    ann_tick(plat_ms());
}

/* ----------------------------------------------------- parameter helpers --- */
static int32_t adj_u8(uint8_t *p, int32_t d, int32_t lo, int32_t hi)
{
    int32_t v = clamp((int32_t)*p + d, lo, hi);
    *p = (uint8_t)v;
    return v;
}

static int32_t adj_i8(int8_t *p, int32_t d, int32_t lo, int32_t hi)
{
    int32_t v = clamp((int32_t)*p + d, lo, hi);
    *p = (int8_t)v;
    return v;
}

static void apply_cur(const char *lbl, const char *val)
{
    dirty = 1u;
    comparing = 0u;
    if (set.engine == ENG_CZ) cz_dsp_set_preset(&cz_edit);
    else                      lyra_dsp_set_preset(&ly_edit);
    app_say(lbl, val);
}

static void apply_cur_num(const char *lbl, int32_t val)
{
    char b[12];
    s_int(val, b);
    apply_cur(lbl, b);
}

static void turn_knob_cz(uint32_t k, int32_t d, int32_t step)
{
    int32_t v;
    char b[12];
    switch (ui.page) {
    case CZP_HOME:
        if (k == 0u)      { v = adj_u8(&cz_edit.dcw_base, step, 0, 100); apply_cur_num("DCW", v); }
        else if (k == 1u) { v = adj_u8(&cz_edit.dco1_w1,  d,    0, 7);   apply_cur("WAVE 1", CZ_WAVE_STR[v]); }
        else if (k == 2u) { v = adj_u8(&cz_edit.rev_mix,  step, 0, 100); apply_cur_num("REVERB", v); }
        else              { v = adj_u8(&cz_edit.chorus,   d,    0, 3);   apply_cur("CHORUS", CZ_CHR_STR[v]); }
        break;
    case CZP_DCO1:
        if (k == 0u)      { v = adj_u8(&cz_edit.line_mode,   d,    0, 4);   apply_cur("LINE", CZ_LINE_STR[v]); }
        else if (k == 1u) { v = adj_u8(&cz_edit.dco1_w1,     d,    0, 7);   apply_cur("DCO1 W1", CZ_WAVE_STR[v]); }
        else if (k == 2u) { v = adj_u8(&cz_edit.dco1_w2,     d,    0, 7);   apply_cur("DCO1 W2", CZ_WAVE_STR[v]); }
        else              { v = adj_i8(&cz_edit.dco2_detune, step, -50, 50); s_signed(v, b); apply_cur("DETUNE", b); }
        break;
    case CZP_DCO2:
        if (k == 0u)      { v = adj_u8(&cz_edit.dco2_w1,   d,    0, 7);   apply_cur("DCO2 W1", CZ_WAVE_STR[v]); }
        else if (k == 1u) { v = adj_u8(&cz_edit.dco2_w2,   d,    0, 7);   apply_cur("DCO2 W2", CZ_WAVE_STR[v]); }
        else if (k == 2u) { v = adj_i8(&cz_edit.dco2_semi, d,  -12, 24);  s_signed(v, b); apply_cur("SEMI 2", b); }
        else              { v = adj_u8(&cz_edit.dco2_mix,  step, 0, 100); apply_cur_num("MIX 2", v); }
        break;
    case CZP_DCW1:
        if (k == 0u)      { v = adj_u8(&cz_edit.dcw_base, step, 0, 100); apply_cur_num("DCW BASE", v); }
        else if (k == 1u) { v = adj_u8(&cz_edit.dcw_env,  step, 0, 100); apply_cur_num("DCW ENV", v); }
        else if (k == 2u) { v = adj_u8(&cz_edit.dcw_atk,  step, 0, 100); apply_cur_num("DCW ATK", v); }
        else              { v = adj_u8(&cz_edit.dcw_dec,  step, 0, 100); apply_cur_num("DCW DEC", v); }
        break;
    case CZP_DCW2:
        if (k == 0u)      { v = adj_u8(&cz_edit.dcw_sus, step, 0, 100); apply_cur_num("DCW SUS", v); }
        else if (k == 1u) { v = adj_u8(&cz_edit.dcw_rel, step, 0, 100); apply_cur_num("DCW REL", v); }
        else if (k == 2u) { v = adj_u8(&cz_edit.dcw_vel, step, 0, 100); apply_cur_num("DCW VEL", v); }
        else              { v = adj_u8(&cz_edit.dcw_kbd, step, 0, 100); apply_cur_num("KEY FLW", v); }
        break;
    case CZP_DCA1:
        if (k == 0u)      { v = adj_u8(&cz_edit.dca_atk, step, 0, 100); apply_cur_num("DCA ATK", v); }
        else if (k == 1u) { v = adj_u8(&cz_edit.dca_dec, step, 0, 100); apply_cur_num("DCA DEC", v); }
        else if (k == 2u) { v = adj_u8(&cz_edit.dca_sus, step, 0, 100); apply_cur_num("DCA SUS", v); }
        else              { v = adj_u8(&cz_edit.dca_rel, step, 0, 100); apply_cur_num("DCA REL", v); }
        break;
    case CZP_DCA2:
        if (k == 0u)      { v = adj_u8(&cz_edit.dca_vel,   step, 0, 100); apply_cur_num("DCA VEL", v); }
        else if (k == 1u) { v = adj_i8(&cz_edit.pit_depth, d,  -24, 24);  s_signed(v, b); apply_cur("PIT DEP", b); }
        else if (k == 2u) { v = adj_u8(&cz_edit.pit_time,  step, 0, 100); apply_cur_num("PIT TIME", v); }
        else              { v = adj_u8(&cz_edit.glide,     step, 0, 100); apply_cur_num("GLIDE", v); }
        break;
    case CZP_FX1:
        if (k == 0u)      { v = adj_u8(&cz_edit.chorus,   d,    0, 3);   apply_cur("CHORUS", CZ_CHR_STR[v]); }
        else if (k == 1u) { v = adj_u8(&cz_edit.rev_mix,  step, 0, 100); apply_cur_num("REV MIX", v); }
        else if (k == 2u) { v = adj_u8(&cz_edit.rev_size, step, 0, 100); apply_cur_num("REV SIZE", v); }
        else              { v = adj_u8(&cz_edit.spread,   step, 0, 100); apply_cur_num("SPREAD", v); }
        break;
    case CZP_FX2:
        if (k == 0u)      { v = adj_u8(&cz_edit.dly_mix,    step, 0, 100); apply_cur_num("DLY MIX", v); }
        else if (k == 1u) { v = adj_u8(&cz_edit.dly_time,   step, 0, 100); apply_cur_num("DLY TIME", v); }
        else if (k == 2u) { v = adj_u8(&cz_edit.dly_fb,     step, 0, 100); apply_cur_num("DLY FB", v); }
        else              { v = adj_u8(&cz_edit.voice_mode, d,    0, 2);   apply_cur("VOICE", CZ_VM_STR[v]); }
        break;
    case CZP_VIB:
        if (k == 0u)      { v = adj_u8(&cz_edit.vib_wave,  d,    0, 3);   apply_cur("VIB WAVE", CZ_VIB_STR[v]); }
        else if (k == 1u) { v = adj_u8(&cz_edit.vib_rate,  step, 0, 100); apply_cur_num("VIB RATE", v); }
        else if (k == 2u) { v = adj_u8(&cz_edit.vib_depth, step, 0, 100); apply_cur_num("VIB DEP", v); }
        else              { v = adj_u8(&cz_edit.vib_delay, step, 0, 100); apply_cur_num("VIB DLY", v); }
        break;
    default:
        break;
    }
}

static void turn_knob_ly(uint32_t k, int32_t d, int32_t step)
{
    int32_t v;
    switch (ui.page) {
    case LYP_HOME:
        if (k == 0u)      { v = adj_u8(&ly_edit.decay,   step, 0, 100); apply_cur_num("DECAY", v); }
        else if (k == 1u) { v = adj_u8(&ly_edit.damp,    step, 0, 100); apply_cur_num("DAMP", v); }
        else if (k == 2u) { v = adj_u8(&ly_edit.chr_mix, step, 0, 100); apply_cur_num("CHORUS", v); }
        else              { v = adj_u8(&ly_edit.rev_mix, step, 0, 100); apply_cur_num("REVERB", v); }
        break;
    case LYP_STR1:
        if (k == 0u)      { v = adj_u8(&ly_edit.exc_type, d,    0, 5);   apply_cur("EXCITER", LY_EXC_STR[v]); }
        else if (k == 1u) { v = adj_u8(&ly_edit.pick_pos, step, 0, 100); apply_cur_num("PICK POS", v); }
        else if (k == 2u) { v = adj_u8(&ly_edit.exc_tone, step, 0, 100); apply_cur_num("TONE", v); }
        else              { v = adj_u8(&ly_edit.decay,    step, 0, 100); apply_cur_num("DECAY", v); }
        break;
    case LYP_STR2:
        if (k == 0u)      { v = adj_u8(&ly_edit.damp,    step, 0, 100); apply_cur_num("DAMPING", v); }
        else if (k == 1u) { v = adj_u8(&ly_edit.stiff,   step, 0, 100); apply_cur_num("STIFF", v); }
        else if (k == 2u) { v = adj_u8(&ly_edit.body,    step, 0, 100); apply_cur_num("BODY", v); }
        else              { v = adj_u8(&ly_edit.release, step, 0, 100); apply_cur_num("RELEASE", v); }
        break;
    case LYP_CHORUS:
        if (k == 0u)      { v = adj_u8(&ly_edit.chr_mode,  d,    0, 3);   apply_cur("CHR MODE", LY_CHR_STR[v]); }
        else if (k == 1u) { v = adj_u8(&ly_edit.chr_depth, step, 0, 100); apply_cur_num("CHR DEP", v); }
        else if (k == 2u) { v = adj_u8(&ly_edit.chr_rate,  step, 0, 100); apply_cur_num("CHR RATE", v); }
        else              { v = adj_u8(&ly_edit.chr_mix,   step, 0, 100); apply_cur_num("CHR MIX", v); }
        break;
    case LYP_DELAY:
        if (k == 0u)      { v = adj_u8(&ly_edit.dly_time, step, 0, 100); apply_cur_num("DLY TIME", v); }
        else if (k == 1u) { v = adj_u8(&ly_edit.dly_fb,   step, 0, 100); apply_cur_num("DLY FB", v); }
        else if (k == 2u) { v = adj_u8(&ly_edit.dly_tone, step, 0, 100); apply_cur_num("DLY TONE", v); }
        else              { v = adj_u8(&ly_edit.dly_mix,  step, 0, 100); apply_cur_num("DLY MIX", v); }
        break;
    case LYP_REVERB:
        if (k == 0u)      { v = adj_u8(&ly_edit.rev_size, step, 0, 100); apply_cur_num("REV SIZE", v); }
        else if (k == 1u) { v = adj_u8(&ly_edit.rev_damp, step, 0, 100); apply_cur_num("REV DAMP", v); }
        else if (k == 2u) { v = adj_u8(&ly_edit.rev_mod,  step, 0, 100); apply_cur_num("REV MOD", v); }
        else              { v = adj_u8(&ly_edit.rev_mix,  step, 0, 100); apply_cur_num("REV MIX", v); }
        break;
    case LYP_MOD:
        if (k == 0u)      { v = adj_u8(&ly_edit.voice_mode, d,    0, 2);   apply_cur("VOICE", LY_VM_STR[v]); }
        else if (k == 1u) { v = adj_u8(&ly_edit.vib_rate,   step, 0, 100); apply_cur_num("VIB RATE", v); }
        else if (k == 2u) { v = adj_u8(&ly_edit.vib_depth,  step, 0, 100); apply_cur_num("VIB DEP", v); }
        else              { v = adj_u8(&ly_edit.spread,     step, 0, 100); apply_cur_num("SPREAD", v); }
        break;
    default:
        break;
    }
}

static void turn_knob(uint32_t k, int32_t d)
{
    int32_t step = (d > 1 || d < -1) ? (d * 3) : (d * 2);
    ui.turned_at[k] = plat_ms();
    ui.redraw = 1u;

    if (save_mode) {
        if (k == 0u) {
            int32_t n = (int32_t)save_name_idx + d;
            while (n < 0) n += 13;
            while (n >= 13) n -= 13;
            save_name_idx = (uint8_t)n;
        }
        return;
    }

    int is_glo = (set.engine == ENG_CZ) ? (ui.page == CZP_GLO) : (ui.page == LYP_GLO);
    if (is_glo) {
        int32_t v;
        if (k == 0u) {
            char b[8];
            v = adj_u8(&set.midi_ch, d, 0, 16);
            if (v == 0) s_copy(b, "OMNI", 8u); else s_int(v, b);
            plat_store_save(OBJ_SETTINGS, &set, sizeof set);
            app_say("MIDI CH", b);
        } else if (k == 1u) {
            v = adj_u8(&set.vel_curve, d, 0, 2);
            cz_dsp_set_global(set.bend_range, set.vel_curve, set.prs_dest);
            lyra_dsp_set_global(set.bend_range, set.vel_curve);
            plat_store_save(OBJ_SETTINGS, &set, sizeof set);
            app_say("VELOCITY", VCURVE_STR[v]);
        } else if (k == 2u) {
            char b[8];
            v = adj_u8(&set.bend_range, d, 1, 12);
            cz_dsp_set_global(set.bend_range, set.vel_curve, set.prs_dest);
            lyra_dsp_set_global(set.bend_range, set.vel_curve);
            s_int(v, b); s_cat(b, " ST");
            plat_store_save(OBJ_SETTINGS, &set, sizeof set);
            app_say("BEND", b);
        } else {
            v = adj_u8(&set.prs_dest, d, 0, 3);
            cz_dsp_set_global(set.bend_range, set.vel_curve, set.prs_dest);
            plat_store_save(OBJ_SETTINGS, &set, sizeof set);
            app_say("PRESSURE", CZ_PRS_STR[v]);
        }
        return;
    }

    if (set.engine == ENG_CZ) turn_knob_cz(k, d, step);
    else                      turn_knob_ly(k, d, step);
}

static void save_confirm_write(void)
{
    int rc_p, rc_s;
    char tag[6];
    if (set.engine == ENG_CZ) {
        if (save_name_idx > 0u && save_name_idx < 13u)
            s_copy(cz_edit.name, CZ_UNAMES[save_name_idx], 12u);
        cz_user.p[save_slot] = cz_edit;
        set.cz_slot = (uint8_t)(CZ_NFACTORY + save_slot);
        cz_saved = cz_edit;
        cz_dsp_all_notes_off();
        rc_p = plat_store_save(OBJ_CZ_USER, &cz_user, sizeof cz_user);
        s_cz_tag(set.cz_slot, tag);
    } else {
        if (save_name_idx > 0u && save_name_idx < 13u)
            s_copy(ly_edit.name, LY_UNAMES[save_name_idx], 12u);
        ly_user.p[save_slot] = ly_edit;
        set.ly_slot = (uint8_t)(LYRA_NFACTORY + save_slot);
        ly_saved = ly_edit;
        lyra_dsp_all_notes_off();
        rc_p = plat_store_save(OBJ_LYRA_USER, &ly_user, sizeof ly_user);
        s_ly_tag(set.ly_slot, tag);
    }
    comparing = 0u;
    save_mode = 0u;
    rc_s = plat_store_save(OBJ_SETTINGS, &set, sizeof set);
    if (rc_p == 0 && rc_s == 0) {
        dirty = 0u;
        app_say("STORED", tag);
    } else {
        app_say("SAVE", "FAILED");
    }
}

/* ----------------------------------------------------------- input handler --- */
static void input(void)
{
    uint32_t keys, btn = plat_buttons(), k;
    int32_t e;

    if (midi_pc_pending) {
        uint8_t pc = midi_pc_val;
        midi_pc_pending = 0u;
        char tag[6];
        if (set.engine == ENG_CZ) { load_cz_slot(pc); s_cz_tag(pc, tag); app_say(tag, cz_edit.name); }
        else                      { load_ly_slot(pc); s_ly_tag(pc, tag); app_say(tag, ly_edit.name); }
    }
    if (midi_cc_dirty) {
        midi_cc_dirty = 0u;
        dirty = 1u;
        ui.redraw = 1u;
    }

    touch_poll();
    keys = touch_keys();
    for (k = 0; k < NKEYS; k++) {
        uint32_t bit = 1u << k;
        if ((keys & bit) && !(ui.keys & bit)) {
            uint32_t v = touch_vel(k);
            int32_t note = 53 + (int32_t)k + 12 * set.octave;
            ui.vel[k] = (uint8_t)v;
            ui.prs[k] = 0u;
            ui.key_note[k] = note;
            if (set.engine == ENG_CZ) cz_dsp_note_on(note, (uint8_t)v);
            else                      lyra_dsp_note_on(note, (uint8_t)v);
            plat_midi_send(0x09u | (0x90u << 8) | ((uint32_t)note << 16) | (v << 24), TO_USB | TO_BLE);
        } else if (!(keys & bit) && (ui.keys & bit)) {
            int32_t note = ui.key_note[k];
            ui.prs[k] = 0u;
            ui.key_note[k] = -1;
            if (note >= 0) {
                if (set.engine == ENG_CZ) cz_dsp_note_off(note);
                else                      lyra_dsp_note_off(note);
                plat_midi_send(0x08u | (0x80u << 8) | ((uint32_t)note << 16), TO_USB | TO_BLE);
            }
        } else if ((keys & bit) && touch_pressure(k) != ui.prs[k]) {
            int32_t note = ui.key_note[k];
            ui.prs[k] = touch_pressure(k);
            if (note >= 0) {
                if (set.engine == ENG_CZ) cz_dsp_poly_pressure(note, ui.prs[k]);
                else                      lyra_dsp_poly_pressure(note, ui.prs[k]);
                plat_midi_send(0x0Au | (0xA0u << 8) | ((uint32_t)note << 16) | ((uint32_t)ui.prs[k] << 24),
                               TO_USB | TO_BLE);
            }
            ui.redraw = 1u;
        }
    }

    for (k = 0; k < NB; k++) {
        uint32_t bit = 1u << k;
        if (!(btn & bit) || (ui.btn & bit)) continue;

        if (save_mode && k != B_SAVE) {
            save_mode = 0u;
            app_say("SAVE", "CANCEL");
            continue;
        }

        if (k == B_SEQ) {
            /* ONE-BUTTON INSTANT SWITCH between CZ-PHASE and LYRA-KS! */
            switch_engine((set.engine == ENG_CZ) ? ENG_LYRA : ENG_CZ, 1);
            continue;
        }

        if (set.engine == ENG_CZ) {
            if (k == B_HOME)      { ui.page = CZP_HOME; ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_EDIT) { ui.page = (ui.page == CZP_DCO1) ? CZP_DCO2 : CZP_DCO1; ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_SEL)  { ui.page = (ui.page == CZP_DCW1) ? CZP_DCW2 : CZP_DCW1; ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_ENV)  { ui.page = (ui.page == CZP_DCA1) ? CZP_DCA2 : CZP_DCA1; ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_FX)   { ui.page = (ui.page == CZP_FX1)  ? CZP_FX2  : CZP_FX1;  ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_LFO)  { ui.page = CZP_VIB; ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_GLO)  { ui.page = CZP_GLO; ui.msg_until = 0u; ui.redraw = 1u; }
        } else {
            if (k == B_HOME)      { ui.page = LYP_HOME;   ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_EDIT) { ui.page = (ui.page == LYP_STR1) ? LYP_STR2 : LYP_STR1; ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_FX)   { ui.page = LYP_CHORUS; ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_SEL)  { ui.page = LYP_DELAY;  ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_ENV)  { ui.page = LYP_REVERB; ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_LFO)  { ui.page = LYP_MOD;    ui.msg_until = 0u; ui.redraw = 1u; }
            else if (k == B_GLO)  { ui.page = LYP_GLO;    ui.msg_until = 0u; ui.redraw = 1u; }
        }

        if (k == B_OCTDN || k == B_OCTUP) {
            int32_t o = clamp(set.octave + (k == B_OCTUP ? 1 : -1), -2, 2);
            if (o != set.octave) {
                char b[6];
                set.octave = (int8_t)o;
                s_signed(o, b);
                app_say("OCTAVE", b);
            }
        } else if (k == B_PLAY) {
            if (set.engine == ENG_CZ) {
                int on = !cz_dsp_demo_running();
                cz_dsp_demo_toggle(on);
                app_say("DEMO", on ? "PLAY" : "STOP");
            } else {
                int on = !lyra_dsp_demo_running();
                lyra_dsp_demo_toggle(on);
                app_say("DEMO", on ? "PLAY" : "STOP");
            }
        } else if (k == B_ARP) {
            if (set.engine == ENG_CZ) {
                cz_preset_t tmp = cz_edit; cz_edit = cz_saved; cz_saved = tmp;
                cz_dsp_set_preset(&cz_edit);
            } else {
                lyra_preset_t tmp = ly_edit; ly_edit = ly_saved; ly_saved = tmp;
                lyra_dsp_set_preset(&ly_edit);
            }
            comparing = (uint8_t)!comparing;
            app_say("COMPARE", comparing ? "ORIG" : "EDIT");
        } else if (k == B_SAVE) {
            if (!save_mode) {
                save_mode = 1u;
                if (set.engine == ENG_CZ)
                    save_slot = (set.cz_slot >= CZ_NFACTORY) ? (uint8_t)(set.cz_slot - CZ_NFACTORY) : 0u;
                else
                    save_slot = (set.ly_slot >= LYRA_NFACTORY) ? (uint8_t)(set.ly_slot - LYRA_NFACTORY) : 0u;
                save_name_idx = 0u;
                ui.msg_until = 0u;
                ui.redraw = 1u;
            } else {
                save_confirm_write();
            }
        } else if (k == B_REC && FM1B_BLE) {
            ui.rec_t = plat_ms();
        }
    }

    if (FM1B_BLE && ui.rec_t) {
        if ((btn >> B_REC) & 1u) {
            if (plat_ms() - ui.rec_t >= 1000u) {
                ui.rec_t = 0u;
                set.ble_off = (uint8_t)!set.ble_off;
                plat_ble_enable(!set.ble_off);
                plat_store_save(OBJ_SETTINGS, &set, sizeof set);
                app_say("BLUETOOTH", set.ble_off ? "OFF" : "ON");
            }
        } else {
            ui.rec_t = 0u;
            if (set.engine == ENG_CZ) cz_dsp_all_notes_off();
            else                      lyra_dsp_all_notes_off();
            app_say("VOICES", "MUTED");
        }
    }

    if ((e = plat_enc(EN_PRESET)) != 0) {
        if (save_mode) {
            int32_t s = (int32_t)save_slot + e;
            while (s < 0) s += 64;
            while (s >= 64) s -= 64;
            save_slot = (uint8_t)s;
            ui.redraw = 1u;
        } else if (set.engine == ENG_CZ) {
            int32_t idx = (int32_t)set.cz_slot + e;
            while (idx < 0) idx += (int32_t)CZ_TOTAL;
            while (idx >= (int32_t)CZ_TOTAL) idx -= (int32_t)CZ_TOTAL;
            load_cz_slot((uint32_t)idx);
            { char tag[6]; s_cz_tag((uint32_t)idx, tag); app_say(tag, cz_edit.name); }
        } else {
            int32_t idx = (int32_t)set.ly_slot + e;
            while (idx < 0) idx += (int32_t)LY_TOTAL;
            while (idx >= (int32_t)LY_TOTAL) idx -= (int32_t)LY_TOTAL;
            load_ly_slot((uint32_t)idx);
            { char tag[6]; s_ly_tag((uint32_t)idx, tag); app_say(tag, ly_edit.name); }
        }
    }

    if ((e = plat_enc(EN_SELECT)) != 0) {
        if (!save_mode) {
            int32_t cnt = (set.engine == ENG_CZ) ? CZP_COUNT : LYP_COUNT;
            int32_t pg = (int32_t)ui.page + e;
            while (pg < 0) pg += cnt;
            while (pg >= cnt) pg -= cnt;
            ui.page = (uint8_t)pg;
            ui.msg_until = 0u;
            ui.redraw = 1u;
        }
    }

    if ((e = plat_enc(EN_ALGO)) != 0) {
        if (!save_mode) {
            if (set.engine == ENG_CZ) {
                int32_t v = adj_u8(&cz_edit.line_mode, e, 0, 4);
                apply_cur("LINE", CZ_LINE_STR[v]);
            } else {
                int32_t v = adj_u8(&ly_edit.exc_type, e, 0, 5);
                apply_cur("EXCITER", LY_EXC_STR[v]);
            }
        }
    }

    for (k = 0; k < 4u; k++) {
        if ((e = plat_enc((int)(EN_K1 + k))) != 0) turn_knob(k, e);
    }

    if (keys != ui.keys || btn != ui.btn) ui.redraw = 1u;
    ui.keys = keys;
    ui.btn = btn;

    {
        uint32_t bleds = 0u;
        if (set.engine == ENG_CZ) {
            if (ui.page == CZP_HOME) bleds |= 1u << B_HOME;
            else if (ui.page == CZP_DCO1 || ui.page == CZP_DCO2) bleds |= 1u << B_EDIT;
            else if (ui.page == CZP_DCW1 || ui.page == CZP_DCW2) bleds |= 1u << B_SEL;
            else if (ui.page == CZP_DCA1 || ui.page == CZP_DCA2) bleds |= 1u << B_ENV;
            else if (ui.page == CZP_FX1  || ui.page == CZP_FX2)  bleds |= 1u << B_FX;
            else if (ui.page == CZP_VIB) bleds |= 1u << B_LFO;
            else if (ui.page == CZP_GLO) bleds |= 1u << B_GLO;
            if (cz_dsp_demo_running()) bleds |= 1u << B_PLAY;
        } else {
            bleds |= 1u << B_SEQ; /* SEQ LED lit = LYRA-KS active! */
            if (ui.page == LYP_HOME) bleds |= 1u << B_HOME;
            else if (ui.page == LYP_STR1 || ui.page == LYP_STR2) bleds |= 1u << B_EDIT;
            else if (ui.page == LYP_CHORUS) bleds |= 1u << B_FX;
            else if (ui.page == LYP_DELAY)  bleds |= 1u << B_SEL;
            else if (ui.page == LYP_REVERB) bleds |= 1u << B_ENV;
            else if (ui.page == LYP_MOD)    bleds |= 1u << B_LFO;
            else if (ui.page == LYP_GLO)    bleds |= 1u << B_GLO;
            if (lyra_dsp_demo_running()) bleds |= 1u << B_PLAY;
        }
        if (dirty || save_mode) bleds |= 1u << B_SAVE;
        if (comparing) bleds |= 1u << B_ARP;
        plat_play_red(0);
        plat_glow(1);
        plat_leds(bleds | btn, keys);
    }
}

void app_input_only(void) { input(); }

/* ----------------------------------------------------------- UI drawing --- */
static void draw_card_themed(int32_t x, int32_t y, int32_t w, int32_t h,
                             const char *ktag, const char *label, const char *val,
                             int32_t pct, int lit, uint16_t bg_c, uint16_t hi_c,
                             uint16_t br_c, uint16_t well_c, uint16_t accent, uint16_t txt_c)
{
    uint16_t bg = lit ? hi_c : bg_c;
    uint16_t br = lit ? accent : br_c;
    int32_t bw = w - 10;
    int32_t fill = (clamp(pct, 0, 100) * bw) / 100;
    int compact = (w < 80);

    cv_rect(x, y, w, h, br);
    cv_rect(x + 1, y + 1, w - 2, h - 2, bg);
    cv_rect(x + 1, y + 1, w - 2, 2, accent);

    if (compact) {
        cv_text(x + 4, y + 5, &FONT_T, ktag, accent);
        cv_text(x + 13, y + 5, &FONT_T, label, txt_c);
        cv_text(x + (w - text_w(&FONT_B, val)) / 2, y + 21, &FONT_B, val, txt_c);
    } else {
        cv_text(x + 7, y + 5, &FONT_XS, ktag, accent);
        cv_text(x + 26, y + 5, &FONT_XS, label, txt_c);
        cv_text(x + (w - text_w(&FONT_B, val)) / 2, y + 22, &FONT_B, val, txt_c);
    }

    cv_rect(x + 5, y + h - 7, bw, 3, well_c);
    if (fill > 0) cv_rect(x + 5, y + h - 7, fill, 3, accent);
}

/* Engine 0 Visualizer: Live Casio CZ Phase Distortion Waveform Oscilloscope */
static void draw_cz_scope(int32_t x, int32_t y, int32_t w, int32_t h, const cz_meter_t *m, int full)
{
    int32_t i, n_pts = 56;
    int32_t top_y = full ? (y + 15) : (y + 3);
    int32_t bot_y = y + h - 3;
    int32_t mid_y = (top_y + bot_y) / 2;
    int32_t amp = (bot_y - top_y) / 2 - 2;
    int32_t px = x + 4, py = mid_y;
    float dcw = (m->active_count > 0u) ? m->live_dcw : ((float)cz_edit.dcw_base * 0.01f);

    cv_rect(x, y, w, h, CZ_BORDER);
    cv_rect(x + 1, y + 1, w - 2, h - 2, CZ_SCP_BG);
    cv_rect(x + 4, mid_y, w - 8, 1, CZ_SCP_GRD);
    cv_rect(x + w / 2, top_y, 1, bot_y - top_y, CZ_SCP_GRD);

    for (i = 0; i <= n_pts; i++) {
        float ph2 = (float)i * (2.0f / (float)n_pts);
        float sv = cz_eval_wave(ph2, cz_edit.dco1_w1, cz_edit.dco1_w2, dcw);
        int32_t nx = x + 4 + (i * (w - 8)) / n_pts;
        int32_t ny = mid_y - (int32_t)(sv * (float)amp);
        if (ny < top_y) ny = top_y;
        if (ny > bot_y) ny = bot_y;
        if (i > 0) cv_line(px, py, nx, ny, CZ_SCP_WAV);
        px = nx; py = ny;
    }

    if (full) {
        char info[24];
        s_copy(info, CZ_WAVE_STR[cz_edit.dco1_w1], 24u);
        if (cz_edit.dco1_w2 != cz_edit.dco1_w1) { s_cat(info, "+"); s_cat(info, CZ_WAVE_STR[cz_edit.dco1_w2]); }
        s_cat(info, " "); s_cat(info, CZ_LINE_STR[cz_edit.line_mode]);
        cv_text(x + 5, y + 3, &FONT_T, info, CZ_TEAL);

        for (i = 0; i < (int32_t)CZ_VOICES; i++) {
            int32_t lx = x + w - 52 + i * 6;
            cv_rect(lx, y + 5, 4, 5, (m->voice_lvl[i] > 6u) ? CZ_SCP_WAV : CZ_SCP_GRD);
        }
    }
}

/* Engine 1 Visualizer: Live LYRA-KS 6-String Vibrating Harp Chamber */
static void draw_lyra_harp(int32_t x, int32_t y, int32_t w, int32_t h, const lyra_meter_t *m, int full)
{
    int32_t s, seg;
    int32_t top_y = full ? (y + 16) : (y + 4);
    int32_t bot_y = y + h - 4;
    int32_t span  = bot_y - top_y;

    cv_rect(x, y, w, h, LY_BORDER);
    cv_rect(x + 1, y + 1, w - 2, h - 2, LY_WELL);

    /* Bridge & nut vertical anchors */
    cv_rect(x + 8, top_y, 2, span, LY_DIM);
    cv_rect(x + w - 10, top_y, 2, span, LY_DIM);

    /* Pick position hairline */
    {
        int32_t px = x + 12 + ((int32_t)ly_edit.pick_pos * (w - 24)) / 100;
        cv_rect(px, top_y, 1, span, RGB(58, 44, 24));
    }

    /* 6 vibrating Karplus-Strong physical strings */
    for (s = 0; s < (int32_t)LYRA_VOICES; s++) {
        int32_t sy = top_y + 3 + (s * (span - 6)) / 5;
        float lvl = (float)m->level[s] * (1.0f / 255.0f);
        uint16_t col = (lvl > 0.08f) ? ((lvl > 0.45f) ? LY_CREAM : LY_GOLD) : RGB(68, 56, 42);
        if (lvl <= 0.04f) {
            cv_rect(x + 10, sy, w - 20, 1, col);
        } else {
            int32_t px = x + 10, py = sy;
            float phase = (float)(ui.anim_tick * 3u + (uint32_t)s * 5u) * 0.28f;
            float amp = lvl * (full ? 5.2f : 2.5f);
            for (seg = 1; seg <= 16; seg++) {
                float u = (float)seg * (1.0f / 16.0f);
                float env = 4.0f * u * (1.0f - u); /* zero at nut & bridge */
                float vib = fm_sin_turns(u * 1.5f + phase) * env * amp;
                int32_t nx = x + 10 + (seg * (w - 20)) / 16;
                int32_t ny = sy + (int32_t)vib;
                cv_line(px, py, nx, ny, col);
                px = nx; py = ny;
            }
        }
    }

    if (full) {
        char info[24];
        s_copy(info, LY_EXC_STR[ly_edit.exc_type], 24u);
        s_cat(info, " / "); s_cat(info, LY_CHR_STR[ly_edit.chr_mode]);
        cv_text(x + 6, y + 3, &FONT_T, info, LY_GOLD);

        /* Active string LEDs */
        for (s = 0; s < (int32_t)LYRA_VOICES; s++) {
            int32_t lx = x + w - 48 + s * 7;
            cv_rect(lx, y + 5, 4, 4, (m->level[s] > 8u) ? LY_GOLD : LY_DIM);
        }
    }
}

static void draw(void)
{
    uint32_t i, now = plat_ms();
    char b0[16], b1[16], b2[16], b3[16], tag[6];
    int lit[4];
    int is_cz = (set.engine == ENG_CZ);

    for (i = 0; i < 4u; i++)
        lit[i] = (ui.turned_at[i] && now - ui.turned_at[i] < 450u) ? 1 : 0;

    uint16_t bg_col   = is_cz ? CZ_CHASSIS : LY_BG;
    uint16_t card_col = is_cz ? CZ_CARD    : LY_CARD;
    uint16_t hi_col   = is_cz ? CZ_CARD_HI : LY_CARD_HI;
    uint16_t br_col   = is_cz ? CZ_BORDER  : LY_BORDER;
    uint16_t well_col = is_cz ? CZ_SCP_BG  : LY_WELL;
    uint16_t pri_col  = is_cz ? CZ_TEAL    : LY_GOLD;
    uint16_t txt_col  = is_cz ? CZ_SILVER  : LY_CREAM;
    uint16_t mut_col  = is_cz ? CZ_MUTED   : LY_MUTED;

    /* ===== TOP HEADER (240 x 52) ===== */
    cv_begin(240, 52, bg_col);

    /* Dual-Engine Switch Pill on top-left + SEQ hint */
    cv_rect(6, 2, 58, 13, is_cz ? CZ_LCD_BG : LY_GOLD);
    cv_text(10, 3, &FONT_T, is_cz ? "CZ-PHASE" : "LYRA-KS", C_BLACK);
    cv_text(68, 3, &FONT_T, is_cz ? "SEQ>LYRA" : "SEQ>CZ", mut_col);

    if ((is_cz && cz_dsp_demo_running()) || (!is_cz && lyra_dsp_demo_running()))
        cv_text(132, 3, &FONT_T, "DEMO", is_cz ? CZ_YELLOW : LY_EMERALD);
    else if (comparing)
        cv_text(132, 3, &FONT_T, "ORIG", pri_col);
    else if (FM1B_BLE)
        cv_text(132, 3, &FONT_T, "BLE", plat_ble_connected() ? pri_col : (is_cz ? CZ_DIM : LY_DIM));

    {
        const char *pt = save_mode ? "SAVE" : (is_cz ? CZP_NAME[ui.page] : LYP_NAME[ui.page]);
        int32_t pw = text_w(&FONT_T, pt) + 8;
        cv_rect(234 - pw, 2, pw, 13, save_mode ? CZ_CORAL : pri_col);
        cv_text(234 - pw + 4, 3, &FONT_T, pt, C_BLACK);
    }

    /* Preset Readout Strip: Authentic Casio Green LCD for CZ-PHASE, Warm Brass for LYRA-KS! */
    if (is_cz) {
        cv_rect(6, 19, 228, 30, CZ_BEZEL);
        cv_rect(8, 21, 224, 26, CZ_LCD_BG);
        cv_rect(8, 21, 224, 2,  CZ_LCD_SH);
        if (now < ui.msg_until) {
            int32_t x = cv_text(12, 26, &FONT_B, ui.msg[0], CZ_LCD_FG);
            cv_text(x + 8, 26, &FONT_B, ui.msg[1], CZ_LCD_FG);
        } else {
            s_cz_tag(set.cz_slot, tag);
            cv_rect(11, 25, 32, 18, CZ_LCD_FG);
            cv_text(11 + (32 - text_w(&FONT_XS, tag)) / 2, 26, &FONT_XS, tag, CZ_LCD_BG);
            {
                int32_t x = cv_text(49, 26, &FONT_B, cz_edit.name, CZ_LCD_FG);
                if (dirty) cv_text(x + 3, 26, &FONT_B, "*", CZ_LCD_FG);
            }
            {
                const char *st = (set.cz_slot < CZ_NFACTORY) ? "PRESET" : "USER";
                cv_text(228 - text_w(&FONT_T, st), 29, &FONT_T, st, CZ_LCD_FG);
            }
        }
    } else {
        cv_rect(6, 19, 228, 30, LY_BORDER);
        cv_rect(7, 20, 226, 28, LY_CARD);
        if (now < ui.msg_until) {
            int32_t x = cv_text(12, 26, &FONT_B, ui.msg[0], LY_GOLD);
            cv_text(x + 8, 26, &FONT_B, ui.msg[1], LY_CREAM);
        } else {
            int is_u = (set.ly_slot >= LYRA_NFACTORY);
            s_ly_tag(set.ly_slot, tag);
            cv_rect(10, 24, 32, 19, is_u ? LY_EMERALD : LY_GOLD);
            cv_text(10 + (32 - text_w(&FONT_XS, tag)) / 2, 26, &FONT_XS, tag, C_BLACK);
            {
                int32_t x = cv_text(48, 26, &FONT_B, ly_edit.name, LY_CREAM);
                if (dirty) cv_text(x + 3, 26, &FONT_B, "*", LY_GOLD);
            }
            {
                const char *ct = is_u ? "USER" : LY_CAT_STR[ly_edit.cat];
                cv_text(228 - text_w(&FONT_T, ct), 29, &FONT_T, ct, LY_MUTED);
            }
        }
    }
    cv_blit(0, 0);

    /* ===== MAIN WORKSPACE (240 x 134, y=52) ===== */
    cv_begin(240, 134, bg_col);

    if (save_mode) {
        char utag[6];
        if (is_cz) s_cz_tag(CZ_NFACTORY + save_slot, utag);
        else       s_ly_tag(LYRA_NFACTORY + save_slot, utag);
        cv_rect(8, 4, 224, 126, pri_col);
        cv_rect(9, 5, 222, 124, card_col);
        cv_text(18, 12, &FONT_B, is_cz ? "STORE CZ USER SLOT" : "STORE LYRA USER SLOT", pri_col);
        cv_text(18, 35, &FONT_XS, "USER SLOT (PRESET):", mut_col);
        cv_rect(18, 50, 44, 22, pri_col);
        cv_text(25, 54, &FONT_B, utag, C_BLACK);
        cv_text(70, 54, &FONT_B, is_cz ? cz_user.p[save_slot].name : ly_user.p[save_slot].name, txt_col);
        cv_text(18, 80, &FONT_XS, "NAME (K1):", mut_col);
        cv_text(86, 80, &FONT_XS,
                save_name_idx == 0u ? (is_cz ? cz_edit.name : ly_edit.name)
                                    : (is_cz ? CZ_UNAMES[save_name_idx] : LY_UNAMES[save_name_idx]),
                pri_col);
        cv_rect(18, 102, 204, 21, CZ_CORAL);
        cv_text(18 + (204 - text_w(&FONT_XS, "PRESS SAVE TO STORE")) / 2, 106,
                &FONT_XS, "PRESS SAVE TO STORE", txt_col);
    } else if (is_cz) {
        cz_meter_t cm;
        cz_dsp_get_meter(&cm);
        if (ui.page == CZP_HOME) {
            draw_cz_scope(6, 2, 228, 67, &cm, 1);
            s_int(cz_edit.dcw_base, b0); s_int(cz_edit.rev_mix, b2);
            draw_card_themed(6,   73, 54, 57, "1", "DCW", b0, cz_edit.dcw_base, lit[0], card_col, hi_col, br_col, well_col, CZ_YELLOW, txt_col);
            draw_card_themed(64,  73, 54, 57, "2", "WAV", CZ_WAVE_STR[cz_edit.dco1_w1], (int32_t)cz_edit.dco1_w1 * 14, lit[1], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
            draw_card_themed(122, 73, 54, 57, "3", "REV", b2, cz_edit.rev_mix, lit[2], card_col, hi_col, br_col, well_col, CZ_PINK, txt_col);
            draw_card_themed(180, 73, 54, 57, "4", "CHR", CZ_CHR_STR[cz_edit.chorus], (int32_t)cz_edit.chorus * 33, lit[3], card_col, hi_col, br_col, well_col, CZ_TEAL, txt_col);
        } else if (ui.page == CZP_DCO1) {
            draw_cz_scope(6, 2, 228, 28, &cm, 0);
            s_signed(cz_edit.dco2_detune, b3);
            draw_card_themed(6,   34, 112, 47, "K1", "LINE",    CZ_LINE_STR[cz_edit.line_mode], (int32_t)cz_edit.line_mode * 25, lit[0], card_col, hi_col, br_col, well_col, CZ_TEAL, txt_col);
            draw_card_themed(122, 34, 112, 47, "K2", "DCO1 W1", CZ_WAVE_STR[cz_edit.dco1_w1], (int32_t)cz_edit.dco1_w1 * 14, lit[1], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
            draw_card_themed(6,   85, 112, 47, "K3", "DCO1 W2", CZ_WAVE_STR[cz_edit.dco1_w2], (int32_t)cz_edit.dco1_w2 * 14, lit[2], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
            draw_card_themed(122, 85, 112, 47, "K4", "DETUNE",  b3, (int32_t)cz_edit.dco2_detune + 50, lit[3], card_col, hi_col, br_col, well_col, CZ_YELLOW, txt_col);
        } else if (ui.page == CZP_DCO2) {
            draw_cz_scope(6, 2, 228, 28, &cm, 0);
            s_signed(cz_edit.dco2_semi, b2); s_int(cz_edit.dco2_mix, b3);
            draw_card_themed(6,   34, 112, 47, "K1", "DCO2 W1", CZ_WAVE_STR[cz_edit.dco2_w1], (int32_t)cz_edit.dco2_w1 * 14, lit[0], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
            draw_card_themed(122, 34, 112, 47, "K2", "DCO2 W2", CZ_WAVE_STR[cz_edit.dco2_w2], (int32_t)cz_edit.dco2_w2 * 14, lit[1], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
            draw_card_themed(6,   85, 112, 47, "K3", "SEMI 2",  b2, ((int32_t)cz_edit.dco2_semi + 12) * 100 / 36, lit[2], card_col, hi_col, br_col, well_col, CZ_TEAL, txt_col);
            draw_card_themed(122, 85, 112, 47, "K4", "MIX 2",   b3, cz_edit.dco2_mix, lit[3], card_col, hi_col, br_col, well_col, CZ_YELLOW, txt_col);
        } else if (ui.page == CZP_DCW1) {
            s_int(cz_edit.dcw_base, b0); s_int(cz_edit.dcw_env, b1); s_int(cz_edit.dcw_atk, b2); s_int(cz_edit.dcw_dec, b3);
            draw_card_themed(6,   6, 112, 58, "K1", "DCW BASE", b0, cz_edit.dcw_base, lit[0], card_col, hi_col, br_col, well_col, CZ_YELLOW, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "DCW ENV",  b1, cz_edit.dcw_env,  lit[1], card_col, hi_col, br_col, well_col, CZ_YELLOW, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "DCW ATK",  b2, cz_edit.dcw_atk,  lit[2], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "DCW DEC",  b3, cz_edit.dcw_dec,  lit[3], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
        } else if (ui.page == CZP_DCW2) {
            s_int(cz_edit.dcw_sus, b0); s_int(cz_edit.dcw_rel, b1); s_int(cz_edit.dcw_vel, b2); s_int(cz_edit.dcw_kbd, b3);
            draw_card_themed(6,   6, 112, 58, "K1", "DCW SUS",  b0, cz_edit.dcw_sus, lit[0], card_col, hi_col, br_col, well_col, CZ_YELLOW, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "DCW REL",  b1, cz_edit.dcw_rel, lit[1], card_col, hi_col, br_col, well_col, CZ_YELLOW, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "DCW VEL",  b2, cz_edit.dcw_vel, lit[2], card_col, hi_col, br_col, well_col, CZ_TEAL, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "KEY FLW",  b3, cz_edit.dcw_kbd, lit[3], card_col, hi_col, br_col, well_col, CZ_TEAL, txt_col);
        } else if (ui.page == CZP_DCA1) {
            s_int(cz_edit.dca_atk, b0); s_int(cz_edit.dca_dec, b1); s_int(cz_edit.dca_sus, b2); s_int(cz_edit.dca_rel, b3);
            draw_card_themed(6,   6, 112, 58, "K1", "DCA ATK",  b0, cz_edit.dca_atk, lit[0], card_col, hi_col, br_col, well_col, CZ_SKY, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "DCA DEC",  b1, cz_edit.dca_dec, lit[1], card_col, hi_col, br_col, well_col, CZ_SKY, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "DCA SUS",  b2, cz_edit.dca_sus, lit[2], card_col, hi_col, br_col, well_col, CZ_SKY, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "DCA REL",  b3, cz_edit.dca_rel, lit[3], card_col, hi_col, br_col, well_col, CZ_SKY, txt_col);
        } else if (ui.page == CZP_DCA2) {
            s_int(cz_edit.dca_vel, b0); s_signed(cz_edit.pit_depth, b1); s_int(cz_edit.pit_time, b2); s_int(cz_edit.glide, b3);
            draw_card_themed(6,   6, 112, 58, "K1", "DCA VEL",  b0, cz_edit.dca_vel, lit[0], card_col, hi_col, br_col, well_col, CZ_SKY, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "PIT DEP",  b1, ((int32_t)cz_edit.pit_depth + 24) * 100 / 48, lit[1], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "PIT TIME", b2, cz_edit.pit_time, lit[2], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "GLIDE",    b3, cz_edit.glide,    lit[3], card_col, hi_col, br_col, well_col, CZ_TEAL, txt_col);
        } else if (ui.page == CZP_FX1) {
            s_int(cz_edit.rev_mix, b1); s_int(cz_edit.rev_size, b2); s_int(cz_edit.spread, b3);
            draw_card_themed(6,   6, 112, 58, "K1", "CHORUS",   CZ_CHR_STR[cz_edit.chorus], (int32_t)cz_edit.chorus * 33, lit[0], card_col, hi_col, br_col, well_col, CZ_TEAL, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "REV MIX",  b1, cz_edit.rev_mix,  lit[1], card_col, hi_col, br_col, well_col, CZ_PINK, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "REV SIZE", b2, cz_edit.rev_size, lit[2], card_col, hi_col, br_col, well_col, CZ_PINK, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "SPREAD",   b3, cz_edit.spread,   lit[3], card_col, hi_col, br_col, well_col, CZ_SKY, txt_col);
        } else if (ui.page == CZP_FX2) {
            s_int(cz_edit.dly_mix, b0); s_int(cz_edit.dly_time, b1); s_int(cz_edit.dly_fb, b2);
            draw_card_themed(6,   6, 112, 58, "K1", "DLY MIX",  b0, cz_edit.dly_mix,  lit[0], card_col, hi_col, br_col, well_col, CZ_PINK, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "DLY TIME", b1, cz_edit.dly_time, lit[1], card_col, hi_col, br_col, well_col, CZ_SKY, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "DLY FB",   b2, cz_edit.dly_fb,   lit[2], card_col, hi_col, br_col, well_col, CZ_PINK, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "VOICE",    CZ_VM_STR[cz_edit.voice_mode], (int32_t)cz_edit.voice_mode * 50, lit[3], card_col, hi_col, br_col, well_col, CZ_YELLOW, txt_col);
        } else if (ui.page == CZP_VIB) {
            s_int(cz_edit.vib_rate, b1); s_int(cz_edit.vib_depth, b2); s_int(cz_edit.vib_delay, b3);
            draw_card_themed(6,   6, 112, 58, "K1", "VIB WAVE", CZ_VIB_STR[cz_edit.vib_wave], (int32_t)cz_edit.vib_wave * 33, lit[0], card_col, hi_col, br_col, well_col, CZ_TEAL, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "VIB RATE", b1, cz_edit.vib_rate,  lit[1], card_col, hi_col, br_col, well_col, CZ_YELLOW, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "VIB DEP",  b2, cz_edit.vib_depth, lit[2], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "VIB DLY",  b3, cz_edit.vib_delay, lit[3], card_col, hi_col, br_col, well_col, CZ_SKY, txt_col);
        } else {
            if (set.midi_ch == 0u) s_copy(b0, "OMNI", 8u); else s_int(set.midi_ch, b0);
            s_int(set.bend_range, b2); s_cat(b2, " ST");
            draw_card_themed(6,   6, 112, 58, "K1", "MIDI CH",  b0, (int32_t)set.midi_ch * 6, lit[0], card_col, hi_col, br_col, well_col, CZ_TEAL, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "VEL CRV",  VCURVE_STR[set.vel_curve], (int32_t)set.vel_curve * 50, lit[1], card_col, hi_col, br_col, well_col, CZ_YELLOW, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "BEND RNG", b2, (int32_t)set.bend_range * 8, lit[2], card_col, hi_col, br_col, well_col, CZ_SKY, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "PRESSURE", CZ_PRS_STR[set.prs_dest], (int32_t)set.prs_dest * 33, lit[3], card_col, hi_col, br_col, well_col, CZ_CORAL, txt_col);
        }
    } else {
        lyra_meter_t lm;
        lyra_dsp_get_meter(&lm);
        if (ui.page == LYP_HOME) {
            draw_lyra_harp(6, 2, 228, 67, &lm, 1);
            s_int(ly_edit.decay, b0); s_int(ly_edit.damp, b1); s_int(ly_edit.chr_mix, b2); s_int(ly_edit.rev_mix, b3);
            draw_card_themed(6,   73, 54, 57, "1", "DEC", b0, ly_edit.decay,   lit[0], card_col, hi_col, br_col, well_col, LY_GOLD, txt_col);
            draw_card_themed(64,  73, 54, 57, "2", "DMP", b1, ly_edit.damp,    lit[1], card_col, hi_col, br_col, well_col, LY_AMBER, txt_col);
            draw_card_themed(122, 73, 54, 57, "3", "CHR", b2, ly_edit.chr_mix, lit[2], card_col, hi_col, br_col, well_col, LY_EMERALD, txt_col);
            draw_card_themed(180, 73, 54, 57, "4", "REV", b3, ly_edit.rev_mix, lit[3], card_col, hi_col, br_col, well_col, LY_VIOLET, txt_col);
        } else if (ui.page == LYP_STR1) {
            draw_lyra_harp(6, 2, 228, 28, &lm, 0);
            s_int(ly_edit.pick_pos, b1); s_int(ly_edit.exc_tone, b2); s_int(ly_edit.decay, b3);
            draw_card_themed(6,   34, 112, 47, "K1", "EXCITER",  LY_EXC_STR[ly_edit.exc_type], (int32_t)ly_edit.exc_type * 20, lit[0], card_col, hi_col, br_col, well_col, LY_GOLD, txt_col);
            draw_card_themed(122, 34, 112, 47, "K2", "PICK POS", b1, ly_edit.pick_pos, lit[1], card_col, hi_col, br_col, well_col, LY_AMBER, txt_col);
            draw_card_themed(6,   85, 112, 47, "K3", "TONE",     b2, ly_edit.exc_tone, lit[2], card_col, hi_col, br_col, well_col, LY_GOLD, txt_col);
            draw_card_themed(122, 85, 112, 47, "K4", "DECAY",    b3, ly_edit.decay,    lit[3], card_col, hi_col, br_col, well_col, LY_GOLD, txt_col);
        } else if (ui.page == LYP_STR2) {
            draw_lyra_harp(6, 2, 228, 28, &lm, 0);
            s_int(ly_edit.damp, b0); s_int(ly_edit.stiff, b1); s_int(ly_edit.body, b2); s_int(ly_edit.release, b3);
            draw_card_themed(6,   34, 112, 47, "K1", "DAMPING", b0, ly_edit.damp,    lit[0], card_col, hi_col, br_col, well_col, LY_AMBER, txt_col);
            draw_card_themed(122, 34, 112, 47, "K2", "STIFF",   b1, ly_edit.stiff,   lit[1], card_col, hi_col, br_col, well_col, LY_AMBER, txt_col);
            draw_card_themed(6,   85, 112, 47, "K3", "BODY",    b2, ly_edit.body,    lit[2], card_col, hi_col, br_col, well_col, LY_GOLD, txt_col);
            draw_card_themed(122, 85, 112, 47, "K4", "RELEASE", b3, ly_edit.release, lit[3], card_col, hi_col, br_col, well_col, LY_GOLD, txt_col);
        } else if (ui.page == LYP_CHORUS) {
            s_int(ly_edit.chr_depth, b1); s_int(ly_edit.chr_rate, b2); s_int(ly_edit.chr_mix, b3);
            draw_card_themed(6,   6, 112, 58, "K1", "MODE",    LY_CHR_STR[ly_edit.chr_mode], (int32_t)ly_edit.chr_mode * 33, lit[0], card_col, hi_col, br_col, well_col, LY_EMERALD, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "DEPTH",   b1, ly_edit.chr_depth, lit[1], card_col, hi_col, br_col, well_col, LY_EMERALD, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "RATE",    b2, ly_edit.chr_rate,  lit[2], card_col, hi_col, br_col, well_col, LY_EMERALD, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "MIX",     b3, ly_edit.chr_mix,   lit[3], card_col, hi_col, br_col, well_col, LY_EMERALD, txt_col);
        } else if (ui.page == LYP_DELAY) {
            s_int(ly_edit.dly_time, b0); s_int(ly_edit.dly_fb, b1); s_int(ly_edit.dly_tone, b2); s_int(ly_edit.dly_mix, b3);
            draw_card_themed(6,   6, 112, 58, "K1", "TIME",    b0, ly_edit.dly_time, lit[0], card_col, hi_col, br_col, well_col, LY_SKY, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "FEEDBK",  b1, ly_edit.dly_fb,   lit[1], card_col, hi_col, br_col, well_col, LY_SKY, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "TONE",    b2, ly_edit.dly_tone, lit[2], card_col, hi_col, br_col, well_col, LY_SKY, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "MIX",     b3, ly_edit.dly_mix,  lit[3], card_col, hi_col, br_col, well_col, LY_SKY, txt_col);
        } else if (ui.page == LYP_REVERB) {
            s_int(ly_edit.rev_size, b0); s_int(ly_edit.rev_damp, b1); s_int(ly_edit.rev_mod, b2); s_int(ly_edit.rev_mix, b3);
            draw_card_themed(6,   6, 112, 58, "K1", "SIZE",    b0, ly_edit.rev_size, lit[0], card_col, hi_col, br_col, well_col, LY_VIOLET, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "DAMP",    b1, ly_edit.rev_damp, lit[1], card_col, hi_col, br_col, well_col, LY_VIOLET, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "SHIMMER", b2, ly_edit.rev_mod,  lit[2], card_col, hi_col, br_col, well_col, LY_VIOLET, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "MIX",     b3, ly_edit.rev_mix,  lit[3], card_col, hi_col, br_col, well_col, LY_VIOLET, txt_col);
        } else if (ui.page == LYP_MOD) {
            s_int(ly_edit.vib_rate, b1); s_int(ly_edit.vib_depth, b2); s_int(ly_edit.spread, b3);
            draw_card_themed(6,   6, 112, 58, "K1", "VOICE",    LY_VM_STR[ly_edit.voice_mode], (int32_t)ly_edit.voice_mode * 50, lit[0], card_col, hi_col, br_col, well_col, LY_GOLD, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "VIB RATE", b1, ly_edit.vib_rate,  lit[1], card_col, hi_col, br_col, well_col, LY_AMBER, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "VIB DEP",  b2, ly_edit.vib_depth, lit[2], card_col, hi_col, br_col, well_col, LY_AMBER, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "SPREAD",   b3, ly_edit.spread,    lit[3], card_col, hi_col, br_col, well_col, LY_EMERALD, txt_col);
        } else {
            if (set.midi_ch == 0u) s_copy(b0, "OMNI", 8u); else s_int(set.midi_ch, b0);
            s_int(set.bend_range, b2); s_cat(b2, " ST");
            draw_card_themed(6,   6, 112, 58, "K1", "MIDI CH",  b0, (int32_t)set.midi_ch * 6, lit[0], card_col, hi_col, br_col, well_col, LY_GOLD, txt_col);
            draw_card_themed(122, 6, 112, 58, "K2", "VEL CRV",  VCURVE_STR[set.vel_curve], (int32_t)set.vel_curve * 50, lit[1], card_col, hi_col, br_col, well_col, LY_AMBER, txt_col);
            draw_card_themed(6,  69, 112, 58, "K3", "BEND RNG", b2, (int32_t)set.bend_range * 8, lit[2], card_col, hi_col, br_col, well_col, LY_SKY, txt_col);
            draw_card_themed(122,69, 112, 58, "K4", "PRESSURE", CZ_PRS_STR[set.prs_dest], (int32_t)set.prs_dest * 33, lit[3], card_col, hi_col, br_col, well_col, LY_EMERALD, txt_col);
        }
    }
    cv_blit(0, 52);

    /* ===== BOTTOM TAB BAR + TOUCHPLATE + TELEMETRY (240 x 54, y=186) ===== */
    cv_begin(240, 54, bg_col);
    cv_rect(0, 0, 240, 1, br_col);
    if (is_cz) {
        static const char *const TABS[5] = { "HOME", "DCO", "DCW", "DCA", "EFX" };
        static const uint16_t TCOL[5] = { CZ_TEAL, CZ_CORAL, CZ_YELLOW, CZ_SKY, CZ_PINK };
        int at = (ui.page == CZP_HOME) ? 0
               : (ui.page == CZP_DCO1 || ui.page == CZP_DCO2) ? 1
               : (ui.page == CZP_DCW1 || ui.page == CZP_DCW2) ? 2
               : (ui.page == CZP_DCA1 || ui.page == CZP_DCA2) ? 3
               : (ui.page == CZP_FX1  || ui.page == CZP_FX2)  ? 4 : -1;
        for (i = 0; i < 5u; i++) {
            int32_t tx = 5 + (int32_t)i * 46;
            int on = ((int)i == at);
            cv_rect(tx, 3, 44, 15, on ? TCOL[i] : card_col);
            cv_rect(tx, 16, 44, 2, TCOL[i]);
            cv_text(tx + (44 - text_w(&FONT_T, TABS[i])) / 2, 5, &FONT_T, TABS[i], on ? C_BLACK : txt_col);
        }
    } else {
        static const char *const TABS[5] = { "HOME", "STR", "CHR", "DLY", "REV" };
        static const uint16_t TCOL[5] = { LY_GOLD, LY_AMBER, LY_EMERALD, LY_SKY, LY_VIOLET };
        int at = (ui.page == LYP_HOME) ? 0
               : (ui.page == LYP_STR1 || ui.page == LYP_STR2) ? 1
               : (ui.page == LYP_CHORUS) ? 2
               : (ui.page == LYP_DELAY)  ? 3
               : (ui.page == LYP_REVERB) ? 4 : -1;
        for (i = 0; i < 5u; i++) {
            int32_t tx = 5 + (int32_t)i * 46;
            int on = ((int)i == at);
            cv_rect(tx, 3, 44, 15, on ? TCOL[i] : card_col);
            cv_rect(tx, 16, 44, 2, TCOL[i]);
            cv_text(tx + (44 - text_w(&FONT_T, TABS[i])) / 2, 5, &FONT_T, TABS[i], on ? C_BLACK : txt_col);
        }
    }

    /* 27-key touchplate */
    {
        static const uint8_t WK[16] = PLAT_WHITE_KEYS;
        static const uint8_t BK[11] = PLAT_BLACK_KEYS;
        static const uint8_t AT[11] = { 0, 1, 2, 4, 5, 7, 8, 9, 11, 12, 14 };
        for (i = 0; i < 16u; i++) {
            int on = (ui.keys >> WK[i]) & 1u;
            cv_rect(8 + (int32_t)i * 14, 27, 12, 9, on ? pri_col : RGB(50, 52, 58));
        }
        for (i = 0; i < 11u; i++) {
            int on = (ui.keys >> BK[i]) & 1u;
            cv_rect(8 + (int32_t)AT[i] * 14 + 8, 22, 10, 6, on ? (is_cz ? CZ_CORAL : LY_AMBER) : RGB(28, 30, 34));
        }
    }

    cv_text(6, 40, &FONT_XS, "OCT", mut_col);
    s_signed(set.octave, b0);
    cv_text(30, 40, &FONT_XS, b0, txt_col);

    cv_text(58, 40, &FONT_XS, is_cz ? CZ_VM_STR[cz_edit.voice_mode] : LY_VM_STR[ly_edit.voice_mode], pri_col);

    cv_text(118, 40, &FONT_XS, "CPU", mut_col);
    s_int((int32_t)ui.cpu_pct, b1); s_cat(b1, "%");
    cv_text(142, 40, &FONT_XS, b1, ui.cpu_pct > 75u ? CZ_CORAL : (is_cz ? CZ_SCP_WAV : LY_EMERALD));

    cv_text(180, 40, &FONT_XS, "VOL", mut_col);
    s_int((int32_t)(plat_master() * 100u / 4096u), b2); s_cat(b2, "%");
    cv_text(206, 40, &FONT_XS, b2, txt_col);
    cv_blit(0, 186);
}

void app_ui_init(void)
{
    touch_on(1);
    lcd_fill(0, 0, 240, 240, set.engine == ENG_CZ ? CZ_CHASSIS : LY_BG);
    ui.redraw = 1u;
}

void app_frame(void)
{
    static uint32_t last_pct, last_ble, last_midi, last_anim_t;
    uint32_t i, now = plat_ms(), pct = plat_master() * 100u / 4096u;
    uint32_t ble_st = (uint32_t)plat_ble_connected();

    input();
    speak();

    for (i = 0; i < 4u; i++) {
        if (ui.turned_at[i] && now - ui.turned_at[i] >= 450u) {
            ui.turned_at[i] = 0u;
            ui.redraw = 1u;
        }
    }

    if (now - last_anim_t >= 60u) {
        last_anim_t = now;
        ui.anim_tick++;
        ui.cpu_pct = plat_cpu_pct();
        if (ui.page <= 2u || cz_dsp_demo_running() || lyra_dsp_demo_running())
            ui.redraw = 1u;
    }

    if (midi_rx_cnt != last_midi || pct != last_pct || ble_st != last_ble
        || (ui.msg_until && now >= ui.msg_until)) {
        last_midi = midi_rx_cnt;
        last_pct = pct;
        last_ble = ble_st;
        if (now >= ui.msg_until) ui.msg_until = 0u;
        ui.redraw = 1u;
    }

    if (ui.redraw) {
        ui.redraw = 0u;
        draw();
    }
}

int app_file_busy(void) { return cz_dsp_demo_running() || lyra_dsp_demo_running(); }

void app_file_changed(uint32_t obj)
{
    if (obj == OBJ_SETTINGS || obj == OBJ_CZ_USER || obj == OBJ_LYRA_USER) {
        store_load_all();
        cz_dsp_set_global(set.bend_range, set.vel_curve, set.prs_dest);
        lyra_dsp_set_global(set.bend_range, set.vel_curve);
        load_cz_slot(set.cz_slot);
        load_ly_slot(set.ly_slot);
        if (set.engine == ENG_CZ) cz_dsp_set_preset(&cz_edit);
        else                      lyra_dsp_set_preset(&ly_edit);
    }
}

#ifdef PLAT_HOST
int app_expect(const char *what, int *got)
{
    if (!strcmp(what, "engine"))        *got = (int)set.engine;
    else if (!strcmp(what, "cz_slot"))  *got = (int)set.cz_slot;
    else if (!strcmp(what, "ly_slot"))  *got = (int)set.ly_slot;
    else if (!strcmp(what, "page"))     *got = (int)ui.page;
    else if (!strcmp(what, "voices")) {
        if (set.engine == ENG_CZ) { cz_meter_t m; cz_dsp_get_meter(&m); *got = (int)m.active_count; }
        else                      { lyra_meter_t m; lyra_dsp_get_meter(&m); *got = (int)m.active_count; }
    }
    else if (!strcmp(what, "dirty"))    *got = (int)dirty;
    else if (!strcmp(what, "savemode")) *got = (int)save_mode;
    else if (!strcmp(what, "demo"))     *got = (set.engine == ENG_CZ) ? cz_dsp_demo_running() : lyra_dsp_demo_running();
    else return 0;
    return 1;
}
#endif
