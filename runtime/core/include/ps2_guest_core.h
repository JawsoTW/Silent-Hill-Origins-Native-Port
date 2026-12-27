#ifndef PS2_GUEST_CORE_H
#define PS2_GUEST_CORE_H

// sho patch 0102 (header firewall): what both the runtime and the recompiled game code need -- the R5900 context,
// the register helpers and the guest-write tracing -- moved out of ps2_runtime.h unchanged. The game code includes
// this through ps2_guest.h; the runtime through ps2_runtime.h. Keep it small: every generated file includes it, so
// a change here rebuilds all of them.

#include <cstring>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <atomic>
#include <iostream>
#include <iomanip>
#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(USE_SSE2NEON)
#include "sse2neon.h"
#else
#include <immintrin.h> // For SSE/AVX instructions
#include <smmintrin.h> // For SSE4.1 instructions
#endif

#include "runtime/ps2_memory_constants.h"
#include "runtime/ps2_address.h"

enum PS2Exception
{
    EXCEPTION_TLB_REFILL = 0x02,          // TLB refill/load exception
    EXCEPTION_ADDRESS_ERROR_LOAD = 0x04,  // Address error on load
    EXCEPTION_ADDRESS_ERROR_STORE = 0x05, // Address error on store
    EXCEPTION_SYSCALL = 0x08,             // SYSCALL instruction
    EXCEPTION_BREAKPOINT = 0x09,          // BREAK instruction
    EXCEPTION_RESERVED_INSTRUCTION = 0x0A,
    EXCEPTION_INTEGER_OVERFLOW = 0x0C, // From MIPS spec
    EXCEPTION_TRAP = 0x0D,             // Trap instruction condition met
};

// PS2 CPU context (R5900)
struct alignas(16) R5900Context
{
    // General Purpose Registers (128-bit)
    __m128i r[32]; // Main registers

    // Control registers
    uint32_t pc;         // Program counter
    uint64_t insn_count; // Instruction counter
    uint64_t hi, lo;     // HI/LO registers for mult/div results
    uint64_t hi1, lo1;   // Secondary HI/LO registers for MULT1/DIV1
    uint32_t sa;         // Shift amount register

    // VU0 registers (when used in macro mode)
    __m128 vu0_vf[32];        // VU0 vector float registers
    uint16_t vi[16];          // VU0 vector integer registers
    float vu0_q;              // VU0 Q register (quotient)
    float vu0_p;              // VU0 P register (EFU result)
    float vu0_i;              // VU0 I register (integer value)
    __m128 vu0_r;             // VU0 R register
    __m128 vu0_acc;           // VU0 ACC accumulator register
    uint16_t vu0_status;      // VU0 status register
    uint32_t vu0_mac_flags;   // VU0 MAC flags
    uint32_t vu0_clip_flags;  // VU0 clipping flags
    uint32_t vu0_clip_flags2; // VU0 clipping flags
    uint32_t vu0_cmsar0;      // VU0 microprogram start address
    uint32_t vu0_cmsar1;      // VU0 microprogram start address
    uint32_t vu0_cmsar2;      // VU0 microprogram start address
    uint32_t vu0_cmsar3;      // VU0 microprogram start address
    uint32_t vu0_vpu_stat;
    uint32_t vu0_vpu_stat2; // extra VPU status (used by CR_VPU_STAT2)
    uint32_t vu0_vpu_stat3; // extra VPU status 3
    uint32_t vu0_vpu_stat4; // extra VPU status 4
    uint32_t vu0_tpc;       // TPC (VU0 PC)
    uint32_t vu0_tpc2;      // second TPC
    uint32_t vu0_fbrst;     // VIF/VU reset register
    uint32_t vu0_fbrst2;    // FBRST2
    uint32_t vu0_fbrst3;    // FBRST3
    uint32_t vu0_fbrst4;    // FBRST4
    uint32_t vu0_itop;
    uint32_t vu0_top;
    uint32_t vu0_info;
    uint32_t vu0_xitop; // VU0 XITOP - input ITOP for VIF/VU sync
    uint32_t vu0_pc;

    float vu0_cf[4]; // VU0 FMAC control floating-point registers

