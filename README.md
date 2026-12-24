# CZ-LYRA — Dual-Engine CZ-PHASE + LYRA-KS Firmware for M-VAVE FM-1

**CZ-LYRA** (`FM-1_75`) unites **two complete flagship synthesizers** by **Maestro Aamann** inside a single M-VAVE FM-1 firmware — switch between them instantaneously with one press of the **`SEQ`** button!

![CZ-PHASE Mode](docs/img/screen-cz.png) ![LYRA-KS Mode](docs/img/screen-lyra.png)

## Two Complete Synthesizers in One Firmware (256 Total Presets!)

### 1. `CZ-PHASE` — 1984 Casio CZ-101 / CZ-1 Phase Distortion Polysynth
- **8-voice polyphonic** (plus `UNI 4` and `MONO`)
- All **8 classic Casio CZ waveforms** (`SAW`, `SQR`, `PLS`, `DBL`, `SPL`, `RSW`, `RTR`, `RTP`) + dual-cycle alternating wave pairs
- All **5 Line/Mod modes**: `1`, `1+1'`, `1+2'`, `RING`, and `NOISE`
- Per-voice **DCW**, **DCA**, and **DCO** envelopes + Vibrato LFO + Stereo Chorus, Ping-Pong Delay, and Reverb
- Authentic **Casio sage-green LCD + live Phase Distortion oscilloscope**
- **64 Zero-Glide Factory Presets (`C00`–`C63`)** (instant locked pitch, zero pitch scoops) + **64 Persistent User Slots (`U00`–`U63`)**

### 2. `LYRA-KS` — Polyphonic Karplus-Strong Plucked String Synthesizer
- **6-voice polyphonic** (plus `12-STR` double-course and `MONO` legato modes)
- **6 physical exciters** (`PICK`, `FINGER`, `MALLET`, `METAL`, `BOW`, `BREATH`) + Pick Position comb, damping, stiffness dispersion, and wooden body resonance
- **4-mode quad-phase stereo analog Chorus** (`SILK`, `JUNO`, `ENSEM`, `HALO`), **stereo ping-pong tape Delay**, and **Dattorro modulated Plate/Hall Reverb**
- **Warm espresso & acoustic gold 6-string vibrating harp visualizer**
- **64 Factory Presets (`L00`–`L63`)** + **64 Persistent User Slots (`U00`–`U63`)**

## Quick Controls

| Control | Function |
|---|---|
| **`SEQ` button** | **Instantly switch between `CZ-PHASE` and `LYRA-KS`** (LED off = CZ, LED lit = LYRA; remembered on reboot!) |
| `PRESET` encoder | Browse Factory & User slots for the active synth |
| `ALGO` encoder | CZ: Line Mode (`1`..`NOIS`) · LYRA: Exciter (`PICK`..`BREATH`) |
| `HOME` knobs | CZ: `1 DCW`, `2 WAV`, `3 REV`, `4 CHR` · LYRA: `1 DEC`, `2 DMP`, `3 CHR`, `4 REV` |
| `EDIT` / `SEL` / `ENV` / `FX` / `LFO` | Full parameter pages for the active engine |
| `SAVE` | Save into the active engine's 64 dedicated flash user slots (`U00`–`U63`) |
| `PLAY` / `ARP` | Built-in audition demo for the active synth / A-B Compare |

## Building from Source

```bash
./build.sh --release 1.0.0
```

Releases are built and attested automatically via `zvenson/fm1-build@v2`. Licensed under **MPL-2.0**.
