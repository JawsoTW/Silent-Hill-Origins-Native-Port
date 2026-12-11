// 0x110D58 OnMessage_110D58(obj, msg): the CAudioUI message handler; msg = {id, data}. After DoNothing_13C2F0
// (0x13C2F0), the 33 message refs at 0x6B4390 (8 apart) map to obj's sounds: ref k (0..16, 19..32) plays sound
// +0x4C + 4 * k (+0x8C for 16, from +0x90 on for 19..) at obj's position (GetPart40_13C330 (0x13C330),
// CallOnMain3_10F1F0
// (0x10F1F0) on the player at +0x44); ref 17 stops sound +0x8C (CallOnMain_10F220 (0x10F220)), ref 18 asks whether it
// plays (CallFindEntry20ByPairUnsetEx_10F2D0 (0x10F2D0)) and answers into data. Other ids leave v0 = 0x6B0000.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x110D58, OnMessage_110D58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t player = obj + 0x44;
    const uint32_t kFirstRef = 0x6B4390u;
    const uint32_t id = g.ld32(msg + 0);
    for (uint32_t k = 0; k < 33; ++k)
    {
        if (id != g.ld32(kFirstRef + 8 * k))
            continue;
        if (k == 17)
        {
            call(rdram, ctx, runtime, 0x10F220u, {player, g.ld32(obj + 0x8C)});
            retVoid(ctx);
            return;
        }
        if (k == 18)
        {
            const uint32_t playing = call(rdram, ctx, runtime, 0x10F2D0u, {player, g.ld32(obj + 0x8C)});
            g.st32(msg + 4, playing);
            ret(ctx, playing);
            return;
        }
        // the sound: +0x4C on for refs 0..16, +0x90 on for 19..32
        const uint32_t soundAt = k < 17 ? 0x4C + 4 * k : 0x90 + 4 * (k - 19);
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        call(rdram, ctx, runtime, 0x10F1F0u, {player, g.ld32(obj + soundAt), pos});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0x6B0000u); // v0: left from a lui
}
