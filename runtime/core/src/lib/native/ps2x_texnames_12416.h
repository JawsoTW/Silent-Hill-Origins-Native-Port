/* port 12416: the model loader's "which texture has this name" table (bindTextures in ps2x_librw_bridge.cpp, run by
 * the 6906 load worker at every model load) in plain C. It was a string-keyed hash map made anew each time: one
 * string and one map node per texture of every loaded model and dictionary, ~12,000 small memory requests a load
 * (12405's top chain in Ally run 121). Now one flat list, kept between loads, sorted by name once and searched by
 * halves: no memory requests once it has grown. Same answers: per name (lower case, first 32 letters) the texture
 * with the highest serial, the first one offered when two have the same serial.
 * PS2X_12416_OFF=1: the old map. */
#ifndef PS2X_TEXNAMES_12416_H
#define PS2X_TEXNAMES_12416_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct TexNameEntry12416
{
    char name[33];         /* lower case, at most 32 letters */
    uint64_t serial;
    void *texture;
    uint32_t order;        /* offer order (ties keep the first) */
} TexNameEntry12416;

typedef struct TexNameTable12416
{
    TexNameEntry12416 *entries;
    size_t count, room;
    int sorted;
} TexNameTable12416;

int ps2xTexNames12416On(void);

/* empties the table (its memory is kept) */
void ps2xTexNamesClear12416(TexNameTable12416 *t);
/* offers a texture under a name; returns 0 when memory ran out */
int ps2xTexNamesOffer12416(TexNameTable12416 *t, const char *name, uint64_t serial, void *texture);
/* sorts and keeps one entry per name; call once after the last offer */
void ps2xTexNamesFinish12416(TexNameTable12416 *t);
/* the texture kept for that name, or NULL */
void *ps2xTexNamesFind12416(const TexNameTable12416 *t, const char *name);

#ifdef __cplusplus
}
#endif

#endif
