#include <cstdlib>
#include "ps2x_iop_debug.h" // port 6404: debug / test switches need debug\sho_debug.dll
#include "iop_emulator.h"
#include "imports/iop_cdvd.h"
#include "core/iop_cpu.h"
#include "imports/iop_heaplib.h"
#include "imports/iop_imports.h"
#include "imports/iop_intrman.h"
#include "imports/iop_ioman.h"
#include "core/iop_kernel.h"
#include "imports/iop_loadcore.h"
#include "core/iop_memory.h"
#include "services/iop_module_loader.h"
#include "services/iop_rpc.h"
#include "imports/iop_stdio.h"
#include "imports/iop_sysclib.h"
#include "imports/iop_sysmem.h"
#include "imports/iop_timrman.h"
#include "imports/iop_vblank.h"
#include "iop_emulator_const.h"
#include "core/iop_fiber.h"            // sho-decomp-clean port 4800
#include "ps2x/iop/iop_native.h"       // sho-decomp-clean port 4800

#include <algorithm>
#include <chrono> // port 4806
#include <vector>
#include <set>
#include <array>
#include <cctype>
#include <exception>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <optional>
#include <span>
#include <sstream>
#include <utility>

// sho-decomp-clean port 4800: the program's source of native functions (iop_native.h); constant-initialized, so a
// static initializer anywhere may set it
namespace ps2x::iop
{
    namespace
    {
        NativeProvider g_nativeProvider = nullptr;
    }
    void setNativeProvider(NativeProvider provider) noexcept
    {
        g_nativeProvider = provider;
    }
}

namespace ps2x::iop::detail
{
    namespace
    {
        constexpr uint32_t kRamSize = IopMemory::RamSize;
        // sho-decomp-clean port 4800: where IOP code called by a native function returns to (never executed)
        constexpr uint32_t kNativeReturnSentinel = 0x1FFFFF08u;
        constexpr size_t kNativeFiberStack = 512u * 1024u;
        // a thread inside native code lets the others run after about this much work (memory accesses and the
        // instructions of the IOP code it calls), as an interpreted thread's slice would end
        constexpr uint64_t kNativeSliceWork = 2048u;
        struct NativeAbort // the IOP code a native function called stopped (an error): the native call is given up
        {
        };
        constexpr uint32_t kKernelHeapBase = IopMemory::HeapBase;
        constexpr uint32_t kKernelHeapLimit = IopMemory::HeapLimit;
        constexpr uint32_t kCallStackBase = kKernelHeapLimit;
        constexpr uint32_t kCallStackLimit = 0x001FFF00u;
        constexpr uint32_t kCallStackSize = 0x2000u;
        constexpr uint32_t kCallStackCapacity = (kCallStackLimit - kCallStackBase) / kCallStackSize;
        constexpr uint64_t kCdvdCompletionCycles = 128u;

        uint32_t physicalAddress(uint32_t address)
        {
            return IopMemory::physicalAddress(address);
        }

        int32_t sign16(uint32_t value)
        {
            return static_cast<int16_t>(value & 0xFFFFu);
        }

        bool iequals(std::string_view lhs, std::string_view rhs)
        {
            if (lhs.size() != rhs.size())
                return false;
            for (size_t i = 0; i < lhs.size(); ++i)
            {
                if (std::tolower(static_cast<unsigned char>(lhs[i])) !=
                    std::tolower(static_cast<unsigned char>(rhs[i])))
                    return false;
            }
            return true;
        }

    }

    class IopEmulator::Impl final : public IopGuestExecutor
    {
    public:
        using CpuState = IopCpuState;

        struct Module
        {
            int id = 0;
            std::string path;
            std::string name;
            uint32_t base = 0;
            uint32_t size = 0;
            uint32_t entry = 0;
            uint32_t gp = 0;
            bool resident = false;
        };

        struct GuestCallback
        {
            uint32_t function = 0;
            uint32_t gp = 0;
        };

        struct ScheduledGuestCallback
        {
            uint32_t function = 0u;
            uint32_t gp = 0u;
            uint32_t argument = 0u;
        };

        explicit Impl(IopHost &hostRef)
            : host(hostRef),
              sysmem(host, memory),
              kernel(memory),
              cdvd(host, memory, kernel),
              vblank(kernel),
              rpc(host, memory, kernel),
              sysclib(memory),
              stdio(host, memory),
              heaplib(memory),
              intrman(memory),
              timrman(),
              ioman(memory),
#if !PS2X_IOP_NO_INTERPRETER // sho-decomp-clean port 5501
              cpuCore(memory),
#endif
              imports(memory),
              loadcore(memory, imports)
        {
            memory.spu2().bind(&totalCycles, memory.changeGenerationCounter());
            memory.spu2().setIopRam9501(memory.ram().data(), static_cast<uint32_t>(memory.ram().size())); // port 9501
            memory.setClock(&totalCycles);
            reset();
        }

        void reset()
        {
            memory.reset();
            kernel.reset();
            modules.clear();
            imports.reset();
            rpc.reset();
            cdvd.reset();
            intrman.reset();
            timrman.reset();
            ioman.reset();
            pendingDmaInterrupts.clear();
            pendingGuestCallbacks.clear();
            spuIrqDue[0] = spuIrqDue[1] = 0u;
            nextSpuCheck = 0u;
            spuIrqEnabledSince[0] = spuIrqEnabledSince[1] = 0u;
            nextModuleId = 1;
            moduleCursor = kModuleLoadBase;
            totalCycles = 0;
            totalInstructions = 0;
            eeCycleCarry = 0;
            activeCpu = nullptr;
            lastError.clear();
            servicingDmaInterrupts = false;
            servicingGuestCallbacks = false;
            callDepth = 0u;
            secrMcCommandHandler = {};
            secrMcDevIdHandler = {};
            checkKelfPathCallback = {};
            resetNative(); // sho-decomp-clean port 4800
        }

        uint8_t read8(uint32_t address) const
        {
            return memory.read8(address);
        }

        uint16_t read16(uint32_t address) const
        {
            return memory.read16(address);
        }

        uint32_t read32(uint32_t address) const
        {
            return memory.read32(address);
        }

        void write8(uint32_t address, uint8_t value)
        {
            memory.write8(address, value);
            schedulePendingDma();
        }

        void write16(uint32_t address, uint16_t value)
        {
            memory.write16(address, value);
            schedulePendingDma();
        }

        void write32(uint32_t address, uint32_t value)
        {
            memory.write32(address, value);
            schedulePendingDma();
        }

        void schedulePendingDma()
        {
            if (const auto dma = memory.takeDmaStart())
            {
                if (dma->irq == 0x24 || dma->irq == 0x28)
                    (void)memory.spu2().takeHostAdma5206(dma->irq == 0x28 ? 1 : 0); // port 5206: belongs to the last transfer
                pendingDmaInterrupts[dma->irq] = totalCycles + dma->delayCycles;
            }
            if (const uint32_t armed = memory.takeSpuIrqArm())
                for (int core = 0; core < 2; ++core)
                    if (armed & (1u << core))
                        spuIrqDue[core] = totalCycles + spuIrqPeriod();
        }

        // how long after its IRQ is enabled a core's address-hit interrupt comes (no voice playback is
        // emulated): ~10 ms of IOP time, the order of an audio streaming block. PS2X_SPU2_IRQ_CYCLES overrides.
        static uint64_t spuIrqPeriod()
        {
            static const uint64_t period = []
            {
                if (const char *env = std::getenv("PS2X_SPU2_IRQ_CYCLES"))
                    if (const unsigned long long v = std::strtoull(env, nullptr, 0))
                        return static_cast<uint64_t>(v);
                return static_cast<uint64_t>(368640u);   // 36.864 MHz / 100
            }();
            return period;
        }

        void servicePendingSpuIrqs()
        {
            if (servicingSpuIrqs)
                return;
            if (memory.spu2Emulated())
            {
                serviceSpu2();
                return;
            }
            for (int core = 0; core < 2; ++core)
            {
                if (spuIrqDue[core] == 0u || spuIrqDue[core] > totalCycles || intrman.isMasked(kSpu2Interrupt))
                    continue;
                spuIrqDue[core] = 0u;
                if (!memory.raiseSpuIrq(core))
                    continue;
                servicingSpuIrqs = true;
                try
                {
                    (void)intrman.dispatchInterrupt(kSpu2Interrupt, *this);
                }
                catch (...)
                {
                    servicingSpuIrqs = false;
                    throw;
                }
                servicingSpuIrqs = false;
                // the handler acknowledges by disabling the IRQ; if it's still enabled (a handler that
                // doesn't), the playback would hit IRQA again a pass later
                schedulePendingDma();
            }
        }

        // SPU2 (sho patch 0030): bring its playback up to the IOP's time and deliver its address-hit IRQ
        void serviceSpu2()
        {
            Spu2 &spu = memory.spu2();
            spu.advance();
            nextSpuCheck = totalCycles + 16u * Spu2::kCyclesPerSample;
            // Safety net: a core whose IRQ stays enabled for 2 s of playback without anything reaching IRQA
            // gets its interrupt anyway (RWA's update thread waits on it; better a glitch than a hang).
            const uint32_t enabled = spu.irqEnabledMask();
            for (int core = 0; core < 2; ++core)
            {
                if (!(enabled & (1u << core)))
                {
                    spuIrqEnabledSince[core] = 0u;
                    continue;
                }
                if (spuIrqEnabledSince[core] == 0u)
                    spuIrqEnabledSince[core] = spu.samplesGenerated() + 1u;
                else if (spu.samplesGenerated() + 1u - spuIrqEnabledSince[core] > 96000u && spu.forceIrq(core))
                {
                    if (!spuWatchdogLogged)
                        log(LogLevel::Warning, "[SPU2] IRQ enabled for 2 s without playback reaching IRQA: raising it anyway");
                    spuWatchdogLogged = true;
                }
            }
            if (!spu.irqPending() || intrman.isMasked(kSpu2Interrupt))
                return;
            spu.clearIrqPending();
            spuIrqEnabledSince[0] = spuIrqEnabledSince[1] = 0u;
            servicingSpuIrqs = true;
            try
            {
                (void)intrman.dispatchInterrupt(kSpu2Interrupt, *this);
            }
            catch (...)
            {
                servicingSpuIrqs = false;
                throw;
            }
            servicingSpuIrqs = false;
        }

        bool readRam(uint32_t address, void *destination, size_t size) const
        {
            return memory.readRam(address, destination, size);
        }

        bool writeRam(uint32_t address, const void *source, size_t size)
        {
            return memory.writeRam(address, source, size);
        }

        bool zeroRam(uint32_t address, size_t size)
        {
            return memory.zeroRam(address, size);
        }

        bool isHardwareAddress(uint32_t phys) const
        {
            return memory.isHardwareAddress(phys);
        }

        uint32_t allocate(uint32_t size, uint32_t alignment = 16u, std::optional<uint32_t> fixed = std::nullopt)
        {
            return memory.allocate(size, alignment, fixed);
        }

        bool freeAllocation(uint32_t address)
        {
            return memory.freeAllocation(address);
        }

        void log(LogLevel level, std::string_view text)
        {
            host.log(level, text);
        }

        // port 4890: the R3000 interpreter is used only with PS2X_4890_OFF=1
        std::set<uint32_t> missing4890;
        bool exceptionLogged4890 = false;
        // sho-decomp-clean port 4899: 4890 stops only code inside a module that has hand-written functions built in. A
        // build without them for a module (the Ally's 11-28 build had none for sio2man, sio2d and dbcman: their start
        // functions stopped and the game sat on a black screen) runs that module in the interpreter as before, logged
        // once per address range. PS2X_4899_OFF=1: as 4890 (stop everything with no hand-written version)
        std::vector<std::pair<uint32_t, uint32_t>> nativeModules4899; // (base, size) of modules with hand-written functions
        std::set<uint32_t> interpreted4899;
        bool inNativeModule4899(uint32_t pc) const
        {
#if PS2X_IOP_NO_INTERPRETER // port 5501: no interpreter to run it in: stopped as 4890 does
            (void)pc;
            return true;
#endif
            static const bool off = [] { const char *e = std::getenv("PS2X_4899_OFF"); return e && e[0] == '1'; }();
            if (off)
                return true;
            const uint32_t a = physicalAddress(pc);
            for (const auto &m : nativeModules4899)
                if (a >= m.first && a - m.first < m.second)
                    return true;
            return false;
        }
        static bool interpreter4890()
        {
#if PS2X_IOP_NO_INTERPRETER // port 5501: PS2X_4890_OFF has nothing to turn back on
            return false;
#endif
            static const bool on = []
            {
                const char *e = std::getenv("PS2X_4890_OFF");
                return e && e[0] == '1';
            }();
            return on;
        }

