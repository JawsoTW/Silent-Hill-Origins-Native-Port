// 0x1EB808 LoadTracks_1EB808(anim): sets the frame count +0x10 to the largest of 1 and the lengths of tracks
// 0x10, 0x11 and 0x12 of the table at +4 (0x1E3B20), sizes the frames (0x1EAE50), gets the three tracks
// ({values, count}, 0x1E3B98) and stores each frame's three values at +0x38/+0x3C/+0x40 of the 0x44-byte frames
// at +0x14; frames past a track's end repeat its last value (the one before the array when the track is empty,
// as the game does). Ends with 0x1EAC28(anim) and returns its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EB808, LoadTracks_1EB808, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), reg64(ctx, 31));
    }
    g.st32(anim + 0x10u, 1);
    uint32_t longest = arg(ctx, 2);
    int32_t slower = 0;
    for (uint32_t track = 0x10u; track <= 0x12u; ++track)
    {
        if (track != 0x10u)
            setReg(ctx, 6, longest);
        const int32_t length = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(anim + 4u), track}));
        const int32_t frames = static_cast<int32_t>(g.ld32(anim + 0x10u));
        slower = length < frames;
        longest = static_cast<uint32_t>(slower ? frames : length);
        g.st32(anim + 0x10u, static_cast<uint32_t>(slower ? frames : length));
    }
    setReg(ctx, 5, static_cast<uint32_t>(slower));
    call(rdram, ctx, runtime, 0x1EAE50u, {anim});
    for (uint32_t k = 0; k < 3; ++k)
        call(rdram, ctx, runtime, 0x1E3B98u, {g.ld32(anim + 4u), 0x10u + k, f.at(k * 0x10u)});
    int32_t i = 0;
    uint32_t at = 0;
    for (; i < static_cast<int32_t>(g.ld32(anim + 0x10u)); ++i, at += 0x44u)
    {
        for (uint32_t k = 0; k < 3; ++k)
        {
            const uint32_t values = g.ld32(f.at(k * 0x10u));
            const int32_t count = static_cast<int32_t>(g.ld32(f.at(k * 0x10u + 4u)));
            const int32_t pick = i < count ? i : count - 1;
            const uint32_t frame = g.ld32(anim + 0x14u) + at;
            if (k == 0)
                setReg(ctx, 6, frame);
            g.st32(frame + 0x38u + k * 4u, g.ld32(values + static_cast<uint32_t>(pick) * 4u));
        }
    }
    setReg(ctx, 5, static_cast<uint32_t>(i));
    if (i > 0)
    {
        setReg(ctx, 7, at);
        setReg(ctx, 8, at);
        setReg(ctx, 9, at);
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1EAC28u, {anim})), retVoid(ctx));
}
