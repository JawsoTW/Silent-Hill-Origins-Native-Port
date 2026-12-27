#ifndef PS2_MEMORY_CONSTANTS_H
#define PS2_MEMORY_CONSTANTS_H

// sho patch 0102 (header firewall): the PS2 memory map constants on their own, so the recompiled game code (via
// ps2_guest.h) can use them without ps2_memory.h and everything it pulls in.

#include <cstddef>
#include <cstdint>

constexpr uint32_t PS2_RAM_SIZE = 32u * 1024u * 1024u; // 32MB
constexpr uint32_t PS2_RAM_MASK = PS2_RAM_SIZE - 1u;   // Mask for 32MB alignment
constexpr uint32_t PS2_RAM_BASE = 0x00000000;          // Physical base of RDRAM
// port 9711 (native memory, full rewrite path, step 1: the window): main RAM sits at the bottom of one reserved
// 256 MB range; guest addresses 0x02000000-0x0FFFFFFF (unmapped on a real EE, so the game never uses them) are kept
// for native arenas above it. Every main-RAM read / write turns a guest address into an offset with ps2xRamOff9711:
// the address itself (any of its 0x2/0x3/0x8/0xA mirrors) when it lies inside the part of the window in use, else
// the old 32 MB wrap. The part in use stays 32 MB until the arenas start (step 2), so nothing changes yet.
constexpr uint32_t PS2X_WINDOW_SIZE_9711 = 256u * 1024u * 1024u;
// the part of the window guest addresses reach (9713: grows when the game heap moves in; one variable for C and
// C++ alike, defined in native/ps2x_mem_9700.c)
extern "C" uint32_t g_ps2xRamBytes9711;
inline uint32_t ps2xRamOff9711(uint32_t addr)
{
    const uint32_t o = addr & 0x0FFFFFFFu;
    return o < g_ps2xRamBytes9711 ? o : (addr & PS2_RAM_MASK);
}
// port 12100: no PS2 size limits left in the native pieces (native/ps2x_limits_12100.h); 0 when PS2X_12100_OFF=1
extern "C" int g_ps2xLimits12100;
// port 12100: a guest address as an offset for the debug / log readers: the window rule, or the old 32 MB wrap when off
inline uint32_t ps2xGuestOff12100(uint32_t addr)
{
    return g_ps2xLimits12100 ? ps2xRamOff9711(addr) : (addr & PS2_RAM_MASK); // PS2-LIMIT-KEPT: the old size only with PS2X_12100_OFF=1
}
constexpr uint32_t PS2_SCRATCHPAD_BASE = 0x70000000;
constexpr uint32_t PS2_SCRATCHPAD_ALIAS_BASE = 0xF0000000;
constexpr uint32_t PS2_SCRATCHPAD_SIZE = 16u * 1024u;  // 16KB
constexpr uint32_t PS2_IO_BASE = 0x10000000;           // Base for many I/O regs (Timers, DMAC, INTC)
constexpr uint32_t PS2_IO_SIZE = 0x10000;              // 64KB
constexpr uint32_t PS2_BIOS_BASE = 0x1FC00000;         // Or BFC00000 depending on KSEG
constexpr uint32_t PS2_BIOS_SIZE = 4u * 1024u * 1024u; // 4MB

constexpr uint32_t PS2_VU0_CODE_BASE = 0x11000000; // Base address as seen from EE
constexpr uint32_t PS2_VU0_DATA_BASE = 0x11004000;
constexpr uint32_t PS2_VU0_CODE_SIZE = 4u * 1024u; // 4KB Micro Memory
constexpr uint32_t PS2_VU0_DATA_SIZE = 4u * 1024u; // 4KB Data Memory (VU Mem)

constexpr uint32_t PS2_VU1_CODE_BASE = 0x11008000;
constexpr uint32_t PS2_VU1_DATA_BASE = 0x1100C000;
constexpr uint32_t PS2_VU1_MEM_BASE = PS2_VU1_CODE_BASE; // Alias used by older code paths
constexpr uint32_t PS2_VU1_CODE_SIZE = 16u * 1024u;      // 16KB Micro Memory
constexpr uint32_t PS2_VU1_DATA_SIZE = 16u * 1024u;      // 16KB Data Memory (VU Mem)

constexpr uint32_t PS2_GS_BASE = 0x12000000;
constexpr uint32_t PS2_GS_PRIV_REG_BASE = PS2_GS_BASE; // GS Privileged Registers
constexpr uint32_t PS2_GS_PRIV_REG_SIZE = 0x2000;
constexpr size_t PS2_GS_VRAM_SIZE = 4u * 1024u * 1024u; // 4MB GS VRAM

inline constexpr uint32_t PS2_FIO_O_RDONLY = 0x0001;
inline constexpr uint32_t PS2_FIO_O_WRONLY = 0x0002;
inline constexpr uint32_t PS2_FIO_O_RDWR = 0x0003;
inline constexpr uint32_t PS2_FIO_O_NBLOCK = 0x0010;
inline constexpr uint32_t PS2_FIO_O_APPEND = 0x0100;
inline constexpr uint32_t PS2_FIO_O_CREAT = 0x0200;
inline constexpr uint32_t PS2_FIO_O_TRUNC = 0x0400;
inline constexpr uint32_t PS2_FIO_O_EXCL = 0x0800;
inline constexpr uint32_t PS2_FIO_O_NOWAIT = 0x8000;

inline constexpr uint32_t PS2_FIO_SEEK_SET = 0;
inline constexpr uint32_t PS2_FIO_SEEK_CUR = 1;
inline constexpr uint32_t PS2_FIO_SEEK_END = 2;

inline constexpr uint32_t PS2_FIO_S_IFDIR = 0x1000;
inline constexpr uint32_t PS2_FIO_S_IFREG = 0x2000;

static_assert((PS2_RAM_SIZE & (PS2_RAM_SIZE - 1u)) == 0u, "PS2_RAM_SIZE must be a power of two");

#endif // PS2_MEMORY_CONSTANTS_H