        bool checkInterrupt(CpuState &cpu)
        {
            const uint32_t status = cpu.cop0[12];
            if ((status & 1u) == 0u)
                return false;
            if ((status & 0x2u) != 0u)
                return false;
            const bool pending = memory.interruptControl() != 0u && (memory.interruptStatus() & memory.interruptMask()) != 0u;
            if (!pending)
                return false;
            if (!interpreter4890() && inNativeModule4899(cpu.pc))
            {
                // port 4890: an exception would send the thread into IOP code at the vector (no hand-written version);
                // the PC's intrman runs the handlers itself (servicePending*), so the exception isn't taken
                if (!exceptionLogged4890)
                {
                    exceptionLogged4890 = true;
                    log(LogLevel::Warning, "[iop] port 4890: an interrupt exception was due on an IOP thread; handled by "
                                           "the PC's intrman, not taken (logged once)");
                }
                return false;
            }
            cpu.cop0[13] |= 0x400u;
#if !PS2X_IOP_NO_INTERPRETER // port 5501
            cpuCore.raiseException(cpu, 0u, cpu.pc, false);
#endif
            return true;
        }

        enum class ImportDisposition
        {
            Handled,
            JumpToGuest,
            Missing,
        };

        ImportDisposition dispatchImport(const IopImportCall &call, CpuState &cpu)
        {
            const uint32_t a0 = cpu.gpr[4];
            auto setV0 = [&](uint32_t value)
            {
                cpu.gpr[2] = value;
            };

            if (iequals(call.library, "sysmem") && sysmem.dispatchImport(call.ordinal, cpu))
                return ImportDisposition::Handled;

            if (iequals(call.library, "cdvdman") && cdvd.dispatchImport(call.ordinal, cpu))
            {
                if (const auto callback = cdvd.takeCompletionCallback())
                {
                    pendingGuestCallbacks.emplace(
                        totalCycles + kCdvdCompletionCycles,
                        ScheduledGuestCallback{
                            callback->address,
                            callback->gp,
                            callback->reason,
                        });
                }
                return ImportDisposition::Handled;
            }

            if (iequals(call.library, "loadcore") && loadcore.dispatchImport(call.ordinal, cpu))
                return ImportDisposition::Handled;

            if (iequals(call.library, "thbase") || iequals(call.library, "threadman"))
            {
                return kernel.dispatchThreadImport(call.ordinal, cpu, totalCycles)
                           ? ImportDisposition::Handled
                           : ImportDisposition::Missing;
            }
            if (iequals(call.library, "thsemap"))
            {
                return kernel.dispatchSemaphoreImport(call.ordinal, cpu)
                           ? ImportDisposition::Handled
                           : ImportDisposition::Missing;
            }
            if (iequals(call.library, "thevent"))
            {
                return kernel.dispatchEventImport(call.ordinal, cpu)
                           ? ImportDisposition::Handled
                           : ImportDisposition::Missing;
            }
            if (iequals(call.library, "sifcmd"))
            {
                return rpc.dispatchSifCmdImport(call.ordinal, cpu)
                           ? ImportDisposition::Handled
                           : ImportDisposition::Missing;
            }
            if (iequals(call.library, "intrman") && intrman.dispatchImport(call.ordinal, cpu, *this))
                return ImportDisposition::Handled;
            if (iequals(call.library, "secrman"))
            {
                switch (call.ordinal)
                {
                case 4: // SecrSetMcCommandHandler
                    secrMcCommandHandler = {a0, cpu.gpr[28]};
                    // sho patch 0055 (mc logging): MC2_D registers the handler secrman would use to talk to the card
                    // during its MagicGate check; SecrAuthCard (6) just passes (0058), so it isn't called. Logged
                    // so the card flow can be traced.
                    {
                        char line[96];
                        std::snprintf(line, sizeof line, "[mc] SecrSetMcCommandHandler handler=0x%x gp=0x%x", a0, cpu.gpr[28]);
                        log(LogLevel::Info, line);
                    }
                    setV0(0);
                    return ImportDisposition::Handled;
                case 6: // SecrAuthCard(port, slot, cnum): the card's MagicGate check -- passes (sho patch 0058)
                    setV0(1);
                    return ImportDisposition::Handled;
                case 5: // SecrSetMcDevIDHandler
                    secrMcDevIdHandler = {a0, cpu.gpr[28]};
                    {
                        char line[96];
                        std::snprintf(line, sizeof line, "[mc] SecrSetMcDevIDHandler handler=0x%x gp=0x%x", a0, cpu.gpr[28]);
                        log(LogLevel::Info, line);
                    }
                    setV0(0);
                    return ImportDisposition::Handled;
                default:
                    break;
                }
            }
            if (iequals(call.library, "modload") && call.ordinal == 13u)
            {
                checkKelfPathCallback = {a0, cpu.gpr[28]};
                setV0(0);
                return ImportDisposition::Handled;
            }
            if (iequals(call.library, "ioman") && ioman.dispatchImport(call.ordinal, cpu, *this))
                return ImportDisposition::Handled;
            if (iequals(call.library, "sifman"))
            {
                // sho patch 0098: sceSifSetDmaIntr (32) = sceSifSetDma plus a completion callback (a2, called with
                // a3). It fell to the default (returns 0 = failed): DBCMAN sends the controller and memory card
                // results to the EE with it ("dbcman: sceSifSetDma faild"), and its callback is what signals the
                // semaphore the next transfer waits on. Now the DMA is done as sceSifSetDma's and the callback runs
                // shortly after, like the DMA-complete interrupt.
                if (call.ordinal == 32u)
                {
                    const uint32_t callback = cpu.gpr[6], argument = cpu.gpr[7], gp = cpu.gpr[28];
                    (void)rpc.dispatchSifManImport(7u, cpu);
                    if (cpu.gpr[2] != 0u && callback != 0u)
                        pendingGuestCallbacks.emplace(totalCycles + 2000u, ScheduledGuestCallback{callback, gp, argument});
                    return ImportDisposition::Handled;
                }
                return rpc.dispatchSifManImport(call.ordinal, cpu)
                           ? ImportDisposition::Handled
                           : ImportDisposition::Missing;
            }
            if (iequals(call.library, "vblank") && vblank.dispatchImport(call.ordinal, cpu, totalCycles))
                return ImportDisposition::Handled;
            if (iequals(call.library, "timrman") && timrman.dispatchImport(call.ordinal, cpu, totalCycles))
                return ImportDisposition::Handled;
            if (iequals(call.library, "dmacman"))
            {
                // sho patch 0058: the SIO2 channels (11 in, 12 out) for the memory card; the others stay no-ops
                switch (call.ordinal)
                {
                case 28: // dmac_request(channel, address, words per block, blocks, direction)
                    memory.sio2().dmaRequest(a0, cpu.gpr[5], cpu.gpr[6], cpu.gpr[7]);
                    setV0(1);
                    return ImportDisposition::Handled;
                case 32: // dmac_transfer(channel)
                    memory.sio2().dmaTransfer(a0);
                    setV0(1);
                    return ImportDisposition::Handled;
                default:
                    setV0(0);
                    return ImportDisposition::Handled;
                }
            }
            if (iequals(call.library, "stdio") && stdio.dispatchImport(call.ordinal, cpu))
                return ImportDisposition::Handled;
            if (iequals(call.library, "sysclib"))
            {
                return sysclib.dispatchImport(call.ordinal, cpu)
                           ? ImportDisposition::Handled
                           : ImportDisposition::Missing;
            }
            if (iequals(call.library, "heaplib") && heaplib.dispatchImport(call.ordinal, cpu))
                return ImportDisposition::Handled;

            const uint32_t target = imports.resolve(call.library, call.ordinal, call.version);
            if (target != 0u)
            {
                cpu.pc = target;
                cpu.branchPending = false;
                return ImportDisposition::JumpToGuest;
            }

            std::ostringstream out;
            out << "[IOP] unhandled import " << call.library << ':' << call.ordinal
                << " version=0x" << std::hex << call.version << " pc=0x" << cpu.pc;
            log(LogLevel::Warning, out.str());
            setV0(0);
            return ImportDisposition::Missing;
        }

        bool step(CpuState &cpu)
        {
            if (cpu.stopped)
                return false;
            if (cpu.pc == kThreadReturnSentinel || cpu.pc == kCallReturnSentinel || cpu.pc == kNativeReturnSentinel)
            {
                cpu.stopped = true;
                return false;
            }
            if (physicalAddress(cpu.pc) >= kRamSize)
            {
                std::ostringstream out;
                out << "[IOP] execution outside RAM pc=0x" << std::hex << cpu.pc;
                log(LogLevel::Error, out.str());
                cpu.stopped = true;
                return false;
            }
            if (checkInterrupt(cpu))
                return true;
            if (!traceAddresses().empty())
                tracePc(cpu);

            // sho-decomp-clean port 4800: the first instruction of a function that has a native version
            // (port 4807: a bit per word of IOP RAM says first whether there's a hook there at all; the map lookup at
            // every interpreted instruction made the IOP's own code ~4x slower on the PC)
            if (!nativeHooks.empty() && !cpu.branchPending && nativeHookAt(cpu.pc))
                if (const auto hook = nativeHooks.find(physicalAddress(cpu.pc)); hook != nativeHooks.end())
                {
                    ++totalInstructions;
                    tick8120();
                    runNative(hook->second, cpu);
                    return !cpu.stopped;
                }

            if (const auto import = imports.decode(cpu.pc))
            {
                const uint32_t intrBefore4809 = memory.interruptControl();
                const ImportDisposition disposition = dispatchImport(*import, cpu);
                if (intrBefore4809 != 0u && memory.interruptControl() == 0u && !nativeHooks.empty())
                    noteIntrOff4809(cpu); // port 4809: who turned interrupts off last
                ++totalInstructions;
                tick8120();
                if (disposition == ImportDisposition::JumpToGuest)
                    return true;
                cpu.pc = cpu.gpr[31];
                cpu.branchPending = false;
                return !cpu.stopped;
            }

            // sho-decomp-clean port 4890: no IOP CPU emulator. Every IOP function of the game is hand-written C++
            // (4854/4855) and the IOP library is the PC's own (imports above), so nothing should be left to interpret.
            // Anything that still lands here is logged once per address and its thread stopped, instead of being run
            // by the R3000 interpreter. PS2X_4890_OFF=1 (needed for iop = none or a partial iop = list): interpret as before
            if (!interpreter4890() && !inNativeModule4899(cpu.pc))
            {
                const uint32_t pc = physicalAddress(cpu.pc);
                if (interpreted4899.size() < 64u && interpreted4899.insert(pc & ~0xFFFu).second)
                {
                    std::ostringstream out;
                    out << "[iop] port 4899: IOP code at pc=0x" << std::hex << pc
                        << " is in no module with hand-written functions built in; interpreted (logged once per 4 KB)";
                    log(LogLevel::Warning, out.str());
                }
            }
            else if (!interpreter4890())
            {
                const uint32_t pc = physicalAddress(cpu.pc);
                if (missing4890.insert(pc).second)
                {
                    std::ostringstream out;
                    out << "[iop] port 4890: IOP code with no hand-written version at pc=0x" << std::hex << pc
                        << " (ra 0x" << cpu.gpr[31] << "); not interpreted, that thread stops (PS2X_4890_OFF=1: interpret)";
                    log(LogLevel::Error, out.str());
                }
                cpu.stopped = true;
                return false;
            }
#if PS2X_IOP_NO_INTERPRETER // port 5501
            return false;
#else
            const bool running = cpuCore.executeInstruction(cpu);
            if (&cpu == sliceCpu && cpu.branchPending && cpu.branchTarget < cpu.pc - 4u && idleSkip)
            {
                const uint32_t op = memory.read32(cpu.pc - 4u) >> 26u;
                if (op == 0x01u || op == 0x02u || (op >= 0x04u && op <= 0x07u)) // REGIMM/J/BEQ/BNE/BLEZ/BGTZ
                    checkIdleLoop(cpu, cpu.pc - 4u);
            }
            schedulePendingDma();
            ++totalInstructions;
            tick8120();
            return running;
#endif
        }

