// padman 0x39CC PadPortOpen(): padPortOpen(port, slot, addr, out): *out = the pad's state block (+0x80, its first words cleared). When
// the pad is not open yet: marks it open, resets its state (EE buffer = addr), creates its event flag and its six
// threads (ready, setup, main mode, actuator alignment, button info x2; low priority) and starts the ready thread.
// 1 when opened; 0 for a bad port/slot, a pad already open, or anything that could not be created.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x39CC, PadPortOpen)
{
    const uint32_t f = frame(c, 0x58);
    saveRa(c, 0x50); // next to the thread parameters given to CreateThread
    const uint32_t port = arg(c, 0), slot = arg(c, 1), addr = arg(c, 2), out = arg(c, 3);
    if (port >= 2 || slot >= 4)
        return ret(c, 0);
    const uint32_t p = padAt(c, port, slot);
    st32(c, out, p + 0x80);
    const uint32_t mask = mod(c, g_openMask) + port * 4;
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        st32(c, p + 0x80 + i, 0);
        st32(c, p + 0xA0 + i, 0);
    }
    if ((ld32(c, mask) >> slot) & 1)
        return ret(c, 0);
    st16(c, p + 0x1AC, port);
    st16(c, p + 0x1AE, slot);
    st32(c, mask, ld32(c, mask) | (1u << slot));
    st16(c, p + 0x17C, 5);
    st8(c, p + 0xC1, 0);
    st16(c, p + 0x17E, 0);
    st32(c, p + 0x180, 0);
    st32(c, p + 0x184, addr);
    st16(c, p + 0x168, 0);
    st16(c, p + 0x174, 0);
    st16(c, p + 0x106, 0);
    st16(c, p + 0x1B0, 0);
    st16(c, p + 0x1B2, 0);
    st32(c, p + 0x1BC, 0);
    st8(c, p + 0xC7, 1);
    st32(c, p + 0x1B8, 0);
    const uint32_t efParam = f + 0x10;
    st32(c, efParam + 0x0, 2);
    st32(c, efParam + 0x8, 0);
    const uint32_t ef = call(c, mod(c, stub::CreateEventFlag), efParam);
    st32(c, p + 0x1A8, ef);
    if (ef == 0)
        return ret(c, 0);
    const uint32_t th = f + 0x20; // {attr, option, entry, stack size, priority}
    const struct { uint32_t entry, stack, slot; } threads[] = {
        {fn::PadReadyThread, 0x600, 0x18C}, {fn::PadSetupThread, 0x600, 0x190}, {fn::MainModeThread, 0x400, 0x198},
        {fn::ActAlignThread, 0x400, 0x19C}, {fn::ButtonInfoThread, 0x400, 0x1A0}, {fn::ButtonInfoOnlyThread, 0x400, 0x1A4}};
    for (const auto &t : threads)
    {
        st32(c, th + 0x04, p);
        st32(c, th + 0x00, 0x2000000);
        st32(c, th + 0x08, mod(c, t.entry));
        st32(c, th + 0x0C, t.stack);
        st32(c, th + 0x10, ld32(c, mod(c, g_threadPrio) + 4));
        const uint32_t id = call(c, mod(c, stub::CreateThread), th);
        st32(c, p + t.slot, id);
        if (id == 0)
            return ret(c, 0);
    }
    if (ld16(c, p + 0x1B0) >= 2)
        return ret(c, 0);
    st16(c, p + 0x1B0, 1);
    call(c, mod(c, stub::StartThread), ld32(c, p + 0x18C), 0);
    ret(c, 1);
}
