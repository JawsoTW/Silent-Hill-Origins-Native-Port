// 0x1D2208 HandleLoadMenuEvent_1D2208(menu, event, extra): the load menu's answer to events 13 and 14 (*event);
// other events return 0 at once. In mode 12 (*menu) it first sets the flag at 0x339B60.
// - Event 13: the object at 0x339168 ends its action (EndAction_1AFB78(obj, 1, 1)) and the loaded chunk
//   [0x339B70] is checked (LoadChunkIfValid on the store FindOrCreate_6B4144); nothing more happens without a valid
//   one. It reads the flag "0x6A0DC0"/"0x6A0DC8" (kind 1) and, when it is set, lets go of the holder at 0x6F86D0 (unless it is the shared one
//   at 0x701A70 or empty), resets that flag (mode 1, 0), sets float 5 to 0 (SetFloat6BF9A0), links the named pairs
//   and clears 0x6F882C. Otherwise it reads tables 1 and 2 into the names at 0x6A0DD0 (kind 7) and, when both are
//   set, lets go of the same holder and reads tables 0xB and 0xC as two points (kind 8, at 0x6A0D88; sp+0x40 and
//   sp+0x30). When both points read, it builds a camera vector from the second one (crossed with (0, 1, 0)), clears
//   its flags (ClearFlags20003) and sets it (SetCamera6BEEF0). Then it hands both names to Call179FF8_6A0888.
// - Both events then call the callback at 0x339B78 (when set) with (menu, event, extra), free the chunk [0x339B70]
//   and clear 0x339B70 and 0x339B74. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1D2208, HandleLoadMenuEvent_1D2208, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x110);
    static const struct { int reg; uint32_t at; } saves[] = {{21, 0xB0}, {23, 0x90}, {16, 0x100}, {17, 0xF0}, {18, 0xE0}, {19, 0xD0}, {20, 0xC0}, {22, 0xA0}, {30, 0x80}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x70u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t menu = reg64(ctx, 4), event = reg64(ctx, 5);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    setReg64(ctx, 21, event);
    setReg64(ctx, 23, menu);
    g.st32(sp + 0x60u, arg(ctx, 2));
    const uint32_t ev = static_cast<uint32_t>(event), mn = static_cast<uint32_t>(menu);

    // lets go of the holder at 0x6F86D0 unless it is the shared one or empty; a0/v0 as the game leaves them
    const auto releaseHolder = [&](uint32_t v0OnShared) {
        setReg(ctx, 4, 0x700000u);
        const uint32_t holder = g.ld32(0x6F86D0u);
        const uint32_t shared = g.ld32(0x701A70u);
        setReg(ctx, 5, holder);
        setReg(ctx, 3, shared);
        if (holder == shared)
        {
            if (v0OnShared)
                setReg(ctx, 2, v0OnShared);
            return;
        }
        setReg(ctx, 2, g.ld32(holder));
        setReg(ctx, 4, sp);
        if (g.ld32(holder) == 0)
            return;
        g.st32(sp, holder);
        g.st32(sp + 4u, 0u);
        callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
    };
    // the store's entry for name (FindOrCreate_6B4144, FindOrAddByName(store, name, create)); 0 when either fails
    // (storeInDelay: the game copies the store to a0 in the test's delay slot, so a0 is 0 without one)
    const auto findEntry = [&](uint32_t name, uint32_t create, bool storeInDelay) -> uint64_t {
        const uint64_t store = callAt(0x1F48D0u); // FindOrCreate_6B4144()
        if (storeInDelay)
            setReg64(ctx, 4, store);
        if (store == 0)
            return 0;
        setReg64(ctx, 4, store);
        setReg(ctx, 5, name);
        setReg(ctx, 6, create);
        const uint64_t entry = callAt(0x1F4F58u); // FindOrAddByName(store, name, create)
        setReg64(ctx, 4, entry);
        return entry;
    };

    const auto body = [&]() -> bool { // false: other events, return at once
        const uint32_t kind = g.ld32(ev) - 0xDu;
        setReg(ctx, 2, kind < 2u ? 1u : 0u);
        if (kind >= 2u)
            return false;
        uint32_t current;
        setReg(ctx, 2, 0xCu);
        if (g.ld32(mn) != 0xCu)
            current = g.ld32(ev);
        else
        {
            setReg(ctx, 3, 0x340000u);
            setReg(ctx, 2, 1u);
            g.st32(0x339B60u, 1u);
            current = g.ld32(ev);
        }
        setReg(ctx, 3, current);
        setReg(ctx, 2, 0xDu);
        setReg(ctx, 22, 0x340000u);
        setReg(ctx, 30, 0x340000u);
        if (current != 0xDu)
            return true;

        setReg(ctx, 2, 0x340000u);
        setReg(ctx, 5, 1u);
        setReg(ctx, 4, g.ld32(0x339168u));
        setReg(ctx, 6, 1u);
        callAt(0x1AFB78u); // EndAction_1AFB78(obj, 1, 1)
        const uint32_t chunk = g.ld32(0x339B70u);
        setReg(ctx, 16, chunk);
        setReg64(ctx, 4, callAt(0x1F48D0u)); // FindOrCreate_6B4144()
        setReg(ctx, 5, chunk);
        const uint64_t valid = callAt(0x1F55D8u); // LoadChunkIfValid(store, chunk)
        setReg(ctx, 17, 0x6A0000u);
        if (valid == 0)
            return true;
        {
            setReg(ctx, 16, 0x6A0000u);
            g.st32(sp + 0x50u, 0u);
            setReg(ctx, 18, sp + 0x50u);
            setReg(ctx, 19, 0x6A0000u);
            setReg(ctx, 20, 0x6A0000u);
            bool read = false;
            {
                const bool store = callAt(0x1F48D0u) != 0; // FindOrCreate_6B4144()
                setReg(ctx, 16, 0x6A0DC0u);
                setReg(ctx, 17, 0x6A0DC8u);
                if (store)
                {
                    setReg64(ctx, 4, reg64(ctx, 2));
                    setReg(ctx, 5, 0x6A0DC0u);
                    setReg(ctx, 6, 0u);
                    const uint64_t entry = callAt(0x1F4F58u); // FindOrAddByName(store, name, 0)
                    setReg64(ctx, 4, entry);
                    if (entry != 0)
                    {
                        setReg(ctx, 5, 0x6A0DC8u);
                        setReg(ctx, 6, sp + 0x50u);
                        read = callAt(0x1F4D20u) != 0; // Call1F5340Kind1(entry, 0x6A0DC8, &flag)
                    }
                }
            }
            setReg(ctx, 2, read ? 1u : 0u);
            const uint32_t flag = g.ld32(sp + 0x50u);
            setReg(ctx, 2, flag);
            if (read && flag != 0)
            {
                setReg(ctx, 2, 0x700000u);
                releaseHolder(0u);
                setReg(ctx, 16, 0x6A0DC0u);
                if (callAt(0x1F48D0u) != 0) // FindOrCreate_6B4144()
                {
                    setReg(ctx, 17, 0x6A0DC8u);
                    setReg64(ctx, 4, reg64(ctx, 2));
                    setReg(ctx, 5, 0x6A0DC0u);
                    setReg(ctx, 6, 1u);
                    const uint64_t entry = callAt(0x1F4F58u); // FindOrAddByName(store, name, 1)
                    setReg64(ctx, 4, entry);
                    if (entry != 0)
                    {
                        setReg(ctx, 5, 0x6A0DC8u);
                        setReg(ctx, 6, 0u);
                        callAt(0x1F4BB8u); // Call1F5080Mode1Ref(entry, 0x6A0DC8, 0)
                    }
                }
                else
                    setReg(ctx, 17, 0x6A0DC8u);
                ctx->f[12] = 0.0f;
                setReg(ctx, 4, 5u);
                callAt(0x17E440u); // SetFloat6BF9A0(5, 0)
                callAt(0x1CF748u); // LinkNamedPairs()
                setReg(ctx, 2, 0x700000u);
                g.st32(0x6F882Cu, 0u);
                return true;
            }
        }
        // the two names (tables 1 and 2, kind 7)
        g.st32(sp + 0x54u, 0u);
        setReg(ctx, 18, sp + 0x54u);
        g.st32(sp + 0x58u, 0u);
        for (uint32_t which = 1; which <= 2; ++which)
        {
            const uint32_t into = sp + 0x50u + 4u * which;
            setReg(ctx, 18, into);
            setReg(ctx, 4, which);
            const uint64_t table = callAt(0x139120u); // GetTable68EA90(which)
            setReg64(ctx, 17, table);
            setReg(ctx, 16, 0x6A0DD0u);
            if (which == 1)
                setReg(ctx, 19, 0x6A0000u);
            const uint64_t entry = findEntry(0x6A0DD0u, 0u, which == 2);
            if (entry != 0)
            {
                setReg64(ctx, 5, table);
                setReg(ctx, 6, into);
                callAt(0x1F4DD0u); // Call1F5340Kind7(entry, table, into)
            }
        }
        const uint32_t first = g.ld32(sp + 0x54u);
        setReg(ctx, 2, first);
        setReg(ctx, 2, g.ld32(sp + 0x58u));
        if (first == 0)
            return true;
        if (g.ld32(sp + 0x58u) == 0)
        {
            setReg(ctx, 2, 0x700000u);
            return true;
        }
        setReg(ctx, 2, 0x700000u);
        releaseHolder(sp + 0x5Cu);
        // the two points (tables 0xB and 0xC, kind 8)
        const uint32_t extra = sp + 0x5Cu;
        bool both = true, firstRead = false;
        for (uint32_t which = 0xB; which <= 0xC; ++which)
        {
            setReg(ctx, 2, extra);
            g.st32(extra, 0u);
            setReg(ctx, 4, which);
            const uint64_t table = callAt(0x139120u); // GetTable68EA90(which)
            if (which == 0xB)
            {
                setReg(ctx, 20, extra);
                setReg(ctx, 19, 0x6A0000u);
            }
            setReg64(ctx, 17, table);
            setReg(ctx, 16, 0x6A0D88u);
            const uint64_t entry = findEntry(0x6A0D88u, 0u, which == 0xC);
            bool read = false;
            if (entry != 0)
            {
                setReg64(ctx, 5, table);
                setReg(ctx, 6, which == 0xB ? sp + 0x40u : sp + 0x30u);
                setReg(ctx, 7, extra);
                read = callAt(0x1F4E20u) != 0; // Call1F5340Kind8(entry, table, point, &extra)
            }
            if (which == 0xB)
            {
                firstRead = read;
                setReg(ctx, 18, read ? 1u : 0u);
            }
            else
            {
                setReg(ctx, 2, read ? 1u : 0u);
                both = read && firstRead;
            }
        }
        setReg(ctx, 4, g.ld32(sp + 0x54u));
        if (both)
        {
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[0] = 1.0f;
            g.st32(sp + 0x20u, 0u);
            g.stf(sp + 0x24u, 1.0f);
            g.st32(sp + 0x28u, 0u);
            float f5 = g.ldf(sp + 0x38u);
            const float f1 = g.ldf(sp + 0x20u);
            float f3 = g.ldf(sp + 0x30u);
            float f0 = g.ldf(sp + 0x34u);
            const float f4 = mul_s(f5, f1);
            float f2 = mul_s(f3, f1);
            f0 = mul_s(f0, f1);
            f2 = sub_s(f2, f4);
            f3 = sub_s(f0, f3);
            f5 = sub_s(f5, f0);
            ctx->f[0] = f0, ctx->f[1] = f1, ctx->f[2] = f2, ctx->f[3] = f3, ctx->f[4] = f4, ctx->f[5] = f5;
            g.stf(sp + 0x14u, f2);
            g.stf(sp + 0x18u, f3);
            g.stf(sp + 0x10u, f5);
            setReg(ctx, 16, sp + 0x10u);
            setReg(ctx, 4, sp + 0x10u);
            callAt(0x24B650u); // ClearFlags20003(vector)
            setReg(ctx, 4, sp + 0x10u);
            callAt(0x14AF08u); // SetCamera6BEEF0(vector)
            setReg(ctx, 4, g.ld32(sp + 0x54u));
        }
        setReg(ctx, 5, g.ld32(sp + 0x58u));
        callAt(0x1CF978u); // Call179FF8_6A0888(first, second)
        return true;
    };
    if (body())
    {
        const uint32_t callback = g.ld32(0x339B78u);
        setReg(ctx, 2, callback);
        setReg(ctx, 6, g.ld32(sp + 0x60u));
        if (callback != 0)
        {
            setReg64(ctx, 4, menu);
            setReg64(ctx, 5, event);
            callAt(callback); // callback(menu, event, extra)
        }
        const uint32_t chunk = g.ld32(0x339B70u);
        setReg(ctx, 4, chunk);
        if (chunk != 0)
            callAt(0x2022E0u); // OperatorDelete(chunk)
        g.st32(0x339B70u, 0u);
        g.st32(0x339B74u, 0u);
    }
    setReg(ctx, 2, 0u);
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x70u)), 8);
    retVoid(ctx);
}
