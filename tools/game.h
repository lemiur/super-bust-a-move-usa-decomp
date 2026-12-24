// game.h -- what is particular to this game, for the C tools. tools/stabs.py has the same for the Python scripts: change both.
// Its name and its executable stand in config/game.json.

#ifndef HH_GAME_H
#define HH_GAME_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GAME_OLDER "the older build"    // what the comments at the places of config/older-tests.csv would call it. There is none

// The alignment of a type that has one of its own, or 0. No record says so: tools/extract.py (ALIGNED) has the evidence.
static __attribute__((unused)) int game_alignment(const char *type)
{
    return !strcmp(type, "sceVu0IVECTOR") || !strcmp(type, "sceVu0FVECTOR") || !strcmp(type, "sceVu0FMATRIX") ? 16 : 0;
}

// The header that a file includes in place of common.h because of a type in its debug info, or NULL
static __attribute__((unused)) const char *game_header(const char *file, const char *type)
{
    (void) file;
    (void) type;
    return NULL;
}

// The header that a file includes besides common.h, for a name that is global in one file and static in others: OWN_HEADER of tools/extract.py. Or NULL
static __attribute__((unused)) const char *game_include(const char *file)
{
    static const char *const with[][2] = {
        {"const.c", "const.h"}, {"display.c", "const.h"}, {"effect.c", "const.h"}, {"ksprite.c", "const.h"}, {"mother.c", "const.h"},
        {"game.c", "title.h"}, {"title.c", "title.h"},
    };

    for (size_t i = 0; i < sizeof with / sizeof with[0]; i++) {
        if (!strcmp(file, with[i][0])) {
            return with[i][1];
        }
    }
    return NULL;
}

// A variable that one file defines as raw memory and others use as a structure: the type those others give it, or NULL
static __attribute__((unused)) const char *game_view(const char *file, const char *variable)
{
    (void) file;
    (void) variable;
    return NULL;
}

// The type that a `void *` of the game points to in this function, or NULL
static __attribute__((unused)) const char *game_pointee(const char *file, const char *function, const char *expression)
{
    // Each kind of effect keeps data of its own in EFFECT.Other. Its functions carry the kind in their names: initEffExp01, effExp01, startKrkg.
    // Most have a local that says which type it is. The first that fits counts.
    static const char *const effects[][2] = {
        {"BExp01", "BEXPDATA"}, {"BPrt01", "BPRTDATA"}, {"BRay01", "BRAYDATA"}, {"BRay02", "BRY2DATA"}, {"Brit01", "BRT1DATA"}, {"Brit02", "BRT2DATA"},
        {"Cros01", "CROSDATA"}, {"Deth01", "DETHDATA"}, {"Exp01", "EXPDATA"}, {"Fire01", "FIREDATA"}, {"Krkg", "KRKGDATA"}, {"Pint01", "PINTDATA"},
        {"Rain01", "RAINDATA"}, {"Shad", "SHADEDATA"}, {"Smok01", "SMOKDATA"}, {"TenP01", "TENPDATA"},
    };
    const char *member = strstr(expression, "->Other");

    if (strcmp(file, "effect.c") || !member || member[7]) {
        return NULL;
    }
    for (size_t i = 0; i < sizeof effects / sizeof effects[0]; i++) {
        if (strstr(function, effects[i][0])) {
            return effects[i][1];
        }
    }
    return NULL;
}

// Expressions for which include/library.h has a macro of ours: {what a draft would say, the macro}, the longest first
static __attribute__((unused)) const char *const game_phrase[][2] = {
    {NULL, NULL}
};

// Where a source file of the debug records stands under src/, or NULL when it isn't the studio's own. They come from the copies of
// one folder, k, that two programmers had. No name occurs in both.
static __attribute__((unused)) const char *game_source(const char *folder, const char *src)
{
    return !strcmp(folder, "/home/matsuo/k/") || !strcmp(folder, "/home/harumi/spb/k/") ? src : NULL;
}

// The same, but a file that isn't the studio's keeps the name it has in the records
static __attribute__((unused)) const char *file_name(const char *folder, const char *src)
{
    const char *own = game_source(folder, src);
    return own ? own : src;
}

#endif
