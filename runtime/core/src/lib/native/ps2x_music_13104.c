/* port 13104: MUSIC PLAYER (see ps2x_music_13104.h). Plain C. */
#include "ps2x_music_13104.h"
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Track
{
    const char *path, *name;
    int seconds;
} Track;

static const Track kTracks[] = {
    {"\\MUSIC\\A\\APRTMENT.RWS", "APRTMENT", 107},
    {"\\MUSIC\\B\\BUTCHSHP.RWS", "BUTCHSHP", 46},
    {"\\MUSIC\\D\\DARKTOWN.RWS", "DARKTOWN", 163},
    {"\\MUSIC\\D\\DHLEV1.RWS", "DHLEV1", 28},
    {"\\MUSIC\\D\\DHLEV2.RWS", "DHLEV2", 122},
    {"\\MUSIC\\D\\DHLEV2A.RWS", "DHLEV2A", 21},
    {"\\MUSIC\\D\\DHLEV3.RWS", "DHLEV3", 54},
    {"\\MUSIC\\H\\HOSDEG1.RWS", "HOSDEG1", 69},
    {"\\MUSIC\\H\\HOSDEG11.RWS", "HOSDEG11", 113},
    {"\\MUSIC\\H\\HOSDEG2.RWS", "HOSDEG2", 96},
    {"\\MUSIC\\H\\HOSDEGP.RWS", "HOSDEGP", 26},
    {"\\MUSIC\\H\\HOSDW1.RWS", "HOSDW1", 122},
    {"\\MUSIC\\H\\HOSDW2.RWS", "HOSDW2", 104},
    {"\\MUSIC\\H\\HOSDW22.RWS", "HOSDW22", 94},
    {"\\MUSIC\\H\\HOSNURSE.RWS", "HOSNURSE", 108},
    {"\\MUSIC\\H\\HOSSJ.RWS", "HOSSJ", 80},
    {"\\MUSIC\\L\\LUMBRYRD.RWS", "LUMBRYRD", 20},
    {"\\MUSIC\\M\\MALESSA.RWS", "MALESSA", 208},
    {"\\MUSIC\\M\\MBUTCHER.RWS", "MBUTCHER", 134},
    {"\\MUSIC\\M\\MCALIBAN.RWS", "MCALIBAN", 131},
    {"\\MUSIC\\M\\MENU.RWS", "MENU", 31},
    {"\\MUSIC\\M\\MFLAUROS.RWS", "MFLAUROS", 140},
    {"\\MUSIC\\M\\MMOMMA.RWS", "MMOMMA", 207},
    {"\\MUSIC\\M\\MOTELAL2.RWS", "MOTELAL2", 24},
    {"\\MUSIC\\M\\MOTELALC.RWS", "MOTELALC", 52},
    {"\\MUSIC\\M\\MOTELBT2.RWS", "MOTELBT2", 138},
    {"\\MUSIC\\M\\MOTELBT3.RWS", "MOTELBT3", 62},
    {"\\MUSIC\\M\\MOTELBTL.RWS", "MOTELBTL", 74},
    {"\\MUSIC\\M\\MOTELD1.RWS", "MOTELD1", 84},
    {"\\MUSIC\\M\\MOTELD2.RWS", "MOTELD2", 118},
    {"\\MUSIC\\M\\MOTELD3.RWS", "MOTELD3", 111},
    {"\\MUSIC\\M\\MOTELDI2.RWS", "MOTELDI2", 32},
    {"\\MUSIC\\M\\MOTELDIN.RWS", "MOTELDIN", 15},
    {"\\MUSIC\\M\\MOTELEX2.RWS", "MOTELEX2", 82},
    {"\\MUSIC\\M\\MOTELEXC.RWS", "MOTELEXC", 124},
    {"\\MUSIC\\M\\MOTELL1.RWS", "MOTELL1", 18},
    {"\\MUSIC\\M\\MOTELL2.RWS", "MOTELL2", 124},
    {"\\MUSIC\\M\\MOTELL3.RWS", "MOTELL3", 138},
    {"\\MUSIC\\S\\SANBOSS.RWS", "SANBOSS", 194},
    {"\\MUSIC\\S\\SANCORRI.RWS", "SANCORRI", 89},
    {"\\MUSIC\\S\\SANDARK1.RWS", "SANDARK1", 61},
    {"\\MUSIC\\S\\SANDARKA.RWS", "SANDARKA", 298},
    {"\\MUSIC\\S\\SANDW1.RWS", "SANDW1", 67},
    {"\\MUSIC\\S\\SANDW2.RWS", "SANDW2", 82},
    {"\\MUSIC\\S\\SANLIGHT.RWS", "SANLIGHT", 147},
    {"\\MUSIC\\S\\SANMEZZ.RWS", "SANMEZZ", 77},
    {"\\MUSIC\\S\\SANMSEC.RWS", "SANMSEC", 142},
    {"\\MUSIC\\S\\SANTHEME.RWS", "SANTHEME", 133},
    {"\\MUSIC\\S\\SANTREAT.RWS", "SANTREAT", 43},
    {"\\MUSIC\\S\\SCN01.RWS", "SCN01", 118},
    {"\\MUSIC\\S\\SHPSP01.RWS", "SHPSP01", 270},
    {"\\MUSIC\\S\\SHPSP02.RWS", "SHPSP02", 268},
    {"\\MUSIC\\S\\SHPSP03.RWS", "SHPSP03", 268},
    {"\\MUSIC\\S\\SHPSP04.RWS", "SHPSP04", 240},
    {"\\MUSIC\\S\\SHPSP05.RWS", "SHPSP05", 97},
    {"\\MUSIC\\S\\SHPSP06.RWS", "SHPSP06", 133},
    {"\\MUSIC\\S\\SHPSP07.RWS", "SHPSP07", 136},
    {"\\MUSIC\\S\\SHPSP08.RWS", "SHPSP08", 146},
    {"\\MUSIC\\S\\SHPSP09.RWS", "SHPSP09", 126},
    {"\\MUSIC\\S\\SHPSP10.RWS", "SHPSP10", 15},
    {"\\MUSIC\\S\\SHPSP11.RWS", "SHPSP11", 141},
    {"\\MUSIC\\S\\SHPSP12.RWS", "SHPSP12", 146},
    {"\\MUSIC\\S\\SHPSP13.RWS", "SHPSP13", 201},
    {"\\MUSIC\\S\\SHPSP14.RWS", "SHPSP14", 124},
    {"\\MUSIC\\T\\THEAMUS1.RWS", "THEAMUS1", 49},
    {"\\MUSIC\\T\\THEAMUS2.RWS", "THEAMUS2", 106},
    {"\\MUSIC\\T\\THEAMUS3.RWS", "THEAMUS3", 99},
    {"\\MUSIC\\T\\THEAMUS4.RWS", "THEAMUS4", 71},
    {"\\MUSIC\\T\\THEAMUS5.RWS", "THEAMUS5", 66},
    {"\\MUSIC\\T\\THEAMUS6.RWS", "THEAMUS6", 217},
    {"\\MUSIC\\T\\THEAMUS7.RWS", "THEAMUS7", 144},
    {"\\MUSIC\\T\\THEAMUS8.RWS", "THEAMUS8", 74},
    {"\\MUSIC\\T\\THEAMUS9.RWS", "THEAMUS9", 79},
    {"\\MUSIC\\T\\THEAMUSA.RWS", "THEAMUSA", 327},
    {"\\MUSIC\\T\\TOWNSAN.RWS", "TOWNSAN", 109},
};
#define TRACKS ((int)(sizeof(kTracks) / sizeof(kTracks[0])))
#define OUT_RATE 48000u
#define MAX_CH 2u
#define MAX_ROW 0x4000u

