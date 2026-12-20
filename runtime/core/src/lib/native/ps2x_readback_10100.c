/* port 10100: see ps2x_readback_10100.h */
#include "ps2x_readback_10100.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#if defined(_WIN32) && !defined(_WIN64)
#define GLAPI10100 __stdcall
#else
#define GLAPI10100
#endif
typedef void(GLAPI10100 *GenBuffers10100)(int, unsigned *);
typedef void(GLAPI10100 *BindBuffer10100)(unsigned, unsigned);
typedef void(GLAPI10100 *BufferData10100)(unsigned, ptrdiff_t, const void *, unsigned);
typedef void(GLAPI10100 *GetBufferSubData10100)(unsigned, ptrdiff_t, ptrdiff_t, void *);
typedef void(GLAPI10100 *ReadPixels10100)(int, int, int, int, unsigned, unsigned, void *);
typedef void *(GLAPI10100 *FenceSync10100)(unsigned, unsigned);
typedef unsigned(GLAPI10100 *ClientWaitSync10100)(void *, unsigned, uint64_t);
typedef void(GLAPI10100 *DeleteSync10100)(void *);
typedef void(GLAPI10100 *GetIntegerv10100)(unsigned, int *);

#define PACK_BUFFER10100 0x88EBu         /* GL_PIXEL_PACK_BUFFER */
#define PACK_BINDING10100 0x88EDu        /* GL_PIXEL_PACK_BUFFER_BINDING */
#define STREAM_READ10100 0x88E1u         /* GL_STREAM_READ */
#define RGBA10100 0x1908u                /* GL_RGBA */
#define UBYTE10100 0x1401u               /* GL_UNSIGNED_BYTE */
#define GPU_DONE10100 0x9117u            /* GL_SYNC_GPU_COMMANDS_COMPLETE */
#define ALREADY_SIGNALED10100 0x911Au    /* GL_ALREADY_SIGNALED */
#define CONDITION_SATISFIED10100 0x911Cu /* GL_CONDITION_SATISFIED */

enum
{
    kSlots10100 = 6 /* (a read is picked up 2-3 frames later; 6 leaves room for a slow GPU) */
};

typedef struct
{
    unsigned buffer;
    void *done; /* the GPU's fence after the reads; 0 = slot free */
    int count;
    double tag;
} Slot10100;

static struct
{
    int known, on, ready;
    GenBuffers10100 genBuffers;
    BindBuffer10100 bindBuffer;
    BufferData10100 bufferData;
    GetBufferSubData10100 getBufferSubData;
    ReadPixels10100 readPixels;
    FenceSync10100 fenceSync;
    ClientWaitSync10100 clientWaitSync;
    DeleteSync10100 deleteSync;
    GetIntegerv10100 getIntegerv;
    Slot10100 slot[kSlots10100];
    int next;   /* the slot the next send uses */
    int oldest; /* the slot the next take looks at */
} s10100;

int ps2xReadback10100On(void)
{
    if (!s10100.known)
    {
        const char *e = getenv("PS2X_10100_OFF");
        s10100.known = 1;
        s10100.on = !(e && e[0] && e[0] != '0');
        fprintf(stderr, "[librw] port 10100: pixel checks read back from the GPU without waiting for it %s\n",
                s10100.on ? "(on)" : "(off: PS2X_10100_OFF=1, read straight back as before)");
    }
    return s10100.on;
}

int ps2xReadback10100Gl(void *genBuffers, void *bindBuffer, void *bufferData, void *getBufferSubData, void *readPixels,
                        void *fenceSync, void *clientWaitSync, void *deleteSync, void *getIntegerv)
{
    if (s10100.ready)
        return 1;
    if (!ps2xReadback10100On() || !genBuffers || !bindBuffer || !bufferData || !getBufferSubData || !readPixels || !fenceSync ||
        !clientWaitSync || !deleteSync || !getIntegerv)
        return 0;
    s10100.genBuffers = (GenBuffers10100)genBuffers;
    s10100.bindBuffer = (BindBuffer10100)bindBuffer;
    s10100.bufferData = (BufferData10100)bufferData;
    s10100.getBufferSubData = (GetBufferSubData10100)getBufferSubData;
    s10100.readPixels = (ReadPixels10100)readPixels;
    s10100.fenceSync = (FenceSync10100)fenceSync;
    s10100.clientWaitSync = (ClientWaitSync10100)clientWaitSync;
    s10100.deleteSync = (DeleteSync10100)deleteSync;
    s10100.getIntegerv = (GetIntegerv10100)getIntegerv;
    {
        int was = 0, i;
        s10100.getIntegerv(PACK_BINDING10100, &was);
        for (i = 0; i < kSlots10100; ++i)
        {
            s10100.genBuffers(1, &s10100.slot[i].buffer);
            s10100.bindBuffer(PACK_BUFFER10100, s10100.slot[i].buffer);
            s10100.bufferData(PACK_BUFFER10100, (ptrdiff_t)(kPs2xReadback10100Spots * 4), NULL, STREAM_READ10100);
        }
        s10100.bindBuffer(PACK_BUFFER10100, (unsigned)was);
    }
    s10100.ready = 1;
    return 1;
}

int ps2xReadback10100Send(const int *x, const int *y, int count, double tag)
{
    Slot10100 *s;
    int was = 0, i;
    if (!s10100.ready || count <= 0)
        return 0;
    if (count > kPs2xReadback10100Spots)
        count = kPs2xReadback10100Spots;
    s = &s10100.slot[s10100.next];
    if (s->done) /* (all slots still out: this frame isn't sampled rather than waited for) */
        return 0;
    s10100.getIntegerv(PACK_BINDING10100, &was);
    s10100.bindBuffer(PACK_BUFFER10100, s->buffer);
    for (i = 0; i < count; ++i) /* (with a pack buffer bound, the last argument is an offset into it) */
        s10100.readPixels(x[i], y[i], 1, 1, RGBA10100, UBYTE10100, (void *)(uintptr_t)(i * 4));
    s10100.bindBuffer(PACK_BUFFER10100, (unsigned)was);
    s->done = s10100.fenceSync(GPU_DONE10100, 0u);
    if (!s->done)
        return 0;
    s->count = count;
    s->tag = tag;
    s10100.next = (s10100.next + 1) % kSlots10100;
    return 1;
}

int ps2xReadback10100Take(unsigned char *rgba, int maxCount, double *tag)
{
    Slot10100 *s;
    unsigned r;
    int was = 0, n;
    if (!s10100.ready)
        return 0;
    s = &s10100.slot[s10100.oldest];
    if (!s->done)
        return 0;
    r = s10100.clientWaitSync(s->done, 0u, 0u); /* (timeout 0: only asks) */
    if (r != ALREADY_SIGNALED10100 && r != CONDITION_SATISFIED10100)
        return 0;
    n = s->count < maxCount ? s->count : maxCount;
    s10100.getIntegerv(PACK_BINDING10100, &was);
    s10100.bindBuffer(PACK_BUFFER10100, s->buffer);
    s10100.getBufferSubData(PACK_BUFFER10100, 0, (ptrdiff_t)(n * 4), rgba);
    s10100.bindBuffer(PACK_BUFFER10100, (unsigned)was);
    s10100.deleteSync(s->done);
    s->done = NULL;
    if (tag)
        *tag = s->tag;
    s10100.oldest = (s10100.oldest + 1) % kSlots10100;
    return n;
}
