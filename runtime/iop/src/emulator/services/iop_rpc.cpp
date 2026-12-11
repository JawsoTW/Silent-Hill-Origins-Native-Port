#include "iop_rpc.h"

#include "../core/iop_cpu.h"
#include "../core/iop_kernel.h"
#include "../core/iop_memory.h"
#include "ps2x/iop/iop_host.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <vector>

namespace
{
    // port 5800: a buffer that lives for one call, in port 5900's RAM counter (disc+IOP) while it lives
    struct IopTempCount5800
    {
        int64_t n;
        explicit IopTempCount5800(size_t bytes) : n(static_cast<int64_t>(bytes)) { ps2xMemAdd5900(PS2X_MEM_DISC_IOP, n); }
        ~IopTempCount5800() { ps2xMemSub5900(PS2X_MEM_DISC_IOP, n); }
    };

    // port 5804: the SIF DMA copies (IOP RAM to EE RAM and back) go through buffers kept for the next call (one per
    // kind of copy and host thread, each as big as the biggest copy up to 256 KB), not a new zero-filled buffer for
    // every call. A bigger one gets a buffer of its own for that call, as before; one over 2 MB (refused by the callers
    // anyway) gets none. PS2X_5804_OFF=1: a new buffer every call, as before.
    uint8_t *sifBuffer5804(int kind, size_t n, std::vector<uint8_t> &oneOff)
    {
        constexpr size_t kKeep = 256u << 10, kMax = 2u << 20;
        static const bool reuse = [] { const char *e = std::getenv("PS2X_5804_OFF"); return !(e && *e == '1'); }();
        if (n > kMax)
            return nullptr;
        if (!reuse || n > kKeep)
        {
            oneOff.assign(n, 0u);
            return oneOff.data();
        }
        thread_local std::vector<uint8_t> kept[3];
        thread_local Ps2xMemTracked5900 mem(PS2X_MEM_DISC_IOP); // (port 5900's RAM counter: disc+IOP)
        std::vector<uint8_t> &b = kept[kind];
        if (b.size() < n)
        {
            b.resize(n);
            mem.set(static_cast<int64_t>(kept[0].capacity() + kept[1].capacity() + kept[2].capacity()));
        }
        return b.data();
    }
}

namespace ps2x::iop::detail
{
    namespace
    {
        // sho patch 0098: say why an IOP sceSifSetDma failed (the module only prints "sceSifSetDma faild")
        void sifDmaFailed(const char *why, uint32_t a, uint32_t b, uint32_t c)
        {
            static int s_reports = 0;
            if (s_reports++ < 8)
                std::fprintf(stderr, "[SIF] IOP sceSifSetDma failed: %s (0x%x 0x%x 0x%x)\n", why, a, b, c);
        }
    }

    IopRpcBridge::IopRpcBridge(IopHost &host, IopMemory &memory, IopKernel &kernel) noexcept
        : m_host(host), m_memory(memory), m_kernel(kernel)
    {
    }

    void IopRpcBridge::reset()
    {
        m_servers.clear();
        m_cmdHandlers.clear();
        m_cmdHandlerTable = 0u;
        m_eeCmdPackets = 0u;
        m_eeCmdNext = 0u;
        m_nextDmaId = 1u;
        m_sifInitialized = false;
    }

