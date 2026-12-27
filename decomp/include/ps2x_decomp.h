#ifndef PS2X_DECOMP_H
#define PS2X_DECOMP_H

// port 6200 (12-03, build time): every one of the ~8,800 files in decomp/src includes this header, so ANY change
// here recompiles all of them (about 30 minutes on the Ally without 6201/6202). New helpers are declared in the .cpp
// file(s) that use them (as port 5534 did with pollStopAnyDepth), not here; change this header only for something
// that really is shared by many files. See decomp/README_BUILD.md.

// sho patch 0302: hand-written (decompiled) game functions in place of the recompiled ones.
//
// One file per function in core/src/decomp/ (built into the exe, so nothing there is dropped by the linker):
//
//     #include "ps2x_decomp.h"
//     // 0x1A2B30 GetThing(list, index): the index-th entry of a list, or 0
//     PS2X_DECOMP(0x1A2B30, GetThing, ps2x_decomp::Leaf)
//     {
//         using namespace ps2x_decomp;
//         const uint32_t list = arg(ctx, 0), index = arg(ctx, 1);
//         ret(ctx, index < ld32(rdram, list) ? ld32(rdram, list + 4 + index * 4) : 0u);
//     }
//
// The function body gets rdram, ctx and runtime like a recompiled one and must end with ret() / retVoid() (pc =
// ra). At start the runtime puts each one in the function table in place of the recompiled one (calls and jumps
// through the dispatcher reach it; a recompiled caller's direct tail jump "J" still goes to the recompiled one).
//
// decomp.ini next to sho.exe (or PS2X_DECOMP_* environment variables) picks what runs:
//     use=all        all | none | a list of addresses or names (comma or space separated)
//     off=           addresses or names to leave recompiled
//     check=8        the first N calls of each Leaf function also run the recompiled one on the same state and
//                    compare (registers the caller sees, EE RAM, scratchpad). A mismatch is logged ([decomp]
//                    lines in sho_run.log) and the function goes back to the recompiled one. 0 = no checks.
//     check_regs=abi abi: v0 s0-s7 gp sp fp ra f0 and pc must match (0303: not v1 / f1, scratch for the EE's
//                    gcc: nothing returns in them); all: every register
//     profile=0      1: logs/decomp_profile.txt every 30 s: the game functions the EE thread spent its time in
//                    (sampled each ms), hottest first, with the decomp progress
//
// Leaf = it calls no other function and no syscall: only those can be checked (the check runs the function
// twice, so anything with side effects outside guest memory would happen twice). A checked function found to
// call something stops being checked (the recompiled run's result is kept that time).

#include <cstdint>
#include <cstring>
#include <initializer_list>

#include "ps2_guest.h"
#include "runtime/ps2_memory_constants.h" // sho patch 0303: PS2_RAM_SIZE / PS2_RAM_MASK (Guest)

namespace ps2x_decomp
{
    using Fn = void (*)(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);

    enum Flags : unsigned
    {
        Calls = 0u, // calls other functions: never checked by re-running
        Leaf = 1u,  // calls nothing: checked against the recompiled one
        Void = 2u,  // sho patch 0304: returns nothing, so v0 isn't compared (the recompiled one leaves whatever
                    // it last held there): ps2x_decomp::Leaf | ps2x_decomp::Void
    };

    struct Entry
    {
        uint32_t addr;
        const char *name;
        unsigned flags;
        Fn fn;        // the hand-written one
        const char *file;
        Fn orig = nullptr;   // what the table had (the recompiled one)
        bool on = false;     // in use
        bool failed = false; // a check found a difference
        int checksLeft = 0;
        int checksDone = 0;
        uint64_t calls = 0;
    };

    bool add(Entry &e, Fn gate);                                               // (static init)
    void run(Entry &e, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime); // the table's entry

