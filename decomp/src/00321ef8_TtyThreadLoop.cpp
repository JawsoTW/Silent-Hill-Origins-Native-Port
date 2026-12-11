// TESTED (first pass) in the never-return (jump-out) mode of kit decomp-0900 (JUMPOUT=1, JUMPOUT_NORET = the four
// handlers 0x321250 0x3211D0 0x321290 0x323B70): 4000 cases, 0 differ, compared at the first handler call. The
// ordinary kit cannot run it (endless loop). The saves and s-registers are mirrored because the frame is live there.
// 0x321EF8 TtyThreadLoop(ring): the TTY output thread. Each time the semaphore *0x7296C0 is signalled
// (WaitSema 0x321360), it takes the next entry of the ring: the counter at +0 (its low 9 bits are the index; it is
// stored back as index + 1), entries of two bytes at +8 (kind, then data). Kind 0 -> 0x321250(data), 1 ->
// 0x3211D0(data), 2 -> 0x321290(data), any other -> 0x323B70 (a0 = 0x6B24C0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x321EF8, TtyThreadLoop, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t ring = arg(ctx, 0);
    const uint32_t kinds = ring + 8u, data = ring + 9u;
    constexpr uint32_t kSema = 0x7296C0u;
    // the game's saves (sd) and its s-registers, which are live while the loop runs
    for (auto [at, r] : {std::pair{0x10u, 17}, {0x60u, 22}, {0x50u, 21}, {0x40u, 20}, {0x30u, 19}, {0x20u, 18},
                         {0x0u, 16}, {0x70u, 31}})
        g.st64(frame.at(at), reg64(ctx, r));
    setReg(ctx, 17, ring);
    setReg(ctx, 22, 0x730000u);
    setReg(ctx, 21, 0x6B0000u);
    setReg(ctx, 20, 1);
    setReg(ctx, 19, 2);
    setReg(ctx, 18, kinds);
    setReg(ctx, 16, data);
    for (;;)
    {
        call(rdram, ctx, runtime, 0x321360u, {g.ld32(kSema)}); // WaitSema
        const uint32_t index = g.ld32(ring) & 0x1FFu;
        g.st32(ring, index + 1u);
        const uint32_t at = index * 2u;
        const uint32_t kind = g.ld8(kinds + at);
        setReg(ctx, 2, kind); // v0, a1 (kind < 2) and a2 (the data's address) as the game leaves them
        setReg(ctx, 5, kind < 2 ? 1u : 0u);
        setReg(ctx, 6, data + at);
        switch (kind)
        {
        case 0: call(rdram, ctx, runtime, 0x321250u, {g.ld8(data + at)}); break;
        case 1: call(rdram, ctx, runtime, 0x3211D0u, {g.ld8(data + at)}); break;
        case 2: call(rdram, ctx, runtime, 0x321290u, {g.ld8(data + at)}); break;
        default: call(rdram, ctx, runtime, 0x323B70u, {0x6B24C0u}); break;
        }
    }
}
