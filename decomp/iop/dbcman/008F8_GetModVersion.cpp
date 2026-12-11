// dbcman 0x08F8 GetModVersion(): (RPC 0x80001363) the module version (0x310).
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x08F8, GetModVersion)
{
    frame(c, 0x18);
    const uint32_t v = mod(c, g_version);
    call(c, mod(c, fn::DebugPrint), mod(c, s_modVersion), ld16(c, v));
    ret(c, ld16(c, v));
}
