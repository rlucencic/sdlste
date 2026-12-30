#pragma once

#include <stdint.h>

/* The Mega STE's 16 MHz, as on the Tab5 (the MaTouch's build stays at
 * 8 MHz)
 */
#define SETTINGS_16MHZ 1

/* The machine (2026-12-16, the user's: the setup screen's Model row; the
 * CPU row went, the model sets the speed: the ST and the STE 8 MHz, the
 * Mega STE 16 MHz)
 */
/* The Mega ST since 2026-12-24, last so the saved values stay (the Model
 * row shows it after the ST: main.c)
 */
enum { SETTINGS_MODEL_ST, SETTINGS_MODEL_STE, SETTINGS_MODEL_MEGA_STE, SETTINGS_MODEL_MEGA_ST, SETTINGS_MODELS };

/* The TOS images, each st/roms/<name>.img (settings_tos_partition(); the
 * boards' flash partitions of those names). 0 and 1 the values the NVS key had before the models
 */
enum { TOS_162, TOS_206, TOS_100, TOS_102, TOS_104, TOS_205, TOS_IMAGES };

/* Machine settings kept in the settings file (section "atari"), as
 * esp32ste's NVS; defaults as its menuconfig's: an STE, TOS 1.62, 1 MB
 */
typedef struct {
    uint8_t model;          /* SETTINGS_MODEL_* */
    uint8_t tos;            /* TOS_*: one the model has (settings_model_tos()) */
    uint16_t ram_kb;        /* one the model has (settings_model_ram()) */
    int8_t resolution;      /* last desktop resolution: 0 low, 1 medium, 2 high, -1 none */
    uint8_t floppy;         /* floppy timing: SETTINGS_FLOPPY_FAST, _AUTO, _REAL */
    uint8_t video;          /* TOS's start: SETTINGS_VIDEO_50HZ (a European STE's), _60HZ (US) */
    uint8_t folder_drive;   /* 0 off (default), 1 mount data folder as GEMDOS C: */
    uint8_t fpu;            /* Mega STE SFP-004 FPU: 0 None, 1 68881, 2 68882 */
} settings_t;

enum { SETTINGS_FLOPPY_FAST, SETTINGS_FLOPPY_AUTO, SETTINGS_FLOPPY_REAL };
enum { SETTINGS_VIDEO_50HZ, SETTINGS_VIDEO_60HZ };

extern settings_t settings;

void settings_load(void);
void settings_save(void);

/* The model's TOS images, in the System row's order (*n of them); the
 * model's own when the setting isn't one of them
 */
const uint8_t *settings_model_tos(int model, int *n);
int settings_model_default_tos(int model);

/* The model's memory sizes in KB, the Memory row's order (*n of them), and
 * the one of them nearest kb
 */
const uint16_t *settings_model_ram(int model, int *n);
uint16_t settings_model_ram_kb(int model, unsigned kb);

/* Partition name of the chosen TOS (tos100, tos102, tos104, tos162,
 * tos205, tos206), and its "TOS x.xx"
 */
const char *settings_tos_partition(void);
const char *settings_tos_name(int tos);