    bool IopRpcBridge::dispatchSifManImport(uint16_t ordinal, IopCpuState &cpu)
    {
        const auto setV0 = [&](uint32_t value)
        {
            cpu.gpr[2] = value;
        };
        switch (ordinal)
        {
        case 4: // sceSifDma2Init
        case 5: // sceSifInit
            m_sifInitialized = true;
            setV0(0u);
            return true;
        case 7: // sceSifSetDma
        {
            constexpr uint32_t kDescriptorSize = 16u;
            constexpr uint32_t kMaxDescriptors = 32u;
            const uint32_t descriptorAddress = cpu.gpr[4];
            const uint32_t descriptorCount = cpu.gpr[5];
            if (descriptorAddress == 0u || descriptorCount == 0u || descriptorCount > kMaxDescriptors)
            {
                sifDmaFailed("bad descriptor list", descriptorAddress, descriptorCount, 0u);
                setV0(0u);
                return true;
            }

            struct PendingTransfer
            {
                uint32_t source = 0u;
                uint32_t destination = 0u;
                uint32_t size = 0u;
            };

            std::array<uint32_t, kMaxDescriptors * 4u> descriptorWords{};
            const size_t descriptorBytes = static_cast<size_t>(descriptorCount) * kDescriptorSize;
            if (!m_memory.readRam(descriptorAddress, descriptorWords.data(), descriptorBytes))
            {
                setV0(0u);
                return true;
            }

            std::array<PendingTransfer, kMaxDescriptors> pending{};
            uint32_t pendingCount = 0u;
            uint32_t largestTransfer = 0u;
            for (uint32_t i = 0u; i < descriptorCount; ++i)
            {
                const uint32_t source = descriptorWords[i * 4u + 0u];
                const uint32_t destination = descriptorWords[i * 4u + 1u];
                const int32_t signedSize = static_cast<int32_t>(descriptorWords[i * 4u + 2u]);
                if (signedSize <= 0)
                    continue;

                const uint32_t size = static_cast<uint32_t>(signedSize);
                // sho patch 0098: any IOP RAM can be sent, as on the PS2. This asked for every byte to have been
                // written before (ownsRamRange), so a buffer with a never-written gap failed -- the likely reason for
                // "dbcman: sceSifSetDma faild" (DBCMAN runs the pad and memory card ports; the card was never read or
                // written past the first 4 commands, and the save screen listed every slot as Empty). Failures that
                // remain are logged with the reason.
                if (size > 0x200000u)
                {
                    sifDmaFailed("a transfer over 2 MB", source, destination, size);
                    setV0(0u);
                    return true;
                }
                pending[pendingCount++] = {source, destination, size};
                largestTransfer = std::max(largestTransfer, size);
            }

            // IOP-side sceSifSetDma sends IOP RAM to the EE. Validate all EE
            // destinations before committing any write so a bad chain cannot
            // partially update guest memory, but maybe we could skip this check if we trust the EE-side SIF driver to validate the chain ?!
            // TODO check later
            std::vector<uint8_t> scratchOwn;
            uint8_t *const scratch = sifBuffer5804(0, largestTransfer, scratchOwn); // port 5804
            const IopTempCount5800 count5800(scratchOwn.size()); // port 5800
            for (uint32_t i = 0u; i < pendingCount; ++i)
            {
                const PendingTransfer &transfer = pending[i];
                if (!m_host.readGuest(transfer.destination, scratch, transfer.size))
                {
                    sifDmaFailed("the EE destination isn't EE RAM", transfer.source, transfer.destination, transfer.size);
                    setV0(0u);
                    return true;
                }
            }

            for (uint32_t i = 0u; i < pendingCount; ++i)
            {
                const PendingTransfer &transfer = pending[i];
                if (!m_memory.readRam(transfer.source, scratch, transfer.size))
                {
                    // not plain RAM (the scratchpad, say): byte by byte through the memory map
                    for (uint32_t k = 0u; k < transfer.size; ++k)
                        scratch[k] = m_memory.read8(transfer.source + k);
                }
                if (!m_host.writeGuest(transfer.destination, scratch, transfer.size))
                {
                    sifDmaFailed("the EE destination isn't EE RAM", transfer.source, transfer.destination, transfer.size);
                    setV0(0u);
                    return true;
                }
            }

            const uint32_t dmaId = m_nextDmaId++;
            if (m_nextDmaId == 0u || m_nextDmaId > static_cast<uint32_t>(std::numeric_limits<int32_t>::max()))
            {
                m_nextDmaId = 1u;
            }
            setV0(dmaId);
            return true;
        }
        case 8: // sceSifDmaStat
            setV0(0xFFFFFFFFu);
            return true;
        case 29: // sceSifCheckInit
            setV0(m_sifInitialized ? 1u : 0u);
            return true;
        default:
        {
            // sho patch 0098: a sifman call nothing answers returns 0; say which, once each
            static bool s_seen[64] = {};
            if (ordinal < 64u && !s_seen[ordinal])
            {
                s_seen[ordinal] = true;
                std::fprintf(stderr, "[SIF] IOP sifman call %u isn't handled: returns 0\n", ordinal);
            }
            setV0(0u);
            return true;
        }
        }
    }

