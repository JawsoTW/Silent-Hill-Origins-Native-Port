// 0x326968 CallNamedRpc (name, len, data, resultOut, fno): with server 0x80000006 bound (0x3267C8; -0x10000 when that fails) and 0x3268C8() 0
// (else 0xFFFEFFFC): the request 0x72D480 gets the name (strncpy 0x312FA8 to +8, 0xFC bytes, +0x103 = 0) and up to 0xFC
// bytes of data at +0x104 (none: +0x104 = 0), its length at +0; SifCallRpc (0x324BB8(0x72D680, fno, 0, request, 0x200,
// request, 8, 0)) sends it: 0xFFFEFFFF when that fails; else *resultOut = the answer's +4 and its +0 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x326968, CallNamedRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t name = arg(ctx, 0), resultOut = arg(ctx, 3);
    const int64_t len = static_cast<int64_t>(reg64(ctx, 5));
    const uint64_t data = reg64(ctx, 6), fno = reg64(ctx, 8);
    const uint32_t req = 0x72D480u;
    jal(rdram, ctx, runtime, 0x3267C8u);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0xFFFF0000u); // the game's v0 was loaded in the branch's delay slot
        return;
    }
    jal(rdram, ctx, runtime, 0x3268C8u);
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0xFFFEFFFCu);
        return;
    }
    jal(rdram, ctx, runtime, 0x312FA8u, {req + 8, name, 0xFC});
    g.st8(req + 0x103, 0);
    if (data == 0)
    {
        g.st8(req + 0x104, 0);
        g.st32(req, 0);
    }
    else if (len < 0xFD)
    {
        setReg64(ctx, 6, static_cast<uint64_t>(len));
        jal(rdram, ctx, runtime, 0x1D7F70u, {req + 0x104, static_cast<uint32_t>(data)});
        g.st32(req, static_cast<uint32_t>(len));
    }
    else
    {
        for (uint32_t i = 0; i < 0xFC; ++i)
            g.st8(req + 0x104 + i, g.ld8(static_cast<uint32_t>(data) + i));
        g.st32(req, 0xFC);
    }
    g.st32(frame.at(0), 0);
    setReg64(ctx, 5, fno);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, req);
    setReg(ctx, 8, 0x200);
    setReg(ctx, 9, req);
    setReg(ctx, 10, 8);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324BB8u, {0x72D680u});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0xFFFEFFFFu);
        return;
    }
    const uint32_t answer = g.ld32(req + 4), result = g.ld32(req);
    g.st32(resultOut, answer);
    ret(ctx, result);
}
