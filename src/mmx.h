//
// mmx.h — Metal Mutant extras: INI config, translation layer, cheat state.
// Local addition, not part of upstream ALIS.
//

#pragma once

#define MMX_PATH_MAX 1024

typedef struct {
    char data_path[MMX_PATH_MAX];   // resolved absolute data folder
    char language[MMX_PATH_MAX];    // resolved translation file, empty = off
    int  fullscreen;
    int  scale;                     // 0 = engine default
    int  mute;
    int  cheats;                    // enables cheat controls
} sMMXConfig;

extern sMMXConfig mmx_cfg;
extern int mmx_turbo;
extern int mmx_slowmo;

// Reads <exe_dir>/metal.ini if present; always fills mmx_cfg with defaults
// (data_path = <exe_dir>/data). exe_dir must end with a path separator.
void mmx_load_config(const char *exe_dir);

// Loads "ORIGINAL=TRANSLATION" pairs from mmx_cfg.language. Returns pair count.
int mmx_translate_load(void);

// In-place patches every known original string found in a script buffer.
// Same-length replacement: shorter is space-padded, longer is truncated.
void mmx_translate_apply(unsigned char *buf, int size);

// --- infinite power cheat -------------------------------------------------
int  mmx_power_enabled(void);
void mmx_cheat_toggle_power(void);

// --- on-screen display ------------------------------------------------------
// Sets the OSD line (also echoed to the console). The renderer polls
// mmx_osd_current() once per drawn frame; it returns NULL once expired.

void        mmx_osd(const char *fmt, ...);
const char *mmx_osd_current(void);
