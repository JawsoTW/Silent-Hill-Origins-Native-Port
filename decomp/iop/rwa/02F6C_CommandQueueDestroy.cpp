// rwa 0x2F6C CommandQueueDestroy(CommandQueue *q): deletes its semaphore (a tail call: DeleteSema's result).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x2F6C, CommandQueueDestroy)
{
    ret(c, call(c, mod(c, stub::DeleteSema), ld32(c, arg(c, 0) + cmdq::sema), arg(c, 1), arg(c, 2), arg(c, 3)));
}
