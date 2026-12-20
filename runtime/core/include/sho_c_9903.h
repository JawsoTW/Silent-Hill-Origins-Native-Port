/* port 9903: the game's memory as plain C sees it, and the first game functions rewritten in plain C.
 *
 * A hand-written game function used to be C++ that reads PS2 registers (a0, a1 ...) and the PS2 memory through
 * helpers. The plain-C version is an ordinary C function: real arguments in, a real result out. Addresses are still
 * the game's own 32-bit PS2 addresses (the game's data holds them), turned into PC pointers by shoRam9903.
 *
 *     ShoGuest g = {rdram, ctx, runtime};      // what the C code needs to reach the game's memory
 *     uint32_t n = shoStrlen9903(&g, name);    // like strlen(name) on the PS2
 *
 * Main RAM (and the memory window above it) is read straight; the scratchpad and hardware registers go through the
 * runtime (ps2xGuestLoad9903 / ps2xGuestStore9903, decomp/runtime/ps2x_decomp.cpp), as the C++ Guest helper does. */
#ifndef SHO_C_9903_H
#define SHO_C_9903_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ShoGuest
{
    uint8_t *ram; /* the PS2 main RAM block (rdram) */
    void *ctx;    /* R5900Context *, only for the runtime's scratchpad / register reads */
    void *rt;     /* PS2Runtime * */
} ShoGuest;

extern uint32_t g_ps2xRamBytes9711; /* port 9711 / 9713: how much of the memory window the game uses */

/* slow path for addresses outside main RAM (scratchpad, hardware registers): bytes = 1, 2 or 4 */
uint32_t ps2xGuestLoad9903(const ShoGuest *g, uint32_t addr, uint32_t bytes);
void ps2xGuestStore9903(const ShoGuest *g, uint32_t addr, uint32_t value, uint32_t bytes);

/* [addr, addr + n) as one PC pointer when it is all main RAM / window (any of its 0x0, 0x2, 0x3, 0x8, 0xA mirrors),
 * else NULL: the same rule as the C++ Guest::ram */
static inline uint8_t *shoRam9903(const ShoGuest *g, uint32_t addr, uint32_t n)
{
    const uint32_t seg = addr & 0xF0000000u, off = addr & 0x0FFFFFFFu;
    if (seg != 0x00000000u && seg != 0x20000000u && seg != 0x30000000u && seg != 0x80000000u && seg != 0xA0000000u)
        return NULL;
    if (off >= g_ps2xRamBytes9711 || n > g_ps2xRamBytes9711 - off)
        return NULL;
    return g->ram + off;
}
static inline uint8_t shoLd8_9903(const ShoGuest *g, uint32_t addr)
{
    const uint8_t *p = shoRam9903(g, addr, 1u);
    return p ? *p : (uint8_t)ps2xGuestLoad9903(g, addr, 1u);
}
static inline void shoSt8_9903(const ShoGuest *g, uint32_t addr, uint8_t v)
{
    uint8_t *p = shoRam9903(g, addr, 1u);
    if (p)
        *p = v;
    else
        ps2xGuestStore9903(g, addr, v, 1u);
}

/* --- the game's C library and small helpers, in plain C (sho_libc_9903.c). Same results as the PS2 code. --- */
uint32_t shoMemset9903(const ShoGuest *g, uint32_t dst, uint32_t c, uint32_t n);         /* 0x3124F4 memset */
void shoMemCopy9903(const ShoGuest *g, uint32_t dst, uint32_t src, uint32_t n);           /* 0x1D7F70 */
uint32_t shoStrlen9903(const ShoGuest *g, uint32_t s);                                    /* 0x312AE0 strlen */
uint32_t shoStrcmp9903(const ShoGuest *g, uint32_t a, uint32_t b);                        /* 0x31287C strcmp */
uint32_t shoStrchr9903(const ShoGuest *g, uint32_t s, uint32_t c);                        /* 0x3126DC strchr */
uint32_t shoStrncpy9903(const ShoGuest *g, uint32_t dst, uint32_t src, uint32_t n);       /* 0x312FA8 strncpy */
uint32_t shoStrEqual9903(const ShoGuest *g, uint32_t a, uint32_t b);                      /* 0x197160 */
uint32_t shoStrEqualNoCase9903(const ShoGuest *g, uint32_t a, uint32_t b);                /* 0x1971A0 */
uint32_t shoIdHash9903(const ShoGuest *g, uint32_t name, uint32_t maxLength);             /* 0x197100 */

/* PS2X_9903_OFF=1: the old C++ bodies run instead (checked once) */
int shoPlainC9903On(void);

#ifdef __cplusplus
}
#endif

#endif /* SHO_C_9903_H */
