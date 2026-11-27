//
// mmx.c — Metal Mutant extras: INI config, translation layer, cheat state.
// Local addition, not part of upstream ALIS.
//

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mmx.h"
#include <SDL_atomic.h>

#ifndef _MSC_VER
#define _strdup strdup
#endif

sMMXConfig mmx_cfg;
int mmx_turbo = 0;
int mmx_slowmo = 0;
static SDL_atomic_t infinite_power;

#define MMX_MAX_PAIRS 1024

typedef struct {
    char *orig;
    char *repl;
    int   olen;
    int   rlen;
} sMMXPair;

static sMMXPair pairs[MMX_MAX_PAIRS];
static int      pair_count = 0;

static void trim_eol(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r'))
        s[--n] = 0;
}

// resolve a possibly-relative path against exe_dir (which ends in a separator)
static void resolve(char *out, size_t outsz, const char *exe_dir, const char *val) {
    int absolute = (val[0] == '/' || val[0] == '\\' ||
                    (val[0] != 0 && val[1] == ':'));
    if (absolute)
        snprintf(out, outsz, "%s", val);
    else
        snprintf(out, outsz, "%s%s", exe_dir, val);
}

void mmx_load_config(const char *exe_dir) {

    memset(&mmx_cfg, 0, sizeof(mmx_cfg));
    resolve(mmx_cfg.data_path, sizeof(mmx_cfg.data_path), exe_dir, "data");

    char ini_path[MMX_PATH_MAX];
    snprintf(ini_path, sizeof(ini_path), "%smetal.ini", exe_dir);

    FILE *fp = fopen(ini_path, "r");
    if (fp == NULL)
        return;

    printf("Config: %s\n", ini_path);

    char line[MMX_PATH_MAX];
    while (fgets(line, sizeof(line), fp)) {
        trim_eol(line);
        if (line[0] == '#' || line[0] == ';' || line[0] == '[' || line[0] == 0)
            continue;

        char *eq = strchr(line, '=');
        if (eq == NULL)
            continue;
        *eq = 0;
        const char *key = line;
        const char *val = eq + 1;

        if      (strcmp(key, "data") == 0 && val[0])
            resolve(mmx_cfg.data_path, sizeof(mmx_cfg.data_path), exe_dir, val);
        else if (strcmp(key, "language") == 0 && val[0])
            resolve(mmx_cfg.language, sizeof(mmx_cfg.language), exe_dir, val);
        else if (strcmp(key, "fullscreen") == 0)
            mmx_cfg.fullscreen = atoi(val);
        else if (strcmp(key, "scale") == 0)
            mmx_cfg.scale = atoi(val);
        else if (strcmp(key, "mute") == 0)
            mmx_cfg.mute = atoi(val);
        else if (strcmp(key, "cheats") == 0)
            mmx_cfg.cheats = atoi(val);
    }
    fclose(fp);
}

// longest originals first, so prefixes of longer strings can't shadow them
static int pair_cmp(const void *a, const void *b) {
    return ((const sMMXPair *)b)->olen - ((const sMMXPair *)a)->olen;
}

int mmx_translate_load(void) {

    pair_count = 0;
    if (mmx_cfg.language[0] == 0)
        return 0;

    FILE *fp = fopen(mmx_cfg.language, "r");
    if (fp == NULL) {
        printf("Translation file not found: %s\n", mmx_cfg.language);
        return 0;
    }

    // format: ORIGINAL|TRANSLATION — '|' because game text itself uses '='
    char line[2048];
    while (fgets(line, sizeof(line), fp) && pair_count < MMX_MAX_PAIRS) {
        trim_eol(line);
        if (line[0] == '#' || line[0] == 0)
            continue;

        char *eq = strchr(line, '|');
        if (eq == NULL || eq == line)
            continue;
        *eq = 0;

        sMMXPair *p = &pairs[pair_count];
        p->orig = _strdup(line);
        p->repl = _strdup(eq + 1);
        p->olen = (int)strlen(p->orig);
        p->rlen = (int)strlen(p->repl);
        if (p->rlen > p->olen) {
            printf("Translation truncated to %d chars: '%s'\n", p->olen, p->repl);
            p->repl[p->olen] = 0;
            p->rlen = p->olen;
        }
        pair_count++;
    }
    fclose(fp);

    qsort(pairs, pair_count, sizeof(sMMXPair), pair_cmp);
    printf("Translation: %d strings loaded from %s\n", pair_count, mmx_cfg.language);
    return pair_count;
}

// ===========================================================================
// On-screen display
// ===========================================================================

#define MMX_OSD_FRAMES 240   // ~4 seconds at 60 fps

static char osd_text[160];
static int  osd_frames = 0;

void mmx_osd(const char *fmt, ...) {

    va_list args;
    va_start(args, fmt);
    vsnprintf(osd_text, sizeof(osd_text), fmt, args);
    va_end(args);
    osd_frames = MMX_OSD_FRAMES;

    printf("%s\n", osd_text);
}

const char *mmx_osd_current(void) {

    if (osd_frames <= 0)
        return NULL;
    osd_frames--;
    return osd_text;
}

int mmx_power_enabled(void) {
    return SDL_AtomicGet(&infinite_power);
}

void mmx_cheat_toggle_power(void) {
    int enabled = !mmx_power_enabled();
    SDL_AtomicSet(&infinite_power, enabled);
    mmx_osd("INFINITE POWER %s", enabled ? "ON" : "OFF");
}

void mmx_translate_apply(unsigned char *buf, int size) {

    if (pair_count == 0 || buf == NULL || size <= 0)
        return;

    for (int i = 0; i < pair_count; i++) {
        sMMXPair *p = &pairs[i];
        int limit = size - p->olen;
        for (int at = 0; at <= limit; at++) {
            if (buf[at] != (unsigned char)p->orig[0] ||
                memcmp(buf + at, p->orig, p->olen) != 0)
                continue;
            memcpy(buf + at, p->repl, p->rlen);
            if (p->rlen < p->olen)
                memset(buf + at + p->rlen, ' ', p->olen - p->rlen);
            at += p->olen - 1;
        }
    }
}
