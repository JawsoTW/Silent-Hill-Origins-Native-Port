/* port 12000: enemy spawn ring follows RENDER DISTANCE (see ps2x_spawnreach_12000.h). Plain C. */
#include "ps2x_spawnreach_12000.h"
#include <stdio.h>
#include <stdlib.h>

int ps2xSpawnReach12000On(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_12000_OFF");
        s_on = (e != NULL && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

float ps2xSpawnReach12000Far(float zoneFar, float cameraFar, int cameraIsOurs)
{
    float use = zoneFar;
    if (!ps2xSpawnReach12000On() || !cameraIsOurs)
        return zoneFar;
    if (!(zoneFar > 0.0f) || !(cameraFar > zoneFar) || cameraFar > 100000.0f)
        return zoneFar;
    use = cameraFar;
    if (use > zoneFar * 3.0f)
        use = zoneFar * 3.0f; /* ZONE: the X3 ring at most */
    return use;
}

void ps2xSpawnReach12000Note(uint32_t spawner, uint32_t zone, float zoneFar, float useFar)
{
    static float s_last = -1.0f;
    static int s_lines = 0;
    float d = useFar - s_last;
    if (d < 0.0f)
        d = -d;
    if (d < 0.01f || s_lines >= 40)
        return;
    s_last = useFar;
    ++s_lines;
    fprintf(stderr,
            "[pc] port 12000: enemy spawners measure from far %.1f (room's own %.1f): made %.1f..%.1f from a spawner, "
            "taken away past %.1f (spawner 0x%X, room 0x%X)\n",
            useFar, zoneFar, useFar + 2.0f, useFar + 8.0f, useFar + 8.0f, (unsigned)spawner, (unsigned)zone);
}