        // Idle loops. Some modules park a low-priority thread in a polling loop (the game's RWA.IRX polls an empty
        // job queue at priority 126, the IOP's whole free time: ~600k interpreted instructions per frame). At every
        // backward branch a thread takes, its registers are hashed; if it comes back to the same branch with the
        // same registers and meanwhile nothing in memory/hardware changed and no thread changed state, the loop
        // can only repeat itself until something outside it happens. The thread then isn't run again until
        // something changes, and the IOP's clock jumps to its next event (timer, interrupt, DMA, a thread waking,
        // or the EE's next command), as when no thread is ready. PS2X_IOP_IDLE_SKIP=0 turns this off.
        const CpuState *sliceCpu = nullptr;
        // the previous backward branch the running thread took, and its state then
        const CpuState *loopCpu = nullptr;
        uint32_t loopPc = 0u;
        uint64_t loopHash = 0u;
        uint64_t loopMemoryGen = 0u;
        uint64_t loopStateGen = 0u;
        // a thread found idling, and the state of things when it was
        const CpuState *idleCpu = nullptr;
        uint64_t idleMemoryGen = 0u;
        uint64_t idleStateGen = 0u;
        uint64_t idleSkippedCycles = 0u;
        const bool idleSkip = []
        {
            const char *env = std::getenv("PS2X_IOP_IDLE_SKIP");
            return !(env && env[0] == '0');
        }();

        void checkIdleLoop(CpuState &cpu, uint32_t branchPc)
        {
            if (!idleSkip)
                return;
            uint64_t h = 1469598103934665603ull;
            auto mix = [&](uint64_t v)
            {
                h ^= v;
                h *= 1099511628211ull;
            };
            for (uint32_t r = 1; r < 32u; ++r)
                mix(cpu.gpr[r]);
            mix(cpu.hi);
            mix(cpu.lo);
            mix(cpu.branchTarget);
            mix(cpu.cop0[12]);
            mix(cpu.pendingLoad ? (static_cast<uint64_t>(cpu.pendingLoadReg) << 32u) | cpu.pendingLoadValue | (1ull << 63u) : 0u);
            const uint64_t memoryGen = memory.changeGeneration();
            const uint64_t stateGen = kernel.stateGeneration();
            if (loopCpu == &cpu && loopPc == branchPc && loopHash == h && loopMemoryGen == memoryGen &&
                loopStateGen == stateGen && memory.journalUnchanged())
            {
                // one more pass changed nothing: the loop is waiting for something outside it
                idleCpu = &cpu;
                idleMemoryGen = memoryGen;
                idleStateGen = stateGen;
                memory.journalReset();
                cpu.yielded = true; // end the slice; runCycles won't pick the thread again until something changes
                return;
            }
            loopCpu = &cpu;
            loopPc = branchPc;
            loopHash = h;
            loopMemoryGen = memoryGen;
            loopStateGen = stateGen;
            memory.journalReset();
        }

        // sho patch 0033: PS2X_IOP_TRACE=<hex address>,... logs the registers each time the IOP reaches one of
        // those addresses (the first PS2X_IOP_TRACE_MAX times each, default 300)
        static const std::vector<uint32_t> &traceAddresses()
        {
            static const std::vector<uint32_t> list = []
            {
                std::vector<uint32_t> out;
                if (const char *env = ps2xIopDebugEnv("PS2X_IOP_TRACE"))
                {
                    const char *p = env;
                    while (*p)
                    {
                        char *end = nullptr;
                        const unsigned long v = std::strtoul(p, &end, 16);
                        if (end == p)
                            break;
                        out.push_back(static_cast<uint32_t>(v));
                        p = *end ? end + 1 : end;
                    }
                }
                return out;
            }();
            return list;
        }

        void tracePc(const CpuState &cpu)
        {
            const auto &list = traceAddresses();
            for (size_t i = 0; i < list.size(); ++i)
            {
                if (list[i] != cpu.pc)
                    continue;
                static std::vector<uint32_t> counts(list.size(), 0u);
                static const uint32_t s_max = []
                {
                    const char *e = ps2xIopDebugEnv("PS2X_IOP_TRACE_MAX");
                    return e ? static_cast<uint32_t>(std::strtoul(e, nullptr, 0)) : 300u;
                }();
                if (counts[i]++ >= s_max)
                    return;
                const IopThread *t = kernel.currentThread();
                char line[320];
                std::snprintf(line, sizeof line,
                              "[IOP trace] pc=%x thread=%d cyc=%llu a0=%x a1=%x a2=%x a3=%x v0=%x v1=%x s0=%x s1=%x s2=%x s3=%x ra=%x sp=%x [a0]=%x %x %x %x",
                              cpu.pc, t ? t->id : -1, static_cast<unsigned long long>(totalCycles), cpu.gpr[4], cpu.gpr[5], cpu.gpr[6], cpu.gpr[7],
                              cpu.gpr[2], cpu.gpr[3], cpu.gpr[16], cpu.gpr[17], cpu.gpr[18], cpu.gpr[19], cpu.gpr[31], cpu.gpr[29],
                              memory.read32(cpu.gpr[4]), memory.read32(cpu.gpr[4] + 4u), memory.read32(cpu.gpr[4] + 8u), memory.read32(cpu.gpr[4] + 12u));
                log(LogLevel::Info, line);
                return;
            }
        }

        uint32_t runCpu(CpuState &cpu, uint32_t instructionBudget)
        {
            CpuState *previous = activeCpu;
            activeCpu = &cpu;
            const uint64_t start = totalInstructions;
            // A slice doesn't end while the thread has interrupts suspended (CpuSuspendIntr .. CpuResumeIntr):
            // on the IOP nothing else runs then, and those sections guard state shared with interrupt
            // handlers and other threads. (Bounded, in case a thread never resumes them.)
            constexpr uint64_t kSuspendedGrace = 2'000'000u;
            while (!cpu.stopped && !cpu.yielded &&
                   (totalInstructions - start < instructionBudget ||
                    (memory.interruptControl() == 0u && totalInstructions - start < instructionBudget + kSuspendedGrace)))
            {
                if (!step(cpu))
                    break;
                if (memory.interruptControl() == 0u)
                    continue;   // interrupts wait until the section ends
                if (!servicingDmaInterrupts && !pendingDmaInterrupts.empty())
                    servicePendingDmaInterrupts();
                if (!servicingGuestCallbacks && !pendingGuestCallbacks.empty())
                    servicePendingGuestCallbacks();
                if (!servicingSpuIrqs && (spuIrqDue[0] != 0u || spuIrqDue[1] != 0u ||
                                          (memory.spu2Emulated() && totalCycles >= nextSpuCheck)))
                    servicePendingSpuIrqs();
            }
            activeCpu = previous;
            return static_cast<uint32_t>(totalInstructions - start);
        }

        uint32_t callFunction(uint32_t address,
                              uint32_t a0,
                              uint32_t a1,
                              uint32_t a2,
                              uint32_t a3,
                              uint32_t gp,
                              uint32_t budget = kMaxCallInstructions,
                              bool mayWait = false)
        {
            struct CallDepthGuard
            {
                uint32_t &depth;
                ~CallDepthGuard() { --depth; }
            };

            const uint32_t depth = callDepth++;
            const CallDepthGuard depthGuard{callDepth};
            // port 8125: a call no longer runs free (8120 had it take no IOP time): code inside a call that polls for
            // time to pass (sceCdRead answering "drive busy, retry", sceCdSync(1), a hardware status register) never
            // saw the clock move and looped for ever -- the likely 12-10 boot hang. Turns that end in a wait stay free.
            // PS2X_8125_OFF=1: calls free as 8120.
            static const bool s_callFree8125 = []
            {
                const char *e = std::getenv("PS2X_8125_OFF");
                return e && e[0] && e[0] != '0';
            }();
            std::optional<Free8120> free8120Call;
            if (s_callFree8125)
                free8120Call.emplace(*this);
            CpuState cpu{};
            cpu.pc = address;
            cpu.gpr[4] = a0;
            cpu.gpr[5] = a1;
            cpu.gpr[6] = a2;
            cpu.gpr[7] = a3;
            cpu.gpr[28] = gp;
            if (depth < kCallStackCapacity)
            {
                const uint32_t stackTop = kCallStackLimit - depth * kCallStackSize;
                cpu.gpr[29] = stackTop - 32u;
            }
            else if (activeCpu && activeCpu->gpr[29] > kCallStackBase + kStackGuardBytes)
            {
                // Extremely deep re-entrancy borrows unused space below the
                // suspended caller's live frame. Stack growth remains away
                // from the caller, so its saved registers stay intact.
                cpu.gpr[29] = (activeCpu->gpr[29] - kStackGuardBytes) & ~15u;
            }
            else
            {
                cpu.gpr[29] = kCallStackBase - 32u;
            }
            cpu.gpr[31] = kCallReturnSentinel;
            // sho patch 0103: a call that may wait runs as a thread of its own (see runCallThatMayWait)
            if (mayWait && depth == 0u && !activeCpu && !inScheduler)
            {
                runCallThatMayWait(cpu, budget);
                return cpu.gpr[2];
            }
            runCpu(cpu, budget);
            return cpu.gpr[2];
        }

        // sho patch 0103: an RPC server function the EE calls (sceSifCallRpc) runs here straight away, not in the
        // server's IOP thread. When it waited for something (WaitEventFlag / WaitSema / DelayThread / SleepThread)
        // nothing waited: with no current thread the wait returned at once, so the function went on with results
        // that weren't there yet. The memory card driver (MC2_D, through DBCMAN's 0x8000131C) asks the SIO2
        // manager's thread for each card transfer and waits for it: every request came back with the previous
        // transfer's reply, the card's specs (command 0x26) were never read, and libmc2 reported no card
        // (sceMc2GetInfo -> 0x8101006F). Now the call gets a thread; when it waits, the IOP's other threads,
        // interrupts and timers run (its clock goes on) until it is woken, then the call carries on. Bounded
        // (PS2X_IOP_RPC_WAIT_MS of IOP time, default 250): past that the wait is given up, as before.
        void runCallThatMayWait(CpuState &cpu, uint32_t budget)
        {
            static const uint64_t s_limitCycles = []
            {
                const char *e = std::getenv("PS2X_IOP_RPC_WAIT_MS");
                const uint64_t ms = e ? std::strtoull(e, nullptr, 0) : 250u;
                return ms * 36864u; // IOP clock: 36.864 MHz
            }();
            const uint32_t entry = cpu.pc;
            IopThread *previous = nullptr;
            IopThread *call = kernel.beginCall(0x10u, previous);
            struct CallEnd // the call's thread goes away however the call ends (callFunction can throw)
            {
                Impl &self;
                IopThread &call;
                IopThread *previous;
                ~CallEnd()
                {
                    self.inScheduler = false;
                    self.kernel.endCall(call, previous);
                }
            } callEnd{*this, *call, previous};
            uint32_t used = 0u;
            bool gaveUp = false;
            while (used < budget)
            {
                used += runCpu(cpu, budget - used);
                if (cpu.stopped || !cpu.yielded)
                    break;
                cpu.yielded = false;
                if (!IopKernel::isWaiting(*call))
                    continue;   // yielded for another reason: carry on
                const uint64_t limit = totalCycles + s_limitCycles;
                inScheduler = true;
                while (IopKernel::isWaiting(*call) && totalCycles < limit)
                    scheduleStep(limit);
                inScheduler = false;
                if (IopKernel::isWaiting(*call))
                    gaveUp = true;
                kernel.resumeCall(*call);
            }
            if (gaveUp)
            {
                static int s_logged = 0;
                if (s_logged < 16)
                {
                    ++s_logged;
                    std::ostringstream out;
                    out << "[IOP] an RPC server call (0x" << std::hex << entry << std::dec
                        << ") waited longer than PS2X_IOP_RPC_WAIT_MS; it carries on without what it waited for";
                    log(LogLevel::Warning, out.str());
                }
            }
        }

