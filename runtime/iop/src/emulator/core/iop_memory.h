#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

#include "ps2x_mem_5800.h" // port 5800
#include "iop_spu2.h"
#include "iop_sio2.h"

namespace ps2x::iop::detail
{
    class IopMemory
    {
    public:
        static constexpr uint32_t RamSize = 2u * 1024u * 1024u;
        static constexpr uint32_t ScratchBase = 0x1F800000u;
        static constexpr uint32_t ScratchSize = 0x400u;
        static constexpr uint32_t HardwareBase = 0x1F801000u;
        static constexpr uint32_t HardwareEnd = 0x1F900000u;
        static constexpr uint32_t Spu2Base = 0x1F900000u;
        static constexpr uint32_t Spu2End = 0x1FA00000u;
        static constexpr uint32_t SifBase = 0x1D000000u;
        static constexpr uint32_t SifEnd = 0x1D001000u;
        static constexpr uint32_t HeapBase = 0x00070000u;   // sho 0034/0035: was 0x120000 (the modules end near 0x6C000)
        static constexpr uint32_t HeapLimit = 0x001F0000u;

        struct Allocation
        {
            uint32_t address = 0;
            uint32_t size = 0;
        };

        struct DmaStart
        {
            int irq = 0;
            uint64_t delayCycles = 0;
        };

        // SPU2 IRQ (address-hit interrupt). Voice playback isn't emulated, so a core whose IRQ is enabled
        // (ATTR bit 6) gets its interrupt some time after it was enabled, as if playback reached IRQA.
        // takeSpuIrqArm(): cores whose IRQ was just enabled (bit 0 = core 0, bit 1 = core 1).
        // raiseSpuIrq(core): sets that core's IRQINFO flag if its IRQ is still enabled; true if raised.
        [[nodiscard]] uint32_t takeSpuIrqArm() noexcept;
        [[nodiscard]] bool raiseSpuIrq(int core);

        IopMemory();

        void reset();

        [[nodiscard]] uint8_t read8(uint32_t address) const;
        [[nodiscard]] uint16_t read16(uint32_t address) const;
        [[nodiscard]] uint32_t read32(uint32_t address) const;
        void write8(uint32_t address, uint8_t value);
        void write16(uint32_t address, uint16_t value);
        void write32(uint32_t address, uint32_t value);

        [[nodiscard]] bool readRam(uint32_t address, void *destination, size_t size) const;
        [[nodiscard]] bool writeRam(uint32_t address, const void *source, size_t size);
        [[nodiscard]] bool zeroRam(uint32_t address, size_t size);
        [[nodiscard]] bool ownsRamRange(uint32_t address, size_t size) const;
        // port 5803: RAM [address, address + size) to read a disc's sectors straight into (nullptr when not all RAM);
        // ramWritten5803 afterwards does what writeRam does after its copy (changed, owned, the SPU2's log)
        [[nodiscard]] uint8_t *ramSpan5803(uint32_t address, size_t size) noexcept;
        void ramWritten5803(uint32_t address, size_t size);
        [[nodiscard]] bool isHardwareAddress(uint32_t address) const;
        [[nodiscard]] std::string readString(uint32_t address, size_t limit = 1024u) const;

        [[nodiscard]] uint32_t allocate(uint32_t size, uint32_t alignment = 16u, std::optional<uint32_t> fixed = std::nullopt);
        [[nodiscard]] bool freeAllocation(uint32_t address);
        [[nodiscard]] uint32_t maxFreeMemory() const;
        [[nodiscard]] uint32_t totalFreeMemory() const;
        [[nodiscard]] std::vector<std::string> describeAllocations() const;
        [[nodiscard]] bool allocationFailed() const noexcept { return m_allocFailed; }
        [[nodiscard]] std::optional<Allocation> allocationContaining(uint32_t address) const;

