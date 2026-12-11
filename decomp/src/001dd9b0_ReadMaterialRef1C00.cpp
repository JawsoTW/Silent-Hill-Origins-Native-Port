// 0x1DD9B0 ReadMaterialRef1C00(stream): m = 16 bytes from the RwEngineInstance allocator (function in the word at
// 0x7310D0, alloc(0x10, 0)); 0 if that fails. m = {0x6A1C00 (its table), 1, value, 0}: the value read with
// 0x249EF8(stream, m+8, 4); if the chunk 0x1B is found (0x249C28(stream, 0x1B, 0, 0)), m+0xC = 0x2751E0(stream).
// Returns m when m+0xC ends up set; otherwise m is freed (function in the word at 0x7310D4) and 0 returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD9B0, ReadMaterialRef1C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t alloc = g.ld32(0x7310D0u);
    setReg(ctx, 2, alloc);
    call(rdram, ctx, runtime, alloc, {0x10u, 0u});
    const uint64_t m64 = reg64(ctx, 2);
    const uint32_t m = static_cast<uint32_t>(m64);
    if (m64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(m + 0xCu, 0);
    g.st32(m, 0x6A1C00u);
    g.st32(m + 4u, 1);
    setReg(ctx, 2, 0x6A1C00u);
    setReg(ctx, 3, 1);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, m + 8u);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 0x1Bu);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 4, stream);
        call(rdram, ctx, runtime, 0x2751E0u);
        g.st32(m + 0xCu, reg(ctx, 2));
    }
    if (g.ld32(m + 0xCu) != 0)
    {
        setReg64(ctx, 2, m64);
        retVoid(ctx);
        return;
    }
    const uint32_t release = g.ld32(0x7310D4u);
    setReg(ctx, 2, release);
    setReg64(ctx, 4, m64);
    call(rdram, ctx, runtime, release);
    ret(ctx, 0);
}
