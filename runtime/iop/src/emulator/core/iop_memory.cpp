#include "iop_memory.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace ps2x::iop::detail
{
    namespace
    {
        constexpr uint32_t kDmaSpu0Chcr = 0x1F8010C8u;
        constexpr uint32_t kDmaSpu1Chcr = 0x1F801508u;
        constexpr uint32_t kDmaStart = 1u << 24u;
        constexpr int kDmaSpu0Irq = 0x24;
        // SPU2: core ATTR registers (16-bit, at 0x1F90019A / 0x1F90059A: the upper halves of these words),
        // bit 6 = IRQ enable; IRQINFO (16-bit at 0x1F9007C2), bit 2 = core 0 IRQ, bit 3 = core 1
        constexpr uint32_t kSpu2Core0AttrWord = 0x1F900198u;
        constexpr uint32_t kSpu2Core1AttrWord = 0x1F900598u;
        constexpr uint32_t kSpu2AttrIrqEnable = 0x40u;
        constexpr uint32_t kSpu2IrqInfoWord = 0x1F9007C0u;
        constexpr uint32_t kSpu2IrqInfoCore0 = 0x4u;
        constexpr int kDmaSpu1Irq = 0x28;

        uint32_t alignUp(uint32_t value, uint32_t alignment)
        {
            return (value + alignment - 1u) & ~(alignment - 1u);
        }
    }

    IopMemory::IopMemory()
        : m_ram(RamSize), m_owned(m_ownBits5802 ? RamSize / 8u : RamSize), m_scratch(ScratchSize)
    {
        if (const char *env = std::getenv("PS2X_SPU2"))
            m_spu2On = std::atoi(env) != 0;
        m_mem5800.set(static_cast<int64_t>(m_owned.capacity())); // port 5800
        reset();
    }

    void IopMemory::reset()
    {
        std::fill(m_ram.begin(), m_ram.end(), uint8_t{0});
        std::fill(m_owned.begin(), m_owned.end(), uint8_t{0});
        std::fill(m_scratch.begin(), m_scratch.end(), uint8_t{0});
        m_hardware.clear();
        m_allocations.clear();
        m_allocFailed = false;
        m_heapCursor = HeapBase;
        m_interruptStatus = 0;
        m_interruptMask = 0;
        m_interruptControl = 1;
        m_dmaStart.reset();
        m_spu2.reset();
        ++m_changeGen;
    }

    uint32_t IopMemory::physicalAddress(uint32_t address) noexcept
    {
        return address & 0x1FFFFFFFu;
    }

    uint8_t IopMemory::read8(uint32_t address) const
    {
        const uint32_t phys = physicalAddress(address);
        if (phys < RamSize)
            return m_ram[phys];
        if (phys >= ScratchBase && phys < ScratchBase + ScratchSize)
            return m_scratch[phys - ScratchBase];
        ++m_hardwareReads; // port 4812
        if (isSpu2Register(phys))
            return static_cast<uint8_t>(m_spu2.read16((phys - Spu2Base) & ~1u) >> ((phys & 1u) * 8u));
        const uint32_t value = readHardware32(phys & ~3u);
        return static_cast<uint8_t>(value >> ((phys & 3u) * 8u));
    }

    uint16_t IopMemory::read16(uint32_t address) const
    {
        const uint32_t phys = physicalAddress(address);
        if (phys + 1u < RamSize)
        {
            uint16_t value;
            std::memcpy(&value, m_ram.data() + phys, sizeof(value));
            return value;
        }
        if ((phys & 1u) == 0u && isSpu2Register(phys))
        {
            ++m_hardwareReads; // port 4812
            return m_spu2.read16(phys - Spu2Base);
        }
        return static_cast<uint16_t>(read8(address) | (static_cast<uint16_t>(read8(address + 1u)) << 8u));
    }

    uint32_t IopMemory::read32(uint32_t address) const
    {
        const uint32_t phys = physicalAddress(address);
        if ((phys & 3u) == 0u && phys + 3u < RamSize)
        {
            uint32_t value;
            std::memcpy(&value, m_ram.data() + phys, sizeof(value));
            return value;
        }
        if ((phys & 3u) == 0u && phys >= ScratchBase && phys + 3u < ScratchBase + ScratchSize)
        {
            uint32_t value;
            std::memcpy(&value, m_scratch.data() + (phys - ScratchBase), sizeof(value));
            return value;
        }
        if ((phys & 3u) == 0u && isSpu2Register(phys))
        {
            ++m_hardwareReads; // port 4812
            return static_cast<uint32_t>(m_spu2.read16(phys - Spu2Base)) | (static_cast<uint32_t>(m_spu2.read16(phys - Spu2Base + 2u)) << 16);
        }
        if ((phys & 3u) == 0u && isHardwareAddress(phys))
        {
            ++m_hardwareReads; // port 4812
            return readHardware32(phys);
        }

        return static_cast<uint32_t>(read8(address)) |
               (static_cast<uint32_t>(read8(address + 1u)) << 8u) |
               (static_cast<uint32_t>(read8(address + 2u)) << 16u) |
               (static_cast<uint32_t>(read8(address + 3u)) << 24u);
    }

    void IopMemory::write8(uint32_t address, uint8_t value)
    {
        const uint32_t phys = physicalAddress(address);
        if (phys < RamSize)
        {
            journal(phys);
            m_ram[phys] = value;
            markOwned(phys, sizeof(value));
            return;
        }
        if (phys >= ScratchBase && phys < ScratchBase + ScratchSize)
        {
            journal(phys);
            m_scratch[phys - ScratchBase] = value;
            return;
        }
        if (isSpu2Register(phys))
        {
            const uint32_t half = (phys - Spu2Base) & ~1u;
            const uint32_t sh = (phys & 1u) * 8u;
            m_spu2.write16(half, static_cast<uint16_t>((m_spu2.read16(half) & ~(0xFFu << sh)) | (static_cast<uint32_t>(value) << sh)));
            ++m_changeGen;
            return;
        }
        const uint32_t aligned = phys & ~3u;
        uint32_t current = readHardware32(aligned);
        const uint32_t shift = (phys & 3u) * 8u;
        current = (current & ~(0xFFu << shift)) | (static_cast<uint32_t>(value) << shift);
        writeHardware32(aligned, current);
    }

    void IopMemory::write16(uint32_t address, uint16_t value)
    {
        const uint32_t phys = physicalAddress(address);
        if (phys + 1u < RamSize)
        {
            journal(phys);
            if ((phys & 3u) == 3u) // an unaligned halfword can straddle two words
                journal(phys + 1u);
            std::memcpy(m_ram.data() + phys, &value, sizeof(value));
            markOwned(phys, sizeof(value));
            return;
        }
        if ((phys & 1u) == 0u && isSpu2Register(phys))
        {
            m_spu2.write16(phys - Spu2Base, value);
            ++m_changeGen;
            return;
        }
        write8(address, static_cast<uint8_t>(value));
        write8(address + 1u, static_cast<uint8_t>(value >> 8u));
    }

    void IopMemory::write32(uint32_t address, uint32_t value)
    {
        const uint32_t phys = physicalAddress(address);
        if ((phys & 3u) == 0u && phys + 3u < RamSize)
        {
            journal(phys);
            std::memcpy(m_ram.data() + phys, &value, sizeof(value));
            markOwned(phys, sizeof(value));
            return;
        }
        if ((phys & 3u) == 0u && phys >= ScratchBase && phys + 3u < ScratchBase + ScratchSize)
        {
            journal(phys);
            std::memcpy(m_scratch.data() + (phys - ScratchBase), &value, sizeof(value));
            return;
        }
        if ((phys & 3u) == 0u && isSpu2Register(phys))
        {
            m_spu2.write16(phys - Spu2Base, static_cast<uint16_t>(value));
            m_spu2.write16(phys - Spu2Base + 2u, static_cast<uint16_t>(value >> 16));
            ++m_changeGen;
            return;
        }
        if ((phys & 3u) == 0u)
        {
            writeHardware32(phys, value);
            return;
        }
        write8(address, static_cast<uint8_t>(value));
        write8(address + 1u, static_cast<uint8_t>(value >> 8u));
        write8(address + 2u, static_cast<uint8_t>(value >> 16u));
        write8(address + 3u, static_cast<uint8_t>(value >> 24u));
    }

    uint32_t IopMemory::peekWord(uint32_t alignedPhys) const noexcept
    {
        uint32_t value = 0u;
        if (alignedPhys + 3u < RamSize)
            std::memcpy(&value, m_ram.data() + alignedPhys, sizeof(value));
        else if (alignedPhys >= ScratchBase && alignedPhys + 3u < ScratchBase + ScratchSize)
            std::memcpy(&value, m_scratch.data() + (alignedPhys - ScratchBase), sizeof(value));
        return value;
    }

    void IopMemory::journal(uint32_t phys) noexcept
    {
        if (m_journalOverflow)
            return; // a loop that stores this much isn't idle; nothing more to track until the next reset
        const uint32_t word = phys & ~3u;
        uint32_t slot = (word * 2654435761u) >> 24u; // 256 slots
        for (uint32_t probe = 0; probe < 8u; ++probe, slot = (slot + 1u) & 255u)
        {
            JournalEntry &e = m_journal[slot];
            if (e.epoch == m_journalEpoch)
            {
                if (e.word == word)
                    return; // the value from before the first store is the one that counts
                continue;
            }
            if (m_journalCount == m_journalUsed.size())
                break;
            e = JournalEntry{word, peekWord(word), m_journalEpoch};
            m_journalUsed[m_journalCount++] = static_cast<uint8_t>(slot);
            return;
        }
        m_journalOverflow = true;
    }

    bool IopMemory::journalUnchanged() const noexcept
    {
        if (m_journalOverflow)
            return false;
        for (uint32_t i = 0; i < m_journalCount; ++i)
        {
            const JournalEntry &e = m_journal[m_journalUsed[i]];
            if (peekWord(e.word) != e.before)
                return false;
        }
        return true;
    }

    bool IopMemory::readRam(uint32_t address, void *destination, size_t size) const
    {
        const uint32_t phys = physicalAddress(address);
        if ((!destination && size != 0u) || phys > RamSize || size > RamSize - phys)
            return false;
        if (size != 0u)
            std::memcpy(destination, m_ram.data() + phys, size);
        return true;
    }

    bool IopMemory::writeRam(uint32_t address, const void *source, size_t size)
    {
        const uint32_t phys = physicalAddress(address);
        if ((!source && size != 0u) || phys > RamSize || size > RamSize - phys)
            return false;
        ++m_changeGen;
        if (size != 0u)
        {
            std::memcpy(m_ram.data() + phys, source, size);
            markOwned(phys, size);
            if (m_spu2On)
                m_spu2.noteOutsideWrite4816(m_ram.data(), phys, static_cast<uint32_t>(size)); // port 4816 (log)
        }
        return true;
    }

    uint8_t *IopMemory::ramSpan5803(uint32_t address, size_t size) noexcept
    {
        const uint32_t phys = physicalAddress(address);
        if (phys > RamSize || size > RamSize - phys)
            return nullptr;
        return m_ram.data() + phys;
    }

    void IopMemory::ramWritten5803(uint32_t address, size_t size)
    {
        const uint32_t phys = physicalAddress(address);
        if (phys > RamSize || size > RamSize - phys)
            return;
        ++m_changeGen;
        if (size != 0u)
        {
            markOwned(phys, size);
            if (m_spu2On)
                m_spu2.noteOutsideWrite4816(m_ram.data(), phys, static_cast<uint32_t>(size)); // port 4816 (log)
        }
    }

    bool IopMemory::zeroRam(uint32_t address, size_t size)
    {
        const uint32_t phys = physicalAddress(address);
        if (phys > RamSize || size > RamSize - phys)
            return false;
        ++m_changeGen;
        if (size != 0u)
        {
            std::memset(m_ram.data() + phys, 0, size);
            markOwned(phys, size);
        }
        return true;
    }

    bool IopMemory::ownsRamRange(uint32_t address, size_t size) const
    {
        const uint32_t phys = physicalAddress(address);
        if (phys > RamSize || size > RamSize - phys)
            return false;
        return allOwned5802(phys, size);
    }

    // port 5802: which RAM bytes have been written, one bit each (byte a: bit a & 7 of m_owned[a >> 3]); or one byte
    // each as before with PS2X_5802_OFF=1. The same answers either way.
    bool IopMemory::ownBits5802()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_5802_OFF");
            const bool off = e && *e == '1';
            std::fprintf(stderr, "[iop] port 5802: written-RAM map %s\n", off ? "one byte a byte (2 MB), PS2X_5802_OFF=1" : "one bit a byte (256 KB)");
            return !off;
        }();
        return on;
    }

    void IopMemory::setOwned5802(uint32_t address, size_t size, bool owned)
    {
        if (!m_ownBits5802)
        {
            std::fill(m_owned.begin() + address, m_owned.begin() + address + size, static_cast<uint8_t>(owned ? 1u : 0u));
            return;
        }
        uint8_t *const bits = m_owned.data();
        if ((address & 7u) + size <= 8u) // (every CPU store: 1, 2 or 4 bytes, one map byte: one OR, as fast as the byte map)
        {
            const uint8_t mask = static_cast<uint8_t>(((1u << size) - 1u) << (address & 7u));
            bits[address >> 3] = owned ? static_cast<uint8_t>(bits[address >> 3] | mask) : static_cast<uint8_t>(bits[address >> 3] & ~mask);
            return;
        }
        size_t i = address;
        const size_t end = static_cast<size_t>(address) + size;
        for (; i < end && (i & 7u); ++i)
            bits[i >> 3] = owned ? static_cast<uint8_t>(bits[i >> 3] | (1u << (i & 7u))) : static_cast<uint8_t>(bits[i >> 3] & ~(1u << (i & 7u)));
        if (i < end && (end >> 3) > (i >> 3))
        {
            std::memset(bits + (i >> 3), owned ? 0xFF : 0x00, (end >> 3) - (i >> 3));
            i = end & ~static_cast<size_t>(7u);
        }
        for (; i < end; ++i)
            bits[i >> 3] = owned ? static_cast<uint8_t>(bits[i >> 3] | (1u << (i & 7u))) : static_cast<uint8_t>(bits[i >> 3] & ~(1u << (i & 7u)));
    }

    bool IopMemory::allOwned5802(uint32_t address, size_t size) const
    {
        if (!m_ownBits5802)
            return std::all_of(m_owned.begin() + address, m_owned.begin() + address + size,
                               [](uint8_t value)
                               { return value != 0u; });
        const uint8_t *const bits = m_owned.data();
        size_t i = address;
        const size_t end = static_cast<size_t>(address) + size;
        for (; i < end && (i & 7u); ++i)
            if (!(bits[i >> 3] & (1u << (i & 7u))))
                return false;
        if (i < end && (end >> 3) > (i >> 3))
        {
            for (size_t b = i >> 3; b < (end >> 3); ++b)
                if (bits[b] != 0xFFu)
                    return false;
            i = end & ~static_cast<size_t>(7u);
        }
        for (; i < end; ++i)
            if (!(bits[i >> 3] & (1u << (i & 7u))))
                return false;
        return true;
    }

    void IopMemory::markOwned(uint32_t address, size_t size)
    {
        if (address > RamSize || size > RamSize - address)
            return;
        setOwned5802(address, size, true); // port 5802
    }

    bool IopMemory::isHardwareAddress(uint32_t address) const
    {
        const uint32_t phys = physicalAddress(address);
        return (phys >= HardwareBase && phys < HardwareEnd) ||
               (phys >= Spu2Base && phys < Spu2End) ||
               (phys >= SifBase && phys < SifEnd);
    }

    uint32_t IopMemory::readHardware32(uint32_t address) const
    {
        if (Sio2::owns(address)) // sho patch 0058
            return m_sio2.read(address);
        if (m_spu2On && (address == kDmaSpu0Chcr - 8u || address == kDmaSpu1Chcr - 8u)) // port 4814
        {
            static const bool s_off = [] { const char *e = std::getenv("PS2X_4814_OFF"); return e && *e == '1'; }();
            uint32_t reached = 0;
            const int core4820 = address == kDmaSpu1Chcr - 8u ? 1 : 0;
            if (!s_off && m_spu2.admaReached(core4820, m_ram.data(), reached))
            {
                m_spu2.notePositionAsked4820(core4820, reached); // port 4820 (log)
                return reached;
            }
        }
        const auto value = m_hardware.find(address);
        if (value != m_hardware.end())
            return value->second;
        switch (address)
        {
        case 0x1F801070u:
            return m_interruptStatus;
        case 0x1F801074u:
            return m_interruptMask;
        case 0x1F801078u:
            return m_interruptControl;
        default:
            return 0u;
        }
    }

    void IopMemory::writeHardware32(uint32_t address, uint32_t value)
    {
        ++m_changeGen;
        if (Sio2::owns(address)) // sho patch 0058: the SIO2; starting a transfer ends with its interrupt
        {
            if (const auto delay = m_sio2.write(address, value, m_ram.data(), RamSize))
            {
                m_dmaStart = DmaStart{Sio2::kIrq, *delay};
                const auto out = m_sio2.lastDmaOut();
                if (out.second)
                    markOwned(out.first, std::min<uint32_t>(out.second, RamSize - std::min(out.first, RamSize)));
            }
            return;
        }
        switch (address)
        {
        case 0x1F801070u:
            m_interruptStatus &= value;
            return;
        case 0x1F801074u:
            m_interruptMask = value;
            return;
        case 0x1F801078u:
            m_interruptControl = value & 1u;
            return;
        default:
            break;
        }

        m_hardware[address] = value;
        if (address == kSpu2Core0AttrWord || address == kSpu2Core1AttrWord)
        {
            const int core = address == kSpu2Core1AttrWord ? 1 : 0;
            const bool enabled = ((value >> 16u) & kSpu2AttrIrqEnable) != 0u;
            if (enabled && !m_spuIrqEnabled[core])
                m_spuIrqArm |= 1u << core;
            if (!enabled)
            {
                // the flag in IRQINFO clears with the enable bit (how the IRQ is acknowledged)
                m_hardware[kSpu2IrqInfoWord] &= ~(kSpu2IrqInfoCore0 << (16u + static_cast<uint32_t>(core)));
            }
            m_spuIrqEnabled[core] = enabled;
            return;
        }
        if ((address != kDmaSpu0Chcr && address != kDmaSpu1Chcr) || (value & kDmaStart) == 0u)
            return;

        const bool secondCore = address == kDmaSpu1Chcr;
        m_hardware[address] = value & ~kDmaStart;

        if (m_spu2On)
        {
            // the transfer itself: IOP RAM at MADR <-> sound RAM at the core's TSA (or the AutoDMA input)
            // port 4814: the address the guest wrote, not where a running AutoDMA has reached (port 4814 makes
            // MADR reads follow the sound; reading that here started the next half at the old half's last block)
            uint32_t written = 0u;
            if (const auto stored = m_hardware.find(address - 8u); stored != m_hardware.end())
                written = stored->second;
            const uint32_t madr = written & 0x1FFFFCu;
            const uint32_t bcr = readHardware32(address - 4u);
            const uint32_t words = std::max<uint32_t>(bcr & 0xFFFFu, 1u) * std::max<uint32_t>(bcr >> 16u, 1u);
            const uint32_t bytes = std::min<uint32_t>(words * 4u, RamSize - madr);
            uint64_t delay;
            if (value & 1u)
                delay = m_spu2.dmaToSpu(secondCore ? 1 : 0, m_ram.data() + madr, bytes);
            else
            {
                delay = m_spu2.dmaFromSpu(secondCore ? 1 : 0, m_ram.data() + madr, bytes);
                markOwned(madr, bytes);
            }
            m_dmaStart = DmaStart{secondCore ? kDmaSpu1Irq : kDmaSpu0Irq, delay};
            return;
        }

        const uint32_t statusAddress = 0x1F900344u + (secondCore ? 0x400u : 0u);
        const uint32_t alignedStatus = statusAddress & ~3u;
        const uint32_t shift = (statusAddress & 2u) * 8u;
        uint32_t status = 0u;
        if (const auto current = m_hardware.find(alignedStatus); current != m_hardware.end())
            status = current->second;
        status |= 0x80u << shift;
        m_hardware[alignedStatus] = status;

        const uint32_t blockControlAddress = address - sizeof(uint32_t);
        uint32_t blockControl = 0u;
        if (const auto current = m_hardware.find(blockControlAddress); current != m_hardware.end())
            blockControl = current->second;
        const uint32_t wordsPerBlock = std::max<uint32_t>(blockControl & 0xFFFFu, 1u);
        const uint32_t blockCount = std::max<uint32_t>(blockControl >> 16u, 1u);
        const uint64_t transferWords = static_cast<uint64_t>(wordsPerBlock) * blockCount;
        m_dmaStart = DmaStart{
            secondCore ? kDmaSpu1Irq : kDmaSpu0Irq,
            std::max<uint64_t>(transferWords * 2u, 64u),
        };
    }

    uint32_t IopMemory::takeSpuIrqArm() noexcept
    {
        const uint32_t armed = m_spuIrqArm;
        m_spuIrqArm = 0;
        return armed;
    }

    bool IopMemory::raiseSpuIrq(int core)
    {
        if (core < 0 || core > 1 || !m_spuIrqEnabled[core])
            return false;
        m_hardware[kSpu2IrqInfoWord] |= kSpu2IrqInfoCore0 << (16u + static_cast<uint32_t>(core));
        return true;
    }

    std::optional<IopMemory::DmaStart> IopMemory::takeDmaStart() noexcept
    {
        std::optional<DmaStart> result = m_dmaStart;
        m_dmaStart.reset();
        return result;
    }

    uint32_t IopMemory::allocate(uint32_t size, uint32_t alignment, std::optional<uint32_t> fixed)
    {
        size = alignUp(std::max(size, 1u), 16u);
        alignment = std::max<uint32_t>(alignment, 4u);
        if (fixed)
        {
            const uint32_t address = *fixed;
            if (address < HeapBase || address + size > HeapLimit)
                return 0u;
            for (const auto &block : m_allocations)
                if (address < block.address + block.size && block.address < address + size)
                    return 0u;
            m_allocations.push_back({address, size});
            markOwned(address, size);
            return address;
        }

        // First fit from the bottom of the heap (sho patch 0034: PS2Recomp started every search at the
        // high-water mark, so memory that was freed was never handed out again and the heap ran out; RWA frees
        // and allocates its stream buffers each time a music stream starts)
        std::sort(m_allocations.begin(), m_allocations.end(),
                  [](const Allocation &x, const Allocation &y) { return x.address < y.address; });
        uint32_t candidate = alignUp(HeapBase, alignment);
        bool found = false;
        for (const auto &block : m_allocations)
        {
            if (block.address + block.size <= candidate)
                continue;
            if (block.address >= candidate && block.address - candidate >= size)
            {
                found = true;
                break;
            }
            candidate = std::max(candidate, alignUp(block.address + block.size, alignment));
        }
        if (!found && (candidate > HeapLimit || size > HeapLimit - candidate))
        {
            m_allocFailed = true;
            return 0u;
        }
        m_allocations.push_back({candidate, size});
        markOwned(candidate, size);
        m_heapCursor = std::max(m_heapCursor, candidate + size);
        return candidate;
    }

    bool IopMemory::freeAllocation(uint32_t address)
    {
        const auto block = std::find_if(m_allocations.begin(), m_allocations.end(),
                                        [&](const Allocation &candidate)
                                        { return candidate.address == address; });
        if (block == m_allocations.end())
            return false;
        if (block->address <= RamSize && block->size <= RamSize - block->address) // (port 5802: as the fill's range)
            setOwned5802(block->address, block->size, false);
        m_allocations.erase(block);
        return true;
    }

    uint32_t IopMemory::maxFreeMemory() const
    {
        // the largest free block
        std::vector<Allocation> sorted = m_allocations;
        std::sort(sorted.begin(), sorted.end(), [](const Allocation &x, const Allocation &y) { return x.address < y.address; });
        uint32_t cursor = HeapBase, best = 0u;
        for (const auto &block : sorted)
        {
            if (block.address > cursor)
                best = std::max(best, block.address - cursor);
            cursor = std::max(cursor, block.address + block.size);
        }
        if (HeapLimit > cursor)
            best = std::max(best, HeapLimit - cursor);
        return best;
    }

    std::vector<std::string> IopMemory::describeAllocations() const
    {
        std::vector<Allocation> sorted = m_allocations;
        std::sort(sorted.begin(), sorted.end(), [](const Allocation &x, const Allocation &y) { return x.address < y.address; });
        std::vector<std::string> lines;
        char line[64];
        for (const auto &block : sorted)
        {
            std::snprintf(line, sizeof line, "alloc 0x%06x size 0x%x (%u)", block.address, block.size, block.size);
            lines.emplace_back(line);
        }
        return lines;
    }

    uint32_t IopMemory::totalFreeMemory() const
    {
        uint32_t used = 0u;
        for (const auto &block : m_allocations)
            if (block.address >= HeapBase && block.address < HeapLimit)
                used += block.size;
        return HeapLimit - HeapBase > used ? HeapLimit - HeapBase - used : 0u;
    }

    std::optional<IopMemory::Allocation> IopMemory::allocationContaining(uint32_t address) const
    {
        const auto block = std::find_if(m_allocations.begin(), m_allocations.end(),
                                        [&](const Allocation &candidate)
                                        {
                                            return address >= candidate.address &&
                                                   address < candidate.address + candidate.size;
                                        });
        if (block == m_allocations.end())
            return std::nullopt;
        return *block;
    }

    std::string IopMemory::readString(uint32_t address, size_t limit) const
    {
        std::string result;
        result.reserve(std::min<size_t>(limit, 64u));
        for (size_t i = 0; i < limit; ++i)
        {
            const char ch = static_cast<char>(read8(address + static_cast<uint32_t>(i)));
            if (ch == '\0')
                break;
            result.push_back(ch);
        }
        return result;
    }
}
