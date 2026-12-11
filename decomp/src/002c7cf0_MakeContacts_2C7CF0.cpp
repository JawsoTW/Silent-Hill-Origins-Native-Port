// 0x2C7CF0 MakeContacts_2C7CF0(state, groups, count, contacts, maxContacts): turns count contact groups for the
// same two ends (0x120 bytes each; the first one's ends +0x58/+0x5C and +0xD8/+0xDC: object and u16 index, 0xFFFF
// none) into contacts (0xE0 bytes each). An end's flags are its object's +8 (0 for none). When either end has flag
// 0x20 no contacts are made: each end with flag 0x40 only gets a touch record (below, contact 0) and 0 is
// returned. Otherwise CollideConvexPair_2C7A40 (f12 = state +0x70) fills contacts from slot 1 on, one per group
// that touches, until maxContacts - 1 are made; then either 0x2C8CC0 reduces them (when the word at gp-0x753C is
// set; f12 = state +0x74, its answer is the count) or the last one is moved to slot 0 (its +0xB0 word kept). When
// either end has flag 0x40, each contact made gives each such end a touch record: state +0x64 holds up to +0x6C
// records of 0x14 bytes (+0x68 used): +0 the object, +4 the other end's object and index (8 bytes), +0xC the
// contact, +0x10 the object's previous first record (+0x2C, which becomes this one). Returns the number of
// contacts.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C7CF0, MakeContacts_2C7CF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0), groups = arg(ctx, 1), count = arg(ctx, 2), contacts = arg(ctx, 3);
    const Frame frame(ctx, 0xC0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    g.st32(at(0), reg(ctx, 8));
    if (count == 0)
    {
        ret(ctx, 0);
        return;
    }
    // each end's object flags (+8), 0 for none
    g.st32(at(4), g.ld16(groups + 0x5C) == 0xFFFF ? 0u : g.ld32(g.ld32(groups + 0x58) + 8));
    g.st32(at(8), g.ld16(groups + 0xDC) == 0xFFFF ? 0u : g.ld32(g.ld32(groups + 0xD8) + 8));
    // a touch record for the end whose object is at +objAt, the other end at +otherAt
    auto touch = [&](uint32_t objAt, uint32_t otherAt, uint32_t contact) {
        const uint32_t used = g.ld32(state + 0x68);
        if (used >= g.ld32(state + 0x6C))
            return;
        const uint32_t object = g.ld32(groups + objAt);
        const uint32_t record = g.ld32(state + 0x64) + 0x14 * used;
        g.st32(state + 0x68, used + 1);
        g.st32(record, object);
        g.stu64(record + 4, g.ldu64(groups + otherAt));
        g.st32(record + 0xC, contact);
        g.st32(record + 0x10, g.ld32(object + 0x2C));
        g.st32(object + 0x2C, record);
    };
    if ((g.ld32(at(4)) & 0x20) || (g.ld32(at(8)) & 0x20)) // triggers: no contacts
    {
        if (g.ld32(at(4)) & 0x40)
            touch(0x58, 0xD8, 0);
        if (g.ld32(at(8)) & 0x40)
            touch(0xD8, 0x58, 0);
        ret(ctx, 0);
        return;
    }
    uint32_t slot = contacts + 0xE0;
    g.st32(at(0xC), slot);
    const uint32_t flags = g.ld32(at(4)) | g.ld32(at(8));
    g.st32(at(0x10), flags);
    uint32_t made = 0;
    const uint32_t room = g.ld32(at(0)) - 1;
    if (room != 0)
    {
        uint32_t group = groups;
        for (uint32_t k = 0; k < count && made < room; ++k, group += 0x120)
        {
            ctx->f[12] = g.ldf(state + 0x70);
            call(rdram, ctx, runtime, 0x2C7A40u, {group, slot});
            if (reg(ctx, 2) != 0)
            {
                ++made;
                slot += 0xE0;
            }
        }
    }
    uint32_t result = 0;
    if (made != 0)
    {
        if (g.ld32(reg(ctx, 28) - 0x753C) != 0)
        {
            ctx->f[12] = g.ldf(state + 0x74);
            call(rdram, ctx, runtime, 0x2C8CC0u, {g.ld32(at(0xC)), made, g.ld32(state + 0x7C), contacts, g.ld32(at(0))});
            result = reg(ctx, 2);
        }
        else // the last contact moves to slot 0, whose +0xB0 stays
        {
            const uint32_t keep = g.ld32(contacts + 0xB0), last = contacts + made * 0xE0;
            for (uint32_t o = 0; o < 0xE0; o += 8)
                g.stu64(contacts + o, g.ldu64(last + o));
            g.st32(contacts + 0xB0, keep);
            result = made;
        }
    }
    if (g.ld32(at(0x10)) & 0x40)
    {
        const bool touchA = g.ld32(at(4)) & 0x40, touchB = g.ld32(at(8)) & 0x40;
        for (uint32_t k = 0; k < result; ++k)
        {
            if (touchA)
                touch(0x58, 0xD8, contacts + 0xE0 * k);
            if (touchB)
                touch(0xD8, 0x58, contacts + 0xE0 * k);
        }
    }
    ret(ctx, result);
}
