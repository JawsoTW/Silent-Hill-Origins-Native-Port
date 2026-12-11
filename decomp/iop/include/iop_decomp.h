// iop_decomp.h: helpers for hand-written IOP (R3000) functions of the disc's IRX modules.
//
// A hand-written function replaces one function of one module. It reads and writes IOP RAM through the Machine,
// gets its arguments from the CPU registers at the call, and calls other IOP code (another function of the module,
// or an import stub such as thsemap:WaitSema) the way a jal would, through call(). Addresses inside the module are
// written as module offsets (the numbers irx_info.py and the file names use) and turned into IOP addresses with
// mod(c, offset), because the module is loaded wherever the IOP loader puts it.
//
// The test kit (/mnt/project-files/decomp-iop) runs each hand-written function next to the original R3000 code in
// PS2Recomp's own IOP interpreter (iop IopCpuCore) and compares IOP RAM, the return value and every import call.
#pragma once
#include <cstdint>

namespace iop_decomp
{
    // What a hand-written function runs on. The kit and the game each give one.
    struct Machine
    {
        virtual ~Machine() = default;
        virtual uint8_t r8(uint32_t address) = 0;
        virtual uint16_t r16(uint32_t address) = 0;
        virtual uint32_t r32(uint32_t address) = 0;
        virtual void w8(uint32_t address, uint8_t value) = 0;
        virtual void w16(uint32_t address, uint16_t value) = 0;
        virtual void w32(uint32_t address, uint32_t value) = 0;
        // Run IOP code at address as if called with jal: a0-a3 = args[0..3], args[4..] on the stack at sp+16,
        // sp = the given stack pointer, v0 = the caller's current v0 (a callee that sets no v0 hands it back).
        // Returns the v0 the code returns with.
        virtual uint32_t call(uint32_t address, const uint32_t *args, int count, uint32_t sp, uint32_t v0) = 0;
        // The original executes a break instruction (a debugger stop, e.g. after a failed RWASSERT).
        virtual void breakpoint(uint32_t code) = 0;
    };

    // One call of a hand-written function.
    struct Ctx
    {
        Machine &m;
        uint32_t base;     // where the module's offset 0 is in IOP RAM
        uint32_t gp;       // the module's gp
        uint32_t a[4];     // a0-a3 at entry
        uint32_t sp;       // sp at entry
        uint32_t frame;    // the function's stack frame (frame()); starts at sp
        uint32_t v0 = 0;   // v0 now: the entry value, then each call's result (what the original's v0 holds), then
                           // what ret() sets. A function that returns nothing just leaves it.
        uint32_t ra = 0;   // the return address the function was called with (the kit: its sentinel)
    };

    inline uint32_t mod(const Ctx &c, uint32_t offset) { return c.base + offset; }
    inline uint32_t arg(const Ctx &c, int i) { return i < 4 ? c.a[i] : c.m.r32(c.sp + 16u + 4u * (i - 4)); }
    inline void ret(Ctx &c, uint32_t v0) { c.v0 = v0; }

    inline uint8_t ld8(Ctx &c, uint32_t a) { return c.m.r8(a); }
    inline int8_t lds8(Ctx &c, uint32_t a) { return static_cast<int8_t>(c.m.r8(a)); }
    inline uint16_t ld16(Ctx &c, uint32_t a) { return c.m.r16(a); }
    inline int16_t lds16(Ctx &c, uint32_t a) { return static_cast<int16_t>(c.m.r16(a)); }
    inline uint32_t ld32(Ctx &c, uint32_t a) { return c.m.r32(a); }
    inline void st8(Ctx &c, uint32_t a, uint32_t v) { c.m.w8(a, static_cast<uint8_t>(v)); }
    inline void st16(Ctx &c, uint32_t a, uint32_t v) { c.m.w16(a, static_cast<uint16_t>(v)); }
    inline void st32(Ctx &c, uint32_t a, uint32_t v) { c.m.w32(a, v); }

    // Open the original's stack frame: the function moves sp down by size bytes (addiu sp, sp, -size). Locals
    // whose address is passed to other IOP code live at the same frame offsets as in the original
    // (frame(c, 0x128) + 0x28), and functions it calls get this frame as their sp, so every stack address the
    // callees see is the original one. A function that never opens a frame calls with its entry sp.
    inline uint32_t frame(Ctx &c, uint32_t size)
    {
        c.frame = c.sp - size;
        return c.frame;
    }

    // saveRa(c, N): mirrors the original's prologue `sw ra, N(sp)`, writing the return address into the frame.
    // Only needed when a stack address next to it is passed out (CpuSuspendIntr(&state), CreateThread(&params)), so
    // the bytes the callee sees are the original's. Call after frame().
    inline void saveRa(Ctx &c, uint32_t offset) { c.m.w32(c.frame + offset, c.ra); }

    // Call IOP code at an absolute address (use mod() for the module's own functions and import stubs).
    // Arguments past the fourth go on the stack at sp+16 of the frame, as the original stores them.
    // The result is also kept as the current v0 (c.v0), as it is in the original's register.
    template <typename... A>
    inline uint32_t call(Ctx &c, uint32_t address, A... args)
    {
        const uint32_t list[sizeof...(A) + 1] = {static_cast<uint32_t>(args)..., 0u};
        for (unsigned i = 4; i < sizeof...(A); ++i)
            c.m.w32(c.frame + 16u + 4u * (i - 4), list[i]);
        c.v0 = c.m.call(address, list, static_cast<int>(sizeof...(A)), c.frame, c.v0);
        return c.v0;
    }

    // divu as the R3000 does it: dividing by zero gives 0xFFFFFFFF (and no exception)
    inline uint32_t divu(uint32_t a, uint32_t b) { return b != 0 ? a / b : 0xFFFFFFFFu; }

    // break code: what the original does after a failed assert. Execution goes on after it, as it would when a
    // debugger resumes.
    inline void brk(Ctx &c, uint32_t code) { c.m.breakpoint(code); }

    using Fn = void (*)(Ctx &);
    struct Entry
    {
        const char *module;  // "rtfssiop", "rwa", ...
        uint32_t offset;     // function's module offset
        const char *name;
        Fn fn;
        Entry *next;
    };
    inline Entry *&entries()
    {
        static Entry *head = nullptr;
        return head;
    }
    struct Register
    {
        Entry e;
        Register(const char *module, uint32_t offset, const char *name, Fn fn) : e{module, offset, name, fn, entries()}
        {
            entries() = &e;
        }
    };
}

// IOP_DECOMP(module, 0xOFFSET, Name) { ... } defines a hand-written function of that module.
#define IOP_DECOMP(MODULE, OFFSET, NAME)                                                     \
    static void NAME(iop_decomp::Ctx &c);                                                    \
    static iop_decomp::Register iop_reg_##NAME(#MODULE, OFFSET, #NAME, &NAME);               \
    static void NAME(iop_decomp::Ctx &c)
