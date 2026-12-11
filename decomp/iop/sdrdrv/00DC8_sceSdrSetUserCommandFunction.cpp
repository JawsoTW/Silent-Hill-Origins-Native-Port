// sdrdrv 0x0DC8 sceSdrSetUserCommandFunction(command, function) (export 5): installs the function RPC command
// 0x9000-0x90F0 runs (slot (command & 0xF0) >> 4) and returns the one it replaces. Any other command returns -1
// (the original branches to a shared `jr ra; li v0, -1` at 0x0E04, which is part of this function).
// The check is command - 0x9000 < 0xF1 (0x9000-0x90F0 inclusive); the low 4 bits are ignored (0x9005 is slot 0).
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0DC8, sceSdrSetUserCommandFunction)
{
    const uint32_t command = arg(c, 0), function = arg(c, 1);
    if (command - 0x9000u >= 0xF1u)
    {
        ret(c, 0xFFFFFFFFu);
        return;
    }
    const uint32_t slot = mod(c, g_userCommands) + ((command & 0xF0) >> 2);
    const uint32_t old = ld32(c, slot);
    st32(c, slot, function);
    ret(c, old);
}
