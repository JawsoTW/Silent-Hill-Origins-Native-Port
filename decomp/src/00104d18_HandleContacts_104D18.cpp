// 0x104D18 HandleContacts_104D18(world): finds the first contact between two different owners that can hit each
// other and handles it. Groups: +4 of them at +8 (0xC each, the current one kept at +0x10), only those whose mask +4
// has
// a bit of +0x18; records: group +0 of them at group +8 (0x80 each, kept at +0x14); a record whose shape (+0x60) has
// flag 0x40 lists contacts at shape +0x2C (next +0x10), each with a pair at +0xC whose two bodies (+0xB4, +0xBC) have
// owners (+0x28). The hitter is B's owner unless A's is the player's (*world + 0x44); it must be of type 1, 2 or 4
// (jump table 0x689870), and its methods 0x30, the other's 0x38 and its 0x48 must agree. Then (each a virtual call
// through the owner's +4, the this offset at the slot and the function 4 after it) an attack flag comes from 0x78,
// 0xF0,
// the other's 0x70 and 0x68 and the hitter's 0x60; the other's 0x28 names an item looked up in the hitter's body
// (FindItemById60_105A10); a type 1 hitter gets 0x108 (0x689860, 0.3, 0.125, 0.075); the strength is 0xA0 (times 3
// unless the other's 0xF8); 0xA8 is told. Unless the other's 0x50 and not the hitter's 0x60 (a push only), the
// other's
// 0xB8 gets the hit (flags 0x10 | 1 (0x60), 4 (0x80), 0x10 (attack), 8 (0x88), 0x200 (0x98), the record's +0x40 -
// +0x64
// way, the item, the strength); else its 0xD8 when 0x50. With the other's 0xE8 it is a push too. Place_105A80 places
// them (pair +0xC and +0 points); after a hit an effect (Global33861C_1586D8, _157820 with the strength as a whole
// number, the contact point and the way, or straight up if the other's 0xB0). Gives back 0xC (0 with no groups) when
// nothing was hit.PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU
// rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x104D18, HandleContacts_104D18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0);
    const bool anyGroups = g.ld32(world + 4) != 0;
    const Frame frame(ctx, 0x130);
    const uint32_t at = frame.at(0x10), base = frame.at(0x20), way = frame.at(0x30), hit = frame.at(0x40);
    const uint32_t up = frame.at(0x50), fxAt = frame.at(0x60), fxWay = frame.at(0x70);
    // a virtual method of obj: the this offset at vtable + slot, the function 4 after it
    auto virt = [&](uint32_t obj, uint32_t slot) {
        const uint32_t vtable = g.ld32(obj + 4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {obj + delta});
    };
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    // sets or clears a bit of the hit's flags (+4)
    auto flag = [&](uint32_t bit, bool on) {
        const uint32_t flags = g.ld32(hit + 4);
        g.st32(hit + 4, on ? flags | bit : flags & ~bit);
    };

    for (uint32_t i = 0; i < g.ld32(world + 4); ++i)
    {
        const uint32_t group = g.ld32(world + 8) + i * 0xC;
        g.st32(world + 0x10, group);
        if ((g.ld32(world + 0x18) & g.ld32(group + 4)) == 0)
            continue;
        for (uint32_t j = 0; j < g.ld32(g.ld32(world + 0x10)); ++j)
        {
            const uint32_t record = g.ld32(g.ld32(world + 0x10) + 8) + j * 0x80;
            g.st32(world + 0x14, record);
            const uint32_t shape = g.ld32(record + 0x60);
            uint32_t contact = (g.ld32(shape + 8) & 0x40) ? g.ld32(shape + 0x2C) : 0;
            for (; contact != 0; contact = g.ld32(contact + 0x10))
            {
                const uint32_t pair = g.ld32(contact + 0xC);
                const uint32_t bodyA = g.ld32(pair + 0xB4), bodyB = g.ld32(pair + 0xBC);
                const uint32_t ownerA = g.ld32(bodyA + 0x28), ownerB = g.ld32(bodyB + 0x28);
                if (ownerA == ownerB || ownerA == 0 || ownerB == 0)
                    continue;
                // the hitter is B's owner unless A's is the player's
                const uint32_t player = g.ld32(world);
                const bool swap = player != 0 && ownerA == player + 0x44;
                const uint32_t hitter = swap ? ownerA : ownerB, other = swap ? ownerB : ownerA;
                uint32_t otherBody = swap ? bodyB : bodyA;
                const uint32_t type = g.ld32(hitter);
                if (!(type < 6 && (type == 1 || type == 2 || type == 4)))
                    continue;
                setReg(ctx, 5, other); // a1, a2: left from the checks
                setReg(ctx, 6, bodyA);
                if (virt(hitter, 0x30) == 0 || virt(other, 0x38) == 0 || virt(hitter, 0x48) == 0)
                    continue;

                // the attack flag
                bool attack = true;
                if (virt(hitter, 0x78) == 0 && virt(hitter, 0xF0) == 0)
                {
                    if (virt(other, 0x70) != 0)
                        attack = false;
                    else if (virt(other, 0x68) != 0)
                        attack = virt(hitter, 0x60) != 0;
                }
                const uint32_t itemId = virt(other, 0x28);
                setReg(ctx, 5, 0x690000u); // a1: the upper half of 0x689860, loaded either way
                if (g.ld32(hitter) == 1)
                {
                    setReg(ctx, 5, 0x689860u);
                    ctx->f[12] = asFloat(0x3E99999Au); // 0.3
                    ctx->f[13] = 0.125f;
                    ctx->f[14] = asFloat(0x3D99999Au); // 0.075
                    virt(hitter, 0x108);
                }
                const uint32_t item = itemId != 0 ? call(rdram, ctx, runtime, 0x105A10u, {itemId, otherBody}) : 0u;
                bool pushOnly = false;
                if (virt(other, 0x50) != 0)
                    pushOnly = virt(hitter, 0x60) == 0;
                virt(hitter, 0xA0);
                float strength = ctx->f[0];
                setReg(ctx, 5, g.ld32(other + 4)); // a1: left from finding the method
                if (virt(other, 0xF8) == 0)
                    strength = FPU_MUL_S(strength, 3.0f);
                setReg(ctx, 5, other);
                virt(hitter, 0xA8);
                copy3(at, pair + 0xC);
                copy3(base, pair);
                const uint32_t rec = g.ld32(world + 0x14);
                for (uint32_t o = 0; o < 12; o += 4)
                    g.stf(way + o, FPU_SUB_S(g.ldf(rec + 0x40 + o), g.ldf(rec + 0x64 + o)));
                if (!pushOnly)
                {
                    g.st32(hit + 0, 0);
                    g.st32(hit + 4, 0x10);
                    flag(0x1, virt(hitter, 0x60) != 0);
                    flag(0x4, virt(hitter, 0x80) != 0);
                    flag(0x10, attack);
                    flag(0x8, virt(hitter, 0x88) != 0);
                    flag(0x200, virt(hitter, 0x98) != 0);
                    setReg(ctx, 5, hitter);
                    setReg(ctx, 6, hit);
                    setReg(ctx, 7, way);
                    setReg(ctx, 8, item);
                    ctx->f[12] = strength;
                    virt(other, 0xB8);
                }
                else if (virt(other, 0x50) != 0)
                {
                    setReg(ctx, 5, hitter);
                    virt(other, 0xD8);
                }
                if (virt(other, 0xE8) != 0)
                    pushOnly = true;
                const uint32_t placed =
                    call(rdram, ctx, runtime, 0x105A80u, {world, other, at, base, way, pushOnly ? 1u : 0u});
                if (pushOnly)
                {
                    setReg(ctx, 2, placed);
                    retVoid(ctx);
                    return;
                }
                // the hit effect: along the way, or straight up
                copy3(up, way);
                if (virt(other, 0xB0) != 0)
                {
                    g.stf(up + 0, 0.0f);
                    g.stf(up + 4, 1.0f);
                    g.stf(up + 8, 0.0f);
                }
                copy3(fxAt, at);
                copy3(fxWay, up);
                const uint32_t effects = call(rdram, ctx, runtime, 0x1586D8u);
                call(rdram, ctx, runtime, 0x157820u, {effects, static_cast<uint32_t>(cvtWS(strength)), fxAt, fxWay});
                retVoid(ctx);
                return;
            }
        }
    }
    setReg(ctx, 2, anyGroups ? 0xC : 0); // v0: 0xC is left from the loop's 12-byte step
    retVoid(ctx);
}