    // COP0 System control registers
    uint32_t cop0_index;
    uint32_t cop0_random;
    uint32_t cop0_entrylo0;
    uint32_t cop0_entrylo1;
    uint32_t cop0_context;
    uint32_t cop0_pagemask;
    uint32_t cop0_wired;
    uint32_t cop0_badvaddr;
    uint32_t cop0_count;
    uint32_t cop0_entryhi;
    uint32_t cop0_compare;
    uint32_t cop0_status;
    uint32_t cop0_cause;
    uint32_t cop0_epc;
    uint32_t cop0_prid;
    uint32_t cop0_config;
    uint32_t cop0_badpaddr;
    uint32_t cop0_debug;
    uint32_t cop0_perf;
    uint32_t cop0_taglo;
    uint32_t cop0_taghi;
    uint32_t cop0_errorepc;

    // LL/SC reservation state (not part of COP0 Status bits).
    uint32_t llbit;
    uint32_t lladdr;

    // Delay slot state tracking
    bool in_delay_slot;
    uint32_t branch_pc;

    // COP2 control registers (VU0 integer + control)
    uint32_t cop2_ccr[32];

    // FPU registers (COP1)
    float f[32];
    float f_acc;    // FPU accumulator
    uint32_t fcr31; // Control/status register

    R5900Context()
    {
        std::memset(this, 0, sizeof(*this));

        // Initialize VU0 registers
        vu0_q = 1.0f; // Q register usually initialized to 1.0

        // Reset COP0 registers
        cop0_random = 47; // Start at maximum value
        // Status as the EE kernel leaves it at handoff. IE (bit 0) and EIE
        // (bit 16) are separate enables and guest code reads both; libkernel's
        // StartThread refuses to run while IE is clear.
        cop0_status = 0x00010001; // EIE | IE
        cop0_prid = 0x00002e20; // CPU ID for R5900

        in_delay_slot = false;
        branch_pc = 0;
    }

    void dump() const
    {
        std::ios_base::fmtflags flags = std::cout.flags();
        std::cout << std::hex << std::setfill('0');
        std::cout << "--- R5900 Context Dump ---\n";
        std::cout << "PC: 0x" << std::setw(8) << pc << "\n";
        std::cout << "HI: 0x" << std::setw(8) << hi << " LO: 0x" << std::setw(8) << lo << "\n";
        std::cout << "HI1:0x" << std::setw(8) << hi1 << " LO1:0x" << std::setw(8) << lo1 << "\n";
        std::cout << "SA: 0x" << std::setw(8) << sa << "\n";
        for (int i = 0; i < 32; ++i)
        {
            std::cout << "R" << std::setw(2) << std::dec << i << ": 0x" << std::hex
                      << std::setw(8) << static_cast<uint32_t>(_mm_extract_epi32(r[i], 3))
                      << std::setw(8) << static_cast<uint32_t>(_mm_extract_epi32(r[i], 2)) << "_"
                      << std::setw(8) << static_cast<uint32_t>(_mm_extract_epi32(r[i], 1))
                      << std::setw(8) << static_cast<uint32_t>(_mm_extract_epi32(r[i], 0)) << "\n";
        }
        std::cout << "Status: 0x" << std::setw(8) << cop0_status
                  << " Cause: 0x" << std::setw(8) << cop0_cause
                  << " EPC: 0x" << std::setw(8) << cop0_epc << "\n";
        std::cout << "--- End Context Dump ---\n";
        std::cout.flags(flags); // Restore format flags
    }

    ~R5900Context() = default;
};

inline uint32_t getRegU32(const R5900Context *ctx, int reg)
{
    // Check if reg is valid (0-31)
    if (reg < 0 || reg > 31)
        return 0;
    if (reg == 0)
        return 0;
    return static_cast<uint32_t>(_mm_extract_epi32(ctx->r[reg], 0));
}

inline void setReturnU32(R5900Context *ctx, uint32_t value)
{
    // R5900 sign-extends 32-bit results into 64-bit GPR, even for unsigned values.
    ctx->r[2] = _mm_set_epi64x(0, static_cast<int64_t>(static_cast<int32_t>(value))); // $v0
}

