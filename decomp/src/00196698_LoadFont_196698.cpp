// 0x196698 LoadFont_196698(name): unless the name is the one already loaded (strcmp (0x31287C) with the string at
// 0x6F8060), opens the file sprintf (0x313F10)(buffer, 0x699B20, name) with func_205110 (0x205110)(buffer, &size, 0).
// A file of exactly 0x2C0E0 bytes is read to 0x6CBF80 (func_24D518 (0x24D518)(file, 0x6CBF80, 0x2C0E0)) and the name
// is kept (strcpy (0x3129C8)); the file is closed (func_24D9A8 (0x24D9A8)(file, 0)). After a load, made textures are
// remade (DestroyRasters338B98 (0x196838), InitTextures_196780 (0x196780)) when 0x338B98 has some.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196698, LoadFont_196698, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4);
    const Frame frame(ctx, 0x90);
    const uint32_t current = 0x6F8060u, buffer = frame.at(0), size = frame.at(0x40);
    setReg(ctx, 5, current);
    call(rdram, ctx, runtime, 0x31287Cu);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0u);
    setReg(ctx, 4, buffer);
    setReg(ctx, 5, 0x699B20u);
    setReg64(ctx, 6, name);
    call(rdram, ctx, runtime, 0x313F10u);
    g.st32(size, 0);
    call(rdram, ctx, runtime, 0x205110u, {buffer, size, 0});
    const uint64_t file = reg64(ctx, 2);
    if (file == 0)
        return ret(ctx, 0x20000u); // the high half of 0x2C0E0, loaded in the branch delay slot
    if (g.ld32(size) != 0x2C0E0u)
    {
        setReg64(ctx, 4, file);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x24D9A8u);
        return retVoid(ctx);
    }
    setReg64(ctx, 4, file);
    setReg(ctx, 5, 0x6CBF80u);
    setReg(ctx, 6, 0x2C0E0);
    call(rdram, ctx, runtime, 0x24D518u);
    setReg(ctx, 4, current);
    setReg64(ctx, 5, name);
    call(rdram, ctx, runtime, 0x3129C8u);
    setReg64(ctx, 4, file);
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x24D9A8u);
    if (const uint32_t made = g.ld32(0x338B98u); made == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x196838u);
    call(rdram, ctx, runtime, 0x196780u);
    retVoid(ctx);
}
