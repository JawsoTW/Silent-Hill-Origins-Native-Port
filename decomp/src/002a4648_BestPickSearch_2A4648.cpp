// 0x2A4648 BestPickSearch_2A4648(outIndex, outLane, a, b, c, floor f12): copies the 12-byte vectors a, b and c
// to the stack and runs the VU0 programs that score c +4 (the count) candidates, four lanes at a time in two sets
// (0x520 starts, 0x4E8 gives candidates in vf3 / vf4, 0x4B0 the next ones in vf6 / vf7). Each lane keeps its
// highest score (compared as signed words, above floor) and the number (from 0) of the candidate that first got
// it, -1 for none. Then for each set the best lane (a tie goes to the lower number; lane 0's tie looks one word
// before the numbers, as the game does), and the set with the higher score wins (a tie: the lower number * 4 +
// lane): *outIndex = its candidate number, *outLane = its lane. Returns f0 = vf9.x * (vf8.x + y + z + w) (VU0).
// 
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2A4648, BestPickSearch_2A4648, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t outIndex = arg(ctx, 0), outLane = arg(ctx, 1);
    const uint32_t a = arg(ctx, 2), b = arg(ctx, 3), c = arg(ctx, 4);
    const Frame frame(ctx, 0x90);
    auto at = [&](uint32_t o) { return frame.at(o); };
    g.stf(at(0x70), ctx->f[12]);
    g.st64(at(0x00), g.ldu64(a));
    g.st32(at(0x08), g.ld32(a + 8));
    g.st64(at(0x10), g.ldu64(b));
    g.st32(at(0x18), g.ld32(b + 8));
    g.st64(at(0x20), g.ldu64(c));
    g.st32(at(0x28), g.ld32(c + 8));
    auto runVU0 = [&](uint32_t program) {
        ctx->vu0_tpc = program;
        runtime->executeVU0Microprogram(rdram, ctx, program);
    };
    ctx->vi[2] = 0;
    ctx->vi[3] = 0x55;
    ctx->vi[4] = 0xAA;
    runVU0(0x520);

    const uint32_t count = g.ld32(at(0x24));
    const uint32_t floorBits = g.ld32(at(0x70));
    // best[set][lane] (the score as a word) and first[set][lane] (the candidate number + 1, 0 for none)
    int32_t best[2][4], first[2][4];
    for (int set = 0; set < 2; ++set)
        for (int lane = 0; lane < 4; ++lane)
        {
            best[set][lane] = static_cast<int32_t>(floorBits);
            first[set][lane] = 0;
        }
    auto score = [&](int set, int vf, int32_t number) {
        int32_t w[4];
        std::memcpy(w, &ctx->vu0_vf[vf], 16);
        for (int lane = 0; lane < 4; ++lane)
            if (w[lane] > best[set][lane])
            {
                best[set][lane] = w[lane];
                first[set][lane] = number;
            }
    };
    // the candidates go in pairs: (count - 1) rounded down to even of them in the loop, then the last one or two
    // (an odd count uses what vf3 / vf4 already hold); a count of 0 would run for ever, as in the game
    int32_t number = 1;
    const uint32_t paired = (count - 1) & ~1u;
    for (uint32_t done = 0; done != paired; done += 2)
    {
        runVU0(0x4E8);
        score(0, 3, number);
        score(1, 4, number);
        ++number;
        runVU0(0x4B0);
        score(0, 6, number);
        score(1, 7, number);
        ++number;
    }
    // (the game reads the cop0 Count before and after the loop, into registers it doesn't use)
    if ((count & 1) == 0)
    {
        runVU0(0x4E8);
        score(0, 3, number);
        score(1, 4, number);
        ++number;
        score(0, 6, number);
        score(1, 7, number);
        ++number;
    }
    else
    {
        score(0, 3, number);
        score(1, 4, number);
        ++number;
    }

    // f0 = vf9.x times the sum of vf8's lanes, with the VU0 multiply-adds (into ACC.x and vf8.x)
    const __m128 vf9 = ctx->vu0_vf[9], vf8 = ctx->vu0_vf[8];
    auto lane = [](__m128 v, int i) {
        float x[4];
        std::memcpy(x, &v, 16);
        return _mm_set1_ps(x[i]);
    };
    __m128 acc = PS2_VMUL(vf9, lane(vf8, 0));
    acc = PS2_VADD(acc, PS2_VMUL(vf9, lane(vf8, 1)));
    acc = PS2_VADD(acc, PS2_VMUL(vf9, lane(vf8, 2)));
    ctx->vu0_acc = _mm_move_ss(ctx->vu0_acc, acc);
    const __m128 sum = PS2_VADD(acc, PS2_VMUL(vf9, lane(vf8, 3)));
    ctx->vu0_vf[8] = _mm_move_ss(vf8, sum);
    ctx->f[0] = _mm_cvtss_f32(sum);

    // the stack: scores of set 0 at +0x30, set 1 at +0x40, candidate numbers (from 0, -1 none) at +0x50 / +0x60
    for (int set = 0; set < 2; ++set)
        for (int i = 0; i < 4; ++i)
        {
            g.st32(at(0x30 + 0x10 * set + 4 * i), static_cast<uint32_t>(best[set][i]));
            g.st32(at(0x50 + 0x10 * set + 4 * i), static_cast<uint32_t>(first[set][i] - 1));
        }
    auto numberAt = [&](uint32_t numbers, int32_t i) {
        return static_cast<int32_t>(g.ld32(numbers + static_cast<uint32_t>(i * 4)));
    };
    // the best lane of a set: the highest score above the floor; a tie goes to the lower candidate number (with no
    // lane picked yet, the game compares with the word just before the numbers)
    auto bestLane = [&](uint32_t scores, uint32_t numbers, int32_t &top) {
        int32_t pick = -1;
        top = static_cast<int32_t>(g.ld32(at(0x70)));
        for (int32_t i = 0; i < 4; ++i)
        {
            const int32_t v = static_cast<int32_t>(g.ld32(scores + 4 * i));
            if (v > top || (v == top && numberAt(numbers, i) < numberAt(numbers, pick)))
            {
                top = v;
                pick = i;
            }
        }
        return pick;
    };
    int32_t top0, top1;
    const int32_t lane0 = bestLane(at(0x30), at(0x50), top0);
    const int32_t lane1 = bestLane(at(0x40), at(0x60), top1);
    if (top0 < top1)
    {
        g.st32(outIndex, static_cast<uint32_t>(numberAt(at(0x60), lane1)));
        g.st32(outLane, static_cast<uint32_t>(lane1));
    }
    else if (top1 < top0)
    {
        g.st32(outIndex, static_cast<uint32_t>(numberAt(at(0x50), lane0)));
        g.st32(outLane, static_cast<uint32_t>(lane0));
    }
    else
    {
        // a tie: the lower number * 4 + lane
        const int32_t n0 = numberAt(at(0x50), lane0), n1 = numberAt(at(0x60), lane1);
        const bool second = static_cast<int32_t>(static_cast<uint32_t>(n1) * 4 + static_cast<uint32_t>(lane1)) <
                            static_cast<int32_t>(static_cast<uint32_t>(n0) * 4 + static_cast<uint32_t>(lane0));
        g.st32(outIndex, static_cast<uint32_t>(second ? n1 : n0));
        g.st32(outLane, static_cast<uint32_t>(second ? lane1 : lane0));
    }
    retVoid(ctx);
}
