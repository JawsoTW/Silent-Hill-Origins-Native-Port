// 0x1AF638 InitObjectBase_1AF638(obj): the base object constructor: tables +4 = 0x69C140 and +0x14 = 0x69BBE8,
// +0 = 1, flags +0x2C / +0xF0 / +0xF4 / +0x14C = 1, +0x150 = 0x1C, clears the rest of the header and the slots at
// +0x210 .. +0x248, a 0x10-byte buffer record 0x2023C0(0x10, 2) at +0x18 holding a 0x64-byte block 0x202220(0x64)
// (capacity 0x19 when it got one), clears +0x30, +0x70, +0xB0 (0x40 each) and +0x15C (0x74), fills +0x1D0 and
// +0xF8 with 1, colour +0x13C = 64 64 64 FF and +0x140 = the word at 0x69C178, +0x230 = -1.0, +0x23C = -1,
// +0x144 = 0x69BD28, registers its four names (0x1FE690) and two handlers (0x1FF260(obj, name, 0x69BD68, 0x8000)),
// and finishes with 0x1B2BA0(obj). Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF638, InitObjectBase_1AF638, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), q[6]);
        g.st64(f.at(0x18u), q[7]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    g.st32(obj + 4u, 0x69C140u);
    g.st32(obj + 0u, 1);
    g.st32(obj + 0x14u, 0x69BBE8u);
    for (const uint32_t off : {0x8u, 0x10u, 0xCu, 0x1Cu, 0x20u, 0x24u, 0x28u, 0x138u, 0x144u, 0x148u, 0x154u, 0x158u,
                               0x218u, 0x21Cu, 0x220u, 0x224u, 0x248u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x14Cu, 1);
    g.st32(obj + 0x150u, 0x1Cu);
    g.st32(obj + 0x2Cu, 1);
    g.st32(obj + 0xF0u, 1);
    g.st32(obj + 0xF4u, 1);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {0x10u, 2, 1, 0x1Cu}); // a2 / a3 hold the 1 and 0x1C
    for (uint32_t k = 0; k < 16; k += 4)
        g.st32(buffer + k, 0);
    const uint32_t block = call(rdram, ctx, runtime, 0x202220u, {0x64u});
    g.st32(buffer, block);
    if (block != 0)
        g.st32(buffer + 4u, 0x19u);
    g.st32(obj + 0x18u, buffer);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x30u, 0, 0x40u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x70u, 0, 0x40u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xB0u, 0, 0x40u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x15Cu, 0, 0x74u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x1D0u, 1, 0x40u});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0xF8u, 1, 0x40u});
    g.st8(obj + 0x13Cu, 0x64u);
    g.st8(obj + 0x13Eu, 0x64u);
    g.st8(obj + 0x13Du, 0x64u);
    g.st8(obj + 0x13Fu, 0xFFu);
    g.st32(obj + 0x140u, g.ld32(0x69C178u));
    for (const uint32_t off : {0x210u, 0x214u, 0x228u, 0x234u, 0x22Cu, 0x238u, 0x244u, 0x240u})
        g.st32(obj + off, 0);
    g.stf(obj + 0x230u, -1.0f);
    g.st32(obj + 0x23Cu, 0xFFFFFFFFu);
    g.st32(obj + 0x144u, 0x69BD28u);
    setReg(ctx, 9, 0x69C178u); // t1 still points at the colour word at the first call
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F86B8u, 0x69BD38u, 0, 0x69BD28u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F86C0u, 0x69BD48u, 0});
    const uint32_t handlerA = 0x6CBCF0u, handlerB = 0x6CBCF8u, owner = 0x69BD68u;
    call(rdram, ctx, runtime, 0x1FE690u, {handlerA, 0x69BD58u, owner});
    call(rdram, ctx, runtime, 0x1FE690u, {handlerB, 0x69BD78u, owner});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, handlerA, owner, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, handlerB, owner, 0x8000u});
    call(rdram, ctx, runtime, 0x1B2BA0u, {obj});
    ret(ctx, obj);
}
