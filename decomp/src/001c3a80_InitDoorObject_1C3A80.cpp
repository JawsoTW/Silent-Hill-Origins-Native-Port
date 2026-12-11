// 0x1C3A80 InitDoorObject_1C3A80(obj, cfg): base setup 0x1AE5A0(obj, cfg), then the type table +0x258 = 0x69E2C8,
// clears +0x260/+0x264/+0x268/+0x274 and sets the flags +0x26C and +0x270 to 1. Reads two names from cfg into
// 0x80-byte stack buffers (memset 0x3124F4, then 0x197CB0(cfg, key 0x69E280 / 0x69E288, buf, 0x80)); a non-empty
// name is looked up with 0x206D58(name, 0) into +0x264 / +0x268. Then reads three numbers with 0x197A90(cfg, key,
// &field) into +0x26C, +0x270 and +0x274 (keys 0x69E290, 0x69E2A0, 0x69E2B0). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3A80, InitDoorObject_1C3A80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x140);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x130u, 0x120u, 0x110u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x100u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    g.st32(obj + 0x260u, 0);
    g.st32(obj + 0x264u, 0);
    g.st32(obj + 0x268u, 0);
    g.st32(obj + 0x274u, 0);
    g.st32(obj + 0x258u, 0x69E2C8u);
    g.st32(obj + 0x270u, 1);
    g.st32(obj + 0x26Cu, 1);
    const uint32_t keys[2] = {0x69E280u, 0x69E288u}, fields[2] = {0x264u, 0x268u};
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t buf = f.at(k * 0x80u);
        call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, keys[k], buf, 0x80u});
        if (static_cast<int8_t>(g.ld8(buf)) != 0)
            g.st32(obj + fields[k], call(rdram, ctx, runtime, 0x206D58u, {buf, 0}));
    }
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E290u, obj + 0x26Cu});
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E2A0u, obj + 0x270u});
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E2B0u, obj + 0x274u});
    ret(ctx, obj);
}