        uint32_t executeGuestFunction(uint32_t address,
                                      uint32_t a0,
                                      uint32_t a1,
                                      uint32_t a2,
                                      uint32_t a3,
                                      uint32_t gp) override
        {
            return callFunction(address, a0, a1, a2, a3, gp);
        }

        uint32_t executeGuestFunctionWithBudget(uint32_t address,
                                                uint32_t a0,
                                                uint32_t a1,
                                                uint32_t a2,
                                                uint32_t a3,
                                                uint32_t gp,
                                                uint32_t instructionBudget) override
        {
            return callFunction(address, a0, a1, a2, a3, gp, instructionBudget);
        }

        uint32_t executeGuestFunctionThatMayWait(uint32_t address,
                                                 uint32_t a0,
                                                 uint32_t a1,
                                                 uint32_t a2,
                                                 uint32_t a3,
                                                 uint32_t gp) override
        {
            return callFunction(address, a0, a1, a2, a3, gp, kMaxCallInstructions, true);
        }

        // Not that good to use exception handling for control flow but will do for now
        void servicePendingDmaInterrupts()
        {
            if (servicingDmaInterrupts)
                return;
            // port 5206: AutoDMA sound the chip played on the sound card's thread while the game was held up: the
            // transfer was played that much sooner, so it's done that much sooner in IOP time too (taken every time, so
            // an old count never moves a later transfer)
            for (int core = 0; core < 2; ++core)
                if (const uint64_t ran = memory.spu2().takeHostAdma5206(core))
                    if (auto it = pendingDmaInterrupts.find(core ? 0x28 : 0x24); it != pendingDmaInterrupts.end())
                    {
                        const uint64_t pull = ran * Spu2::kCyclesPerSample;
                        it->second = it->second > totalCycles + pull ? it->second - pull : std::min(it->second, totalCycles);
                    }

            if (pendingDmaInterrupts.empty())
                return;

            servicingDmaInterrupts = true;

            std::vector<int> completed;
            for (auto it = pendingDmaInterrupts.begin(); it != pendingDmaInterrupts.end();)
            {
                if (it->second > totalCycles || intrman.isMasked(it->first))
                {
                    ++it;   // not due, or masked: stays pending until DisableIntr is undone
                    continue;
                }
                completed.push_back(it->first);
                it = pendingDmaInterrupts.erase(it);
            }
            try
            {
                for (const int irq : completed)
                    (void)intrman.dispatchInterrupt(irq, *this);
            }
            catch (...)
            {
                servicingDmaInterrupts = false;
                throw;
            }
            servicingDmaInterrupts = false;
        }

        void servicePendingGuestCallbacks()
        {
            if (servicingGuestCallbacks || pendingGuestCallbacks.empty())
                return;

            std::vector<ScheduledGuestCallback> callbacks;
            for (auto it = pendingGuestCallbacks.begin(); it != pendingGuestCallbacks.end();)
            {
                if (it->first > totalCycles)
                    break;
                callbacks.push_back(it->second);
                it = pendingGuestCallbacks.erase(it);
            }
            if (callbacks.empty())
                return;

            servicingGuestCallbacks = true;
            try
            {
                for (const ScheduledGuestCallback &callback : callbacks)
                {
                    if (callback.function != 0u)
                    {
                        (void)callFunction(callback.function,
                                           callback.argument,
                                           0u,
                                           0u,
                                           0u,
                                           callback.gp,
                                           100000u);
                    }
                }
            }
            catch (...)
            {
                servicingGuestCallbacks = false;
                throw;
            }
            servicingGuestCallbacks = false;
        }

        // sho-decomp-clean port 4804: with hand-written functions in, the IOP clock could run past the EE's target:
        // a native function counts its memory accesses as cycles and runs on to its end (or 2048 of them) whatever
        // the target, and that overshoot was never taken back. The SPU2 is clocked by these cycles, so the sound ran
        // fast (11-26, sdrdrv + cdvdstm + rtfssiop: the Options music skipped; the log: 845 samples per vsync,
        // 801 without). Now the overshoot is owed and taken off the next targets. Without native functions nothing
        // changes (the same as before 4800).
        uint64_t nativeOwed = 0u, nativeOwedLogAt = 0u, nativeOwedTotal = 0u;
        void runCycles(uint64_t cycles) noexcept
        {
            try
            {
                status4809();
                stuck4809 = 0u; // counts within one run only (a stuck function never comes back here)
                const bool owes = !nativeHooks.empty();
                if (owes)
                {
                    if (nativeOwed >= cycles)
                    {
                        nativeOwed -= cycles; // still ahead of the EE: this time the IOP waits
                        return;
                    }
                    cycles -= nativeOwed;
                    nativeOwed = 0u;
                }
                const uint64_t target = totalCycles + cycles;
                const uint64_t t0 = owes ? profNow() : 0u; // port 4806
                inScheduler = true;
                while (totalCycles < target)
                    scheduleStep(target);
                inScheduler = false;
                if (owes)
                    nativeProfRunNs += profNow() - t0;
                if (owes && totalCycles > target)
                {
                    nativeOwed = totalCycles - target;
                    nativeOwedTotal += nativeOwed;
                }
                if (owes && totalCycles >= nativeOwedLogAt)
                {
                    if (nativeOwedLogAt != 0u && ps2xIopDebugTools()) // port 6405: only with the debug tools
                    {
                        std::ostringstream out;
                        out << "[iop decomp] IOP clock: " << nativeOwedTotal << " cycles run past the EE's targets in the "
                            << "last 5 s (" << (nativeOwedTotal * 1000u / (36864000u * 5u)) / 10.0
                            << "% of IOP time), taken back from the next ones (port 4804)";
                        log(LogLevel::Info, out.str());
                    }
                    nativeOwedTotal = 0u;
                    nativeOwedLogAt = totalCycles + 36864000ull * 5u;
                    if (ps2xIopDebugTools() && // port 6405: the PC time log (4806) is a debug tool
                        (std::getenv("PS2X_4806_OFF") == nullptr || *std::getenv("PS2X_4806_OFF") != '1'))
                        nativeProfReport(); // port 4806
                    else
                        nativeProf.clear();
                }
            }
            catch (...)
            {
                inScheduler = false;
                // Runtime scheduling must never throw through EeScheduler::accountCycles().
            }
        }

        // one pass of the IOP's scheduler (sho patch 0103: out of runCycles, so a call that waits can run it):
        // due interrupts and callbacks, then a slice of the highest-priority ready thread, or the clock moved
        // on to the next event (at most to target)
        bool inScheduler = false;

        // port 7213: interrupts on/off per thread, as on a real IOP (each thread's status register is saved on a
        // switch). Before, one global flag: rwa's AudioThread turned interrupts off (CpuSuspendIntr) and then
        // waited inside that section, so every other thread ran with them off -- rtfssiop's file thread spun in
        // rtFsSemaphoreWait for 2M accesses (port 4810 warning, RtFsThreadFunc 153 ms per 5 s instead of ~9) and
        // no SPU2/DMA interrupt was served (rwa stream refills late: bad sound at the first outdoor pickup, laptop
        // 12-06). Now a thread's turn runs with its own state and the scheduler gets its own back after the turn.
        // PS2X_7213_OFF=1: the old global flag.
        static bool perThreadIntr7213()
        {
            static const bool on = []
            {
                const char *e = std::getenv("PS2X_7213_OFF");
                return !(e && *e && *e != '0');
            }();
            return on;
        }
        uint64_t intrLeftOff7213 = 0u;
        void takeBackIntr7213(IopThread &thread, uint32_t outside)
        {
            const uint32_t own = memory.interruptControl();
            thread.intrControl7213 = own;
            if (own == 0u && IopKernel::isWaiting(thread))
            {
                // the case the global flag got wrong: it waits with interrupts off; the others run with theirs
                if (intrLeftOff7213++ == 0u)
                    log(LogLevel::Info, "[iop] thread " + std::to_string(thread.id) +
                                            " waits with interrupts off: kept for that thread only, others run "
                                            "with their own (port 7213; logged once)");
            }
            if (own != outside)
                memory.setInterruptControl(outside);
        }

        // port 8120 (12-10, native piece 5: threads and waits). The IOP's own code (the hand-written modules:
        // rwa sound, rtfssiop files, cdvd, libsd ...) counted every memory access as one IOP clock cycle (36.864
        // MHz), so the work a thread did before it waited took PS2 time on the IOP clock: replies to the EE, file
        // and sound-bank requests waited for that time to pass in game time, although the PC did the work at once.
        // Now a thread's turn that ends with the thread waiting (semaphore, event flag, sleep, delay) and every
        // call the IOP makes (RPC servers, interrupt handlers, callbacks) takes no IOP time: what they asked for is
        // there at once. The clock itself (timers, the sound chip, DMA and disc completion times, delays) moves only
        // with the game clock, as before. A turn that runs its whole share without waiting (a busy thread, a poll of
        // a hardware register) is counted as before, and so is everything once the IOP's free work went over 4 ms of
        // PC time in a 16.7 ms stretch (PS2X_8120_BUDGET_US), so a thread that never waits can't hold the game up.
        // PS2X_8120_OFF=1: every access counted as before.
        static bool on8120()
        {
            static const bool s_on = []
            {
                // port 8126: on by default again (12-10: boots with 8125's fix); PS2X_8120_OFF=1 turns it off
                const char *e = std::getenv("PS2X_8120_OFF");
                return !(e && e[0] && e[0] != '0');
            }();
            return s_on;
        }
        int free8120 = 0;
        uint64_t owed8120 = 0u;
        void tick8120() noexcept
        {
            if (free8120 > 0)
                ++owed8120;
            else
                ++totalCycles;
        }
        struct Free8120
        {
            Impl &self;
            bool on;
            uint64_t start;
            explicit Free8120(Impl &s) : self(s), on(on8120()), start(s.owed8120)
            {
                if (on)
                    ++self.free8120;
            }
            ~Free8120()
            {
                if (!on)
                    return;
                --self.free8120;
                self.free8120Units += self.owed8120 - start;
                self.owed8120 = start;
            }
        };
        uint64_t free8120Units = 0u, charged8120Units = 0u, free8120Turns = 0u, charged8120Turns = 0u;
        uint64_t budget8120WindowNs = 0u, budget8120UsedNs = 0u, budget8120Over = 0u, log8120At = 0u;
        uint64_t free8120HostNs = 0u;
        uint64_t streak8123 = 0u, streakCharged8123 = 0u; // port 8123