    bool IopRpcBridge::deliverEeCommand(uint32_t commandId, const uint8_t *packet, uint32_t packetSize,
                                        IopGuestExecutor &executor)
    {
        constexpr uint32_t kMaxPacketSize = 112u;
        constexpr uint32_t kSlots = 32u;   // packets stay valid for a while: handlers may keep the pointer
        const auto handler = m_cmdHandlers.find(commandId);
        if (handler == m_cmdHandlers.end() || !packet || packetSize < 16u || packetSize > kMaxPacketSize)
            return false;
        if (m_eeCmdPackets == 0u)
        {
            m_eeCmdPackets = m_memory.allocate(kMaxPacketSize * kSlots, 16u);
            if (m_eeCmdPackets == 0u)
                return false;
        }
        const uint32_t address = m_eeCmdPackets + (m_eeCmdNext++ % kSlots) * kMaxPacketSize;
        if (!m_memory.writeRam(address, packet, packetSize))
            return false;
        (void)executor.executeGuestFunctionWithBudget(handler->second.function, address, handler->second.data,
                                                      0u, 0u, handler->second.gp, 200000u);
        return true;
    }

    bool IopRpcBridge::dispatchSifCmdImport(uint16_t ordinal, IopCpuState &cpu)
    {
        const auto setV0 = [&](uint32_t value)
        {
            cpu.gpr[2] = value;
        };
        switch (ordinal)
        {
        case 8: // sceSifSetCmdBuffer(table, entries): returns the previous table
        {
            const uint32_t previous = m_cmdHandlerTable;
            m_cmdHandlerTable = cpu.gpr[4];
            setV0(previous);
            return true;
        }
        case 10: // sceSifAddCmdHandler(cid, handler, data)
        {
            const uint32_t cid = cpu.gpr[4];
            CmdHandler handler;
            handler.function = cpu.gpr[5];
            handler.data = cpu.gpr[6];
            handler.gp = cpu.gpr[28];
            if (handler.function != 0u)
                m_cmdHandlers[cid] = handler;
            else
                m_cmdHandlers.erase(cid);
            setV0(0);
            return true;
        }
        case 11: // sceSifRemoveCmdHandler(cid)
            m_cmdHandlers.erase(cpu.gpr[4]);
            setV0(0);
            return true;
        case 4: // InitCmd
        case 5:
        case 6:
        case 7:
        case 9:
        case 14: // InitRpc
        case 15:
        case 16:
            setV0(0);
            return true;
        case 12: // sceSifSendCmd
        case 13: // isceSifSendCmd
        {
            constexpr uint32_t kHeaderSize = 16u;
            constexpr uint32_t kMaxPacketSize = 112u;
            const uint32_t commandId = cpu.gpr[4];
            const uint32_t packetAddress = cpu.gpr[5];
            const uint32_t packetSize = cpu.gpr[6];
            const uint32_t extraSource = cpu.gpr[7];
            const uint32_t stackPointer = cpu.gpr[29];
            const uint32_t extraDestination = m_memory.read32(stackPointer + 16u);
            const int32_t signedExtraSize = static_cast<int32_t>(m_memory.read32(stackPointer + 20u));

            // (sho patch 0098: any IOP RAM, as for sceSifSetDma -- no longer "every byte written before")
            std::array<uint8_t, kMaxPacketSize> packet{};
            if (packetAddress == 0u || packetSize < kHeaderSize || packetSize > kMaxPacketSize ||
                !m_memory.readRam(packetAddress, packet.data(), packetSize))
            {
                sifDmaFailed("sceSifSendCmd: bad packet", packetAddress, packetSize, commandId);
                setV0(0u);
                return true;
            }

            uint32_t extraSize = 0u;
            if (signedExtraSize > 0)
            {
                extraSize = static_cast<uint32_t>(signedExtraSize);
                std::vector<uint8_t> extraOwn;
                uint8_t *const extra = sifBuffer5804(1, extraSize, extraOwn); // port 5804
                const IopTempCount5800 count5800(extraOwn.size()); // port 5800
                if (extraSource == 0u || extraDestination == 0u || extraSize > 0x200000u || !extra ||
                    !m_memory.readRam(extraSource, extra, extraSize) ||
                    !m_host.writeGuest(extraDestination, extra, extraSize))
                {
                    sifDmaFailed("sceSifSendCmd: bad extra data", extraSource, extraDestination, extraSize);
                    setV0(0u);
                    return true;
                }
            }

            const uint32_t sizeWord = packetSize | (extraSize << 8u);
            std::memcpy(packet.data() + 0u, &sizeWord, sizeof(sizeWord));
            std::memcpy(packet.data() + 4u, &extraDestination, sizeof(extraDestination));
            std::memcpy(packet.data() + 8u, &commandId, sizeof(commandId));

            if (!m_host.sendSifCommand(commandId, packet.data(), packetSize))
            {
                // A command without an EE handler is still a completed DMA on  real hardware. Only malformed packets fail above.
            }

            const uint32_t dmaId = m_nextDmaId++;
            if (m_nextDmaId == 0u || m_nextDmaId > static_cast<uint32_t>(std::numeric_limits<int32_t>::max()))
                m_nextDmaId = 1u;
            setV0(dmaId);
            return true;
        }
        case 17: // sceSifRegisterRpc
        {
            RpcServer server;
            server.serverData = cpu.gpr[4];
            server.sid = cpu.gpr[5];
            server.function = cpu.gpr[6];
            server.gp = cpu.gpr[28];
            server.buffer = cpu.gpr[7];
            const uint32_t stackPointer = cpu.gpr[29];
            server.callback = m_memory.read32(stackPointer + 16u);
            server.callbackBuffer = m_memory.read32(stackPointer + 20u);
            server.queue = m_memory.read32(stackPointer + 24u);
            m_servers[server.sid] = server;
            if (server.serverData != 0u)
            {
                m_memory.write32(server.serverData + 0x20u, server.sid);
                m_memory.write32(server.serverData + 0x28u, server.function);
                m_memory.write32(server.serverData + 0x2Cu, server.buffer);
            }
            setV0(server.serverData);
            return true;
        }
        case 18:
            setV0(0);
            return true;
        case 19: // SetRpcQueue
            setV0(cpu.gpr[4]);
            return true;
        case 20:
        case 21:
            setV0(0);
            return true;
        case 22: // RpcLoop
            m_kernel.sleepCurrent(cpu);
            setV0(0);
            return true;
        case 23:
            setV0(0);
            return true;
        case 24: // RemoveRpc
        {
            const uint32_t serverData = cpu.gpr[4];
            for (auto server = m_servers.begin(); server != m_servers.end(); ++server)
            {
                if (server->second.serverData == serverData)
                {
                    m_servers.erase(server);
                    break;
                }
            }
            setV0(0);
            return true;
        }
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
            setV0(0);
            return true;
        default:
            return false;
        }
    }

