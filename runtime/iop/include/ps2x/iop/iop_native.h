#pragma once
// sho-decomp-clean port 4800: native (hand-written C++) functions in place of IRX module functions.
//
// The IOP still loads each module (the disc's .irx) and runs it in its R3000 interpreter. When the interpreter
// reaches the first instruction of a function that has a native version, it runs the native one instead: the
// function gets its arguments from the CPU registers, reads and writes IOP RAM, and calls other IOP code (module
// functions, import stubs such as WaitSema) through NativeMachine::call, which runs that code in the interpreter
// (or natively again, when it has a native version too). The result goes back in v0 and the interpreter carries on
// at the return address.
//
// A native function that waits (WaitSema, SleepThread, DelayThread, WaitEventFlag...) waits like an IOP thread: each
// IOP thread that is inside native code has a native stack of its own (a fiber), so the IOP's other threads,
// interrupts and timers run while it waits, and it carries on where it was when it is woken.
//
// The functions come from a provider the program sets (core's ps2x_iop_decomp.cpp: the clean project's
// decomp/iop/<module>/*.cpp, chosen in decomp.ini). With no provider, or one that gives nothing, nothing changes.
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace ps2x::iop
{
    struct NativeMachine
    {
        virtual ~NativeMachine() = default;
        virtual uint8_t r8(uint32_t address) = 0;
        virtual uint16_t r16(uint32_t address) = 0;
        virtual uint32_t r32(uint32_t address) = 0;
        virtual void w8(uint32_t address, uint8_t value) = 0;
        virtual void w16(uint32_t address, uint16_t value) = 0;
        virtual void w32(uint32_t address, uint32_t value) = 0;
        // run IOP code at address as a jal would: a0-a3 = args[0..3] (the rest are on the stack at sp+16 already),
        // sp, v0 = v0 (a callee that sets none hands it back); returns the v0 it comes back with
        virtual uint32_t call(uint32_t address, const uint32_t *args, int count, uint32_t sp, uint32_t v0) = 0;
        virtual void breakpoint(uint32_t code) = 0;
    };

    // one call of a native function: what it is called with, and v0 to fill in
    struct NativeCall
    {
        NativeMachine &machine;
        uint32_t base;  // the module's offset 0 in IOP RAM
        uint32_t gp;    // the module's gp
        uint32_t a[4];  // a0-a3
        uint32_t sp;
        uint32_t ra;
        uint32_t v0;    // v0 at entry; the function's result on return
    };

    using NativeFunction = void (*)(void *user, NativeCall &call);

    struct NativeFunctionInfo
    {
        uint32_t offset = 0;           // the function's offset in the module
        const char *name = "";
        NativeFunction function = nullptr;
        void *user = nullptr;
    };

    // Called for every IRX the IOP loads: its leaf name ("RWA.IRX", "buffer@0x..." when loaded from EE memory) and
    // its bytes. Returns the module's short name ("rwa") and the native functions to use, or nothing.
    struct NativeModule
    {
        std::string name;
        std::vector<NativeFunctionInfo> functions;
    };
    using NativeProvider = NativeModule (*)(std::string_view fileName, std::span<const uint8_t> image);

    // Set once, before the IOP loads modules (a static initializer may set it: the pointer is constant-initialized)
    void setNativeProvider(NativeProvider provider) noexcept;
}
