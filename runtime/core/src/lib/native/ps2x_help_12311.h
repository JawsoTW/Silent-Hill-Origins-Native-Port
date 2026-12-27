/* port 12311: one short help line for the choice now showing, for the graphics lines of ports 11700-12309
 * (12-24: "Make the descriptions fit as well on screen and in the launcher, if it's better seperate it per
 * highlighted setting ... Do this for everything that needs it").
 * Plain C, header only, so the game and the launcher share one table without a new build line.
 * key = the launcher's ini key, shown = the choice's name as the line shows it ("OFF", "GTAO HALF", "16X", "110%").
 * Returns NULL when there's no short line (the old whole-line help is used then). PS2X_12311_OFF=1: always NULL.
 * Each line is kept to about 90 letters, so it fits on one line in PC Settings at full size and in the launcher. */
#ifndef PS2X_HELP_12311_H
#define PS2X_HELP_12311_H

#include <stdlib.h>
#include <string.h>

typedef struct Ps2xHelp12311
{
    const char *key, *shown, *line; /* shown NULL: any other choice of that key */
} Ps2xHelp12311;

static const Ps2xHelp12311 kPs2xHelp12311[] = {
    /* (copy: only the lines this tree has: COLOR GRADING as port 14404 left it, WEATHER (port 12312), HDR OUTPUT) */
    {"color_grading", "OFF", "OFF: the game's own colours. ENHANCED gives a little more colour and contrast."},
    {"color_grading", "ENHANCED", "ENHANCED: a little more colour and contrast. Greys stay grey. Menus keep their colours."},
    {"weather", "OFF", "OFF: no falling ash or blood rain."},
    {"weather", "ON", "ON: ash falls in the fog town and blood rain in the Otherworld town, outdoors."},
    {"hdr_output", "OFF", "OFF: a normal picture. HDR needs VULKAN and HDR turned on in Windows."},
    {"hdr_output", "ON", "ON: HDR with the game's own colours. Needs VULKAN and HDR turned on in Windows."},
    {"hdr_output", "VIVID", "VIVID: HDR with brighter lamps and flashlight. Needs VULKAN and Windows HDR."},
};

static inline int ps2xHelp12311Off(void)
{
    static int off = -1;
    if (off < 0)
    {
        const char *e = getenv("PS2X_12311_OFF");
        off = e && *e == '1';
    }
    return off;
}

/* the short line for this choice, or NULL */
static inline const char *ps2xHelp12311(const char *key, const char *shown)
{
    size_t i;
    const char *any = NULL;
    if (!key || !shown || ps2xHelp12311Off())
        return NULL;
    for (i = 0; i < sizeof kPs2xHelp12311 / sizeof kPs2xHelp12311[0]; ++i)
        if (strcmp(kPs2xHelp12311[i].key, key) == 0)
        {
            if (!kPs2xHelp12311[i].shown)
                any = kPs2xHelp12311[i].line;
            else if (strcmp(kPs2xHelp12311[i].shown, shown) == 0)
                return kPs2xHelp12311[i].line;
        }
    return any;
}

#endif
