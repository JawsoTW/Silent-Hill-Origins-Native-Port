// libsd 0x33FC sceSdProcBatch(batch, results, count): runs count 8-byte commands {u16 command, u16 entry, u32 value}
// (the low halfword of value where a call takes 16 bits):
//   1 sceSdSetParam(entry, value)    2 sceSdSetSwitch(entry, value)  3 sceSdSetAddr(entry, value)
//   4 sceSdSetCoreAttr(entry, value) 5 *(u32 *)value = entry
//   6 send entry (one word, through g_batchWord) to EE address value  7 send entry bytes of results to EE address value
//   0x11 sceSdGetParam(entry)  0x12 sceSdGetSwitch(entry)  0x13 sceSdGetAddr(entry)  0x14 sceSdGetCoreAttr(entry)
// (the Get ones and 6/7 give a result; the rest 0; GetParam and GetCoreAttr are cut to 16 bits). When results isn't
// null each command's result is stored there in turn. Returns the number of commands run, or -(i + 1) at the first
// unknown command i.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x33FC, sceSdProcBatch)
{
    const uint32_t batch = arg(c, 0), results = arg(c, 1), count = arg(c, 2);
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x38);
    uint32_t i = 0, out = results;
    for (; i < count; ++i)
    {
        const uint32_t entry = batch + 8 * i;
        const uint32_t e2 = ld16(c, entry + 2);
        uint32_t result = 0;
        switch (ld16(c, entry))
        {
        case 1: call(c, mod(c, fn_sceSdSetParam), e2, ld16(c, entry + 4)); break;
        case 2: call(c, mod(c, fn_sceSdSetSwitch), e2, ld32(c, entry + 4)); break;
        case 3: call(c, mod(c, fn_sceSdSetAddr), e2, ld32(c, entry + 4)); break;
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
        case 0x11: result = call(c, mod(c, fn_sceSdGetParam), e2) & 0xFFFF; break;
        case 0x12: result = call(c, mod(c, fn_sceSdGetSwitch), e2); break;
        case 0x13: result = call(c, mod(c, fn_sceSdGetAddr), e2); break;
        case 0x14: result = call(c, mod(c, fn_sceSdGetCoreAttr), e2) & 0xFFFF; break;
        default:
            st32(c, f + 0x10, 0);
            st32(c, f + 0x14, ld32(c, f + 0x10));
            ret(c, static_cast<uint32_t>(-1) - i);
            return;
        }
        if (results != 0)
            st32(c, out, result);
        out += 4;
    }
    st32(c, f + 0x10, 0);
    st32(c, f + 0x14, ld32(c, f + 0x10));
    ret(c, i);
}