    RpcResult IopRpcBridge::handleRpc(const RpcRequest &request, IopGuestExecutor &executor)
    {
        RpcResult result{};
        const auto serverIt = m_servers.find(request.sid);
        if (serverIt == m_servers.end() || serverIt->second.function == 0u)
            return result;

        RpcServer &server = serverIt->second;
        if (request.send.size != 0u && server.buffer != 0u)
        {
            const uint32_t copySize = std::min<uint32_t>(request.send.size, IopMemory::RamSize - std::min(server.buffer, IopMemory::RamSize));
            if (copySize != 0u)
            {
                std::vector<uint8_t> payloadOwn;
                uint8_t *const payload = sifBuffer5804(2, copySize, payloadOwn); // port 5804
                const IopTempCount5800 count5800(payloadOwn.size()); // port 5800
                if (payload && m_host.readGuest(request.send.address, payload, copySize))
                    (void)m_memory.writeRam(server.buffer, payload, copySize);
            }
        }

        // sho patch 0103: DBCMAN's device-data server (0x8000131C: the memory card driver MC2_D and the pad
        // driver behind it) waits for the SIO2 manager's thread to do each transfer, so it runs as a call that
        // may wait (IopEmulator::runCallThatMayWait). PS2X_IOP_RPC_WAIT=all: every RPC server; 0: none.
        static const int s_waitMode = []
        {
            const char *e = std::getenv("PS2X_IOP_RPC_WAIT");
            if (e && e[0] == '0')
                return 0;
            if (e && (e[0] == 'a' || e[0] == 'A'))
                return 2;
            return 1;
        }();
        const bool mayWait = s_waitMode == 2 || (s_waitMode == 1 && request.sid == 0x8000131Cu);
        uint32_t returnPointer = mayWait
                                     ? executor.executeGuestFunctionThatMayWait(server.function, request.function,
                                                                                server.buffer, request.send.size, 0u,
                                                                                server.gp)
                                     : executor.executeGuestFunction(server.function,
                                                                     request.function,
                                                                     server.buffer,
                                                                     request.send.size,
                                                                     0u,
                                                                     server.gp);
        if (returnPointer == 0u)
            returnPointer = server.buffer;
        if (request.receive.address != 0u && request.receive.size != 0u && returnPointer != 0u)
        {
            const uint32_t physical = IopMemory::physicalAddress(returnPointer);
            if (physical < IopMemory::RamSize)
            {
                const uint32_t copySize = std::min<uint32_t>(request.receive.size, IopMemory::RamSize - physical);
                (void)m_host.writeGuest(request.receive.address, m_memory.ram().data() + physical, copySize);
                if (copySize < request.receive.size)
                    (void)m_host.zeroGuest(request.receive.address + copySize, request.receive.size - copySize);
            }
        }

        result.handled = true;
        result.resultAddress = request.receive.address;
        result.serverDispatchPolicy = ServerDispatchPolicy::Suppress;
        result.signalNowaitCompletion = true;
        result.signalCompletion = true;
        return result;
    }

    void IopRpcBridge::onSifTransfer(const SifTransfer &transfer)
    {
        // The EE SIF transport owns the actual directional memory movement.
        // Services still receive both phases through IopSubsystem, but mirroring
        // IOP bytes through an equal-numbered EE address would alias two distinct
        // PS2 address spaces and can overwrite live game data.
        (void)transfer;
    }

    void IopRpcBridge::removeServersInRange(uint32_t base, uint32_t size)
    {
        for (auto server = m_servers.begin(); server != m_servers.end();)
        {
            const uint32_t function = IopMemory::physicalAddress(server->second.function);
            if (function >= base && function < base + size)
                server = m_servers.erase(server);
            else
                ++server;
        }
    }

    bool IopRpcBridge::hasServer(uint32_t sid) const noexcept
    {
        const auto server = m_servers.find(sid);
        return server != m_servers.end() && server->second.function != 0u;
    }
}
