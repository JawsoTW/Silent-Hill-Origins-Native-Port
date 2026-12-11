// 0x2DAB60 AcquireBankBinding(bank, owner, alloc, allocArg): the binding between a bank and an owner (owner+0x4C
// holds a ring at +4 of bindings, linked at +0x14). An existing one gets its count (+0xC) raised. Otherwise, after
// 0x2DAE40(bank, owner, 1) agrees, a new one of 0x1C + 8 * (bank+0x14 + bank+0x16) bytes comes from alloc(size,
// allocArg) (then +0x10 = 1) or from CallAllocHook 0x2DC1D8(size, 0x3080A) (+0x10 = 0): +0 the bank, +4 / +8 its
// two tables of 8-byte entries (one per bank+0x14 / +0x16 key), count 0. Each entry is matched by key
// (Key16Compare 0x2DF450 of the bank's key at +0x10 / +0xC, 0x14 apart, with the owner's at +0x10 / +0x14, 0x18
// apart): the last match's index (halfword +4) and its value (+0x14) are kept. The binding goes to the ring's front.
// Returns it, or 0.
// 0xC0-byte frame: owner +0, the key count +4, the ring +8, the new link +0xC, a2 kept over calls +0x10, ra +0x20,
// fp +0x30, s7..s0 +0x40..+0xB0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DAB60, AcquireBankBinding, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t bank64 = reg64(ctx, 4); // compared and passed as the whole register
    const uint32_t bank = reg(ctx, 4), alloc = reg(ctx, 6);
    const uint64_t allocArg = reg64(ctx, 7);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x20u, ra);
    g.st32(sp, reg(ctx, 5));
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const uint32_t links = g.ld32(reg(ctx, 5) + 0x4Cu); // s4
    const uint32_t ring = links + 4u;
    for (uint32_t at = g.ld32(ring); at != ring; at = g.ld32(at))
        if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(at - 0x14u)))) == bank64)
        {
            const uint32_t found = at - 0x14u;
            g.st32(found + 0xCu, g.ld32(found + 0xCu) + 1u);
            return finish(found);
        }
    setReg64(ctx, 4, bank64);
    setReg(ctx, 5, g.ld32(sp));
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x2DAE40u);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    const uint32_t size = g.ld16(bank + 0x14u) * 8u + (g.ld16(bank + 0x16u) * 8u + 0x1Cu);
    uint32_t binding;
    setReg(ctx, 4, size);
    if (alloc != 0)
    {
        setReg64(ctx, 5, allocArg);
        call(rdram, ctx, runtime, alloc);
        binding = reg(ctx, 2);
        if (binding == 0)
            return finish(0);
        g.st32(binding + 0x10u, 1);
    }
    else
    {
        setReg(ctx, 5, 0x3080Au);
        call(rdram, ctx, runtime, 0x2DC1D8u);
        binding = reg(ctx, 2);
        if (binding == 0)
            return finish(0);
        g.st32(binding + 0x10u, 0);
    }
    const uint32_t first = binding + 0x1Cu;
    g.st32(binding + 4u, first);
    g.st32(sp + 8u, ring);
    g.st32(sp + 0xCu, binding + 0x14u);
    g.st32(binding, bank);
    g.st32(binding + 0xCu, 0);
    g.st32(binding + 8u, first + g.ld16(bank + 0x14u) * 8u);
    // the entries: for each of the bank's keys, the owner's matching key
    const auto match = [&](uint32_t countOff, uint32_t ownerCountOff, uint32_t bankKeys, uint32_t ownerKeys, uint32_t table) {
        const uint32_t n = g.ld16(bank + countOff);
        g.st32(sp + 4u, n);
        const uint32_t m = g.ld16(g.ld32(g.ld32(sp) + 0x4Cu) + ownerCountOff);
        for (uint32_t i = 0; i < n; i = (i + 1u) & 0xFFFFu)
            for (uint32_t j = 0; j < m; j = (j + 1u) & 0xFFFFu)
            {
                const uint32_t mine = g.ld32(links + ownerKeys) + j * 0x18u;
                setReg(ctx, 5, g.ld32(g.ld32(bank + bankKeys) + i * 0x14u));
                setReg(ctx, 4, g.ld32(mine));
                setReg(ctx, 6, 0x18);
                uint8_t a2[16];
                std::memcpy(a2, &ctx->r[6], 16);
                for (uint32_t k = 0; k < 16; ++k)
                    g.st8(sp + 0x10u + k, a2[k]);
                call(rdram, ctx, runtime, 0x2DF450u);
                for (uint32_t k = 0; k < 16; ++k)
                    a2[k] = static_cast<uint8_t>(g.ld8(sp + 0x10u + k));
                std::memcpy(&ctx->r[6], a2, 16);
                if (reg64(ctx, 2) == 0)
                {
                    g.st16(g.ld32(binding + table) + i * 8u + 4u, static_cast<uint16_t>(j));
                    g.st32(g.ld32(binding + table) + i * 8u, g.ld32(g.ld32(links + ownerKeys) + j * 0x18u + 0x14u));
                }
            }
    };
    match(0x14u, 0xCu, 0x10u, 0x10u, 4u);
    match(0x16u, 0xEu, 0xCu, 0x14u, 8u);
    // to the front of the ring
    g.st32(binding + 0x14u, g.ld32(links + 4u));
    g.st32(binding + 0x18u, g.ld32(sp + 8u));
    g.st32(g.ld32(links + 4u) + 4u, g.ld32(sp + 0xCu));
    g.st32(links + 4u, g.ld32(sp + 0xCu));
    finish(binding);
}
