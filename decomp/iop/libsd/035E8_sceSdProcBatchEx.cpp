// libsd 0x35E8 sceSdProcBatchEx(batch, results, count, voiceMask): sceSdProcBatch with voice masks. A SetParam /
// GetParam command whose entry has all voice bits set (entry & 0x3E == 0x3E), or a SetAddr / GetAddr one with
// entry & 0x7E == 0x7E, runs for each voice 0-23 in voiceMask (the voice put in bits 1-5 of the entry):
//   SetParam / SetAddr: one call per voice; the results index moves on by one per voice called, less one.
//   GetParam: a result slot for EVERY voice 0-23, holding the last value read (0 before the first masked voice).
//   GetAddr: a result slot per masked voice.
// After each command its result (0 for the Set ones) is stored at results[index] and the index moves on.
// Returns the final index (the number of result slots), or -(i + 1) at the first unknown command i.
// The original keeps count and voiceMask in its caller's argument slots.
#include "libsd.h"
using namespace libsd;

namespace
{
    uint32_t VoiceEntry(uint32_t entry, uint32_t voice) { return ((entry & 0xFFC1) | (voice << 1)) & 0xFFFF; }
}

IOP_DECOMP(libsd, 0x35E8, sceSdProcBatchEx)
{
    const uint32_t batch = arg(c, 0), results = arg(c, 1);
    st32(c, c.sp + 8, arg(c, 2));
    st32(c, c.sp + 0xC, arg(c, 3));
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C);
    const auto mask = [&c]() { return ld32(c, c.sp + 0xC); };
    uint32_t i = 0, index = 0;
    if (ld32(c, c.sp + 8) != 0)
    {
        do
        {
            const uint32_t entry = batch + 8 * i;
            const uint32_t e2 = ld16(c, entry + 2);
            uint32_t result = 0;
            switch (ld16(c, entry))
            {
            case 1: // SetParam
                if ((e2 & 0x3E) != 0x3E)
                    call(c, mod(c, fn_sceSdSetParam), e2, ld16(c, entry + 4));
                else
                {
                    for (uint32_t v = 0; v < 24; ++v)
                        if (mask() & (1u << v))
                        {
                            ++index;
                            call(c, mod(c, fn_sceSdSetParam), VoiceEntry(ld16(c, entry + 2), v), ld16(c, entry + 4));
                        }
                    --index;
                }
                break;
            case 2: call(c, mod(c, fn_sceSdSetSwitch), e2, ld32(c, entry + 4)); break;
            case 3: // SetAddr
                if ((e2 & 0x7E) != 0x7E)
                    call(c, mod(c, fn_sceSdSetAddr), e2, ld32(c, entry + 4));
                else
                {
                    for (uint32_t v = 0; v < 24; ++v)
                        if (mask() & (1u << v))
                        {
                            ++index;
                            call(c, mod(c, fn_sceSdSetAddr), VoiceEntry(ld16(c, entry + 2), v), ld32(c, entry + 4));
                        }
                    --index;
                }
                break;
            case 4: call(c, mod(c, fn_sceSdSetCoreAttr), e2, ld16(c, entry + 4)); break;
            case 5: st32(c, ld32(c, entry + 4), e2); break;
            case 6:
            {
                const uint32_t dest = ld32(c, entry + 4);
                st32(c, mod(c, g_batchWord), ld16(c, entry + 2));
                result = call(c, mod(c, fn_SifSendAndWait), dest, mod(c, g_batchWord), 4);
                break;
            }
            case 7:
            {
                const uint32_t dest = ld32(c, entry + 4);
                result = call(c, mod(c, fn_SifSendAndWait), dest, results, ld16(c, entry + 2));
                break;
            }
            case 0x11: // GetParam
                if ((e2 & 0x3E) != 0x3E)
                    result = call(c, mod(c, fn_sceSdGetParam), e2) & 0xFFFF;
                else
                {
                    uint32_t out = results + 4 * index;
                    for (uint32_t v = 0; v < 24; ++v, ++index, out += 4)
                    {
                        if (mask() & (1u << v))
                            result = call(c, mod(c, fn_sceSdGetParam), VoiceEntry(ld16(c, entry + 2), v)) & 0xFFFF;
                        if (results != 0)
                            st32(c, out, result);
                    }
                    --index;
                }
                break;
            case 0x12: result = call(c, mod(c, fn_sceSdGetSwitch), e2); break;
            case 0x13: // GetAddr
                if ((e2 & 0x7E) != 0x7E)
                    result = call(c, mod(c, fn_sceSdGetAddr), e2);
                else
                {
                    uint32_t out = results + 4 * index;
                    for (uint32_t v = 0; v < 24; ++v)
                        if (mask() & (1u << v))
                        {
                            result = call(c, mod(c, fn_sceSdGetAddr), VoiceEntry(ld16(c, entry + 2), v));
                            if (results != 0)
                                st32(c, out, result);
                            out += 4;
                            ++index;
                        }
                    --index;
                }
                break;
            case 0x14: result = call(c, mod(c, fn_sceSdGetCoreAttr), e2) & 0xFFFF; break;
            default:
                st32(c, f + 0x10, 0);
                st32(c, f + 0x14, ld32(c, f + 0x10));
                ret(c, ~i);
                return;
            }
            if (results != 0)
                st32(c, results + 4 * index, result);
            ++i;
            ++index;
        } while (i < ld32(c, c.sp + 8));
    }
    st32(c, f + 0x10, 0);
    st32(c, f + 0x14, ld32(c, f + 0x10));
    ret(c, index);
}
