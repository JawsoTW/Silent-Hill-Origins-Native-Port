// 0x3282B0 AddAlarm (time, handler, arg): 0x80000016 without a handler; takes a record from the free list at 0x72FB40 (0x80008005 when it
// is empty); id = 0x327CE0() (a new timer); when negative the record goes back on the list and id is returned; else the
// record keeps handler (+8), arg (+0xC) and id (+4), SetTimerHandler (0x327ED8(id, time, 0x328120, record)) and
// StartTimer (0x327DA8(id)); returns (record << 4) | (id & 0xFE) | 1
#include "decomp_d.h"

PS2X_DECOMP(0x3282B0, AddAlarm, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint64_t time = reg64(ctx, 4);
    const uint32_t handler = arg(ctx, 1), argument = arg(ctx, 2);
    const uint32_t freeList = 0x72FB40u;
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0x80000016u);
        return;
    }
    const uint32_t rec = g.ld32(freeList);
    if (rec != 0)
        g.st32(freeList, g.ld32(rec));
    if (rec == 0)
    {
        ret(ctx, 0x80008005u);
        return;
    }
    jal(rdram, ctx, runtime, 0x327CE0u);
    const uint64_t id = reg64(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(id) < 0)
    {
        const uint32_t head = g.ld32(freeList);
        g.st32(freeList, rec);
        g.st32(rec, head);
        g.st32(rec + 4, 0);
        retVoid(ctx);
        return;
    }
    g.st32(rec + 8, handler);
    g.st32(rec + 0xC, argument);
    g.st32(rec + 4, static_cast<uint32_t>(id));
    setReg64(ctx, 4, id);
    setReg64(ctx, 5, time);
    setReg(ctx, 6, 0x328120u);
    setReg(ctx, 7, rec);
    jal(rdram, ctx, runtime, 0x327ED8u);
    setReg64(ctx, 4, id);
    jal(rdram, ctx, runtime, 0x327DA8u);
    ret(ctx, (rec << 4) | (static_cast<uint32_t>(id) & 0xFE) | 1);
}
