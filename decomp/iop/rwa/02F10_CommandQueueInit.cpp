// rwa 0x2F10 CommandQueueInit(CommandQueue *q, entries, capacity): an empty ring over entries (capacity commands
// of 20 bytes) and its semaphore (1 of 1). Returns q, or 0 when the semaphore can't be made.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SemaphoreCreate = 0x1A8B0;

IOP_DECOMP(rwa, 0x2F10, CommandQueueInit)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x18);
    st32(c, q + cmdq::entries, arg(c, 1));
    st16(c, q + cmdq::capacity, arg(c, 2));
    st16(c, q + cmdq::write, 0);
    st16(c, q + cmdq::read, 0);
    st16(c, q + cmdq::full, 0);
    ret(c, call(c, mod(c, SemaphoreCreate), q + cmdq::sema, 1, 1) != 0 ? q : 0);
}
