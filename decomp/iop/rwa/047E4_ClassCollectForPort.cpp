// rwa 0x47E4 int ClassCollectForPort(Class *root, Port *port, PtrList *list): adds to list every class in the
// tree under root (root itself included) that has ports and that port accepts (ClassWalk with
// ClassCollectCallback). Returns 0 when adding failed (the list was cleared), else 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassWalk = 0x48D4, ClassCollectCallback = 0x4A08;

IOP_DECOMP(rwa, 0x47E4, ClassCollectForPort)
{
    const uint32_t f = frame(c, 0x28);
    const uint32_t ctx = f + 0x20; // { port, list }
    st32(c, ctx, arg(c, 1));
    st32(c, ctx + 4, arg(c, 2));
    call(c, mod(c, ClassWalk), arg(c, 0), 0, mod(c, ClassCollectCallback), ctx, 1);
    ret(c, ld32(c, ctx + 4) != 0);
}