        void scheduleStep(uint64_t target)
        {
            if (memory.interruptControl() != 0u)
            {
                servicePendingDmaInterrupts();
                servicePendingSpuIrqs();
                servicePendingGuestCallbacks();
                timrman.serviceDue(totalCycles, *this);
            }
            IopThread *next = kernel.beginNextReady(totalCycles);
            if (next && idleCpu == &next->cpu && memory.changeGeneration() == idleMemoryGen &&
                kernel.stateGeneration() == idleStateGen && memory.journalUnchanged() && !kernel.hasOtherReady(*next))
            {
                kernel.endTimeslice(*next, kThreadReturnSentinel); // still only waiting: treat as not ready
                next = nullptr;
            }
            if (!next)
            {
                uint64_t nextWake = kernel.nextWakeCycle(target);
                for (const auto &[irq, completionCycle] : pendingDmaInterrupts)
                    if (!intrman.isMasked(irq))
                        nextWake = std::min(nextWake, completionCycle);
                if (!intrman.isMasked(kSpu2Interrupt))
                    for (const uint64_t due : spuIrqDue)
                        if (due != 0u)
                            nextWake = std::min(nextWake, due);
                if (!pendingGuestCallbacks.empty())
                    nextWake = std::min(nextWake, pendingGuestCallbacks.begin()->first);
                if (memory.spu2Emulated())
                    nextWake = std::min(nextWake, totalCycles + memory.spu2().cyclesToNextEvent());
                nextWake = timrman.nextEventCycle(nextWake);
                totalCycles = std::max(totalCycles + 1u, std::min(target, nextWake));
                streak8123 = 0u; // port 8123: every thread waits: free turns again
                return;
            }
            const uint64_t before = totalCycles;
            const uint32_t outside7213 = memory.interruptControl();
            if (perThreadIntr7213() && outside7213 != next->intrControl7213)
                memory.setInterruptControl(next->intrControl7213); // port 7213: the thread's own state
            sliceCpu = &next->cpu;
            const bool on8120Turn = on8120(); // port 8120
            const uint64_t owedStart8120 = owed8120;
            const auto hostStart8120 = on8120Turn ? std::chrono::steady_clock::now() : std::chrono::steady_clock::time_point{};
            if (on8120Turn)
                ++free8120;
            if (!suspendedJobs.empty()) // sho-decomp-clean port 4800: the thread waited inside a native function
                resumeNativeJob(*next);
            runCpu(next->cpu, static_cast<uint32_t>(std::min<uint64_t>(kDefaultSlice, target - totalCycles)));
            sliceCpu = nullptr;
            if (on8120Turn)
            {
                --free8120;
                const uint64_t used = owed8120 - owedStart8120;
                owed8120 = owedStart8120;
                const uint64_t nowNs = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(
                                                                 std::chrono::steady_clock::now().time_since_epoch())
                                                                 .count());
                const uint64_t tookNs = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(
                                                                  std::chrono::steady_clock::now() - hostStart8120)
                                                                  .count());
                static const uint64_t s_budgetNs = []
                {
                    const char *e = std::getenv("PS2X_8120_BUDGET_US");
                    return (e && e[0] ? std::strtoull(e, nullptr, 0) : 4000ull) * 1000ull;
                }();
                if (nowNs - budget8120WindowNs >= 16'666'667ull)
                {
                    budget8120WindowNs = nowNs;
                    budget8120UsedNs = 0u;
                }
                const bool waits = IopKernel::isWaiting(*next) || next->state == IopThreadState::Dormant ||
                                   next->state == IopThreadState::Dead;
                // port 8123 (12-10 hang before the first frame with 8120/8121): threads that wake each other in turn
                // (one signals, the other runs and signals back) each end their turn waiting, so every turn was free
                // and the IOP clock stood still; the thread waiting for something TIMED (a transfer's end, the sound
                // chip's interrupt, a delay) never got it, and nothing ever left the scheduler. Now after 64 free
                // turns in a row with some thread always ready, turns count their time as before until a moment
                // when every thread waits. PS2X_8123_OFF=1: as 8120.
                // port 8133 (12-10: the game froze on a grey screen after the burning house's floor-fall cutscene;
                // PS2X_8123_OFF=1 got past it): 8123 was a guess at the boot hang, whose real cause 8125 fixed (calls
                // count their time). 8123 now OFF by default. PS2X_8123_ON=1: on (for tests). PS2X_8133_OFF=1: as before.
                static const bool s_on8123 = []
                {
                    const char *o8133 = std::getenv("PS2X_8133_OFF");
                    const bool keepOld = o8133 && o8133[0] && o8133[0] != '0';
                    const char *e = std::getenv(keepOld ? "PS2X_8123_OFF" : "PS2X_8123_ON");
                    const bool set = e && e[0] && e[0] != '0';
                    const bool on = keepOld ? !set : set;
                    std::fprintf(stderr, "[iop] port 8133: 8123 (charged turns after 64 free ones) %s\n",
                                 on ? "on" : "off (PS2X_8123_ON=1 for it)");
                    return on;
                }();
                const bool streakOver8123 = s_on8123 && streak8123 >= 64u;
                if (streakOver8123)
                    ++streakCharged8123;
                if (waits && budget8120UsedNs < s_budgetNs && !streakOver8123)
                {
                    ++streak8123;
                    budget8120UsedNs += tookNs;
                    free8120HostNs += tookNs;
                    free8120Units += used;
                    ++free8120Turns;
                }
                else
                {
                    if (waits)
                        ++budget8120Over;
                    totalCycles += used; // counted as before
                    charged8120Units += used;
                    ++charged8120Turns;
                }
                if (nowNs >= log8120At)
                {
                    if (log8120At != 0u)
                    {
                        std::ostringstream out;
                        out << "[iop] port 8120: last 30 s: " << free8120Turns << " thread turns up to a wait took no IOP time ("
                            << free8120Units / 36864u << " ms of IOP clock, " << free8120HostNs / 1000000u
                            << " ms on the PC), " << charged8120Turns << " busy turns counted (" << charged8120Units / 36864u
                            << " ms), " << budget8120Over << " over the PC-time budget, " << streakCharged8123
                            << " counted after 64 free turns in a row (port 8123)";
                        log(LogLevel::Info, out.str());
                    }
                    free8120Units = charged8120Units = free8120Turns = charged8120Turns = budget8120Over = 0u;
                    streakCharged8123 = 0u;
                    free8120HostNs = 0u;
                    log8120At = nowNs + 30'000'000'000ull;
                }
            }
            if (perThreadIntr7213())
                takeBackIntr7213(*next, outside7213);
            kernel.endTimeslice(*next, kThreadReturnSentinel);
            if (totalCycles == before)
                ++totalCycles;
        }

        ModuleLoadResult loadImage(std::string path, std::span<const uint8_t> image, const void *arguments, uint32_t argumentSize)
        {
            ModuleLoadResult result{true, -1, -1};
            const IopImageLoadResult loaded = IopModuleLoader::load(image, memory, moduleCursor);
            moduleCursor = loaded.nextModuleCursor;
            if (!loaded)
            {
                if (loaded.error == IopImageLoadError::InvalidElf)
                    log(LogLevel::Error, "[IOP] rejected invalid/non-MIPS IRX ELF");
                else if (loaded.error == IopImageLoadError::ArenaExhausted)
                    log(LogLevel::Error, "[IOP] module arena exhausted");
                return result;
            }
            if (!loaded.relocationsComplete)
                log(LogLevel::Warning, "[IOP] one or more IRX relocations were unsupported");

            Module module;
            module.id = nextModuleId++;
            module.path = std::move(path);
            const size_t slash = module.path.find_last_of("/\\:");
            module.name = slash == std::string::npos ? module.path : module.path.substr(slash + 1u);
            module.base = loaded.base;
            module.size = loaded.size;
            module.entry = loaded.entry;
            module.gp = loaded.gp;
            installNative(module, image); // sho-decomp-clean port 4800: before its start function runs

            uint32_t args = 0u;
            if (arguments && argumentSize)
            {
                args = allocate(argumentSize + 1u, 16u);
                if (args)
                {
                    writeRam(args, arguments, argumentSize);
                    write8(args + argumentSize, 0u);
                }
            }
            const uint32_t startResult = callFunction(module.entry, argumentSize, args, 0u, 0u, module.gp);
            if (args)
                freeAllocation(args);
            module.resident = startResult == 0u || startResult == 2u;
            result.moduleId = module.id;
            result.startResult = static_cast<int32_t>(startResult);
            modules[module.id] = std::move(module);

            std::ostringstream out;
            out << "[IOP] loaded IRX id=" << result.moduleId
                << " entry=0x" << std::hex << modules[result.moduleId].entry
                << " base=0x" << modules[result.moduleId].base
                << " start=" << std::dec << result.startResult;
            log(LogLevel::Info, out.str());
            return result;
        }

        ModuleLoadResult loadModule(std::string_view path, const void *arguments, uint32_t argumentSize)
        {
            std::vector<uint8_t> image;
            if (!IopModuleLoader::readWholeHostFile(host, path, image))
            {
                log(LogLevel::Warning, std::string("[IOP] failed to open IRX '") + std::string(path) + "'");
                return {true, -1, -1};
            }
            return loadImage(std::string(path), image, arguments, argumentSize);
        }

        ModuleLoadResult loadModuleBuffer(uint32_t guestAddress, const void *arguments, uint32_t argumentSize)
        {
            std::vector<uint8_t> image;
            if (!IopModuleLoader::readElfFromGuest(host, guestAddress, image))
                return {true, -1, -1};
            std::ostringstream tag;
            tag << "buffer@0x" << std::hex << guestAddress;
            return loadImage(tag.str(), image, arguments, argumentSize);
        }

        bool stopModule(int32_t moduleId, int32_t *result)
        {
            auto it = modules.find(moduleId);
            if (it == modules.end())
                return false;
            // A removable IRX normally exposes a stop entry through module metadata. We do not guess it; terminate owned execution and release the image cleanly.
            kernel.terminateThreadsInRange(it->second.base, it->second.size);
            rpc.removeServersInRange(it->second.base, it->second.size);
            imports.eraseRange(it->second.base, it->second.size);
            for (auto hook = nativeHooks.begin(); hook != nativeHooks.end();) // sho-decomp-clean port 4800
                hook = hook->second.base == it->second.base ? nativeHooks.erase(hook) : std::next(hook);
            rebuildNativeHookBits(); // port 4807
            modules.erase(it);
            kernel.cleanupDeadThreads();
            if (result)
                *result = 0;
            return true;
        }


        // ---- sho-decomp-clean port 4800: native functions (iop_native.h) ----
        struct NativeHook
        {
            NativeFunctionInfo info;
            uint32_t base = 0u;
            uint32_t gp = 0u;
            std::string module;
        };
        std::unordered_map<uint32_t, NativeHook> nativeHooks; // by the physical address of the first instruction
        // sho-decomp-clean port 4807: one bit per word of IOP RAM, set where nativeHooks has a function. Laptop log
        // 11-27 00:10Z (8 modules on): the IOP took 2.2-2.9 ms of the game thread per vsync (0.6 with them off), all
        // the time, not only in movies: every interpreted instruction looked its pc up in nativeHooks (a hash map).
        std::vector<uint64_t> nativeHookBits = std::vector<uint64_t>(kRamSize / 4u / 64u, 0u);
        bool nativeHookAt(uint32_t pc) const noexcept
        {
            const uint32_t w = physicalAddress(pc) >> 2u;
            return w < kRamSize / 4u && ((nativeHookBits[w >> 6u] >> (w & 63u)) & 1u) != 0u;
        }
        void rebuildNativeHookBits()
        {
            std::fill(nativeHookBits.begin(), nativeHookBits.end(), 0u);
            for (const auto &[a, h] : nativeHooks)
                if ((a >> 2u) < kRamSize / 4u)
                    nativeHookBits[(a >> 2u) >> 6u] |= 1ull << ((a >> 2u) & 63u);
        }

        // A native function run by an IOP thread from its slice runs on a fiber of its own (a job), so it can wait.
        struct PoolFiber;
        struct NativeJob
        {
            NativeHook hook;
            CpuState *threadCpu = nullptr; // the thread's own CPU state (its pc stays at the function until done)
            int threadId = 0;
            uint32_t entryPc = 0u, entrySp = 0u;
            PoolFiber *fiber = nullptr;
            bool done = false;
            std::exception_ptr error;
            uint64_t work = 0u;                 // since the thread's last turn began
            uint64_t idleMemoryGen = ~0ull, idleStateGen = ~0ull;
            bool profStarted = false; // port 4806
            // port 4808: the last IOP call the native code made with nothing changed so far (see nativeCallIdleCheck)
            bool anchorSet = false;
            uint64_t anchorHash = 0u, anchorMemoryGen = 0u, anchorStateGen = 0u, anchorResets = 0u;
            uint64_t anchorHardwareReads = 0u, anchorHardwareReadsTurn = ~0ull; // port 4812
            uint32_t callsSinceAnchor = 0u;
            std::vector<const NativeHook *> stack4809; // port 4809: the hand-written functions it is inside now
        };
        struct PoolFiber
        {
            Impl *owner = nullptr;
            IopFiber *fiber = nullptr;
            NativeJob *job = nullptr;
        };
        std::vector<PoolFiber *> idleFibers;
        std::map<int, NativeJob *> suspendedJobs; // by thread id
        NativeJob *currentJob = nullptr;          // the job whose fiber is running now
        std::unordered_set<const CpuState *> jobCpus; // CPU states of IOP code a running job's native code called
        std::map<uint32_t, bool> nativeBreaksLogged;

        // sho-decomp-clean port 4806: where the PC's time goes with hand-written IOP functions in. With them on, the
        // IOP took 2.7-3.5 ms of the game thread per vsync (0.6 with them off; laptop log 11-27 00:05Z), and movies
        // ran at 88-94% speed. Every 5 s of IOP time: the whole IOP's PC time, and the hand-written functions that
        // took the most (time on their own fiber or as a direct call, with what they called; calls; memory accesses).
        struct NativeProf
        {
            std::string module, name;
            uint64_t ns = 0u, calls = 0u, work = 0u;
        };
        std::unordered_map<uint32_t, NativeProf> nativeProf; // by the function's physical address
        uint64_t nativeProfRunNs = 0u, nativeProfLogAt = 0u, nativeProfDirectDepth = 0u;
        static uint64_t profNow()
        {
            return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(
                                             std::chrono::steady_clock::now().time_since_epoch()).count());
        }
        void nativeProfAdd(const NativeHook &hook, uint64_t ns, uint64_t calls, uint64_t work)
        {
            NativeProf &p = nativeProf[physicalAddress(hook.base + hook.info.offset)];
            if (p.module.empty())
            {
                p.module = hook.module;
                p.name = hook.info.name ? hook.info.name : "?";
            }
            p.ns += ns;
            p.calls += calls;
            p.work += work;
        }
        void nativeProfReport()
        {
            std::vector<NativeProf> v;
            uint64_t sum = 0u;
            for (const auto &[a, p] : nativeProf)
            {
                v.push_back(p);
                sum += p.ns;
            }
            std::sort(v.begin(), v.end(), [](const NativeProf &a, const NativeProf &b) { return a.ns > b.ns; });
            std::ostringstream out;
            out << "[iop decomp] PC time in 5 s of IOP time: IOP " << nativeProfRunNs / 1000000u << " ms, hand-written functions "
                << sum / 1000000u << " ms; most:";
            for (size_t i = 0; i < v.size() && i < 8u; ++i)
                out << " " << v[i].module << " " << v[i].name << " "
                    << v[i].ns / 100000u / 10.0 << " ms (" << v[i].calls << " calls, " << v[i].work << " accesses);";
            out << " (port 4806)";
            if (direct4829On())
            {
                out << "; port 4829: " << direct4829Hooks + direct4829Imports << " calls made directly ("
                    << direct4829Hooks << " hand-written, " << direct4829Imports << " library), " << direct4829Interp
                    << " through the interpreter";
                direct4829Hooks = direct4829Imports = direct4829Interp = 0u;
            }
            if (nativeIdleTurns4808 != 0u || nativeIdleDiag4808[6] != 0u)
            {
                out << "; native loops let go as idle: " << nativeIdleTurns4808 << " (port 4808; marks "
                    << nativeIdleDiag4808[6] << ", same call again " << nativeIdleDiag4808[0] << ", not idle because: "
                    << "outside change " << nativeIdleDiag4808[1] << ", thread state " << nativeIdleDiag4808[2]
                    << ", journal reset " << nativeIdleDiag4808[3] << ", a store " << nativeIdleDiag4808[4]
                    << ", interrupts off " << nativeIdleDiag4808[5] << "; read hardware " << nativeIdleDiag4812
                    << " (port 4812))";
                nativeIdleDiag4812 = 0u;
            }
            nativeIdleTurns4808 = 0u;
            for (uint64_t &d : nativeIdleDiag4808)
                d = 0u;
            log(LogLevel::Info, out.str());
            nativeProf.clear();
            nativeProfRunNs = 0u;
        }

        void installNative(const Module &module, std::span<const uint8_t> image)
        {
            if (!g_nativeProvider)
                return;
            NativeModule found = g_nativeProvider(module.name, image);
            if (found.functions.empty())
                return;
            for (const NativeFunctionInfo &f : found.functions)
                if (f.function && f.offset < module.size)
                    nativeHooks[physicalAddress(module.base + f.offset)] = NativeHook{f, module.base, module.gp, found.name};
            nativeModules4899.push_back({physicalAddress(module.base), module.size}); // port 4899
            rebuildNativeHookBits(); // port 4807
            std::ostringstream out;
            out << "[iop decomp] " << found.name << ": " << found.functions.size()
                << " hand-written functions run in place of the module's own (port 4800)";
            log(LogLevel::Info, out.str());
        }

        void resetNative()
        {
            nativeHooks.clear();
            nativeModules4899.clear(); // port 4899
            rebuildNativeHookBits(); // port 4807
            nativeProf.clear(); // port 4806
            for (auto &[id, job] : suspendedJobs)
            {
                // a thread that was waiting inside native code when the IOP was reset: its stack is dropped
                iopFiberDestroy(job->fiber->fiber);
                delete job->fiber;
                delete job;
            }
            suspendedJobs.clear();
            jobCpus.clear();
        }

        enum class NativeMode
        {
            Job,    // on its thread's fiber: may wait (the fiber is put aside) and lets other threads run now and then
            Direct, // a direct call (module start, RPC server, interrupt handler, callback): runs to the end here
        };

        // what a native function runs on: IOP memory, and IOP code it calls run in the interpreter
        struct GameMachine final : NativeMachine
        {
            Impl &self;
            NativeMode mode;
            CpuState state; // the registers the code it calls starts from (kept from call to call, as in the original)
            uint32_t gp;

            GameMachine(Impl &s, NativeMode m, const CpuState &caller, uint32_t moduleGp)
                : self(s), mode(m), state(caller), gp(moduleGp)
            {
            }

            void work()
            {
                self.tick8120();
                ++self.totalInstructions;
                if (++self.stuck4809 >= kStuck4809)
                    self.logStuck4809(nullptr);
                if (mode == NativeMode::Job && ++self.currentJob->work >= kNativeSliceWork)
                    self.nativeTurnOver();
            }
            uint8_t r8(uint32_t a) override { work(); return self.read8(a); }
            uint16_t r16(uint32_t a) override { work(); return self.read16(a); }
            uint32_t r32(uint32_t a) override { work(); return self.read32(a); }
            void w8(uint32_t a, uint8_t v) override { work(); self.write8(a, v); }
            void w16(uint32_t a, uint16_t v) override { work(); self.write16(a, v); }
            void w32(uint32_t a, uint32_t v) override { work(); self.write32(a, v); }
            void breakpoint(uint32_t code) override
            {
                if (!self.nativeBreaksLogged[code])
                {
                    self.nativeBreaksLogged[code] = true;
                    std::ostringstream out;
                    out << "[iop decomp] a hand-written function reached the original's break " << code
                        << " (an assert); it carries on (port 4800)";
                    self.log(LogLevel::Warning, out.str());
                }
            }
            uint32_t call(uint32_t address, const uint32_t *args, int count, uint32_t sp, uint32_t v0) override
            {
                if (mode == NativeMode::Job)
                    self.nativeCallIdleCheck(address, args, count, sp, v0); // port 4808
                CpuState &n = state;
                n.pc = address;
                for (int i = 0; i < 4; ++i)
                    n.gpr[4 + i] = i < count ? args[i] : 0u;
                n.gpr[2] = v0;
                n.gpr[28] = gp;
                n.gpr[29] = sp;
                n.gpr[31] = kNativeReturnSentinel;
                n.branchPending = false;
                n.pendingLoad = false;
                n.stopped = n.yielded = n.exception = false;
                if (mode == NativeMode::Job)
                    self.jobCpus.insert(&n);
                struct Unlist
                {
                    Impl &self;
                    const CpuState *n;
                    bool on;
                    ~Unlist()
                    {
                        if (on)
                            self.jobCpus.erase(n);
                    }
                } unlist{self, &n, mode == NativeMode::Job};
                if (self.direct4829(n, mode))
                    return n.gpr[2];
                self.runNested(n, mode);
                return n.gpr[2];
            }
        };

        // sho-decomp-clean port 4829 (native sound, step 3a): a call a hand-written function makes to another
        // hand-written function, or to an IOP library function the PC already provides (thread, semaphore, event,
        // interrupt, SIF, sysclib... imports), is made straight from C++. Before, every such call went into the
        // interpreter for one step (the first instruction of the callee, or the import stub) and came back out. Same
        // order of things as step(): an interrupt that is due, tracing, or an import that waits or goes on into IOP
        // code still goes through the interpreter (runNested) from where the call stands. On whenever hand-written
        // IOP functions are (decomp.ini iop = ...); PS2X_4829_OFF=1 turns it off. Every 5 s with 4806's log: "[iop decomp] port 4829: N calls made directly".
        uint64_t direct4829Hooks = 0u, direct4829Imports = 0u, direct4829Interp = 0u;
        static bool direct4829On()
        {
            static const bool on = []
            {
                const char *e = std::getenv("PS2X_4829_OFF");
                return !(e && e[0] == '1');
            }();
            return on;
        }
        bool interruptDue4829(const CpuState &cpu) const
        {
            const uint32_t status = cpu.cop0[12];
            if ((status & 1u) == 0u || (status & 0x2u) != 0u)
                return false;
            return memory.interruptControl() != 0u && (memory.interruptStatus() & memory.interruptMask()) != 0u;
        }
        // true: the call is done and n.gpr[2] is its result
        bool direct4829(CpuState &n, NativeMode mode)
        {
            if (!direct4829On())
                return false;
            if (interruptDue4829(n) || !traceAddresses().empty())
            {
                ++direct4829Interp;
                return false;
            }
            CpuState *previous = activeCpu;
            activeCpu = &n;
            struct Back
            {
                CpuState *&a;
                CpuState *p;
                ~Back() { a = p; }
            } back{activeCpu, previous};
            if (!nativeHooks.empty() && nativeHookAt(n.pc))
                if (const auto hook = nativeHooks.find(physicalAddress(n.pc)); hook != nativeHooks.end())
                {
                    ++totalInstructions;
                    tick8120();
                    ++direct4829Hooks;
                    runNative(hook->second, n);
                    if (n.stopped)
                        throw NativeAbort{};
                    if (mode == NativeMode::Job && currentJob)
                        ++currentJob->work;
                    afterStep4829();
                    return true; // n.pc = its return address (kNativeReturnSentinel)
                }
            const auto import = imports.decode(n.pc);
            if (!import)
            {
                ++direct4829Interp;
                return false;
            }
            const uint32_t intrBefore4809 = memory.interruptControl();
            const ImportDisposition disposition = dispatchImport(*import, n);
            if (intrBefore4809 != 0u && memory.interruptControl() == 0u && !nativeHooks.empty())
                noteIntrOff4809(n);
            ++totalInstructions;
            tick8120();
            if (mode == NativeMode::Job && currentJob)
                ++currentJob->work;
            if (disposition == ImportDisposition::JumpToGuest)
            {
                ++direct4829Interp;
                activeCpu = previous;
                runNested(n, mode); // on into IOP code from the import's target
                return true;
            }
            n.pc = n.gpr[31];
            n.branchPending = false;
            if (n.stopped || n.yielded)
            {
                // it waits (or ended its turn): the interpreter's loop does the waiting, then stops at the return
                ++direct4829Interp;
                activeCpu = previous;
                runNested(n, mode);
                return true;
            }
            ++direct4829Imports;
            afterStep4829();
            return true;
        }
        // what runCpu does after each step while interrupts are on
        void afterStep4829()
        {
            if (memory.interruptControl() != 0u)
            {
                if (!servicingDmaInterrupts && !pendingDmaInterrupts.empty())
                    servicePendingDmaInterrupts();
                if (!servicingGuestCallbacks && !pendingGuestCallbacks.empty())
                    servicePendingGuestCallbacks();
                if (!servicingSpuIrqs && (spuIrqDue[0] != 0u || spuIrqDue[1] != 0u ||
                                          (memory.spu2Emulated() && totalCycles >= nextSpuCheck)))
                    servicePendingSpuIrqs();
            }
        }

        // run IOP code a native function called until it returns to kNativeReturnSentinel
        void runNested(CpuState &n, NativeMode mode)
        {
            uint64_t used = 0u;
            for (;;)
            {
                const uint32_t ran = runCpu(n, kDefaultSlice);
                used += ran;
                if ((stuck4809 += ran) >= kStuck4809 && (currentJob || !directStack4809.empty()))
                    logStuck4809(&n);
                if (n.stopped)
                {
                    if (n.pc == kNativeReturnSentinel)
                        return;
                    throw NativeAbort{}; // outside RAM or the like: the interpreter would stop the thread too
                }
                if (mode == NativeMode::Job)
                {
                    currentJob->work += ran;
                    if (n.yielded)
                    {
                        n.yielded = false;
                        nativeTurnOver(true); // it waits (or gave up its turn): other threads run until it is woken
                    }
                    else if (currentJob->work >= kNativeSliceWork)
                        nativeTurnOver();
                    continue;
                }
                if (n.yielded)
                {
                    n.yielded = false;
                    const IopThread *t = kernel.currentThread();
                    if (t && t->callContext && IopKernel::isWaiting(*t))
                        waitInPlace(*const_cast<IopThread *>(t)); // an RPC server call that may wait (0103)
                    // else: a wait with no thread of its own returns at once, as for interpreted code
                    continue;
                }
                if (used >= kMaxCallInstructions)
                {
                    log(LogLevel::Warning, "[iop decomp] IOP code called from a hand-written function ran past the "
                                           "instruction budget of a direct call; given up (port 4800)");
                    throw NativeAbort{};
                }
            }
        }

        // 0103's wait for a call that has a thread of its own (runCallThatMayWait), for native code
        void waitInPlace(IopThread &call)
        {
            static const uint64_t s_limitCycles = []
            {
                const char *e = std::getenv("PS2X_IOP_RPC_WAIT_MS");
                const uint64_t ms = e ? std::strtoull(e, nullptr, 0) : 250u;
                return ms * 36864u;
            }();
            const uint64_t limit = totalCycles + s_limitCycles;
            const bool wasInScheduler = inScheduler;
            inScheduler = true;
            while (IopKernel::isWaiting(call) && totalCycles < limit)
                scheduleStep(limit);
            inScheduler = wasInScheduler;
            kernel.resumeCall(call);
        }

        // inside a job: end the thread's turn (it waits, or it has run its share); the fiber is put aside until
        // the scheduler picks the thread again
        static constexpr uint64_t kNativeSuspendedGrace = 2'000'000u; // port 4810: as runCpu's kSuspendedGrace
        bool suspendedGraceLogged4810 = false;
        void nativeTurnOver(bool waits = false)
        {
            NativeJob *job = currentJob;
            // interrupts suspended: nothing else may run now (as runCpu's slices). Port 4810: bounded like runCpu's
            // (kSuspendedGrace): a thread that polls while another one left interrupts off (laptop 11-27 01:35Z,
            // rwa on: rtfssiop's async file thread, interrupts off) otherwise never gave its turn up and the game
            // stopped on its first loading screen.
            if (!waits && memory.interruptControl() == 0u && job->work < kNativeSliceWork + kNativeSuspendedGrace)
                return;
            if (!waits && memory.interruptControl() == 0u && !suspendedGraceLogged4810)
            {
                suspendedGraceLogged4810 = true;
                log(LogLevel::Warning, "[iop decomp] a hand-written function (" +
                                           stackText4809(job->stack4809) + ") ran 2M accesses with interrupts off: "
                                           "its turn ends anyway, as for the IOP's own code; interrupts were turned off "
                                           "by: " + intrOff4809 + " (port 4810; logged once)");
            }
            if (!waits)
            {
                // the thread only polls (nothing changed in a whole turn and nobody else is ready): treated as idle,
                // as checkIdleLoop does for interpreted loops, until something changes
                const uint64_t memoryGen = memory.changeGeneration(), stateGen = kernel.stateGeneration();
                if (idleSkip && job->idleMemoryGen == memoryGen && job->idleStateGen == stateGen && memory.journalUnchanged() &&
                    job->anchorHardwareReadsTurn == memory.hardwareReads()) // port 4812
                {
                    idleCpu = job->threadCpu;
                    idleMemoryGen = memoryGen;
                    idleStateGen = stateGen;
                }
                job->idleMemoryGen = memoryGen;
                job->idleStateGen = stateGen;
                job->anchorHardwareReadsTurn = memory.hardwareReads();
                memory.journalReset();
            }
            job->work = 0u;
            iopFiberSwitchBack(job->fiber->fiber); // back in runNativeJob; returns when the thread runs again
        }

        // sho-decomp-clean port 4808: native code that only polls is let go as soon as one pass of its loop has
        // changed nothing. The turn-over check above needs two whole turns (2 x 2048 accesses) with nothing changed,
        // and starts again each time anything changes (every interrupt does), so a native poll loop never got
        // treated as idle for long: in game (8 modules on, laptop 11-27 00:4xZ) rtfssiop's async file thread
        // (RtFsAsyncFThread under RtFsThreadFunc, an empty-queue poll through WaitSema/SignalSema) took ~700 ms of
        // PC time in every 5 s of IOP time, where the interpreted loop costs next to nothing (checkIdleLoop lets it
        // go after one quiet pass). Here every IOP call a job's native code makes is a mark in its loop, as a
        // backward branch is for checkIdleLoop: the same call (address, sp, a0-a3, v0) made again with no store
        // that changed memory, no change from outside and no thread state change since = one quiet pass: the
        // thread is idle until something changes. The mark moves on when 64 calls go by without it coming back
        // (it was made outside the loop). Laptop 11-27 01:19Z, title screen, 8 modules: IOP 650 -> 130 ms of PC
        // time per 5 s, RtFsThreadFunc 530 -> 8.5 ms. PS2X_4808_OFF=1: off.
        static constexpr uint32_t kNativeIdleMarkCalls = 64u; // calls a loop pass may make before its mark moves
        uint64_t nativeIdleTurns4808 = 0u;
        uint64_t nativeIdleDiag4812 = 0u; // same call again, but a hardware register was read in the pass
        uint64_t nativeIdleDiag4808[7]{}; // same call again; then why not idle: outside change, thread state, journal reset, a store, interrupts off; [6] marks set
        void nativeCallIdleCheck(uint32_t address, const uint32_t *args, int count, uint32_t sp, uint32_t v0)
        {
            static const bool s_off = []
            {
                const char *e = std::getenv("PS2X_4808_OFF");
                return e && e[0] == '1';
            }();
            NativeJob *job = currentJob;
            if (s_off || !idleSkip || job == nullptr)
                return;
            uint64_t h = 1469598103934665603ull;
            auto mix = [&](uint64_t v)
            {
                h ^= v;
                h *= 1099511628211ull;
            };
            mix(address);
            mix(sp);
            mix(v0);
            mix(static_cast<uint64_t>(count));
            for (int i = 0; i < count && i < 4; ++i)
                mix(args[i]);
            const uint64_t memoryGen = memory.changeGeneration(), stateGen = kernel.stateGeneration();
            if (job->anchorSet && job->anchorHash == h)
            {
                ++nativeIdleDiag4808[0];
                if (job->anchorMemoryGen != memoryGen)
                    ++nativeIdleDiag4808[1];
                else if (job->anchorStateGen != stateGen)
                    ++nativeIdleDiag4808[2];
                else if (job->anchorResets != memory.journalResets())
                    ++nativeIdleDiag4808[3];
                else if (!memory.journalUnchanged())
                    ++nativeIdleDiag4808[4];
                else if (memory.interruptControl() == 0u)
                    ++nativeIdleDiag4808[5];
                if (job->anchorHardwareReads != memory.hardwareReads())
                    ++nativeIdleDiag4812;
                if (job->anchorMemoryGen == memoryGen && job->anchorStateGen == stateGen &&
                    job->anchorResets == memory.journalResets() && memory.journalUnchanged() &&
                    memory.interruptControl() != 0u &&
                    // port 4812: a pass that read a hardware register (the SPU2's play position, a timer) may be
                    // waiting for it to move: not idle. Laptop 11-27 02:02Z: the opening movie's words stuttered
                    // with 4808 (libsd on, rwa off) -- the thread that tops the movie's sound up was parked.
                    job->anchorHardwareReads == memory.hardwareReads())
                {
                    // one quiet pass: idle until something changes (as nativeTurnOver's check)
                    idleCpu = job->threadCpu;
                    idleMemoryGen = memoryGen;
                    idleStateGen = stateGen;
                    job->idleMemoryGen = memoryGen;
                    job->idleStateGen = stateGen;
                    ++nativeIdleTurns4808;
                    memory.journalReset();
                    loopCpu = nullptr;
                    job->work = 0u;
                    job->anchorSet = false;
                    iopFiberSwitchBack(job->fiber->fiber); // back in runNativeJob; returns when the thread runs again
                }
                else
                    job->anchorSet = false; // something changed in the pass: start again from here
            }
            else if (job->anchorSet && ++job->callsSinceAnchor > kNativeIdleMarkCalls)
                job->anchorSet = false; // the mark isn't in the loop the code runs now: move it here
            if (!job->anchorSet)
            {
                // the mark compares with memory as it is now: the journal starts again here. Stores made before it
                // in this turn are then out of the journal, so this turn can't count as quiet for nativeTurnOver.
                if (!memory.journalUnchanged())
                    job->idleMemoryGen = ~0ull;
                memory.journalReset();
                loopCpu = nullptr; // an interpreted loop's pass across this reset can't be compared either
                ++nativeIdleDiag4808[6];
                job->anchorSet = true;
                job->callsSinceAnchor = 0u;
                job->anchorHash = h;
                job->anchorMemoryGen = memory.changeGeneration();
                job->anchorStateGen = kernel.stateGeneration();
                job->anchorResets = memory.journalResets();
                job->anchorHardwareReads = memory.hardwareReads();
            }
        }

        // sho-decomp-clean port 4809: with rwa's hand-written functions on, the game stopped on its first "loading"
        // screen (laptop 11-27 01:24Z and 01:27Z, also with 4808 off): rwa loaded, mc2_d never did. Two things are
        // logged so the next run shows where: (1) a hand-written function (or IOP code it called) that runs 100M
        // accesses (~3 s of IOP time) without its thread's turn ending: the functions it is inside and the IOP pc;
        // (2) every 10 s of PC time: the IOP's clock, how often the EE ran it, and every IOP thread (state, priority,
        // pc, what it waits on, the hand-written functions a waiting one is inside). PS2X_4809_OFF=1: no status lines.
        static constexpr uint64_t kStuck4809 = 100000000ull;
        uint64_t stuck4809 = 0u;
        unsigned stuckLogs4809 = 0u;
        std::vector<const NativeHook *> directStack4809;
        static std::string stackText4809(const std::vector<const NativeHook *> &v)
        {
            std::string out;
            for (const NativeHook *h : v)
            {
                if (!out.empty())
                    out += " > ";
                out += h->module + " " + (h->info.name ? h->info.name : "?");
            }
            return out.empty() ? std::string("(none)") : out;
        }
        std::string intrOff4809;
        void noteIntrOff4809(const CpuState &cpu)
        {
            std::ostringstream out;
            const IopThread *t = kernel.currentThread();
            out << "thread " << (t ? t->id : -1) << " import at pc 0x" << std::hex << cpu.pc << " ra 0x" << cpu.gpr[31]
                << std::dec << ", inside: " << stackText4809(currentJob ? currentJob->stack4809 : directStack4809);
            intrOff4809 = out.str();
        }
        void logStuck4809(const CpuState *nested)
        {
            stuck4809 = 0u;
            if (stuckLogs4809 >= 20u)
                return;
            ++stuckLogs4809;
            std::ostringstream out;
            const IopThread *t = kernel.currentThread();
            out << "[iop decomp] STUCK? 100M accesses without the turn ending: thread " << (t ? t->id : -1)
                << ", interrupts " << (memory.interruptControl() != 0u ? "on" : "off") << ", inside: "
                << stackText4809(currentJob ? currentJob->stack4809 : directStack4809);
            if (nested)
                out << "; IOP code it called at pc 0x" << std::hex << nested->pc << " ra 0x" << nested->gpr[31] << std::dec;
            if (memory.interruptControl() == 0u)
                out << "; interrupts were turned off last by: " << intrOff4809;
            out << " (port 4809)";
            log(LogLevel::Warning, out.str());
        }
        uint64_t statusRuns4809 = 0u;
        std::chrono::steady_clock::time_point statusAt4809{};
        void status4809()
        {
            static const bool s_off = []
            {
                const char *e = std::getenv("PS2X_4809_OFF");
                return e && e[0] == '1';
            }();
            if (s_off || nativeHooks.empty())
                return;
            ++statusRuns4809;
            const auto now = std::chrono::steady_clock::now();
            if (statusAt4809.time_since_epoch().count() == 0)
                statusAt4809 = now;
            if (now - statusAt4809 < std::chrono::seconds(10))
                return;
            statusAt4809 = now;
            static const char *const names[] = {"dormant", "ready", "running", "sleep", "delay", "sema", "event", "suspended", "dead"};
            std::ostringstream out;
            out << "[iop decomp] IOP status: clock " << totalCycles / 36864u << " ms, run by the EE " << statusRuns4809
                << " times in 10 s; threads:";
            for (const auto &[id, th] : kernel.threads())
            {
                const unsigned st = static_cast<unsigned>(th.state);
                out << " #" << id << " " << (st < 9u ? names[st] : "?") << " p" << th.priority << " pc 0x" << std::hex
                    << th.cpu.pc << std::dec;
                if (th.waitId != 0)
                    out << " on " << th.waitId;
                if (const auto j = suspendedJobs.find(id); j != suspendedJobs.end())
                    out << " in [" << stackText4809(j->second->stack4809) << "]";
                out << ";";
            }
            out << " (port 4809)";
            log(LogLevel::Info, out.str());
            statusRuns4809 = 0u;
        }

        static void poolFiberEntry(void *p)
        {
            PoolFiber *pf = static_cast<PoolFiber *>(p);
            for (;;)
            {
                NativeJob &job = *pf->job;
                try
                {
                    pf->owner->runNativeBody(job.hook, *job.threadCpu, NativeMode::Job);
                }
                catch (...)
                {
                    job.error = std::current_exception();
                }
                job.done = true;
                iopFiberSwitchBack(pf->fiber);
            }
        }

        // run (or carry on) a job on its fiber until it is done or the thread's turn is over
        void runNativeJob(NativeJob *job)
        {
            NativeJob *previous = currentJob;
            currentJob = job;
            job->fiber->job = job;
            const uint64_t t0 = profNow(), w0 = totalCycles; // port 4806
            const bool fresh = !job->profStarted;
            job->profStarted = true;
            stuck4809 = 0u;
            iopFiberSwitchTo(job->fiber->fiber);
            stuck4809 = 0u;
            nativeProfAdd(job->hook, profNow() - t0, fresh ? 1u : 0u, totalCycles - w0);
            currentJob = previous;
            if (!job->done)
            {
                suspendedJobs[job->threadId] = job;
                job->threadCpu->yielded = true; // the slice ends; the thread waits or is ready, as the kernel says
                return;
            }
            const std::exception_ptr error = job->error;
            job->fiber->job = nullptr;
            idleFibers.push_back(job->fiber);
            delete job;
            if (error)
                std::rethrow_exception(error);
        }

        void resumeNativeJob(IopThread &thread)
        {
            const auto it = suspendedJobs.find(thread.id);
            if (it == suspendedJobs.end())
                return;
            NativeJob *job = it->second;
            suspendedJobs.erase(it);
            if (job->threadCpu != &thread.cpu || thread.cpu.pc != job->entryPc || thread.cpu.gpr[29] != job->entrySp)
            {
                // the thread was started again from the top meanwhile: what it did in native code is dropped
                iopFiberDestroy(job->fiber->fiber);
                delete job->fiber;
                delete job;
                return;
            }
            runNativeJob(job);
        }

        // the interpreter reached a function with a native version (step)
        void runNative(const NativeHook &hook, CpuState &cpu)
        {
            if (cpu.pendingLoad) // the caller's delay-slot load lands before the function's first instruction
            {
                if (cpu.pendingLoadReg != 0u)
                    cpu.gpr[cpu.pendingLoadReg] = cpu.pendingLoadValue;
                cpu.pendingLoad = false;
            }
            const IopThread *thread = kernel.currentThread();
            if (!currentJob && &cpu == sliceCpu && thread && !thread->callContext && &thread->cpu == &cpu)
            {
                // a thread's own code: on a fiber, so it can wait
                PoolFiber *pf = nullptr;
                if (!idleFibers.empty())
                {
                    pf = idleFibers.back();
                    idleFibers.pop_back();
                }
                else
                {
                    pf = new PoolFiber;
                    pf->owner = this;
                    pf->fiber = iopFiberCreate(&Impl::poolFiberEntry, pf, kNativeFiberStack);
                    if (!pf->fiber)
                    {
                        delete pf;
                        log(LogLevel::Error, "[iop decomp] no fiber for a hand-written function: it runs without "
                                             "being able to wait (port 4800)");
                        runNativeBody(hook, cpu, NativeMode::Direct);
                        return;
                    }
                }
                NativeJob *job = new NativeJob;
                job->hook = hook;
                job->threadCpu = &cpu;
                job->threadId = thread->id;
                job->entryPc = cpu.pc;
                job->entrySp = cpu.gpr[29];
                job->fiber = pf;
                runNativeJob(job);
                return;
            }
            const NativeMode mode = currentJob && jobCpus.count(&cpu) ? NativeMode::Job : NativeMode::Direct;
            if (mode == NativeMode::Direct && !currentJob && nativeProfDirectDepth == 0u) // port 4806: top-level only
            {
                const uint64_t t0 = profNow(), w0 = totalCycles;
                ++nativeProfDirectDepth;
                struct Down
                {
                    uint64_t &d;
                    ~Down() { --d; }
                } down{nativeProfDirectDepth};
                runNativeBody(hook, cpu, mode);
                nativeProfAdd(hook, profNow() - t0, 1u, totalCycles - w0);
                return;
            }
            runNativeBody(hook, cpu, mode);
        }

        void runNativeBody(const NativeHook &hook, CpuState &cpu, NativeMode mode)
        {
            std::vector<const NativeHook *> &stack = currentJob ? currentJob->stack4809 : directStack4809;
            stack.push_back(&hook);
            struct Pop
            {
                std::vector<const NativeHook *> &s;
                ~Pop() { s.pop_back(); }
            } pop{stack};
            GameMachine machine(*this, mode, cpu, hook.gp);
            NativeCall call{machine, hook.base, hook.gp, {cpu.gpr[4], cpu.gpr[5], cpu.gpr[6], cpu.gpr[7]}, cpu.gpr[29],
                            cpu.gpr[31], cpu.gpr[2]};
            try
            {
                hook.info.function(hook.info.user, call);
            }
            catch (const NativeAbort &)
            {
                cpu.stopped = true;
                return;
            }
            cpu.gpr[2] = call.v0;
            cpu.cop0 = machine.state.cop0; // status changes made by what it called
            cpu.pc = cpu.gpr[31];
            cpu.branchPending = false;
        }

        IopHost &host;
        IopMemory memory;
        IopSysmem sysmem;
        IopKernel kernel;
        IopCdvd cdvd;
        IopVblank vblank;
        IopRpcBridge rpc;
        IopSysclib sysclib;
        IopStdio stdio;
        IopHeaplib heaplib;
        IopIntrman intrman;
        IopTimrman timrman;
        IopIoman ioman;
