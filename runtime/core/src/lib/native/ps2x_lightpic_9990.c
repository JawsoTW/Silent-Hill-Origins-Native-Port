/* port 9990 (redo of 8157, 12-12: "when the flashlight shines through the mirror there is a big framedrop";
   his timed runs in room 205 and its Otherworld twin: the GPU took 0.4-0.7 ms more a frame with the torch on the
   mirror). The light picture (0216: the dark copy lit by the torch) is drawn with depth writes on by a program that
   has a discard in it (0263's cut), so the GPU must shade every pixel in full -- torch, shadow lookups -- before it
   knows whether the pixel is hidden. With the torch into the mirror the beam covers the mirrored room behind the walls.

   8157 swapped to a second program built with the depth test first; that program's settings fell out of step with
   the first one and the screen went black (8162 didn't save it, 8163 turned it off). This one keeps the SAME program:
   the dark copy is drawn twice, first for its depth only (the shader returns at once: uLightPicDepth9990 = 1, black,
   the picture's clear colour), then for its colours with depth writes off and depth LEQUAL, so only the nearest
   surface of each pixel is shaded and the GPU throws the rest away before shading. Same program, same vertices, same
   depth, so the same pixels win as before (the last drawn of the nearest).

   This file only holds the switch and the log; the drawing is in ps2_runtime.cpp. PS2X_9990_OFF=1: as before. */
#include "ps2x_lightpic_9990.h"

#include <stdio.h>
#include <stdlib.h>

static int s_on9990 = -1;            /* -1 = not asked yet */
static unsigned long s_pics9990[2];  /* light pictures drawn: [0] one pass, [1] depth first */
static unsigned long s_meshes9990;   /* dark copy meshes drawn with the depth first */
static unsigned long s_notes9990;

int ps2xLightPic9990On(void)
{
    if (s_on9990 < 0)
    {
        const char *e = getenv("PS2X_9990_OFF");
        s_on9990 = (e && e[0] && e[0] != '0') ? 0 : 1;
        fprintf(stderr, "[librw] port 9990: torch light picture depth drawn first, then shaded once per pixel %s\n",
                s_on9990 ? "(on; PS2X_9990_OFF=1: off)" : "(off: PS2X_9990_OFF=1)");
    }
    return s_on9990;
}

void ps2xLightPic9990Note(int passes, unsigned meshes)
{
    if (passes == 2)
    {
        ++s_pics9990[1];
        s_meshes9990 += meshes;
    }
    else
        ++s_pics9990[0];
    /* the first one, then every 1800 light pictures (about 30 s at 60 a second) */
    if (++s_notes9990 == 1u || s_notes9990 % 1800u == 0u)
        fprintf(stderr, "[librw] port 9990: %lu light pictures depth first (%lu meshes), %lu in one pass\n",
                s_pics9990[1], s_meshes9990, s_pics9990[0]);
}
