// 0x321FD0 StartTtyThread (): -1 when the TTY thread (id at 0x687548) runs already (above 0); CreateSema (0x321320) with a SemaParam at sp+0x30
// of a 0x90-byte stack frame (max 0xFF, init 0, option 0x6B24E8): the id goes to 0x7296C0, -1 when negative; CreateThread
// (0x321120) with a ThreadParam at sp (entry 0x321EF8, stack 0x7292C0, size 0x400, gp 0x6BB070, priority 0, option
// 0x6B24E8): the id goes to 0x687548; when negative DeleteSema (0x321330) and -1; else clears the words at 0x7296C8 and
// 0x7296CC, StartThread (0x322228(id, 0x7296C8)), 0x3211B0(GetThreadId (0x321210), 1); returns the thread id
#include "decomp_d.h"

PS2X_DECOMP(0x321FD0, StartTtyThread, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t threadAt = 0x687548u, semaAt = 0x7296C0u, option = 0x6B24E8u;
    if (static_cast<int32_t>(g.ld32(threadAt)) > 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t sema = frame.at(0x30);
    g.st32(sema + 4, 0xFF);
    g.st32(sema + 8, 0);
    g.st32(sema + 0x14, option);
    const uint32_t semaId = jal(rdram, ctx, runtime, 0x321320u, {sema});
    g.st32(semaAt, semaId);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(semaId) < 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t param = frame.at(0);
    g.st32(param + 4, 0x321EF8u);
    g.st32(param + 8, 0x7292C0u);
    g.st32(param + 0xC, 0x400);
    g.st32(param + 0x10, 0x6BB070u);
    g.st32(param + 0x20, option);
    g.st32(param + 0x14, 0);
    const uint32_t id = jal(rdram, ctx, runtime, 0x321120u, {param});
    g.st32(threadAt, id);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(id) < 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(semaAt)});
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(0x7296C8u, 0);
    g.st32(0x7296CCu, 0);
    jal(rdram, ctx, runtime, 0x322228u, {id, 0x7296C8u});
    const uint32_t self = jal(rdram, ctx, runtime, 0x321210u);
    jal(rdram, ctx, runtime, 0x3211B0u, {self, 1u});
    ret(ctx, g.ld32(threadAt));
}
