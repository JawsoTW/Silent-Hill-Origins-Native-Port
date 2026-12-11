// 0x2F8668 SendRpc131C (handle, kind, req, data, t0): 0 with the message 0x6B0458 (0x2F87C8) when the request's length (req->+0) is above 0x2080;
// under the semaphore 0x727B80 (0x321360 / 0x321340), 0 with the message 0x6B0488 when the RPC is busy (0x324DB8(0x725710)
// is 1); else the block at 0x725880 gets handle, kind, the length and the data bytes (+0xC), then SifCallRpc (0x324BB8(
// 0x725710, 0x8000131C, 1, block, 0x2090, block, 0x2090, t0), stack 0): 1, or 0 when that fails
#include "decomp_d.h"

PS2X_DECOMP(0x2F8668, SendRpc131C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t handle = arg(ctx, 0), kind = arg(ctx, 1), req = arg(ctx, 2), data = arg(ctx, 3);
    const uint64_t t0 = reg64(ctx, 8);
    const uint32_t block = 0x725880u, client = 0x725710u, sema = 0x727B80u;
    const uint32_t length = g.ld32(req);
    if (!(static_cast<int32_t>(length) < 0x2081))
    {
        jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B0458u, length});
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(sema)});
    jal(rdram, ctx, runtime, 0x324DB8u, {client});
    if (reg64(ctx, 2) == 1)
    {
        setReg(ctx, 7, 0x720000u);
        jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B0488u});
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
        ret(ctx, 0);
        return;
    }
    g.st32(block, handle);
    g.st32(block + 4, kind);
    g.st32(block + 8, g.ld32(req));
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(req)); ++k)
        g.st8(block + 0xC + static_cast<uint32_t>(k), g.ld8(data + static_cast<uint32_t>(k)));
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0x2090);
    setReg(ctx, 9, block);
    setReg(ctx, 10, 0x2090);
    setReg64(ctx, 11, t0);
    jal(rdram, ctx, runtime, 0x324BB8u, {client, 0x8000131Cu, 1u, block});
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    const bool failed = static_cast<int32_t>(reg(ctx, 2)) < 0;
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
    ret(ctx, failed ? 0u : 1u);
}
