/* port 10000: LANGUAGE switches to and from Japanese while the game runs (see ps2x_lang_10000.h) */
#include "ps2x_lang_10000.h"

#include <stdlib.h>
#include <string.h>

/* main RAM's size in the window (native/ps2x_mem_9700.c, port 9713) and a guest address's offset in it, as
 * ps2xRamOff9711 (runtime/ps2_memory_constants.h, C++ only) works it out */
extern uint32_t g_ps2xRamBytes9711;

static uint32_t ramOff(uint32_t addr)
{
    const uint32_t o = addr & 0x0FFFFFFFu;
    return o < g_ps2xRamBytes9711 ? o : (addr & 0x01FFFFFFu);
}

static uint32_t rd32(const uint8_t *ram, uint32_t addr)
{
    uint32_t v = 0u;
    const uint32_t o = ramOff(addr);
    if (o + 4u <= g_ps2xRamBytes9711)
        memcpy(&v, ram + o, 4u);
    return v;
}

static void wr32(uint8_t *ram, uint32_t addr, uint32_t v)
{
    const uint32_t o = ramOff(addr);
    if (o + 4u <= g_ps2xRamBytes9711)
        memcpy(ram + o, &v, 4u);
}

enum
{
    kList = 0x702D30u,     /* {count, head, tail} */
    kFontBytes = 0x29Cu,   /* a font object (CreateFirstIfEmpty_702D34 allocates 0x29C) */
    kLinkBytes = 0xCu,     /* a list link {item, next, prev} */
    kJapanese = 5
};

int ps2xLangLive10000(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_10000_OFF");
        on = (e && *e && atoi(e) != 0) ? 0 : 1;
    }
    return on;
}

int ps2xLangFontFamily10000(int lang)
{
    return lang == kJapanese ? 1 : 0;
}

uint32_t ps2xFontCurrent10000(const uint8_t *ram)
{
    const uint32_t head = rd32(ram, kList + 4u);
    return head != 0u ? rd32(ram, head) : 0u;
}

void ps2xFontListEmpty10000(uint8_t *ram, Ps2xFontList10000 *saved)
{
    saved->count = rd32(ram, kList);
    saved->head = rd32(ram, kList + 4u);
    saved->tail = rd32(ram, kList + 8u);
    wr32(ram, kList + 4u, 0u);
    wr32(ram, kList + 8u, 0u);
}

uint32_t ps2xFontListRestore10000(uint8_t *ram, const Ps2xFontList10000 *saved)
{
    /* AddIfListEmpty on the emptied list: one link, head = tail = it (its prev 0, as the tail was 0) */
    const uint32_t link = rd32(ram, kList + 4u);
    const uint32_t font = link != 0u ? rd32(ram, link) : 0u;
    wr32(ram, kList, saved->count);
    wr32(ram, kList + 4u, saved->head);
    wr32(ram, kList + 8u, saved->tail);
    if (saved->tail != 0u)
        wr32(ram, saved->tail + 4u, 0u); /* (the old tail stays the last link) */
    return font;
}

static int inside(uint32_t off, uint32_t start, uint32_t bytes)
{
    return start != 0u && off >= start && off < start + bytes;
}

uint32_t ps2xFontSwitch10000(uint8_t *ram, uint32_t old, uint32_t font)
{
    const uint32_t head = rd32(ram, kList + 4u);
    const uint32_t oldOff = old != 0u ? ramOff(old) : 0u, fontOff = ramOff(font), headOff = head != 0u ? ramOff(head) : 0u;
    uint32_t moved = 0u, a;
    if (head == 0u || font == 0u)
        return 0u;
    wr32(ram, head, font);
    if (old == 0u || old == font)
        return 0u;
    /* every other word that held the old font (word-aligned: the game keeps pointers aligned) */
    for (a = 0x1000u; a + 4u <= g_ps2xRamBytes9711; a += 4u)
    {
        uint32_t v;
        memcpy(&v, ram + a, 4u);
        if (v != old)
            continue;
        if (inside(a, oldOff, kFontBytes) || inside(a, fontOff, kFontBytes) || inside(a, headOff, kLinkBytes))
            continue;
        memcpy(ram + a, &font, 4u);
        ++moved;
    }
    return moved;
}

void ps2xFontButtonSlots10000(uint8_t *ram, uint32_t font, int swapped)
{
    /* SetSlotRecord_702D34(i, j): slot i of the table at font+0x3C = (records at font+0x38) + j * 0x18 */
    const uint32_t records = rd32(ram, font + 0x38u), table = rd32(ram, font + 0x3Cu);
    if (font == 0u || records == 0u || table == 0u)
        return;
    wr32(ram, table, records + (swapped ? 0x18u : 0u));
    wr32(ram, table + 4u, records + (swapped ? 0u : 0x18u));
}
