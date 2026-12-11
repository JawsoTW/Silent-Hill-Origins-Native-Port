// 0x1D5578 StepEventState_1D5578(obj, event): obj {+0 last event, +4 state, +8 vtable (+0x78 / +0x90 this-offsets,
// +0x7C / +0x94 methods), +0x84 entries (0x98 bytes each: +0 kind, +0x88 slot, +0x94), +0x88 entry count, +0x8C
// current entry, +0x90, +0x94 / +0x98 handles, +0x9C}. busy = 0x1D2E08(obj + 4, &event), which may change the event.
// Event 9 in states 4 and 10..13 marks the current entry's slot in the table at *0x6F8838 with 0xDEADF00D when that
// entry's kind is 0x16 and then drops the event. Then by state (a jump table at 0x6A1230):
// 1: events 2, 9 and 11 call method 0x7C(2) and become 14. 3, 7, 10, 12: event 3 becomes 9 and 9 becomes 8.
// 11: event 3 calls method 0x94(0, 0, 0, 0, 0), clears +0x8C, frees the +0x94 / +0x98 handles (0x1D65A8 / 0x1D65B8),
// clears +0x90 and each entry's +0x94, empties the list and becomes 14. 13: events other than 0, 10, 13, 14 call
// method 0x7C(2) and become 13. Event 6 becomes 2 while *0x6F8830 is 0.
// When not busy the event picks a call of method 0x94 (a jump table at 0x6A1270) with a message from 0x6A1120..
// 0x6A1210 (4 picks 3 or 4 by the state); event 13 also resets the state to 0 and 14 only does that. The event
// ends up in obj+0 and is returned.
// the prologue's saves (s0 / s1 as quadwords, ra), which 0x1D2E08 sees next to the event
// method at vtable+fnOff on obj + (int16)vtable[thisOff]
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5578, StepEventState_1D5578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kSlotTable = 0x6F8838u, kGate = 0x6F8830u, kMsg13 = 0x6F882Cu;
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x40);
    const uint32_t eventAt = f.at(0);
    auto saveQ = [&](uint32_t off, int r)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(f.at(off), q[0]);
        g.st64(f.at(off + 8u), q[1]);
    };
    saveQ(0x30u, 16);
    saveQ(0x20u, 17);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    g.st32(eventAt, arg(ctx, 1));
    call(rdram, ctx, runtime, 0x1D2E08u, {obj + 4u, eventAt});
    const uint64_t busy = reg64(ctx, 2);
    auto event = [&]() { return g.ld32(eventAt); };
    auto setEvent = [&](uint32_t e) { g.st32(eventAt, e); };
    auto method = [&](uint32_t thisOff, uint32_t fnOff, std::initializer_list<uint32_t> rest)
    {
        const uint32_t vt = g.ld32(obj + 8u);
        const uint32_t self = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + thisOff))));
        const uint32_t fn = g.ld32(vt + fnOff);
        uint32_t a[6] = {self};
        size_t n = 1;
        for (uint32_t v : rest) a[n++] = v;
        switch (n)
        {
        case 2: call(rdram, ctx, runtime, fn, {a[0], a[1]}); break;
        default: call(rdram, ctx, runtime, fn, {a[0], a[1], a[2], a[3], a[4], a[5]}); break;
        }
    };
    const uint32_t state0 = g.ld32(obj + 4u);
    if (event() == 9 && (state0 - 10u < 4u || state0 == 4))
    {
        const uint32_t entries = g.ld32(obj + 0x84u);
        const uint32_t entry = g.ld32(obj + 0x8Cu) * 0x98u + entries;
        setReg(ctx, 4, entries);
        setReg(ctx, 5, 0x16);
        if (g.ld32(entry) == 0x16)
        {
            const uint32_t table = g.ld32(kSlotTable);
            g.st32(g.ld32(entry + 0x88u) * 0x34u + table - 0x30u, 0xDEADF00Du);
            setReg(ctx, 4, table);
            setReg(ctx, 5, 0x34);
            setReg(ctx, 6, 0x700000u);
            setEvent(0);
        }
    }
    const uint32_t state = g.ld32(obj + 4u);
    switch (state)
    {
    case 1:
    {
        const uint32_t e = event();
        if (e == 2 || e == 9 || e == 11)
        {
            method(0x78u, 0x7Cu, {2});
            setEvent(14);
        }
        break;
    }
    case 3: case 7: case 10: case 12:
        if (event() == 3)
            setEvent(9);
        else if (event() == 9)
            setEvent(8);
        break;
    case 11:
        if (event() == 3)
        {
            method(0x90u, 0x94u, {0, 0, 0, 0, 0});
            g.st32(obj + 0x8Cu, 0);
            if (const uint32_t h = g.ld32(obj + 0x94u))
                call(rdram, ctx, runtime, 0x1D65A8u, {obj, h});
            if (const uint32_t h = g.ld32(obj + 0x98u))
                call(rdram, ctx, runtime, 0x1D65B8u, {obj, h});
            g.st32(obj + 0x90u, 0);
            uint32_t off = 0;
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x88u)); ++i, off += 0x98u)
                g.st32(off + g.ld32(obj + 0x84u) + 0x94u, 0);
            g.st32(obj + 0x88u, 0);
            setEvent(14);
        }
        break;
    case 13:
    {
        const uint32_t e = event();
        if (e != 0 && e != 10 && e != 13 && e != 14)
        {
            method(0x78u, 0x7Cu, {2});
            setEvent(13);
        }
        break;
    }
    default:
        break;
    }
    if (event() == 6 && g.ld32(kGate) == 0)
        setEvent(2);
    uint32_t result = event();
    if (busy == 0)
    {
        const uint32_t e = event();
        if (e < 15u)
        {
            static const uint32_t kMsg[] = {0, 0x6A1120u, 0x6A1138u, 0x6A1150u, 0x6A1168u, 0x6A1180u, 0, 0x6A1198u,
                                            0x6A11B0u, 0x6A11D0u, 0x6A11F0u, 0x6A1210u};
            switch (e)
            {
            case 1: method(0x90u, 0x94u, {kMsg[1], 0, 0, 0, 0}); break;
            case 3: method(0x90u, 0x94u, {kMsg[3], 2, 5, 0, 0}); break;
            case 4:
            {
                const uint32_t s = g.ld32(obj + 4u);
                const bool inMenu = s == 1 || s == 3 || s == 7 || s == 12 || s == 10;
                method(0x90u, 0x94u, {kMsg[4], 2, inMenu ? 3u : 4u, 0, 0});
                break;
            }
            case 2: case 5: case 8: case 9: case 10: case 11:
                method(0x90u, 0x94u, {kMsg[e], 3, 2, 0, 0});
                break;
            case 6: method(0x90u, 0x94u, {g.ld32(kGate), 3, 2, 0, 0}); break;
            case 7: method(0x90u, 0x94u, {kMsg[7], 2, 4, 0, 0}); break;
            case 12: method(0x90u, 0x94u, {g.ld32(obj + 0x9Cu), 2, 1, 0, 0}); break;
            case 13:
                method(0x90u, 0x94u, {g.ld32(kMsg13), 1, 0, 0, 0});
                [[fallthrough]];
            case 14:
                g.st32(obj + 4u, 0);
                setEvent(0);
                break;
            default: // 0
                break;
            }
            result = event();
        }
    }
    g.st32(obj, result);
    setReg(ctx, 2, result);
    retVoid(ctx);
}
