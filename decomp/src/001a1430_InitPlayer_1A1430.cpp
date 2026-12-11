// 0x1A1430 InitPlayer_1A1430(obj, owner): sets up the parts at +0x10 (0x1AAEA8) and +0x1220 (0x1ACCA8), +0 =
// owner, clears +0x1298/+0x12A4/+0x12B0 (12 bytes each), +0x12CC (0x54) and +0x1230 (0x60) with 0x3124F4 and a run
// of words from +0x1290 to +0x13A0 (+0x1390 = -1); +0x1280 = 1, +0x1274 = 0xFFFF, +0x1278 = 1.0472 (pi/3),
// +0x127C = 0.1745 (10 degrees), the part's handler +0x38 = 0x1AC890, then 0x1AAF70(obj+0x10, obj+0x1230).
// Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A1430, InitPlayer_1A1430, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), owner = arg(ctx, 1);
    const uint32_t part = obj + 0x10u, state = obj + 0x1230u;
    call(rdram, ctx, runtime, 0x1AAEA8u, {part});
    call(rdram, ctx, runtime, 0x1ACCA8u, {obj + 0x1220u});
    g.st32(obj, owner);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x1298u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x12A4u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x12B0u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x12CCu, 0, 0x54u});
    static const uint16_t kCleared[] = {0x1320, 0x1324, 0x1328, 0x132C, 0x1294, 0x1290, 0x1340, 0x1344, 0x1348, 0x1350,
                                        0x1364, 0x1368, 0x1360, 0x1374, 0x1378, 0x1370, 0x1384, 0x1388, 0x1380, 0x12C8,
                                        0x134C, 0x13A0, 0x1394, 0x1334, 0x1338, 0x1330, 0x1398, 0x139C};
    for (uint16_t off : kCleared)
        g.st32(obj + off, 0);
    g.st32(obj + 0x1390u, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x3124F4u, {state, 0, 0x60u, obj + 0x1380u, 0xFFFFFFFFu});
    g.st32(obj + 0x1280u, 1);
    g.st16(obj + 0x1274u, 0xFFFFu);
    g.st32(obj + 0x1278u, 0x3F860A92u);
    g.st32(obj + 0x127Cu, 0x3E32B8C3u);
    g.st32(part + 0x28u, 0x1AC890u);
    ctx->f[0] = asFloat(0x3F860A92u);
    ctx->f[1] = asFloat(0x3E32B8C3u);
    call(rdram, ctx, runtime, 0x1AAF70u, {part, state});
    ret(ctx, obj);
}
