// 0x2F0AA8 Mc2StartThread () (sceMc2 init, 0x100-byte stack frame): stops a running system first (0x2F0C50 when 0x686338 is 1); creates the
// semaphores sceMc2_sema_main (count 1, max 0x7F), _start and _end (count 0) into 0x70F62C / 0x70F624 / 0x70F628 (0x321320)
// and the thread sceMc2_basic_thread (0x321120: entry 0x2F1888, stack 0x70F640 of 0xC000, gp 0x6BB070, priority 1) into
// 0x70F620 (all -1 first); then 0x2F7118 must work, 0x2F64E0, 0x2F21E0 and StartThread 0x322228(thread, 0); 0x686338 = 1
// and 0 is returned; a failure sets 0x686338 = 1, stops again (0x2F0C50) and returns 0x81018003 (0x81018004 for the
// thread)
#include "decomp_d.h"

PS2X_DECOMP(0x2F0AA8, Mc2StartThread, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    if (g.ld32(0x686338u) == 1)
        jal(rdram, ctx, runtime, 0x2F0C50u);
    const uint32_t sema = frame.at(0x60);
    g.st32(frame.at(0x74), 0x6B0060u);
    g.st32(0x70F62Cu, 0xFFFFFFFFu);
    g.st32(0x70F620u, 0xFFFFFFFFu);
    g.st32(0x70F624u, 0xFFFFFFFFu);
    g.st32(0x70F628u, 0xFFFFFFFFu);
    g.st32(frame.at(0x68), 1);
    g.st32(frame.at(0x64), 0x7F);
    auto fail = [&](uint32_t code) {
        g.st32(0x686338u, 1);
        jal(rdram, ctx, runtime, 0x2F0C50u);
        ret(ctx, code);
    };
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    const uint32_t mainSema = jal(rdram, ctx, runtime, 0x321320u, {sema});
    g.st32(0x70F62Cu, mainSema);
    if (static_cast<int32_t>(mainSema) < 0)
    {
        fail(0x81018003u);
        return;
    }
    g.st32(frame.at(0x68), 0);
    g.st32(frame.at(0x64), 0x7F);
    g.st32(frame.at(0x74), 0x6B0078u);
    const uint32_t startSema = jal(rdram, ctx, runtime, 0x321320u, {sema});
    g.st32(0x70F624u, startSema);
    if (static_cast<int32_t>(startSema) < 0)
    {
        fail(0x81018003u);
        return;
    }
    g.st32(frame.at(0x64), 0x7F);
    g.st32(frame.at(0x74), 0x6B0090u);
    g.st32(frame.at(0x68), 0);
    const uint32_t endSema = jal(rdram, ctx, runtime, 0x321320u, {sema});
    g.st32(0x70F628u, endSema);
    if (static_cast<int32_t>(endSema) < 0)
    {
        fail(0x81018003u);
        return;
    }
    g.st32(0x70F104u, 0);
    g.st32(frame.at(4), 0x2F1888u);
    g.st32(frame.at(8), 0x70F640u);
    g.st32(frame.at(0xC), 0xC000);
    g.st32(frame.at(0x10), 0x6BB070u);
    g.st32(frame.at(0x20), 0x6B00A0u);
    g.st32(frame.at(0x14), 1);
    setReg(ctx, 8, 0xC000);
    const uint32_t thread = jal(rdram, ctx, runtime, 0x321120u, {frame.at(0), 0x70F640u, 0x6BB070u, 0x6B00A0u});
    g.st32(0x70F620u, thread);
    if (static_cast<int32_t>(thread) < 0)
    {
        fail(0x81018004u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7118u);
    if (reg64(ctx, 2) == 0)
    {
        fail(0x81018003u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F64E0u);
    jal(rdram, ctx, runtime, 0x2F21E0u);
    jal(rdram, ctx, runtime, 0x322228u, {g.ld32(0x70F620u), 0});
    g.st32(0x686338u, 1);
    ret(ctx, 0);
}
