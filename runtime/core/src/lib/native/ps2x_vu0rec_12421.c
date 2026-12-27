/* port 12421: see ps2x_vu0rec_12421.h */
#include "ps2x_vu0rec_12421.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEYS_12421 64

static int s_limit12421 = -1;
static uint32_t s_keys12421[KEYS_12421];
static uint32_t s_counts12421[KEYS_12421];
static int s_used12421;
static FILE *s_file12421;
static int s_failed12421;

static int limit12421(void)
{
    if (s_limit12421 < 0)
    {
        const char *e = getenv("PS2X_12421_REC");
        s_limit12421 = e ? atoi(e) : 0;
        if (s_limit12421 < 0)
            s_limit12421 = 0;
    }
    return s_limit12421;
}

int ps2xVu0RecWanted12421(int image, uint32_t entry)
{
    if (limit12421() == 0)
        return 0;
    const uint32_t key = ((uint32_t)(image & 0xFF) << 16) | (entry & 0xFFFFu);
    for (int k = 0; k < s_used12421; ++k)
        if (s_keys12421[k] == key)
        {
            if (s_counts12421[k] >= (uint32_t)limit12421())
                return 0;
            ++s_counts12421[k];
            return 1;
        }
    if (s_used12421 >= KEYS_12421)
        return 0;
    s_keys12421[s_used12421] = key;
    s_counts12421[s_used12421] = 1u;
    ++s_used12421;
    return 1;
}

void ps2xVu0RecWrite12421(const char *logsDir, int image, uint32_t entry, const Vu0RecState12421 *in,
                          const uint8_t *dataBefore, const Vu0RecState12421 *out, const uint8_t *dataAfter,
                          uint32_t dataSize)
{
    if (s_failed12421)
        return;
    if (!s_file12421)
    {
        char path[1024];
        snprintf(path, sizeof path, "%svu0_rec_12421.bin", logsDir ? logsDir : "");
        s_file12421 = fopen(path, "wb");
        if (!s_file12421)
        {
            s_failed12421 = 1;
            fprintf(stderr, "[vu0] port 12421: can't write %s\n", path);
            return;
        }
        fprintf(stderr, "[vu0] port 12421: recording VU0 program runs to %s (first %d runs of each)\n", path, limit12421());
    }
    const int32_t img = image;
    fwrite("V0R1", 1, 4, s_file12421);
    fwrite(&img, sizeof img, 1, s_file12421);
    fwrite(&entry, sizeof entry, 1, s_file12421);
    fwrite(&dataSize, sizeof dataSize, 1, s_file12421);
    fwrite(in, sizeof *in, 1, s_file12421);
    fwrite(dataBefore, 1, dataSize, s_file12421);
    fwrite(out, sizeof *out, 1, s_file12421);
    fwrite(dataAfter, 1, dataSize, s_file12421);
    fflush(s_file12421);
}
