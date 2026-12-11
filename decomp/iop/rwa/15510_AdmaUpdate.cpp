// rwa 0x15510 Object *AdmaUpdate(Object *o): the AutoDMA stream output's per-update step (the class's suspend
// slot), by its mode (o[0x60]) and play state (o[0x68], also copied to o[0xE8]):
//   mode 1: state 7 -> 8; state 8: fn_15CC8, AdmaFlush(o, 1) unless p[0x248] & 0x30, and when p[0x248] & 0x40
//           PlayerStop and that bit cleared.
//   mode 2: state 3: fn_15C38, then fn_15CDC + PlayerStop when it gave non-zero, else state 7; state 5: the same
//           but nothing when it gave 0; state 6: fn_160C4, fn_15C38; state 7: fn_15C38, and when non-zero fn_15CDC
//           and state 6.
//   mode 3: state 4: fn_15CC8, PlayerStop; state 5: fn_15C38; state 7: fn_15C38, and when non-zero state 4.
// Then with p[0x248] & 0x100 in mode 2 the state becomes 7. Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerStop = 0x9968, AdmaFlush = 0x159F0;
static constexpr uint32_t fn_15C38 = 0x15C38, fn_15CC8 = 0x15CC8, fn_15CDC = 0x15CDC, fn_160C4 = 0x160C4;

IOP_DECOMP(rwa, 0x15510, AdmaUpdate)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x20);
    const uint32_t p = o + 0x40;
    const uint32_t mode = ld32(c, o + 0x60), state = ld32(c, o + 0x68);
    st32(c, o + 0xE8, state);
    if (mode == 3)
    {
        if (state == 4)
        {
            call(c, mod(c, fn_15CC8), o);
            call(c, mod(c, PlayerStop), o);
        }
        else if (state == 5)
            call(c, mod(c, fn_15C38), o);
        else if (state == 7)
        {
            if (call(c, mod(c, fn_15C38), o) != 0)
                st32(c, o + 0x68, 4);
        }
    }
    else if (mode == 2)
    {
        if (state == 3)
        {
            if (call(c, mod(c, fn_15C38), o) != 0)
            {
                call(c, mod(c, fn_15CDC), o);
                call(c, mod(c, PlayerStop), o);
            }
            else
                st32(c, o + 0x68, 7);
        }
        else if (state == 5)
        {
            if (call(c, mod(c, fn_15C38), o) != 0)
            {
                call(c, mod(c, fn_15CDC), o);
                call(c, mod(c, PlayerStop), o);
            }
        }
        else if (state == 6)
        {
            call(c, mod(c, fn_160C4), o);
            call(c, mod(c, fn_15C38), o);
        }
        else if (state == 7)
        {
            if (call(c, mod(c, fn_15C38), o) != 0)
            {
                call(c, mod(c, fn_15CDC), o);
                st32(c, o + 0x68, 6);
            }
        }
    }
    else if (mode == 1)
    {
        if (state == 7)
            st32(c, o + 0x68, 8);
        else if (state == 8)
        {
            call(c, mod(c, fn_15CC8), o);
            if ((ld32(c, p + 0x248) & 0x30) == 0)
                call(c, mod(c, AdmaFlush), o, 1);
            if (ld32(c, p + 0x248) & 0x40)
            {
                call(c, mod(c, PlayerStop), o);
                st32(c, p + 0x248, ld32(c, p + 0x248) & ~0x40u);
            }
        }
    }
    if ((ld32(c, p + 0x248) & 0x100) && ld32(c, o + 0x60) == 2)
        st32(c, o + 0x68, 7);
    ret(c, o);
}
