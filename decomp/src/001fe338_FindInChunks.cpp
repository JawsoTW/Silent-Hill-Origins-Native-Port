// 0x1FE338 FindInChunks(key, owner): walks the chunks that 0x1FC700(&it, key, word 0x701A68) starts on: for each
// chunk of type 0 (+4), 0x2018F0(chunk + 8, &found, 0, 0) looks it up, and when the engine's check (word 0x73108C +
// 0x24)(owner, found) says 0 the result's +0x18 is the answer; between chunks it steps by the chunk's size and on
// with 0x1FC320(&it, 1) (SkipToNextChunk), until an answer or a 0-size chunk. Returns the answer or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE338, FindInChunks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), owner = arg(ctx, 1);
    constexpr uint32_t kEngine = 0x73108Cu;
    Frame frame(ctx, 0x70);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t it = frame.at(0x0), found = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {it, key, g.ld32(0x701A68u)});
    uint32_t answer = 0;
    if (g.ld32(g.ld32(it)) != 0)
    {
        do
        {
            const uint32_t chunk = g.ld32(it);
            if (g.ld32(chunk + 0x4u) == 0)
            {
                g.st32(found, 0);
                const uint32_t result = call(rdram, ctx, runtime, 0x2018F0u, {chunk + 0x8u, found, 0u, 0u});
                if (result != 0 && call(rdram, ctx, runtime, g.ld32(kEngine + 0x24u), {owner, g.ld32(found)}) == 0)
                    answer = g.ld32(result + 0x18u);
            }
            const uint32_t at = g.ld32(it);
            g.st32(it, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {it, 1u});
        } while (g.ld32(g.ld32(it)) != 0 && answer == 0);
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x60)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x50)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x40)), 16);
    std::memcpy(&ctx->r[19], mem(rdram, frame.at(0x30)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    ret(ctx, answer);
}
