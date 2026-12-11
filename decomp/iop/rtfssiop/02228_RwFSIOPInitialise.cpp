// rtfssiop 0x2228 RwFSIOPInitialise(const Config *config, uint32_t *tkInterfaceOut): sets the file system up from
// the EE's config block (words 0-3 and 5 into g_config). For the disc it waits until a disc is in (polling once a
// second) and reads the TOC once. Then, with interrupts held off: an optional SIF command buffer (config word 4),
// the SIF command handler (command 4, RwFSCmdHandler), the g_files table on the first call, and (on every call) a
// new ring buffer per EE file and a one-sector buffer per TkSky file. Quirk kept: a second call leaks the old
// buffers. Finally gives back g_eeSema (taken by RwFSMainRPCThread) and
// hands out the TkSky function table. Returns nothing (v0 is SignalSema's result).
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSCmdHandler = 0xAD0;
static constexpr uint32_t ReadTOC = 0x20E4;

IOP_DECOMP(rtfssiop, 0x2228, RwFSIOPInitialise)
{
    const uint32_t config = arg(c, 0);
    const uint32_t tkInterfaceOut = arg(c, 1);
    const uint32_t oldState = frame(c, 0x30) + 0x2C;
    st32(c, mod(c, g_config + 0x0), ld32(c, config + 0x0)); // g_maxFiles
    st32(c, mod(c, g_config + 0x4), ld32(c, config + 0x4)); // g_tkFiles
    st32(c, mod(c, g_config + 0x8), ld32(c, config + 0x8)); // g_ringSectors
    st32(c, mod(c, g_config + 0xC), ld32(c, config + 0xC)); // g_readChunk
    st32(c, mod(c, g_deviceType), ld32(c, config + 0x14));
    st32(c, mod(c, g_doneDmaId), 0);
    st32(c, mod(c, g_notifyDmaId), 0);

    call(c, mod(c, stub::sceCdDiskReady), 0);
    uint32_t diskType = call(c, mod(c, stub::sceCdGetDiskType));
    if (ld32(c, config + 0x14) == 2)
    {
        while (diskType < 2) // no disc yet, or still detecting
        {
            call(c, mod(c, stub::DelayThread), 1000000);
            diskType = call(c, mod(c, stub::sceCdGetDiskType));
        }
        if (ld32(c, mod(c, g_tocRead)) == 0)
            call(c, mod(c, ReadTOC));
    }

    call(c, mod(c, stub::CpuSuspendIntr), oldState);
    if (ld32(c, config + 0x10) != 0)
        call(c, mod(c, stub::sceSifSetCmdBuffer), mod(c, g_cmdBuffer), 2);
    call(c, mod(c, stub::sceSifAddCmdHandler), 4, mod(c, RwFSCmdHandler), mod(c, g_config));
    if (ld32(c, mod(c, g_files)) == 0)
    {
        const int32_t entries = static_cast<int32_t>(ld32(c, mod(c, g_maxFiles)) + ld32(c, mod(c, g_tkFiles)));
        st32(c, mod(c, g_files), call(c, mod(c, stub::AllocSysMemory), 0, entries * 0x90, 0));
    }
    // every call (not just the first) gives every entry a new buffer: the old ones are never freed here
    uint32_t bufferSize = ld32(c, mod(c, g_ringSectors)) << 11;
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_maxFiles)) + ld32(c, mod(c, g_tkFiles))); ++i)
    {
        if (static_cast<uint32_t>(i) == ld32(c, mod(c, g_maxFiles)))
            bufferSize = 0x800; // the TkSky entries buffer one sector
        const uint32_t offset = i * 0x90;
        st32(c, ld32(c, mod(c, g_files)) + offset + file::inUse, 0);
        const uint32_t buffer = call(c, mod(c, stub::AllocSysMemory), 0, bufferSize, 0);
        st32(c, ld32(c, mod(c, g_files)) + offset + file::buffer, buffer);
        st32(c, ld32(c, mod(c, g_files)) + offset + file::closes, 0);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState));
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema)));
    st32(c, tkInterfaceOut, mod(c, g_tkInterface));
}