        [[nodiscard]] uint32_t interruptStatus() const noexcept { return m_interruptStatus; }
        [[nodiscard]] uint32_t interruptMask() const noexcept { return m_interruptMask; }
        [[nodiscard]] uint32_t interruptControl() const noexcept { return m_interruptControl; }
        void setInterruptStatus(uint32_t value) noexcept { m_interruptStatus = value; ++m_changeGen; }
        void setInterruptMask(uint32_t value) noexcept { m_interruptMask = value; ++m_changeGen; }
        void setInterruptControl(uint32_t value) noexcept { m_interruptControl = value & 1u; ++m_changeGen; }
        // Idle-loop detection (a thread whose loop sees the same memory and registers every pass is only
        // waiting). changeGeneration() changes when memory is written from outside the IOP's own stores (EE
        // transfers, loaders) and on every hardware/interrupt-state access; guest stores to RAM/scratchpad go
        // to a journal of each word's value before its first store since journalReset().
        [[nodiscard]] uint64_t changeGeneration() const noexcept { return m_changeGen; }
        [[nodiscard]] uint64_t *changeGenerationCounter() noexcept { return &m_changeGen; }
        void journalReset() noexcept
        {
            ++m_journalResets; // port 4808
            m_journalCount = 0u;
            m_journalOverflow = false;
            if (++m_journalEpoch == 0u)
            {
                m_journal.fill(JournalEntry{});
                m_journalEpoch = 1u;
            }
        }
        [[nodiscard]] bool journalUnchanged() const noexcept;
        // sho-decomp-clean port 4808: how many times the journal was reset (same count = it covers every store since)
        [[nodiscard]] uint64_t journalResets() const noexcept { return m_journalResets; }
        // sho-decomp-clean port 4812: reads of hardware registers (SPU2, timers, DMA, ...). Their values move with
        // time (a voice's play position, an AutoDMA's progress) without any store, so a loop that reads them isn't
        // idle even when nothing in memory changes.
        [[nodiscard]] uint64_t hardwareReads() const noexcept { return m_hardwareReads; }

        [[nodiscard]] std::optional<DmaStart> takeDmaStart() noexcept;

        // the SPU2 (sho patch 0030); off with PS2X_SPU2=0 (then only the IRQ stand-in from 0004 remains)
        [[nodiscard]] Spu2 &spu2() noexcept { return m_spu2; }
        // the SIO2 and the memory card behind it (sho patch 0058)
        [[nodiscard]] Sio2 &sio2() noexcept { return m_sio2; }
        // the IOP's cycle counter (for devices that need the time: the SPU2, CD read timing)
        void setClock(const uint64_t *clock) noexcept { m_clock = clock; }
        [[nodiscard]] uint64_t now() const noexcept { return m_clock ? *m_clock : 0u; }
        [[nodiscard]] bool spu2Emulated() const noexcept { return m_spu2On; }
        [[nodiscard]] std::span<const uint8_t> ram() const noexcept { return m_ram; }

        [[nodiscard]] static uint32_t physicalAddress(uint32_t address) noexcept;

    private:
        [[nodiscard]] uint32_t readHardware32(uint32_t address) const;
        void writeHardware32(uint32_t address, uint32_t value);
        void markOwned(uint32_t address, size_t size);
        void journal(uint32_t phys) noexcept;
        [[nodiscard]] uint32_t peekWord(uint32_t alignedPhys) const noexcept;
        struct JournalEntry
        {
            uint32_t word = 0u;
            uint32_t before = 0u;
            uint32_t epoch = 0u;
        };
        std::array<JournalEntry, 256> m_journal{};
        std::array<uint8_t, 96> m_journalUsed{};
        uint32_t m_journalEpoch = 1u;
        uint64_t m_journalResets = 0u; // port 4808
        mutable uint64_t m_hardwareReads = 0u; // port 4812
        uint32_t m_journalCount = 0u;
        bool m_journalOverflow = false;

        std::vector<uint8_t> m_ram;
        // port 5802: one bit a RAM byte (256 KB), not one byte (2 MB), unless PS2X_5802_OFF=1; set before m_owned
        bool m_ownBits5802 = ownBits5802();
        std::vector<uint8_t> m_owned;
        Ps2xMemTracked5900 m_mem5800{PS2X_MEM_DISC_IOP}; // port 5800: the owned map (the RAM itself is port 5900's "PS2")
        static bool ownBits5802();
        void setOwned5802(uint32_t address, size_t size, bool owned);
        [[nodiscard]] bool allOwned5802(uint32_t address, size_t size) const;
        std::vector<uint8_t> m_scratch;
        std::unordered_map<uint32_t, uint32_t> m_hardware;
        std::vector<Allocation> m_allocations;
        uint32_t m_heapCursor = HeapBase;
        uint32_t m_interruptStatus = 0;
        uint32_t m_interruptMask = 0;
        uint32_t m_interruptControl = 1;
        std::optional<DmaStart> m_dmaStart;
        uint32_t m_spuIrqArm = 0;
        bool m_spuIrqEnabled[2] = {false, false};
        uint64_t m_changeGen = 0;
        bool m_allocFailed = false;
        mutable Spu2 m_spu2;
        mutable Sio2 m_sio2; // reading its FIFO register takes a byte out
        const uint64_t *m_clock = nullptr;
        bool m_spu2On = true;
        [[nodiscard]] bool isSpu2Register(uint32_t phys) const noexcept { return m_spu2On && phys >= Spu2Base && phys < Spu2Base + 0x800u; }
    };
}