#if !PS2X_IOP_NO_INTERPRETER // sho-decomp-clean port 5501
        IopCpuCore cpuCore;
#endif
        IopImportRegistry imports;
        IopLoadcore loadcore;
        std::map<int, Module> modules;
        std::map<int, uint64_t> pendingDmaInterrupts;
        std::multimap<uint64_t, ScheduledGuestCallback> pendingGuestCallbacks;
        static constexpr int kSpu2Interrupt = 9;
        uint64_t spuIrqDue[2] = {0u, 0u};
        uint64_t nextSpuCheck = 0u;
        uint64_t spuIrqEnabledSince[2] = {0u, 0u};
        bool spuWatchdogLogged = false;
        bool servicingSpuIrqs = false;
        uint32_t nextModuleId = 1;
        uint32_t moduleCursor = kModuleLoadBase;
        uint64_t totalCycles = 0;
        uint64_t totalInstructions = 0;
        uint64_t eeCycleCarry = 0;
        CpuState *activeCpu = nullptr;
        std::string lastError;
        bool servicingDmaInterrupts = false;
        bool servicingGuestCallbacks = false;
        uint32_t callDepth = 0u;
        GuestCallback secrMcCommandHandler;
        GuestCallback secrMcDevIdHandler;
        GuestCallback checkKelfPathCallback;
    };

    IopEmulator::IopEmulator(IopHost &host)
        : m_impl(std::make_unique<Impl>(host))
    {
    }

    IopEmulator::~IopEmulator() = default;

    void IopEmulator::reset()
    {
        m_impl->reset();
    }

    ModuleLoadResult IopEmulator::loadModule(std::string_view path, const void *arguments, uint32_t argumentSize)
    {
        return m_impl->loadModule(path, arguments, argumentSize);
    }

    ModuleLoadResult IopEmulator::loadModuleBuffer(uint32_t guestAddress, const void *arguments, uint32_t argumentSize)
    {
        return m_impl->loadModuleBuffer(guestAddress, arguments, argumentSize);
    }

    bool IopEmulator::stopModule(int32_t moduleId, int32_t *result)
    {
        return m_impl->stopModule(moduleId, result);
    }

    void IopEmulator::runEeCycles(uint64_t eeCycles) noexcept
    {
        const uint64_t total = m_impl->eeCycleCarry + eeCycles;
        const uint64_t iopCycles = total / 8u;
        m_impl->eeCycleCarry = total % 8u;
        if (iopCycles)
            m_impl->runCycles(iopCycles);
    }

    RpcResult IopEmulator::handleRpc(const RpcRequest &request)
    {
        return m_impl->rpc.handleRpc(request, *m_impl);
    }

    std::vector<std::string> IopEmulator::describeThreads() const
    {
        std::vector<std::string> lines = m_impl->kernel.describeThreads();
        // sho patch 0035: the IOP heap (who holds the memory), once an allocation has failed
        if (!m_impl->memory.allocationFailed())
            return lines;
        lines.push_back("heap: largest free block " + std::to_string(m_impl->memory.maxFreeMemory()) + ", total free " +
                        std::to_string(m_impl->memory.totalFreeMemory()));
        for (const std::string &line : m_impl->memory.describeAllocations())
            lines.push_back(line);
        return lines;
    }

    bool IopEmulator::deliverEeCommand(uint32_t commandId, const uint8_t *packet, uint32_t packetSize)
    {
        return m_impl->rpc.deliverEeCommand(commandId, packet, packetSize, *m_impl);
    }

    bool IopEmulator::hasRpcServer(uint32_t sid) const noexcept
    {
        return m_impl->rpc.hasServer(sid);
    }

    void IopEmulator::onSifTransfer(const SifTransfer &transfer)
    {
        m_impl->rpc.onSifTransfer(transfer);
    }

    uint32_t IopEmulator::allocateMemory(uint32_t size, uint32_t alignment)
    {
        return m_impl->memory.allocate(size, alignment);
    }

    bool IopEmulator::freeMemory(uint32_t address)
    {
        return m_impl->memory.freeAllocation(address);
    }

    bool IopEmulator::readMemory(uint32_t address, void *destination, size_t size) const
    {
        return isMemoryRange(address, size) &&
               m_impl->memory.readRam(address, destination, size);
    }

    bool IopEmulator::writeMemory(uint32_t address, const void *source, size_t size)
    {
        return isMemoryRange(address, size) &&
               m_impl->memory.writeRam(address, source, size);
    }

    bool IopEmulator::zeroMemory(uint32_t address, size_t size)
    {
        return isMemoryRange(address, size) &&
               m_impl->memory.zeroRam(address, size);
    }

    bool IopEmulator::isMemoryRange(uint32_t address, size_t size) const
    {
        const bool physicalSegment = address < IopMemory::RamSize;
        const bool cachedSegment = address >= 0x80000000u && address < 0x80200000u;
        const bool uncachedSegment = address >= 0xA0000000u && address < 0xA0200000u;
        if (!physicalSegment && !cachedSegment && !uncachedSegment)
            return false;
        const uint32_t physical = IopMemory::physicalAddress(address);
        return physical <= IopMemory::RamSize && size <= IopMemory::RamSize - physical;
    }

    uint64_t IopEmulator::cycles() const noexcept
    {
        return m_impl->totalCycles;
    }

    uint64_t IopEmulator::instructions() const noexcept
    {
        return m_impl->totalInstructions;
    }

    uint32_t IopEmulator::loadedModuleCount() const noexcept
    {
        return static_cast<uint32_t>(m_impl->modules.size());
    }

    uint32_t IopEmulator::threadCount() const noexcept
    {
        return static_cast<uint32_t>(m_impl->kernel.threadCount());
    }

    uint32_t IopEmulator::rpcServerCount() const noexcept
    {
        return static_cast<uint32_t>(m_impl->rpc.serverCount());
    }

}