inline void setReturnS32(R5900Context *ctx, int32_t value)
{
    // Signed 32-bit return should be sign-extended when observed as 64-bit.
    ctx->r[2] = _mm_set_epi64x(0, static_cast<int64_t>(value)); // $v0
}

inline void setReturnU64(R5900Context *ctx, uint64_t value)
{
    // Keep both conventions: full 64-bit value in $v0 and high 32-bit in $v1.
    ctx->r[2] = _mm_set_epi64x(0, static_cast<int64_t>(value));
    ctx->r[3] = _mm_set_epi64x(0, static_cast<int64_t>(static_cast<uint32_t>(value >> 32)));
}

inline constexpr uint32_t PS2_PATH_WATCH_ADDR = 0x01EFFFA0u;
inline constexpr uint32_t PS2_PATH_WATCH_BYTES = 0x200u;

inline uint32_t ps2PathWatchPhysAddr()
{
    return PS2_PATH_WATCH_ADDR & PS2_RAM_MASK;
}

inline uint8_t ps2PathWatchExtractByteFromWrite(uint32_t writeAddr, uint32_t watchAddr, uint64_t valueLo, uint64_t valueHi)
{
    const uint32_t byteIndex = watchAddr - writeAddr;
    if (byteIndex < 8u)
    {
        return static_cast<uint8_t>((valueLo >> (byteIndex * 8u)) & 0xFFu);
    }
    return static_cast<uint8_t>((valueHi >> ((byteIndex - 8u) * 8u)) & 0xFFu);
}

// sho patch 0060: the game's own stores into a watched address range. PS2X_WATCH_ADDR=<hex>[:len] (recomp.bat
// --watch) now also catches stores made by recompiled game code (every sb/sh/sw/sd/sq goes through here), not only
// C-library writes: each hit is kept (address, value, the function's pc, ra, sp, the last few dispatches) in a ring
// that is printed when an EE thread dies by returning to address 0 and when the game exits; the first hits are
// also printed as they happen. Off, it costs one load and a branch per store.
struct Ps2StoreWatchRange
{
    bool on = false;
    uint32_t lo = 0u, hi = 0u;
};
Ps2StoreWatchRange ps2InitStoreWatchRange();
inline const Ps2StoreWatchRange g_ps2StoreWatch = ps2InitStoreWatchRange();
void ps2RecordStoreWatchHit(uint32_t guestAddr, uint32_t size, uint64_t valueLo, uint64_t valueHi, const char *op,
                            const R5900Context *ctx);
void ps2DumpStoreWatch(const char *why);
// sho patch 0088: a write into game memory made by the runtime itself (a scratchpad -> RAM DMA, the IOP's SIF DMA),
// which no store instruction makes: reported when it lands on the main thread's stack (0x1F80000-0x1FC0000), and
// put in the store-watch ring when it overlaps the watched range. `source` = the bytes written (or null: zeros).
void ps2NoteHostWrite(uint32_t guestAddr, uint32_t size, const void *source, const char *op);

// sho patch 0099: the main thread's stack written by anything other than the main thread. The freezes (the hospital,
// the main menu, the new-game screen) are all a saved register or return address in one of the main thread's stack
// frames changed while that frame's function was waiting (zeros, 2D vertex data, an older register value). On the
// PS2 nothing but the main thread uses that stack. While another EE thread or an interrupt/callback runs,
// `foreign` is set (EeScheduler) and a store into [lo, hi) is reported with the writer's pc, ra and thread.
struct Ps2MainStackGuard
{
    bool foreign = false;
    int writer = 0;          // the EE thread running (with an invocation when invocation != 0)
    int invocation = 0;
    uint32_t lo = 0u, hi = 0u;
};
inline Ps2MainStackGuard g_ps2MainStackGuard;
void ps2ReportForeignStackWrite(uint32_t guestAddr, uint32_t size, uint64_t value, const char *op,
                                const R5900Context *ctx);

