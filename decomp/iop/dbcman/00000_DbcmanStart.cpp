// dbcman 0x0000 DbcmanStart(): module entry: registers the dbcman library, makes the DMA lock (a semaphore with count 1), clears the
// EE link table, starts the RPC threads and empties the dep, socket and link tables. Returns 0 (stay resident), or 1
// when the library could not be registered.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0000, DbcmanStart)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20); // next to the semaphore parameters CreateSema is given
    if (call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports)) != 0)
        return ret(c, 1);
    const uint32_t sp = f + 0x10; // iop_sema_t {attr, option, initial, max}
    st32(c, sp + 0x0, 0);
    st32(c, sp + 0x8, 1);
    st32(c, sp + 0xC, 0x40);
    st32(c, mod(c, g_sema), call(c, mod(c, stub::CreateSema), sp));
    for (int32_t i = COUNT - 1; i >= 0; --i)
        st32(c, eeLink(c, i), 0);
    st32(c, mod(c, g_eeLinkAddr), 0);
    call(c, mod(c, fn::StartThreads));
    call(c, mod(c, fn::DepsInit));
    call(c, mod(c, fn::SocketsInit));
    call(c, mod(c, fn::LinksInit));
    ret(c, 0);
}
