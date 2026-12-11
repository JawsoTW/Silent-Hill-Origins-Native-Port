// 0x10DB38 UpdateMusicStream_10DB38(music, f12 = dt): the music stream's state machine. The fade time +0x13E0 counts
// down
// (not below 0) and +0x13E4 keeps the stream's state (StreamState2E9DA0 (0x2E9DA0) of +0x1244). By +0x13E8 (jump
// table
// 0x68A180): 0 waits for a queued name (+0x1358; then 10 tries); 1 opens it: an "IStream:" name as it is, else
// "dvd:" + the music folder (GetOrDefault_702D28_205D68 (0x205D68, 1)) + "/" + its first letter + "\" + the name,
// upper
// case, with "/" turned to "\" (sprintf_313F10, strupr_3175B0, strncmp_312DE0, strcpy_3129C8, memset_3124F4), set on
// the stream (SetStreamInfo2E9C80 (0x2E9C80) with +0x1220 = the path; 0x2E9D80 2, 0x2E9C60 0); 2 when ready (state 6)
// moves playing (+0x12D0) to +0x1248 and the queued name to playing, else on a failure (9 or 3) retries, and after 10
// re-makes the stream (0x2E9D80 1, DetachSoundChannel_2DA708 (0x2DA708), Global6F8A64_1D9908 (0x1D9908),
// Send70E400_2E9B80 (0x2E9B80)); 3 plays (pausing it, 0x2E9D80 3, with 0x3382EC and no +0x1354), ends when it stops
// (3)
// and with a stop request (+0x1350) fades (4) or stops (5, 0x2E9D80 1); 4 waits out the fade; 5 waits for the stop.
// Then a playing stream gets the volume +0x10 * +0x14 (times the fade when stopping) held to 0..1
// (SetFixedVector_2E9DD8
// (0x2E9DD8), {-1, -1, -1, volume}).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN
// never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10DB38, UpdateMusicStream_10DB38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t music = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x190);
    const uint32_t path = frame.at(0), folder = frame.at(0x80), letter = frame.at(0x100);
    const uint32_t playing = music + 0x12D0, queued = music + 0x1358, state = music + 0x13E8;
    const uint32_t streamAt = music + 0x1244;
    const uint32_t status = call(rdram, ctx, runtime, 0x2E9DA0u, {g.ld32(streamAt)});
    // the fade time counts down, not below 0 (through the stack)
    {
        const uint32_t left = frame.at(0x110), zero = frame.at(0x114);
        const float t = FPU_SUB_S(g.ldf(music + 0x13E0), dt);
        g.st32(music + 0x13E4, status);
        g.stf(zero, 0.0f);
        g.stf(left, t);
        g.st32(music + 0x13E0, g.ld32(setCC(ctx, FPU_C_LT_S(t, 0.0f)) ? zero : left));
    }
    auto command = [&](uint32_t what) { call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(streamAt), what}); };
    auto stopped = [&]() {
        g.st8(playing, 0);
        g.st32(playing + 0x80, 0);
        g.st32(playing + 0x84, 0);
    };
    auto toStop = [&]() {
        if (g.ld32(streamAt) != 0)
            command(1);
        g.st32(state, 5);
    };
    switch (g.ld32(state))
    {
    case 0: // waiting for a name
        if (static_cast<int8_t>(g.ld8(queued)) != 0)
        {
            g.st32(music + 0x13EC, 10);
            g.st32(state, 1);
        }
        break;
    case 1: // open it
    {
        g.st8(folder, g.ld8(0x68A128u));
        call(rdram, ctx, runtime, 0x3124F4u, {folder + 1, 0, 0x7F});
        if (call(rdram, ctx, runtime, 0x312DE0u, {queued, 0x68A140u, 8}) == 0) // "IStream:"
            call(rdram, ctx, runtime, 0x3129C8u, {path, queued});
        else
        {
            g.st8(letter, g.ld8(0x68A128u));
            call(rdram, ctx, runtime, 0x3124F4u, {letter + 1, 0, 7});
            const uint32_t first = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(queued))));
            call(rdram, ctx, runtime, 0x313F10u, {letter, 0x68A130u, first}); // "/%c"
            const uint32_t dir = call(rdram, ctx, runtime, 0x205D68u, {1});
            call(rdram, ctx, runtime, 0x313F10u, {folder, 0x68A138u, dir, letter, queued}); // "%s%s\%s"
            call(rdram, ctx, runtime, 0x3175B0u, {folder});
            call(rdram, ctx, runtime, 0x3175B0u, {folder});
            call(rdram, ctx, runtime, 0x313F10u, {path, 0x68A150u, folder}); // "dvd:%s"
            if (static_cast<int8_t>(g.ld8(path)) != 0)
            {
                for (uint32_t c = path; static_cast<int8_t>(g.ld8(c)) != 0; ++c)
                    if (static_cast<int8_t>(g.ld8(c)) == '/')
                        g.st8(c, '\\');
                setReg(ctx, 6, '\\'); // a2 / a3: left by the loop
                setReg(ctx, 7, '/');
            }
        }
        g.st32(music + 0x1220, path);
        call(rdram, ctx, runtime, 0x2E9C80u, {g.ld32(streamAt), music + 0x1220});
        const uint32_t stream = g.ld32(streamAt);
        if (stream != 0)
        {
            call(rdram, ctx, runtime, 0x2E9D80u, {stream, 2});
            call(rdram, ctx, runtime, 0x2E9C60u, {stream, 0});
        }
        g.st32(state, 2);
        break;
    }
    case 2: // opening
    {
        const uint32_t now = g.ld32(music + 0x13E4);
        if (now == 6)
        {
            // ready: playing moves to +0x1248, the queued name becomes playing
            for (uint32_t o = 0; o < 0x88; o += 8)
                g.st64(music + 0x1248 + o, g.ld64(playing + o));
            for (uint32_t o = 0; o < 0x88; o += 8)
                g.st64(playing + o, g.ld64(queued + o));
            g.st8(queued, 0);
            g.st32(queued + 0x84, 0);
            g.st32(queued + 0x80, 0);
            g.st32(state, 3);
            break;
        }
        if (now != 9 && now != 3)
            break;
        // failed: try again, or after 10 tries make a new stream
        const uint32_t tries = g.ld32(music + 0x13EC) - 1;
        g.st32(music + 0x13EC, tries);
        if (tries != 0)
        {
            g.st32(state, 1);
            break;
        }
        if (g.ld32(music + 8) != 0)
        {
            const uint32_t stream = g.ld32(streamAt);
            if (stream != 0)
            {
                call(rdram, ctx, runtime, 0x2E9D80u, {stream, 1});
                call(rdram, ctx, runtime, 0x2DA708u, {stream, 0, 0});
            }
            g.st32(streamAt, 0);
            stopped();
            g.st8(queued, 0);
            g.st32(queued + 0x84, 0);
            g.st32(queued + 0x80, 0);
            g.st32(music + 0x13E0, 0);
            g.st32(music + 0x13E4, 0);
            g.st32(state, 0);
            g.st32(music + 8, 0);
        }
        const uint32_t audio = call(rdram, ctx, runtime, 0x1D9908u);
        g.st32(streamAt, call(rdram, ctx, runtime, 0x2E9B80u, {audio, 0, 0, 0, 0}));
        g.st32(music + 8, 1);
        break;
    }
    case 3: // playing
    {
        const bool pause = g.ld32(0x3382ECu) != 0 && g.ld32(music + 0x1354) == 0;
        if (g.ld32(music + 0x13E4) == 6 && pause && g.ld32(streamAt) != 0)
            command(3);
        if (g.ld32(music + 0x13E4) == 3)
        {
            // it ended
            if (g.ld32(streamAt) != 0)
                command(1);
            g.st32(state, 0);
            stopped();
            break;
        }
        if (g.ld32(playing + 0x80) == 0)
            break;
        // asked to stop: fade first when there is a fade time
        if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(music + 0x13E0))))
            g.st32(state, 4);
        else
            toStop();
        break;
    }
    case 4: // fading
        if (setCC(ctx, FPU_C_EQ_S(g.ldf(music + 0x13E0), 0.0f)))
            toStop();
        break;
    case 5: // stopping
        if (g.ld32(music + 0x13E4) == 3)
        {
            g.st32(state, 0);
            stopped();
        }
        break;
    default:
        break;
    }
    // the volume
    ctx->f[0] = g.ldf(music + 0x14);
    float volume = FPU_MUL_S(g.ldf(music + 0x10), ctx->f[0]);
    const uint32_t stopping = g.ld32(playing + 0x80);
    if (stopping != 0)
    {
        ctx->f[0] = g.ldf(music + 0x13E0);
        volume = FPU_MUL_S(volume, ctx->f[0]);
    }
    const uint32_t stream = g.ld32(streamAt);
    if (stream == 0)
    {
        ret(ctx, stopping);
        return;
    }
    if (call(rdram, ctx, runtime, 0x2E9DA0u, {stream}) != 6)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vec = frame.at(0);
    g.st32(vec + 4, 0xFFFFFFFFu);
    g.st32(vec + 0, 0xFFFFFFFFu);
    g.st32(vec + 8, 0xFFFFFFFFu);
    float v = 1.0f;
    if (!setCC(ctx, FPU_C_LT_S(1.0f, volume)))
        v = setCC(ctx, FPU_C_LT_S(volume, 0.0f)) ? 0.0f : volume;
    g.stf(vec + 0xC, v);
    call(rdram, ctx, runtime, 0x2E9DD8u, {stream, vec});
    retVoid(ctx);
}
