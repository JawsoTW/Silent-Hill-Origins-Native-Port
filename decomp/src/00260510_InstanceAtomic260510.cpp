// 0x260510 InstanceAtomic260510(inst, extra): runs the instancing steps on inst's pipeline data (inst +8):
// 0x25FD80(data, inst), 0x25FE40(data), 0x25FE48(data, inst), 0x25FE80(data, inst), 0x25FFA8(data),
// 0x25FFC8(data, extra), 0x260018(data, &word) (a stack word), 0x260110(inst, word), 0x2601D8(data, inst) and
// 0x2601F0(inst). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x260510, InstanceAtomic260510, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint32_t inst = arg(ctx, 0), extra = arg(ctx, 1);
    const uint32_t data = g.ld32(inst + 8);
    call(rdram, ctx, runtime, 0x25FD80u, {data, inst});
    call(rdram, ctx, runtime, 0x25FE40u, {data});
    call(rdram, ctx, runtime, 0x25FE48u, {data, inst});
    call(rdram, ctx, runtime, 0x25FE80u, {data, inst});
    call(rdram, ctx, runtime, 0x25FFA8u, {data});
    call(rdram, ctx, runtime, 0x25FFC8u, {data, extra});
    const uint32_t word = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x260018u, {data, word});
    call(rdram, ctx, runtime, 0x260110u, {inst, g.ld32(word)});
    call(rdram, ctx, runtime, 0x2601D8u, {data, inst});
    call(rdram, ctx, runtime, 0x2601F0u, {inst});
    ret(ctx, 1);
}