static Ps2xMusicHost13104 g_host;
static atomic_int g_hostSet;
static atomic_int g_want = -1;  /* the track asked for (-1 off) */
static atomic_int g_asks;       /* bumped on every pick, so the same track picked again starts again */
static atomic_int g_playing;

/* the sound card's thread only */
static struct
{
    int track, asks; /* what is open */
    void *file;
    uint32_t dataStart, blockSize, rowSize, channels, rate, validPerChannel;
    uint32_t pos;                         /* bytes per channel decoded so far */
    int32_t hist[MAX_CH][2];
    int16_t pcm[MAX_ROW / 16u * 28u * 2u]; /* one row of each channel, decoded, interleaved stereo */
    uint32_t pcmFrames, pcmAt;
    uint32_t phase;                       /* 16.16 position between frames a and b */
    int16_t a[2], b[2];                   /* the two source frames the output is between */
    int primed;
} S = {-1, 0};

static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static uint32_t rd16(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8; }

int ps2xMusic13104Available(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_13104_OFF");
        s_on = (e != NULL && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

void ps2xMusic13104SetHost(const Ps2xMusicHost13104 *host)
{
    if (host == NULL || atomic_load(&g_hostSet))
        return;
    g_host = *host;
    atomic_store(&g_hostSet, 1);
}

int ps2xMusic13104Count(void) { return TRACKS; }
const char *ps2xMusic13104Name(int track) { return track >= 0 && track < TRACKS ? kTracks[track].name : ""; }
int ps2xMusic13104Seconds(int track) { return track >= 0 && track < TRACKS ? kTracks[track].seconds : 0; }
int ps2xMusic13104Track(void) { return ps2xMusic13104Available() ? atomic_load(&g_want) : -1; }

void ps2xMusic13104Pick(int track)
{
    if (!ps2xMusic13104Available() || track < 0 || track >= TRACKS)
        track = -1;
    atomic_store(&g_want, track);
    atomic_fetch_add(&g_asks, 1);
}

const char *ps2xMusic13104MenuText(char *buf, int n)
{
    const int t = ps2xMusic13104Track();
    if (buf == NULL || n <= 0)
        return "";
    if (t < 0)
        snprintf(buf, (size_t)n, "OFF");
    else
        snprintf(buf, (size_t)n, "%d %s %d:%02d", t + 1, kTracks[t].name, kTracks[t].seconds / 60, kTracks[t].seconds % 60);
    return buf;
}

int ps2xMusic13104Playing(void) { return atomic_load(&g_playing); }

static void closeTrack(void)
{
    if (S.file != NULL && g_host.close != NULL)
        g_host.close(S.file);
    S.file = NULL;
    S.track = -1;
    S.pcmFrames = S.pcmAt = 0;
    atomic_store(&g_playing, 0);
}

/* the RWS header, as the native sound reads it (ps2x_snd_9500.c streamOpenFile): chunk 0x80D holds 0x80E (the
   header) then 0x80F (the data); the PS2 ADPCM format sits 0x1C bytes before the codec GUID d9ea9798-... */
static int openTrack(int track)
{
    static const uint32_t kGuid[4] = {0xD9EA9798u, 0x447BBBBCu, 0x4765B296u, 0x162E1059u};
    uint8_t head[0x800];
    uint32_t size = 0, got, headerSize, i, fmt = 0;
    closeTrack();
    if (!atomic_load(&g_hostSet) || g_host.open == NULL || (S.file = g_host.open(kTracks[track].path, &size)) == NULL)
    {
        fprintf(stderr, "[audio] port 13104: MUSIC PLAYER: %s not found on the disc\n", kTracks[track].path);
        return 0;
    }
    memset(head, 0, sizeof head);
    got = g_host.read(S.file, 0, head, sizeof head);
    if (got < 0x100u || rd32(head) != 0x80Du || rd32(head + 0xC) != 0x80Eu)
    {
        fprintf(stderr, "[audio] port 13104: MUSIC PLAYER: %s is not an RWS stream\n", kTracks[track].path);
        closeTrack();
        return 0;
    }
    headerSize = rd32(head + 0x10);
    S.dataStart = 0x18u + headerSize + 0xCu;
    for (i = 0x20; i + 16u <= got && i < 0x18u + headerSize; i += 4)
        if (rd32(head + i) == kGuid[0] && rd32(head + i + 4) == kGuid[1] && rd32(head + i + 8) == kGuid[2] && rd32(head + i + 12) == kGuid[3])
        {
            fmt = i - 0x1Cu;
            break;
        }
    if (fmt < 0x40u)
    {
        closeTrack();
        return 0;
    }
    S.rate = rd32(head + fmt);
    S.channels = head[fmt + 0xD];
    S.rowSize = rd16(head + fmt - 0x10u);
    S.blockSize = rd32(head + 0x48);
    S.validPerChannel = S.channels ? rd32(head + fmt + 8) / S.channels : 0u;
    if (S.blockSize < S.channels * S.rowSize)
        S.blockSize = S.channels * S.rowSize;
    if (!S.channels || S.channels > MAX_CH || !S.rowSize || (S.rowSize & 15u) || S.rowSize > MAX_ROW || !S.rate || head[fmt + 0xC] != 4)
    {
        fprintf(stderr, "[audio] port 13104: MUSIC PLAYER: %s: format not played (%u ch, %u Hz)\n", kTracks[track].path, S.channels, S.rate);
        closeTrack();
        return 0;
    }
    S.track = track;
    S.pos = 0;
    memset(S.hist, 0, sizeof S.hist);
    S.pcmFrames = S.pcmAt = 0;
    S.phase = 0;
    S.primed = 0;
    atomic_store(&g_playing, 1);
    fprintf(stderr, "[audio] port 13104: MUSIC PLAYER: playing %d %s (%u ch, %u Hz)\n", track + 1, kTracks[track].name, S.channels, S.rate);
    return 1;
}

/* PS-ADPCM: 16-byte frames, byte 0 = shift (low 4 bits) and filter (bits 4..6), byte 1 = flags, then 28 4-bit samples */
static void decodeRow(const uint8_t *row, uint32_t bytes, uint32_t ch, int16_t *dst, uint32_t stride)
{
    static const int kF[5][2] = {{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}};
    uint32_t f, k;
    int32_t h1 = S.hist[ch][0], h2 = S.hist[ch][1];
    for (f = 0; f + 16u <= bytes; f += 16u)
    {
        const int shift = row[f] & 15, filter = (row[f] >> 4) & 7;
        const int f0 = kF[filter < 5 ? filter : 0][0], f1 = kF[filter < 5 ? filter : 0][1];
        for (k = 0; k < 28u; ++k)
        {
            const int nib = (row[f + 2u + k / 2u] >> ((k & 1u) * 4u)) & 15;
            int32_t s = (int32_t)(int16_t)(nib << 12) >> (shift > 12 ? 12 : shift);
            s += (h1 * f0 + h2 * f1 + 32) >> 6;
            if (s > 32767)
                s = 32767;
            if (s < -32768)
                s = -32768;
            h2 = h1;
            h1 = s;
            *dst = (int16_t)s;
            dst += stride;
        }
    }
    S.hist[ch][0] = h1;
    S.hist[ch][1] = h2;
}

/* the next row of every channel into pcm; 0 at the track's end */
static int fillRow(void)
{
    static uint8_t row[MAX_ROW];
    const uint32_t valid = S.validPerChannel & ~15u;
    uint32_t ch, n, block;
    if (S.pos >= valid)
        return 0;
    block = S.pos / S.rowSize;
    n = S.rowSize;
    if (n > valid - S.pos)
        n = valid - S.pos;
    for (ch = 0; ch < S.channels; ++ch)
    {
        memset(row, 0, S.rowSize);
        if (g_host.read(S.file, S.dataStart + block * S.blockSize + ch * S.rowSize, row, n) == 0)
            return 0;
        decodeRow(row, n, ch, S.pcm + ch, 2u);
    }
    S.pcmFrames = n / 16u * 28u;
    if (S.channels == 1u)
        for (ch = 0; ch < S.pcmFrames; ++ch)
            S.pcm[2u * ch + 1u] = S.pcm[2u * ch];
    S.pcmAt = 0;
    S.pos += n;
    return S.pcmFrames != 0u;
}

/* the next source frame, or 0 at the track's end */
static int nextFrame(int16_t lr[2])
{
    while (S.pcmAt >= S.pcmFrames)
        if (!fillRow())
            return 0;
    lr[0] = S.pcm[2u * S.pcmAt];
    lr[1] = S.pcm[2u * S.pcmAt + 1u];
    ++S.pcmAt;
    return 1;
}

void ps2xMusic13104Mix(int16_t *out, unsigned int frames, int gain)
{
    static int s_asks = 0;
    const int want = ps2xMusic13104Track();
    const int asks = atomic_load(&g_asks);
    unsigned int i;
    if (want < 0)
    {
        if (S.file != NULL)
        {
            closeTrack();
            fprintf(stderr, "[audio] port 13104: MUSIC PLAYER off: the game's music again\n");
        }
        s_asks = asks;
        return;
    }
    if (asks != s_asks || S.track != want)
    {
        s_asks = asks;
        if (!openTrack(want))
        {
            atomic_store(&g_want, -1);
            return;
        }
    }
    if (S.file == NULL)
        return;
    {
        const uint32_t step = (uint32_t)(((uint64_t)S.rate << 16) / OUT_RATE);
        if (!S.primed)
        {
            if (!nextFrame(S.a) || !nextFrame(S.b))
                goto ended;
            S.primed = 1;
            S.phase = 0;
        }
        for (i = 0; i < frames; ++i)
        {
            uint32_t c;
            while (S.phase >= 0x10000u)
            {
                S.phase -= 0x10000u;
                S.a[0] = S.b[0];
                S.a[1] = S.b[1];
                if (!nextFrame(S.b))
                    goto ended;
            }
            for (c = 0; c < 2u; ++c)
            {
                const int32_t a = S.a[c], b = S.b[c];
                const int32_t v = a + (int32_t)(((int64_t)(b - a) * (int64_t)S.phase) >> 16);
                int32_t m = out[2u * i + c] + (int32_t)(((int64_t)v * gain) >> 15);
                if (m > 32767)
                    m = 32767;
                if (m < -32768)
                    m = -32768;
                out[2u * i + c] = (int16_t)m;
            }
            S.phase += step;
        }
        return;
    }
ended:
    {
        const int next = (want + 1) % TRACKS;
        closeTrack();
        atomic_store(&g_want, next); /* the next track, from its start */
        fprintf(stderr, "[audio] port 13104: MUSIC PLAYER: %s ended, on to %s\n", kTracks[want].name, kTracks[next].name);
    }
}
