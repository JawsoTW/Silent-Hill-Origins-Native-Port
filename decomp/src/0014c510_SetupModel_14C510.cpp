// 0x14C510 SetupModel_14C510(unused, out, def, owner): sets up a model from its definition. Finds def's entry in
// the dictionary at 0x338B2C (Call18D538_1902E0 (0x1902E0)), leaves when there is none; out +0 = its clump
// (CallIfField64_18C978 (0x18C978)), +4 = the clump's hierarchy (Query2266F0_206F90 (0x206F90)), attached
// (RpHAnimHierarchyAttach_250638 (0x250638)); +8 = def +0x54 - 2 for kinds 3..11 (a jump table), else 0. Every atomic
// gets the owner's bit (GetF6CField4_127010 (0x127010), RpClumpForAllAtomics_255168 (0x255168), callback 0x14D390);
// +0x10 = a copy of def's name (DuplicateString_206D58 (0x206D58)), +0x14 = def. When def +0x50 is 2 it builds the
// link
// table +0xC (_2023C0 (0x2023C0) 0x2C bytes, ClearSix_RetObj_105568 (0x105568), InitTable_105588 (0x105588) with the
// identity matrix at 0x6BEF60) from the entry's link records (GetField6C_18C9D0 (0x18C9D0); 0x20 bytes, grouped by
// +8):
// per group SetBuffer_1055F0 (0x1055F0), per record AddItem_105650 (0x105650) with the two bones found by id in the
// hierarchy (0 / 1 when missing), then AdvanceField10By12_105820 (0x105820); last ClearFields28And10_105838
// (0x105838)
// and +0x24 from the owner. Ends with a notice through 0x6B4768 carrying the clump.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14C510, SetupModel_14C510, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 1), def = arg(ctx, 2), owner = arg(ctx, 3);
    if (def == 0)
    {
        retVoid(ctx); // v0: as it came in
        return;
    }
    const Frame frame(ctx, 0xC0);
    const uint32_t notice = frame.at(0), ownerAt = frame.at(0x10);
    const uint32_t entry = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(0x338B2Cu), def});
    if (entry == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(out + 0x0, call(rdram, ctx, runtime, 0x18C978u, {entry}));
    g.st32(out + 0x4, call(rdram, ctx, runtime, 0x206F90u, {g.ld32(out + 0x0)}));
    call(rdram, ctx, runtime, 0x250638u, {g.ld32(out + 0x4)});
    const uint32_t kind = g.ld32(def + 0x54) - 3;
    g.st32(out + 0x8, kind < 9 ? kind + 1 : 0u);
    const uint32_t bit = call(rdram, ctx, runtime, 0x127010u, {owner});
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(out + 0x0), 0x14D390u, 1u << (bit & 31)});
    g.st32(out + 0x10, call(rdram, ctx, runtime, 0x206D58u, {def, 0}));
    g.st32(out + 0x14, def);
    if (g.ld32(def + 0x50) != 2)
    {
        g.st32(out + 0xC, 0);
    }
    else
    {
        const uint32_t links = call(rdram, ctx, runtime, 0x18C9D0u, {entry});
        g.st32(ownerAt, owner + 4);
        const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x2C, 2});
        g.st32(out + 0xC, call(rdram, ctx, runtime, 0x105568u, {mem}));
        // the number of groups (runs of records with the same +8)
        int32_t groups = 0;
        const int32_t records = static_cast<int32_t>(g.ld32(links + 0));
        if (records > 0)
        {
            uint32_t last = 0xFFFFFFFFu;
            for (int32_t r = 0; r < records; ++r)
            {
                const uint32_t key = g.ld32(g.ld32(links + 4) + 0x20 * r + 8);
                if (key != last)
                {
                    last = key;
                    ++groups;
                }
            }
        }
        // the identity matrix
        const uint32_t identity = 0x6BEF60u;
        for (uint32_t o : {0x30u, 0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(identity + o, 0.0f);
        for (uint32_t o : {0x0u, 0x28u, 0x14u})
            g.stf(identity + o, 1.0f);
        g.st32(identity + 0xC, g.ld32(identity + 0xC) | 0x20003u);
        call(rdram, ctx, runtime, 0x105588u, {g.ld32(out + 0xC), static_cast<uint32_t>(groups), identity, owner});
        // a bone's index in the hierarchy by its id, -1 when it has none
        auto findBone = [&](uint32_t hier, uint32_t id) {
            const int32_t bones = static_cast<int32_t>(g.ld32(hier + 4));
            for (int32_t b = 0; b < bones; ++b)
                if (g.ld32(g.ld32(hier + 0x10) + 0x10 * b) == id)
                    return b;
            return -1;
        };
        int32_t i = 0;
        for (int32_t group = 0; group < groups; ++group)
        {
            const uint32_t recs = g.ld32(links + 4);
            const int32_t total = static_cast<int32_t>(g.ld32(links + 0));
            const uint32_t key = g.ld32(recs + 0x20 * i + 8);
            int32_t end = i;
            if (i < total)
                for (end = i + 1; end < total && g.ld32(recs + 0x20 * end + 8) == key; ++end)
                    ;
            const int32_t run = end - i;
            setReg(ctx, 6, key); // a2 / a3 / t0: left
            setReg(ctx, 7, recs);
            setReg(ctx, 8, static_cast<uint32_t>(total));
            call(rdram, ctx, runtime, 0x1055F0u, {g.ld32(out + 0xC), static_cast<uint32_t>(run)});
            for (int32_t k = 0; k < run; ++k)
            {
                const uint32_t hier = g.ld32(out + 4);
                const uint32_t rec = g.ld32(links + 4) + 0x20 * i;
                ++i;
                int32_t bone = findBone(hier, g.ld32(rec + 0));
                int32_t parent = findBone(hier, g.ld32(rec + 4));
                if (parent < 0)
                    parent = 1;
                if (bone < 0)
                    bone = 0;
                const uint32_t nodes = g.ld32(hier + 0x10);
                const uint32_t boneAt = g.ld32(nodes + 0x10 * bone + 0xC) + 0x50;
                const uint32_t parentAt = g.ld32(nodes + 0x10 * parent + 0xC) + 0x50;
                ctx->f[12] = g.ldf(rec + 0xC);
                ctx->f[13] = g.ldf(rec + 0x10);
                call(rdram, ctx, runtime, 0x105650u,
                     {g.ld32(out + 0xC), boneAt, parentAt, rec + 0x14, static_cast<uint32_t>(bone), 2, 3});
            }
            setReg(ctx, 5, static_cast<uint32_t>(run)); // a1: left
            call(rdram, ctx, runtime, 0x105820u, {g.ld32(out + 0xC)});
        }
        call(rdram, ctx, runtime, 0x105838u, {g.ld32(out + 0xC)});
        const uint32_t info = g.ld32(g.ld32(g.ld32(ownerAt) + 8) + 0x7C);
        g.st32(g.ld32(out + 0xC) + 0x24, info != 0 ? g.ld32(info + 4) : 0u);
    }
    const uint32_t handle = g.ld32(0x6B4768u), clump = g.ld32(out + 0x0);
    if (handle == g.ld32(0x701A70u))
    {
        ret(ctx, handle); // v0: the empty handle
        return;
    }
    if (g.ld32(handle) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(notice + 0, handle);
    g.st32(notice + 4, clump);
    call(rdram, ctx, runtime, 0x1FF460u, {notice});
    retVoid(ctx);
}