    // --- registers (EE ABI: a0-a3 then t0-t3 are the 8 argument registers; v0 v1 return; f12.. float args, f0) ---
    inline uint32_t reg(const R5900Context *ctx, int n)
    {
        if (n == 0)
            return 0u;
        uint32_t v;
        std::memcpy(&v, &ctx->r[n], 4);
        return v;
    }
    inline uint64_t reg64(const R5900Context *ctx, int n)
    {
        if (n == 0)
            return 0u;
        uint64_t v;
        std::memcpy(&v, &ctx->r[n], 8);
        return v;
    }
    // a 32-bit result, sign-extended to 64 bits as the EE does; the upper 64 bits are kept
    inline void setReg(R5900Context *ctx, int n, uint32_t v)
    {
        if (n == 0)
            return;
        const int64_t v64 = static_cast<int32_t>(v);
        std::memcpy(&ctx->r[n], &v64, 8);
    }
    inline void setReg64(R5900Context *ctx, int n, uint64_t v)
    {
        if (n != 0)
            std::memcpy(&ctx->r[n], &v, 8);
    }
    // sho patch 0307: a 32-bit value as the EE holds it in a 64-bit register (sign-extended), for comparing with a
    // whole register the way the EE's beq / bne / slt do
    inline uint64_t sext(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
    inline uint32_t arg(const R5900Context *ctx, int i) { return reg(ctx, 4 + i); } // i = 0..7
    inline float farg(const R5900Context *ctx, int i) { return ctx->f[12 + i]; }
    inline void retVoid(R5900Context *ctx) { ctx->pc = reg(ctx, 31); }
    inline void ret(R5900Context *ctx, uint32_t v0)
    {
        setReg(ctx, 2, v0);
        retVoid(ctx);
    }
    inline void fret(R5900Context *ctx, float f0)
    {
        ctx->f[0] = f0;
        retVoid(ctx);
    }
    // sho patch 0309: FPU register bits (mtc1 / mfc1 move them unchanged)
    inline float asFloat(uint32_t bits)
    {
        float f;
        std::memcpy(&f, &bits, sizeof f);
        return f;
    }
    inline uint32_t asBits(float f)
    {
        uint32_t bits;
        std::memcpy(&bits, &f, sizeof bits);
        return bits;
    }
    // The EE's cvt.w.s: rounds toward zero, and exponents of 2^31 and up (the EE has no Inf/NaN) saturate
    inline int32_t cvtWS(float f)
    {
        const uint32_t bits = asBits(f);
        if (((bits >> 23) & 0xFFu) >= 158u)
            return (bits >> 31) ? INT32_MIN : INT32_MAX;
        return static_cast<int32_t>(f);
    }
    // c.xx.s: sets or clears the FPU condition bit (fcr31 bit 23) that bc1t / bc1f test, and returns the condition
    inline bool setCC(R5900Context *ctx, bool c)
    {
        ctx->fcr31 = c ? (ctx->fcr31 | 0x800000u) : (ctx->fcr31 & ~0x800000u);
        return c;
    }

    // --- EE main RAM (any of its mirrors) and, port 5541, the scratchpad. Hardware registers: use the runtime's
    // Load/Store. ---
    // port 5541 (12-03, the Ally search: RenderStateSet 0x230338 alone made the game black / grow 15 MB a second):
    // RenderWare builds its DMA packets in the scratchpad (the buffer at *0x6B3EA8 = 0x70002000), and ~400 hand-written
    // functions write them with ld / st / mem, which took 0x70002xxx as main RAM 0x2xxx: the A+D packets never reached
    // the scratchpad, the GS got whatever was left there, and low RAM was overwritten. Now 0x70000000-0x70003FFF (and
    // its 0xF0000000 view) is the scratchpad, as the game's sq / sd / sw reach it. PS2X_5541_OFF=1: as before.
    uint8_t *scratch5541(); // ps2x_decomp.cpp: the runtime's scratchpad (nullptr: off)
    inline uint8_t *mem(uint8_t *rdram, uint32_t addr)
    {
        if ((addr & 0x7FFFC000u) == 0x70000000u)
            if (uint8_t *s = scratch5541())
                return ps2xSprCount12400(0, addr & 0x3FFFu), s + (addr & 0x3FFFu); // port 12400 (log; runtime/ps2_memory.h)
        return rdram + ps2xRamOff9711(addr); // port 9711: the window
    }
    template <typename T>
    inline T ld(uint8_t *rdram, uint32_t addr)
    {
        T v;
        std::memcpy(&v, mem(rdram, addr), sizeof v);
        return v;
    }
    template <typename T>
    inline void st(uint8_t *rdram, uint32_t addr, T v) { std::memcpy(mem(rdram, addr), &v, sizeof v); }
    inline uint32_t ld32(uint8_t *rdram, uint32_t addr) { return ld<uint32_t>(rdram, addr); }
    inline uint16_t ld16(uint8_t *rdram, uint32_t addr) { return ld<uint16_t>(rdram, addr); }
    inline uint8_t ld8(uint8_t *rdram, uint32_t addr) { return ld<uint8_t>(rdram, addr); }
    inline float ldf(uint8_t *rdram, uint32_t addr) { return ld<float>(rdram, addr); }
    inline void st32(uint8_t *rdram, uint32_t addr, uint32_t v) { st<uint32_t>(rdram, addr, v); }
    inline void st16(uint8_t *rdram, uint32_t addr, uint16_t v) { st<uint16_t>(rdram, addr, v); }
    inline void st8(uint8_t *rdram, uint32_t addr, uint8_t v) { st<uint8_t>(rdram, addr, v); }
    inline void stf(uint8_t *rdram, uint32_t addr, float v) { st<float>(rdram, addr, v); }

    // sho patch 0303: any guest address, as the recompiled code's READ8/WRITE8 reach it: main RAM directly, the
    // scratchpad and hardware registers through the runtime. For functions handed a pointer that may not be in main
    // RAM (memset, strcpy ... are also used on scratchpad buffers).
    //     Guest g{rdram, ctx, runtime};
    //     g.st8(dst, g.ld8(src));
    //     if (uint8_t *p = g.ram(dst, n)) std::memset(p, 0, n); // n bytes all in main RAM: one host pointer
    struct Guest
    {
        uint8_t *rdram;
        R5900Context *ctx;
        PS2Runtime *runtime;
        uint8_t ld8(uint32_t addr) const
        {
            return PS2Runtime::isSpecialAddress(addr) ? runtime->Load8(rdram, ctx, addr) : rdram[ps2xRamOff9711(addr)];
        }
        void st8(uint32_t addr, uint8_t v) const
        {
            if (PS2Runtime::isSpecialAddress(addr))
                runtime->Store8(rdram, ctx, addr, v);
            else
                rdram[ps2xRamOff9711(addr)] = v;
        }
        // sho patch 0304: wider loads / stores, the same way (Load32 / Store32 ... for scratchpad and registers)
        template <typename T, typename Load>
        T ldw(uint32_t addr, Load load) const
        {
            if (PS2Runtime::isSpecialAddress(addr))
                return static_cast<T>((runtime->*load)(rdram, ctx, addr));
            T v;
            std::memcpy(&v, rdram + ps2xRamOff9711(addr), sizeof v);
            return v;
        }
        template <typename T, typename Store>
        void stw(uint32_t addr, T v, Store store) const
        {
            if (PS2Runtime::isSpecialAddress(addr))
                (runtime->*store)(rdram, ctx, addr, v);
            else
                std::memcpy(rdram + ps2xRamOff9711(addr), &v, sizeof v);
        }
        uint16_t ld16(uint32_t addr) const { return ldw<uint16_t>(addr, &PS2Runtime::Load16); }
        uint32_t ld32(uint32_t addr) const { return ldw<uint32_t>(addr, &PS2Runtime::Load32); }
        uint64_t ld64(uint32_t addr) const { return ldw<uint64_t>(addr, &PS2Runtime::Load64); }
        void st16(uint32_t addr, uint16_t v) const { stw(addr, v, &PS2Runtime::Store16); }
        void st32(uint32_t addr, uint32_t v) const { stw(addr, v, &PS2Runtime::Store32); }
        void st64(uint32_t addr, uint64_t v) const { stw(addr, v, &PS2Runtime::Store64); }
        // sho patch 0307: any alignment (the EE's ldl/ldr, lwl/lwr, sdl/sdr, swl/swr pairs), byte by byte, low first
        uint64_t ldu64(uint32_t addr) const
        {
            uint64_t v = 0;
            for (uint32_t i = 0; i < 8; ++i)
                v |= static_cast<uint64_t>(ld8(addr + i)) << (i * 8);
            return v;
        }
        uint32_t ldu32(uint32_t addr) const
        {
            uint32_t v = 0;
            for (uint32_t i = 0; i < 4; ++i)
                v |= static_cast<uint32_t>(ld8(addr + i)) << (i * 8);
            return v;
        }
        void stu64(uint32_t addr, uint64_t v) const
        {
            for (uint32_t i = 0; i < 8; ++i)
                st8(addr + i, static_cast<uint8_t>(v >> (i * 8)));
        }
        void stu32(uint32_t addr, uint32_t v) const
        {
            for (uint32_t i = 0; i < 4; ++i)
                st8(addr + i, static_cast<uint8_t>(v >> (i * 8)));
        }
        float ldf(uint32_t addr) const
        {
            const uint32_t bits = ld32(addr);
            float f;
            std::memcpy(&f, &bits, 4);
            return f;
        }
        void stf(uint32_t addr, float f) const
        {
            uint32_t bits;
            std::memcpy(&bits, &f, 4);
            st32(addr, bits);
        }
        // [addr, addr + n) as one host pointer when it is all main RAM without wrapping (seen through 0x00000000,
        // 0x20000000, 0x30000000, 0x80000000 or 0xA0000000), else nullptr (then go byte by byte with ld8/st8)
        uint8_t *ram(uint32_t addr, uint32_t n) const
        {
            const uint32_t seg = addr & 0xF0000000u, off = ps2xRamOff9711(addr); // port 9711: the window
            const bool mirror = (seg == 0x00000000u || seg == 0x20000000u || seg == 0x30000000u || seg == 0x80000000u ||
                                 seg == 0xA0000000u) &&
                                (addr & 0x0FFFFFFFu) < g_ps2xRamBytes9711;
            return mirror && n <= g_ps2xRamBytes9711 - off ? rdram + off : nullptr;
        }
    };

    // Calls a game function as a jal would (through the dispatcher, so the runtime's hooks still see it): args in
    // a0.., returns v0. ra and the caller's own registers s0-s7/gp/sp/fp come back as they were. Safe points don't
    // stop the callee (port 5504: they do now, and wait in place). Since base patch 0003 the callee may also wait (vsync, semaphores, sleep), give way to another
    // thread or run a callback: the scheduler then runs on top of this frame until the thread is back, and call()
    // returns when the callee does (EeScheduler::waitInPlace). If the thread ends meanwhile, this frame is dropped
    // (C++ unwinding, so Frame and other destructors run). A hand-written function must not itself do a syscall
    // that waits; only its callees may.
    uint32_t call(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t fn,
                  std::initializer_list<uint32_t> args = {});

    // port 5507: a safe point for a hand-written loop that polls guest memory without calling anything (waiting for
    // an interrupt handler, the IOP or another thread to change it): when one is due, the scheduler runs here, as at
    // a recompiled loop's safe point, and comes back to this thread. Call it once per turn of such a loop. Does
    // nothing inside the checker, an interrupt handler or a no-stop section (as 5504's stops in call()).
    void pollStop(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime);

    // Room on the guest stack for out-parameters: sp goes down by `bytes` (16-aligned) while it lives.
    struct Frame
    {
        R5900Context *ctx;
        uint32_t oldSp, base;
        Frame(R5900Context *c, uint32_t bytes) : ctx(c), oldSp(reg(c, 29))
        {
            base = (oldSp - ((bytes + 15u) & ~15u)) & ~15u;
            setReg(ctx, 29, base);
        }
        ~Frame() { setReg(ctx, 29, oldSp); }
        uint32_t at(uint32_t offset) const { return base + offset; }
        Frame(const Frame &) = delete;
        Frame &operator=(const Frame &) = delete;
    };
}

#define PS2X_DECOMP_JOIN2(a, b) a##b
#define PS2X_DECOMP_JOIN(a, b) PS2X_DECOMP_JOIN2(a, b)

// PS2X_DECOMP(address, Name, ps2x_decomp::Leaf or ps2x_decomp::Calls) { body }
#define PS2X_DECOMP(ADDR, NAME, FLAGS)                                                                           \
    static void PS2X_DECOMP_JOIN(ps2xDecomp_, NAME)(uint8_t * rdram, R5900Context * ctx, PS2Runtime * runtime); \
    static ps2x_decomp::Entry PS2X_DECOMP_JOIN(ps2xDecompEntry_, NAME){                                          \
        static_cast<uint32_t>(ADDR), #NAME, static_cast<unsigned>(FLAGS), PS2X_DECOMP_JOIN(ps2xDecomp_, NAME),  \
        __FILE__};                                                                                               \
    static void PS2X_DECOMP_JOIN(ps2xDecompGate_, NAME)(uint8_t * r, R5900Context * c, PS2Runtime * rt)          \
    {                                                                                                            \
        ps2x_decomp::run(PS2X_DECOMP_JOIN(ps2xDecompEntry_, NAME), r, c, rt);                                    \
    }                                                                                                            \
    [[maybe_unused]] static const bool PS2X_DECOMP_JOIN(ps2xDecompAdded_, NAME) =                                           \
        ps2x_decomp::add(PS2X_DECOMP_JOIN(ps2xDecompEntry_, NAME), PS2X_DECOMP_JOIN(ps2xDecompGate_, NAME));    \
    static void PS2X_DECOMP_JOIN(ps2xDecomp_, NAME)(uint8_t * rdram, R5900Context * ctx, PS2Runtime * runtime)

#endif // PS2X_DECOMP_H
