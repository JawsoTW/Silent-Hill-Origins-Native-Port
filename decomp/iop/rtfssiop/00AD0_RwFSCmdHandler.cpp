// rtfssiop 0x0AD0 RwFSCmdHandler(packet, data): SIF command 4 from the EE. The packet's word at +0xC holds a file
// index (low byte) and a type (the rest); type 1 marks that file's transfer as answered.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x0AD0, RwFSCmdHandler)
{
    const uint32_t word = ld32(c, arg(c, 0) + 0xC);
    const uint32_t f = ld32(c, mod(c, g_files)) + (word & 0xFF) * 0x90;
    if ((word >> 8) == 1)
        st32(c, f + file::eeAck, 1);
}
