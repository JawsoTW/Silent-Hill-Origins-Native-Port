// 0x326BD8 LoadModuleRequest (path, argLen): 0x3283D8(0, 0) and (1, 0), 0x3215F0(), then the IOP load request at 0x72D6C0: the path (without its 0) at
// +0x18, its length +0x10, argLen +0x14, +4 = 0, +8 = 0x80000003, packet size byte 0x68; written back (0x3242E0) and sent
// by DMA (0x3216E0 with the entry {request, 0x321730(0x80000000), 0x68, 0x44}); 0 when that fails, else after the
// 0x321720 signals (4, 0x40000 before; 4, 0x10000; 4, 0x20000; 0x80000002; 0x80000000) 1
#include "decomp_d.h"

PS2X_DECOMP(0x326BD8, LoadModuleRequest, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t path = arg(ctx, 0), argLen = arg(ctx, 1);
    const uint32_t req = 0x72D6C0u;
    jal(rdram, ctx, runtime, 0x3283D8u, {0u, 0u});
    jal(rdram, ctx, runtime, 0x3283D8u, {1u, 0u});
    jal(rdram, ctx, runtime, 0x3215F0u);
    const uint32_t iopAddr = jal(rdram, ctx, runtime, 0x321730u, {0x80000000u});
    g.st32(req + 0x14, argLen);
    uint32_t len = 0;
    for (; static_cast<int8_t>(g.ld8(path + len)) != 0; ++len)
        g.st8(req + 0x18 + len, g.ld8(path + len));
    g.st32(req + 4, 0);
    g.st32(req + 0x10, len);
    g.st32(req + 8, 0x80000003u);
    g.st64(req, g.ld64(req) & 0xFFFFFFFF000000FFull);
    g.st8(req, 0x68);
    const uint32_t entry = frame.at(0);
    g.st32(entry + 4, iopAddr);
    g.st32(entry + 8, 0x68);
    g.st32(entry + 0xC, 0x44);
    g.st32(entry, req);
    jal(rdram, ctx, runtime, 0x3242E0u, {req, 0x68u});
    jal(rdram, ctx, runtime, 0x321720u, {4u, 0x40000u});
    jal(rdram, ctx, runtime, 0x3216E0u, {entry, 1u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x321720u, {4u, 0x10000u});
    jal(rdram, ctx, runtime, 0x321720u, {4u, 0x20000u});
    jal(rdram, ctx, runtime, 0x321720u, {0x80000002u, 0u});
    jal(rdram, ctx, runtime, 0x321720u, {0x80000000u, 0u});
    ret(ctx, 1);
}
