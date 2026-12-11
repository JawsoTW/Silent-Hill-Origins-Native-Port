// rwa 0x16404 EeFormatQuery(a0): answers an EE question about a player's output (the request block g_eeQuery
// 0x2799C: +0 -> the object pointer, +4 the question, +8.. the answer words) and sends the block back (EeRequest
// command 0x3D, 0xC0 bytes, to g_27898, with a0). The object o is (*block[0])[0x44]; its output binding is
// BindingGetOutput(o, o[0x70], 2):
//   1: g_279A4 = binding[0xC];
//   2: the format: entry index by the stage at g_27A24 (3: g_279A4 as it is, 2: fn_12E0(o + 0x74, &g_279A4),
//      1: fn_1374(o + 0x74, &g_279A4), others: s3 as the caller left it (the kit enters with 0)); with a usable entry
//      the answer is the item table (g_27A28), bytes per channel block (g_27A2C = entry's first word / the format's
//      block samples * its block bytes / channels (1 for a packed format)), the sample rate (g_27A30), stage 3;
//      otherwise those and the stage are cleared;
//   3: g_279A8 = the channel count of format g_279A4 (1 when packed, 0 when there is no such format);
//   4: copies g_279A4..g_279AC to the object's +0x90..+0x98.
// Returns EeRequest's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BindingGetOutput = 0x9C54, EeRequest = 0x10EA0, fn_12E0 = 0x12E0, fn_1374 = 0x1374;
static constexpr uint32_t g_27898 = 0x27898, g_eeQuery = 0x2799C, g_question = 0x279A0;
static constexpr uint32_t g_answer0 = 0x279A4, g_answer1 = 0x279A8, g_answer2 = 0x279AC;
static constexpr uint32_t g_stage = 0x27A24, g_items = 0x27A28, g_blockBytes = 0x27A2C, g_rate = 0x27A30;

// a WaveFormat's channel count, 1 when its flags say packed (bit 4)
static uint32_t Channels(Ctx &c, uint32_t w)
{
    return (ld8(c, w + 0x18) & 4) ? 1 : ld8(c, w + wfmt::channels);
}

IOP_DECOMP(rwa, 0x16404, EeFormatQuery)
{
    const uint32_t a0 = arg(c, 0);
    frame(c, 0x38);
    const uint32_t q = ld32(c, ld32(c, mod(c, g_eeQuery))) + 0x30;
    const uint32_t question = ld32(c, mod(c, g_question));
    if (question == 3)
    {
        const uint32_t o = ld32(c, q + 0x14);
        const uint32_t b = call(c, mod(c, BindingGetOutput), o, ld32(c, o + 0x70), 2);
        const uint32_t i = ld32(c, mod(c, g_answer0));
        uint32_t f = 0;
        if (i < ld32(c, b + 0x14))
            f = ld32(c, b + 0x18) + i * 40;
        st32(c, mod(c, g_answer1), f != 0 ? Channels(c, ld32(c, f + 0x14)) : 0);
    }
    else if (question == 2)
    {
        const uint32_t o = ld32(c, q + 0x14);
        bool ok = true;
        const uint32_t b = call(c, mod(c, BindingGetOutput), o, ld32(c, o + 0x70), 2);
        if (b == 0)
            ok = false;
        else
        {
            uint32_t index = 0; // s3: the caller's when the stage is none of 1-3
            const uint32_t stage = ld32(c, mod(c, g_stage));
            if (stage == 3)
                index = ld32(c, mod(c, g_answer0));
            else if (stage == 2)
                index = call(c, mod(c, fn_12E0), o + 0x74, mod(c, g_answer0));
            else if (stage == 1)
                index = call(c, mod(c, fn_1374), o + 0x74, mod(c, g_answer0));
            const uint32_t e = ld32(c, b + 0x10) + index * 32;
            if (index == 0xFFFFFFFFu || e == 0 || ld32(c, b + 0x14) == 0)
                ok = false;
            else
            {
                st32(c, mod(c, g_items), ld32(c, b + 0x14));
                const uint32_t fmt = ld32(c, b + 0x18);
                const uint32_t samples = divu(ld32(c, ld32(c, e + 0xC)), ld16(c, fmt + 0x1A));
                const uint32_t bytes = ld32(c, fmt + 0xC) * samples;
                st32(c, mod(c, g_blockBytes), divu(bytes, Channels(c, ld32(c, fmt + 0x14))));
                st32(c, mod(c, g_rate), ld32(c, ld32(c, ld32(c, b + 0x18) + 0x14)));
                st32(c, mod(c, g_stage), 3);
                st32(c, mod(c, g_answer0), index);
            }
        }
        if (!ok)
        {
            st32(c, mod(c, g_items), 0);
            st32(c, mod(c, g_blockBytes), 0);
            st32(c, mod(c, g_stage), 0);
        }
    }
    else if (question == 1)
    {
        const uint32_t o = ld32(c, q + 0x14);
        const uint32_t b = call(c, mod(c, BindingGetOutput), o, ld32(c, o + 0x70), 2);
        st32(c, mod(c, g_answer0), ld32(c, b + 0xC));
    }
    else if (question == 4)
    {
        st32(c, q + 0x60, ld32(c, mod(c, g_answer0)));
        st32(c, q + 0x64, ld32(c, mod(c, g_answer1)));
        st32(c, q + 0x68, ld32(c, mod(c, g_answer2)));
    }
    call(c, mod(c, EeRequest), ld32(c, mod(c, g_27898)), mod(c, g_eeQuery), 0xC0, 0x3D, 0, a0, 0, 0);
}
