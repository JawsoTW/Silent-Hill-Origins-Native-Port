// rwa 0x4A08 int ClassCollectCallback(Class *parent, Class *cls, Ctx *ctx {Port *port; PtrList *list}): the
// ClassWalk callback of ClassCollectForPort: adds cls to ctx->list when cls has ports (flag 4) and ctx->port
// accepts it; when adding fails the list is cleared and ctx->list set to 0. Always returns 0 (keep walking).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortAccepts = 0x6CD8, PtrListAdd = 0x3464, PtrListClear = 0x34D8;

IOP_DECOMP(rwa, 0x4A08, ClassCollectCallback)
{
    const uint32_t klass = arg(c, 1), ctx = arg(c, 2);
    frame(c, 0x20);
    if ((ld32(c, klass + rwclass::flags) & 4) == 0 || ld32(c, ctx + 4) == 0)
    {
        ret(c, 0);
        return;
    }
    if (call(c, mod(c, PortAccepts), ld32(c, ctx), klass, 0) != 0 &&
        call(c, mod(c, PtrListAdd), ld32(c, ctx + 4), klass) == 0)
    {
        call(c, mod(c, PtrListClear), ld32(c, ctx + 4));
        st32(c, ctx + 4, 0);
    }
    ret(c, 0);
}