inline void ps2TraceGuestWrite(uint8_t *rdram,
                               uint32_t guestAddr,
                               uint32_t size,
                               uint64_t valueLo,
                               uint64_t valueHi,
                               const char *op,
                               const R5900Context *ctx)
{
    (void)rdram;
    if (g_ps2MainStackGuard.foreign) [[unlikely]]
    {
        const uint32_t a = ps2xGuestOff12100(guestAddr); // port 12100 (was & PS2_RAM_MASK)
        if (a < g_ps2MainStackGuard.hi && a + size > g_ps2MainStackGuard.lo)
            ps2ReportForeignStackWrite(guestAddr, size, valueLo, op, ctx);
    }
    if (g_ps2StoreWatch.on)
    {
        const uint32_t a0 = ps2xGuestOff12100(guestAddr); // port 12100 (was & PS2_RAM_MASK)
        if (a0 < g_ps2StoreWatch.hi && a0 + size > g_ps2StoreWatch.lo)
            ps2RecordStoreWatchHit(guestAddr, size, valueLo, valueHi, op, ctx);
    }
}

// sho patch 0054: watch a guest address range for writes done through the C library (strcpy / strncpy / memcpy /
// memmove / memset / sprintf / snprintf / SIF DMA / fio reads ...). For tracking down memory corruption of a fixed
// address -- e.g. the RenderWare observer list at 0x3388b8 being overwritten with an enemy-name string
// ("Saviour..."), which crashed func_001FF460. Off unless PS2X_WATCH_ADDR=<hex>[:len] is set (len default 16). On
// a write that overlaps the range it logs the op, destination, caller pc/ra and the bytes landing there (as text
// and hex), rate-limited. Reads only rdram and the ctx, so it is safe from any caller thread.
inline void ps2TraceGuestRangeWrite(uint8_t *rdram,
                                    uint32_t guestAddr,
                                    uint32_t size,
                                    const char *op,
                                    const R5900Context *ctx)
{
    struct Watch
    {
        bool on = false;
        uint32_t lo = 0, hi = 0;
    };
    static const Watch w = [] {
        Watch r;
        const char *e = std::getenv("PS2X_WATCH_ADDR");
        if (e && *e)
        {
            char *end = nullptr;
            // port 12100: a game heap address (0x02000000 up) stays itself (only the mirror bits go); off: the 32 MB wrap
            const uint32_t raw = static_cast<uint32_t>(std::strtoul(e, &end, 16));
            const uint32_t base = g_ps2xLimits12100 ? (raw & 0x0FFFFFFFu) : (raw & PS2_RAM_MASK); // PS2-LIMIT-KEPT: the old size only with PS2X_12100_OFF=1
            uint32_t len = 16u;
            if (end && *end == ':')
                len = static_cast<uint32_t>(std::strtoul(end + 1, nullptr, 0));
            if (len == 0u)
                len = 1u;
            r.on = true;
            r.lo = base;
            r.hi = base + len;
        }
        return r;
    }();
    if (!w.on || !rdram || size == 0u)
        return;
    const uint32_t a0 = ps2xGuestOff12100(guestAddr); // port 12100 (was & PS2_RAM_MASK)
    const uint32_t a1 = a0 + size;
    if (a1 <= w.lo || a0 >= w.hi) // no overlap
        return;
    static std::atomic<int> s_count{0};
    if (s_count.fetch_add(1, std::memory_order_relaxed) >= 64)
        return;
    char text[25];
    char hex[49];
    const uint32_t show = size < 24u ? size : 24u;
    for (uint32_t i = 0; i < show; ++i)
    {
        const uint32_t p = ps2xGuestOff12100(a0 + i); // port 12100 (was & PS2_RAM_MASK, < PS2_RAM_SIZE)
        const uint8_t b = p < g_ps2xRamBytes9711 ? rdram[p] : 0u;
        text[i] = (b >= 0x20u && b < 0x7Fu) ? static_cast<char>(b) : '.';
        std::snprintf(hex + i * 2u, 3u, "%02x", b);
    }
    text[show] = '\0';
    std::fprintf(stderr, "[watch] %s wrote 0x%x bytes at 0x%x (watch 0x%x) caller ra=0x%x: \"%s\" %s\n",
                 op ? op : "?", size, guestAddr, w.lo,
                 ctx ? getRegU32(ctx, 31) : 0u, // ra = the game code that called the stub
                 text, hex);
}

#endif // PS2_GUEST_CORE_H
