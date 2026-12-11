// rwa 0x4FE4 int SubsystemsOpen(Pair *table, uint32_t n, int (*onOpen)(Pair *, i), void (*onFail)(Pair *, i)): runs the n {open, close} pairs' open functions in order, calling onOpen (when given) after each one
// that worked; when an open (or onOpen) gives 0, closes the ones opened so far in reverse, calling onFail (when
// given) after each, and returns 0. 1 when all opened.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x4FE4, SubsystemsOpen)
{
    frame(c, 0x30);
    const uint32_t table = arg(c, 0), n = arg(c, 1), onOpen = arg(c, 2), onFail = arg(c, 3);
    uint32_t i = 0;
    while (i < n)
    {
        const uint32_t pair = table + i * 8;
        c.v0 = ld32(c, pair); // jalr v0
        uint32_t ok = call(c, c.v0);
        if (ok != 0)
        {
            if (onOpen != 0)
                ok = call(c, onOpen, pair, i);
            ++i;
        }
        if (ok == 0)
        {
            for (; i != 0; --i)
            {
                c.v0 = ld32(c, table + i * 8 - 4); // the close of pair i - 1 (jalr v0)
                call(c, c.v0);
                if (onFail != 0)
                    call(c, onFail, table + (i - 1) * 8, i - 1);
            }
            return ret(c, 0);
        }
    }
    ret(c, 1);
}
