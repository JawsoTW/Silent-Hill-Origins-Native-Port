#include "Common.h"
#include "../../native/ps2x_disc_9850.h" // port 9850
#include "RPC.h"
#include "../../ps2_iop_transport.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <sstream>
#include <vector>

// sho patch 0270: calls to RTFSSIOP's RPC server (sid 0x525446, RenderWare's file system on the IOP: the game's
// own files, SH.ARC; music streams go through RWA instead); FAST LOADING (ps2_runtime.cpp) counts them
std::atomic<uint64_t> g_ps2xRtfsRpcs{0};
// sho-decomp-clean port 3101: the RTF server's open / read / seek / close answered natively (ps2x_disc_files.cpp)
std::string ps2xUserDir();                                                         // ps2_runtime.cpp (0112)
std::string ps2xIniGet(const std::filesystem::path &ini, const std::string &key); // ps2x_isopick.cpp (0134)
bool ps2xSaveFilesNative9400(); // ps2x_save_files.cpp (port 9400)
bool ps2xSndNative9500();       // ps2x_snd_glue_9500.cpp (port 9500)
bool ps2xDiscNative9850();      // ps2x_disc_files.cpp (port 9850)
bool ps2xSndCommand9500(uint8_t *rdram, uint32_t packetAddr, uint32_t srcExtra, uint32_t sizeExtra); // (port 9500)
bool ps2xDiscFilesRpc(uint8_t *rdram, PS2Runtime *runtime, uint32_t function, uint32_t send, uint32_t sendSize,
                      uint32_t reply, uint32_t replySize);

namespace ps2_syscalls
{
    namespace
    {
        SifRpcDebugEvent makeRpcDebugEvent(const char *op, R5900Context *ctx, PS2Runtime *runtime)
        {
            SifRpcDebugEvent event{};
            event.op = op;
            event.pc = ctx ? ctx->pc : 0u;
            event.ra = ctx ? getRegU32(ctx, 31) : 0u;
            event.threadId = runtime ? static_cast<uint32_t>(runtime->eeScheduler().currentThreadId()) : 0u;
            return event;
        }

        void pushSifRpcDebugEventLocked(SifRpcDebugEvent event)
        {
            event.seq = ++g_sif_rpc_debug_next_seq;
            g_sif_rpc_debug_history[event.seq % kSifRpcDebugHistoryCount] = event;
        }

        void pushSifRpcDebugEvent(SifRpcDebugEvent event)
        {
            std::lock_guard<std::mutex> lock(g_rpc_mutex);
            pushSifRpcDebugEventLocked(event);
        }

        void fillRpcDebugPreview(const uint8_t *rdram, uint32_t addr, uint32_t size, uint8_t *preview, uint32_t &previewSize)
        {
            previewSize = 0u;
            if (!rdram || !addr || !preview || size == 0u)
            {
                return;
            }

            const uint32_t count = std::min<uint32_t>(size, static_cast<uint32_t>(kSifRpcDebugPreviewBytes));
            for (uint32_t i = 0; i < count; ++i)
            {
                const uint8_t *ptr = getConstMemPtr(rdram, addr + i);
                if (!ptr)
                {
                    break;
                }
                preview[i] = *ptr;
                ++previewSize;
            }
        }

        std::string formatRpcTraceBytes(const uint8_t *bytes, uint32_t count)
        {
            std::string out;
            if (!bytes || count == 0u)
            {
                return out;
            }

            char item[4] = {};
            for (uint32_t i = 0; i < count; ++i)
            {
                std::snprintf(item, sizeof(item), "%02X", bytes[i]);
                if (!out.empty())
                {
                    out.push_back(' ');
                }
                out += item;
            }
            return out;
        }

#ifndef PS2X_ENABLE_IOP_RPC_TRACE
#define PS2X_ENABLE_IOP_RPC_TRACE 1
#endif

#if PS2X_ENABLE_IOP_RPC_TRACE
        std::string loadedIopModuleTraceSummary()
        {
            std::lock_guard<std::mutex> lock(g_sif_module_mutex);
            std::string out;
            uint32_t count = 0u;
            for (const auto &entry : g_sif_modules_by_id)
            {
                const SifModuleRecord &module = entry.second;
                if (!module.loaded)
                {
                    continue;
                }

                if (!out.empty())
                {
                    out += "; ";
                }
                out += module.pathKey.empty() ? module.path : module.pathKey;
                ++count;
                if (count >= 6u)
                {
                    break;
                }
            }
            return out;
        }

        void logUnhandledRpcTrace(const SifRpcDebugEvent &event)
        {
            static std::unordered_set<uint64_t> loggedSignatures;
            if (std::strcmp(event.op ? event.op : "", "CallRpc") != 0)
            {
                return;
            }

            uint64_t signature = 1469598103934665603ull;
            auto mixSignature = [&](uint32_t value)
            {
                signature ^= static_cast<uint64_t>(value);
                signature *= 1099511628211ull;
            };
            mixSignature(event.sid);
            mixSignature(event.rpcNum);
            mixSignature(event.sendSize);
            mixSignature(event.recvSize);
            if (!loggedSignatures.insert(signature).second || loggedSignatures.size() > 128u)
            {
                return;
            }

            const std::string modules = loadedIopModuleTraceSummary();
            std::cerr << "[IOP/RPC trace:unhandled]"
                      << " sid=0x" << std::hex << event.sid
                      << " rpc=0x" << event.rpcNum
                      << " pc=0x" << event.pc
                      << " ra=0x" << event.ra
                      << " send=0x" << event.sendBuf << "/" << std::dec << event.sendSize
                      << " recv=0x" << std::hex << event.recvBuf << "/" << std::dec << event.recvSize
                      << " sendBytes=[" << formatRpcTraceBytes(event.sendPreview, event.sendPreviewSize) << "]"
                      << " loadedModules=[" << modules << "]"
                      << std::dec << std::endl;
        }
#endif

        bool signalRpcCompletionSema(PS2Runtime *runtime, uint32_t semaId)
        {
            if (!runtime || semaId == 0u || semaId > 0xFFFFu)
            {
                return false;
            }
            return runtime->eeScheduler().signalSemaphore(static_cast<int>(semaId), true) >= 0;
        }

    } // namespace

    void SifStopModule(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const int32_t moduleId = static_cast<int32_t>(getRegU32(ctx, 4)); // $a0
        const uint32_t resultAddr = getRegU32(ctx, 7);                    // $a3 (int* result, optional)

        int32_t moduleResult = -1;
        const bool stoppedByEmulator = runtime->stopIopModule(moduleId, &moduleResult);
        uint32_t refsLeft = 0;
        const bool knownModule = trackSifModuleStop(moduleId, &refsLeft);
        const int32_t ret = (stoppedByEmulator || knownModule) ? 0 : -1;

        if (resultAddr != 0)
        {
            int32_t *hostResult = reinterpret_cast<int32_t *>(getMemPtr(rdram, resultAddr));
            if (hostResult)
            {
                *hostResult = stoppedByEmulator ? moduleResult : (knownModule ? 0 : -1);
            }
        }

        if (stoppedByEmulator || knownModule)
        {
            std::string modulePath;
            {
                std::lock_guard<std::mutex> lock(g_sif_module_mutex);
                auto it = g_sif_modules_by_id.find(moduleId);
                if (it != g_sif_modules_by_id.end())
                {
                    modulePath = it->second.path;
                }
            }
            logSifModuleAction(stoppedByEmulator ? "stop-emulated" : "stop", moduleId, modulePath, refsLeft);
        }

        setReturnS32(ctx, ret);
    }

    // sho-decomp-clean port 3102: the controller is read natively at the game's scePad* calls (Kernel/Stubs/Pad.cpp,
    // which the game's 13 pad functions are bound to), so the IOP's pad driver PADMAN.IRX is not loaded into the
    // emulated IOP any more: nothing calls it (its RPC servers 0x80000100 / 0x80000101 are only bound by the
    // game's scePadInit, which is Pad.cpp's). The game is told it loaded. Vibration is Pad.cpp's too (PadRumble.cpp).
    // pad=iop in sho_pc.ini, or PS2X_PAD=iop, loads it as before (the reference). SIO2MAN, SIO2D, DBCMAN and MC2_D
    // still load: the memory card side still starts through them (they go with the memory card step).
    bool ps2xSkipIopModule(const std::string &path)
    {
        std::string leaf = path;
        if (const size_t cut = leaf.find_last_of("\\/:"); cut != std::string::npos)
            leaf = leaf.substr(cut + 1u);
        if (const size_t semi = leaf.find(';'); semi != std::string::npos)
            leaf = leaf.substr(0, semi);
        for (char &c : leaf)
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        // port 9400 (12-16: saving all native): while the save files answer every libmc2 call (2400 + 9400), the
        // memory card's IOP modules have nothing to do: SIO2MAN, SIO2D and DBCMAN (the controller side is native since
        // 3102) and MC2_D are not loaded, so the IOP never drives the SIO2 and the card image is never opened. The game
        // is told they loaded. saves=card or PS2X_9400_OFF=1: they load as before
        if (leaf == "SIO2MAN.IRX" || leaf == "SIO2D.IRX" || leaf == "DBCMAN.IRX" || leaf == "MC2_D.IRX")
        {
            const bool native = ps2xSaveFilesNative9400();
            std::fprintf(stderr, native ? "[saves] %s not loaded into the emulated IOP: saving is native (port 9400)\n"
                                        : "[saves] %s loads into the emulated IOP (the memory card path, port 9400 not in use)\n",
                         path.c_str());
            return native;
        }
        // port 9500 (12-16: native sound): the game's sound commands are answered natively (ps2x_snd_9500.c), so
        // the IOP's sound modules have nothing to do: LIBSD, SDRDRV and RWA are not loaded (the game is told they
        // loaded) and the emulated IOP never drives the sound chip. sound=iop or PS2X_9500_OFF=1: they load as before
        if (leaf == "LIBSD.IRX" || leaf == "SDRDRV.IRX" || leaf == "RWA.IRX")
        {
            const bool native = ps2xSndNative9500();
            std::fprintf(stderr, native ? "[audio] %s not loaded into the emulated IOP: sound is native (port 9500)\n"
                                        : "[audio] %s loads into the emulated IOP (port 9500 not in use)\n",
                         path.c_str());
            return native;
        }
        // port 9850 (12-17: disc reading fully native): the game's files are read natively (3101) and the only
        // other user of RenderWare's RTFSSIOP and Sony's CDVDSTM (RWA's music streams) is native (9500): neither is
        // loaded (the game is told they loaded); the RTF calls left are answered in ps2x_disc_files.cpp. disc=iop,
        // PS2X_9850_OFF=1, files=iop or sound=iop: they load as before
        if (leaf == "RTFSSIOP.IRX" || leaf == "CDVDSTM.IRX")
        {
            const bool native = ps2xDiscNative9850();
            std::fprintf(stderr, native ? "[files] %s not loaded into the emulated IOP: disc reading is native (port 9850)\n"
                                        : "[files] %s loads into the emulated IOP (port 9850 not in use)\n",
                         path.c_str());
            return native;
        }
        if (leaf != "PADMAN.IRX" && leaf != "XPADMAN.IRX")
            return false;
        static const bool s_iop = []
        {
            std::string how;
            if (const char *e = std::getenv("PS2X_PAD"); e && *e)
                how = e;
            else
                how = ps2xIniGet(std::filesystem::path(ps2xUserDir()) / "sho_pc.ini", "pad");
            for (char &c : how)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            return how == "iop";
        }();
        std::fprintf(stderr, s_iop ? "[pad] pad=iop: %s loads into the emulated IOP as before (port 3102)\n"
                                   : "[pad] %s not loaded into the emulated IOP: the controller is read natively (port 3102)\n",
                     path.c_str());
        return !s_iop;
    }

    void SifLoadModule(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t pathAddr = getRegU32(ctx, 4);     // $a0
        const uint32_t argumentSize = getRegU32(ctx, 5); // $a1
        const uint32_t argumentAddr = getRegU32(ctx, 6); // $a2
        const std::string modulePath = readGuestCStringBounded(rdram, pathAddr, kMaxSifModulePathBytes);
        if (modulePath.empty())
        {
            setReturnS32(ctx, -1);
            return;
        }

        std::vector<uint8_t> arguments;
        constexpr uint32_t kMaxIopModuleArguments = 64u * 1024u;
        if (!copyGuestBytesBounded(rdram, argumentAddr, argumentSize, kMaxIopModuleArguments, arguments))
        {
            setReturnS32(ctx, -1);
            return;
        }

        if (!runtime)
        {
            setReturnS32(ctx, -1);
            return;
        }

        if (ps2xSkipIopModule(modulePath)) // sho-decomp-clean port 3102
        {
            constexpr int32_t kNativePadModuleId = 0x7F000001; // a module id no loaded IRX gets
            trackSifModuleLoadExternal(modulePath, kNativePadModuleId);
            logSifModuleAction("native", kNativePadModuleId, modulePath, 1u);
            setReturnS32(ctx, kNativePadModuleId);
            return;
        }

        const auto loaded = runtime->loadIopModule(modulePath, arguments.empty() ? nullptr : arguments.data(), static_cast<uint32_t>(arguments.size()));
        if (!loaded.handled || loaded.moduleId <= 0)
        {
            setReturnS32(ctx, -1);
            return;
        }

        trackSifModuleLoadExternal(modulePath, loaded.moduleId);
        logSifModuleAction("load-emulated", loaded.moduleId, modulePath, 1u);
        setReturnS32(ctx, loaded.moduleId);
    }

    void SifInitRpc(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        std::lock_guard<std::mutex> lock(g_rpc_mutex);
        if (!g_rpc_initialized)
        {
            g_rpc_servers.clear();
            g_rpc_clients.clear();
            g_rpc_next_id = 1;
            g_rpc_packet_index = 0;
            g_rpc_server_index = 0;
            g_rpc_active_queue = 0;
            g_sif_rpc_debug_next_seq = 0;
            for (size_t i = 0; i < kSifRpcDebugHistoryCount; ++i)
            {
                g_sif_rpc_debug_history[i] = SifRpcDebugEvent{};
            }
            g_rpc_initialized = true;
            RUNTIME_LOG("[SifInitRpc] Initialized");
        }

        SifRpcDebugEvent event = makeRpcDebugEvent("InitRpc", ctx, runtime);
        event.result = 0;
        pushSifRpcDebugEventLocked(event);
        setReturnS32(ctx, 0);
    }

    void SifBindRpc(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t clientPtr = getRegU32(ctx, 4);
        uint32_t rpcId = getRegU32(ctx, 5);
        uint32_t mode = getRegU32(ctx, 6);

        t_SifRpcClientData *client = reinterpret_cast<t_SifRpcClientData *>(getMemPtr(rdram, clientPtr));

        if (!client)
        {
            SifRpcDebugEvent event = makeRpcDebugEvent("BindRpc", ctx, runtime);
            event.clientPtr = clientPtr;
            event.sid = rpcId;
            event.mode = mode;
            event.flags = kSifRpcDebugFlagMissingClient;
            event.result = -1;
            pushSifRpcDebugEvent(event);
            setReturnS32(ctx, -1);
            return;
        }

        client->command = 0;
        client->buf = 0;
        client->cbuf = 0;
        client->end_function = 0;
        client->end_param = 0;
        client->server = 0;
        client->hdr.pkt_addr = 0;
        client->hdr.sema_id = -1;
        client->hdr.mode = mode;

        uint32_t serverPtr = 0;
        {
            std::lock_guard<std::mutex> lock(g_rpc_mutex);
            client->hdr.rpc_id = g_rpc_next_id++;
            auto it = g_rpc_servers.find(rpcId);
            if (it != g_rpc_servers.end())
            {
                serverPtr = it->second.sd_ptr;
            }
            g_rpc_clients[clientPtr] = {};
            g_rpc_clients[clientPtr].sid = rpcId;
        }

        // port 9850: RTFSSIOP isn't loaded, so nothing registers the RTF server (0x525446); CdDeviceCreate 0x2742F8
        // binds until the client has a server: it gets a stand-in, as the HLE routes do (its calls never reach the IOP)
        if (!serverPtr && (PS2IopTransport::canBindRpc(runtime, rpcId) || (rpcId == 0x525446u && ps2xDiscNative9850())))
        {
            // EE-side servers and HLE routes need a descriptor in guest RAM.
            // With an emulated IOP, only publish it after the IRX has actually
            // registered the SID; cd->server == nullptr is the SDK's retry
            // signal while the IOP server thread is still starting.
            serverPtr = rpcAllocServerAddr(rdram);
            if (serverPtr)
            {
                t_SifRpcServerData *dummy = reinterpret_cast<t_SifRpcServerData *>(getMemPtr(rdram, serverPtr));
                if (dummy)
                {
                    std::memset(dummy, 0, sizeof(*dummy));
                    dummy->sid = static_cast<int>(rpcId);
                }
                std::lock_guard<std::mutex> lock(g_rpc_mutex);
                g_rpc_servers[rpcId] = {rpcId, serverPtr};
            }
        }

        if (serverPtr)
        {
            t_SifRpcServerData *sd = reinterpret_cast<t_SifRpcServerData *>(getMemPtr(rdram, serverPtr));
            client->server = serverPtr;
            client->buf = sd ? sd->buf : 0;
            client->cbuf = sd ? sd->cbuf : 0;
        }
        else
        {
            client->server = 0;
            client->buf = 0;
            client->cbuf = 0;
        }

        SifRpcDebugEvent event = makeRpcDebugEvent("BindRpc", ctx, runtime);
        event.clientPtr = clientPtr;
        event.serverPtr = serverPtr;
        event.sid = rpcId;
        event.mode = mode;
        event.result = 0;
        pushSifRpcDebugEvent(event);
        setReturnS32(ctx, 0);
    }

    void SifCallRpc(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        std::lock_guard<std::recursive_mutex> rpcCallLock(g_sif_call_rpc_mutex);

        const uint32_t clientPtr = getRegU32(ctx, 4);
        const uint32_t rpcNum = getRegU32(ctx, 5);
        const uint32_t mode = getRegU32(ctx, 6);
        const uint32_t sendBuf = getRegU32(ctx, 7);
        const uint32_t stackPointer = getRegU32(ctx, 29);

        const uint32_t sendSizeRegisters = getRegU32(ctx, 8);
        const uint32_t receiveBufferRegisters = getRegU32(ctx, 9);
        const uint32_t receiveSizeRegisters = getRegU32(ctx, 10);
        const uint32_t endFunctionRegisters = getRegU32(ctx, 11);
        uint32_t endParameterRegisters = 0u;
        (void)readStackU32(rdram, stackPointer, 0x0u, endParameterRegisters);

        uint32_t sendSizeStack = 0u;
        uint32_t receiveBufferStack = 0u;
        uint32_t receiveSizeStack = 0u;
        uint32_t endFunctionStack = 0u;
        uint32_t endParameterStack = 0u;
        (void)readStackU32(rdram, stackPointer, 0x10u, sendSizeStack);
        (void)readStackU32(rdram, stackPointer, 0x14u, receiveBufferStack);
        (void)readStackU32(rdram, stackPointer, 0x18u, receiveSizeStack);
        (void)readStackU32(rdram, stackPointer, 0x1Cu, endFunctionStack);
        (void)readStackU32(rdram, stackPointer, 0x20u, endParameterStack);

        const auto looksLikeGuestPointer = [](uint32_t value)
        {
            if (value == 0u)
            {
                return true;
            }
            const uint32_t normalized = value & 0x1FFFFFFFu;
            return normalized >= 0x10000u && normalized < g_ps2xRamBytes9711;
        };
        const auto looksLikeSize = [](uint32_t value)
        {
            return value <= (g_ps2xLimits12100 ? g_ps2xRamBytes9711 : 0x02000000u); // port 12100 (was 32 MB); PS2-LIMIT-KEPT: the old size only with PS2X_12100_OFF=1
        };
        const auto plausiblePack = [&](uint32_t sendSize,
                                       uint32_t receiveBuffer,
                                       uint32_t receiveSize,
                                       uint32_t endFunction)
        {
            return looksLikeSize(sendSize) &&
                   looksLikeGuestPointer(receiveBuffer) &&
                   looksLikeSize(receiveSize) &&
                   (endFunction == 0u || looksLikeGuestPointer(endFunction));
        };

        const bool registerPackPlausible =
            plausiblePack(sendSizeRegisters,
                          receiveBufferRegisters,
                          receiveSizeRegisters,
                          endFunctionRegisters);
        const bool stackPackPlausible =
            plausiblePack(sendSizeStack,
                          receiveBufferStack,
                          receiveSizeStack,
                          endFunctionStack);

        uint32_t sidHint = 0u;
        {
            std::lock_guard<std::mutex> lock(g_rpc_mutex);
            const auto clientIt = g_rpc_clients.find(clientPtr);
            if (clientIt != g_rpc_clients.end())
            {
                sidHint = clientIt->second.sid;
            }
        }

        ps2x::iop::RpcAbi selectedAbi = ps2x::iop::RpcAbi::RuntimeDefault;
        {
            ps2x::iop::RpcAbiRequest request{};
            request.boundSid = sidHint;
            request.function = rpcNum;
            request.registers = {
                sendSizeRegisters,
                receiveBufferRegisters,
                receiveSizeRegisters,
                endFunctionRegisters,
                endParameterRegisters,
                registerPackPlausible,
            };
            request.stack = {
                sendSizeStack,
                receiveBufferStack,
                receiveSizeStack,
                endFunctionStack,
                endParameterStack,
                stackPackPlausible,
            };
            selectedAbi = PS2IopTransport::selectRpcAbi(runtime, request);
        }

        bool useRegisterConvention = selectedAbi != ps2x::iop::RpcAbi::Stack;
        if (selectedAbi == ps2x::iop::RpcAbi::RuntimeDefault && !registerPackPlausible && stackPackPlausible)
        {
            const bool registersHaveCallback = endFunctionRegisters != 0u && looksLikeGuestPointer(endFunctionRegisters);
            const bool stackHasCallback = endFunctionStack != 0u && looksLikeGuestPointer(endFunctionStack);
            if (!(registersHaveCallback && !stackHasCallback))
            {
                useRegisterConvention = false;
            }
        }
        else if (selectedAbi == ps2x::iop::RpcAbi::Registers)
        {
            useRegisterConvention = true;
        }

        const uint32_t sendSize = useRegisterConvention ? sendSizeRegisters : sendSizeStack;
        const uint32_t receiveBuffer = useRegisterConvention ? receiveBufferRegisters : receiveBufferStack;
        const uint32_t receiveSize = useRegisterConvention ? receiveSizeRegisters : receiveSizeStack;
        const uint32_t endFunction = useRegisterConvention ? endFunctionRegisters : endFunctionStack;
        const uint32_t endParameter = useRegisterConvention ? endParameterRegisters : endParameterStack;

        auto *client = reinterpret_cast<t_SifRpcClientData *>(getMemPtr(rdram, clientPtr));
        if (!client)
        {
            SifRpcDebugEvent event = makeRpcDebugEvent("CallRpc", ctx, runtime);
            event.clientPtr = clientPtr;
            event.sid = sidHint;
            event.rpcNum = rpcNum;
            event.mode = mode;
            event.sendBuf = sendBuf;
            event.sendSize = sendSize;
            event.recvBuf = receiveBuffer;
            event.recvSize = receiveSize;
            event.endFunc = endFunction;
            event.endParam = endParameter;
            event.flags = kSifRpcDebugFlagMissingClient | ((mode & kSifRpcModeNowait) ? kSifRpcDebugFlagNowait : 0u);
            event.result = -1;
            pushSifRpcDebugEvent(event);
            setReturnS32(ctx, -1);
            return;
        }

        client->command = rpcNum;
        client->end_function = endFunction;
        client->end_param = endParameter;
        client->hdr.mode = mode;

        uint32_t sid = 0u;
        {
            std::lock_guard<std::mutex> lock(g_rpc_mutex);
            auto &state = g_rpc_clients[clientPtr];
            state.busy = true;
            state.last_rpc = rpcNum;
            sid = state.sid;
            if (sid == 0x525446u)
                g_ps2xRtfsRpcs.fetch_add(1u, std::memory_order_relaxed); // sho patch 0270
            if (sid != 0u)
            {
                const auto serverIt = g_rpc_servers.find(sid);
                if (serverIt != g_rpc_servers.end() &&
                    serverIt->second.sd_ptr != 0u)
                {
                    client->server = serverIt->second.sd_ptr;
                }
            }
        }

        // sho-decomp-clean port 3101: the game's file calls on the RTF server (blocking, no callback) are answered by
        // PC code here; the IOP's rtfssiop never sees them. The rest goes on as before.
        if (sid == 0x525446u && (mode & kSifRpcModeNowait) == 0u && endFunction == 0u &&
            ps2xDiscFilesRpc(rdram, runtime, rpcNum, sendBuf, sendSize, receiveBuffer, receiveSize))
        {
            {
                std::lock_guard<std::mutex> lock(g_rpc_mutex);
                g_rpc_clients[clientPtr].busy = false;
            }
            setReturnS32(ctx, 0);
            return;
        }

        const uint32_t serverPtr = client->server;
        auto *server = serverPtr
                           ? reinterpret_cast<t_SifRpcServerData *>(getMemPtr(rdram, serverPtr))
                           : nullptr;
        if (server)
        {
            server->client = clientPtr;
            server->pkt_addr = client->hdr.pkt_addr;
            server->rpc_number = rpcNum;
            server->size = static_cast<int>(sendSize);
            server->recvbuf = receiveBuffer;
            server->rsize = static_cast<int>(receiveSize);
            server->rmode = ((mode & kSifRpcModeNowait) && endFunction == 0u) ? 0 : 1;
            server->rid = 0;

            if (server->buf != 0u && sendBuf != 0u && sendSize != 0u)
            {
                rpcCopyToRdram(rdram, server->buf, sendBuf, sendSize);
            }
        }

        ps2x::iop::RpcResult iopResult{};
        uint32_t completionSemaphore = static_cast<uint32_t>(client->hdr.sema_id);
        if (completionSemaphore == 0xFFFFFFFFu || completionSemaphore == 0u)
        {
            completionSemaphore = endParameter;
        }

        {
            ps2x::iop::RpcRequest request{};
            request.clientAddress = clientPtr;
            request.serverAddress = serverPtr;
            request.serverFunction = server ? server->func : 0u;
            request.serverBuffer = server ? server->buf : 0u;
            request.sid = sid;
            request.function = rpcNum;
            request.mode = mode;
            request.send = {sendBuf, sendSize};
            request.receive = {receiveBuffer, receiveSize};
            request.endFunction = endFunction;
            request.endParameter = endParameter;

            iopResult = PS2IopTransport::handleRpc(runtime, rdram, ctx, request);
            if (rpcNum >= 0x8000u && rpcNum <= 0x81FFu) // port 4821 (log only): the game's sound RPCs (sdrdrv)
            {
                static int s_lines4821 = 0;
                static uint64_t s_status4821 = 0;
                if (rpcNum == 0x8100u)
                    ++s_status4821;
                else if (s_lines4821 < 150)
                {
                    ++s_lines4821;
                    uint32_t w[5] = {};
                    for (uint32_t i = 0; i < 5u && i * 4u + 3u < sendSize; ++i)
                        for (uint32_t b = 0; b < 4u; ++b)
                            if (const uint8_t *src = getConstMemPtr(rdram, sendBuf + i * 4u + b))
                                w[i] |= static_cast<uint32_t>(*src) << (8u * b);
                    const long long clock = static_cast<long long>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() % 1000000);
                    std::fprintf(stderr, "[RPC] sound 0x%x (%08x %08x %08x %08x %08x) mode 0x%x at clock %lld ms; %llu position asks before it (port 4821)%s\n",
                                 rpcNum, w[0], w[1], w[2], w[3], w[4], mode, clock, static_cast<unsigned long long>(s_status4821),
                                 s_lines4821 == 150 ? " (no more of these lines)" : "");
                    s_status4821 = 0;
                }
            }
            {
                std::ostringstream event;
                event << "RPC sid=0x" << std::hex << sid << " fn=0x" << rpcNum << " mode=0x" << mode
                      << " send=0x" << sendBuf << "/0x" << sendSize << " recv=0x" << receiveBuffer << "/0x" << receiveSize;
                for (uint32_t i = 0; i < sendSize && i < 32u; i += 4u)
                {
                    uint32_t word = 0;
                    for (uint32_t b = 0; b < 4u; ++b)
                        if (const uint8_t *src = getConstMemPtr(rdram, sendBuf + i + b))
                            word |= static_cast<uint32_t>(*src) << (8u * b);
                    event << ' ' << std::setw(8) << std::setfill('0') << word;
                }
                event << (iopResult.handled ? " handled" : " NOT handled");
                PS2Runtime::recordRecentEvent(event.str());
            }
            {
                static int rpcLogCount = 0;
                if (rpcLogCount < 400)
                {
                    ++rpcLogCount;
                    RUNTIME_LOG("[SifCallRpc] sid=0x" << std::hex << sid << " fn=0x" << rpcNum << " mode=0x" << mode
                                                      << " send=0x" << sendBuf << "/0x" << sendSize
                                                      << " recv=0x" << receiveBuffer << "/0x" << receiveSize
                                                      << (iopResult.handled ? " handled" : " NOT handled")
                                                      << (iopResult.signalCompletion ? " done" : "")
                                                      << (iopResult.signalNowaitCompletion ? " nowait-done" : "")
                                                      << std::dec << std::endl);
                }
            }

            if (iopResult.signalNowaitCompletion &&
                (mode & kSifRpcModeNowait) != 0u)
            {
                (void)signalRpcCompletionSema(runtime, completionSemaphore);
            }
            if (iopResult.signalCompletion)
            {
                (void)signalRpcCompletionSema(runtime, completionSemaphore);
            }
        }

        uint32_t guestFunction = iopResult.guestFunction;
        uint32_t guestA0 = iopResult.guestArguments[0];
        uint32_t guestA1 = iopResult.guestArguments[1];
        uint32_t guestA2 = iopResult.guestArguments[2];
        uint32_t guestA3 = iopResult.guestArguments[3];
        uint32_t guestDefaultResult = iopResult.guestDefaultResultAddress;
        if (guestFunction == 0u && server && server->func != 0u &&
            iopResult.serverDispatchPolicy != ps2x::iop::ServerDispatchPolicy::Suppress)
        {
            guestFunction = server->func;
            guestA0 = rpcNum;
            guestA1 = server->buf;
            guestA2 = sendSize;
            guestDefaultResult = server->buf != 0u ? server->buf : receiveBuffer;
        }
        const bool serverDispatched = guestFunction != 0u && runtime->hasFunction(guestFunction);

        auto finishCall = [=](const R5900Context *guestResult, R5900Context &parent)
        {
            bool handled = iopResult.handled;
            uint32_t resultPointer = iopResult.resultAddress;
            bool copiedFallback = false;
            bool zeroedFallback = false;
            if (guestResult)
            {
                handled = true;
                resultPointer = getRegU32(guestResult, 2);
                if (resultPointer == 0u)
                {
                    resultPointer = guestDefaultResult;
                }
            }

            if (receiveBuffer != 0u && receiveSize != 0u)
            {
                if (handled && resultPointer != 0u && resultPointer != receiveBuffer)
                {
                    rpcCopyToRdram(rdram, receiveBuffer, resultPointer, receiveSize);
                }
                else if (!handled && sendBuf != 0u && sendSize != 0u && sendBuf != receiveBuffer)
                {
                    rpcCopyToRdram(rdram, receiveBuffer, sendBuf, std::min(sendSize, receiveSize));
                    copiedFallback = true;
                }
                else if (!handled)
                {
                    rpcZeroRdram(rdram, receiveBuffer, receiveSize);
                    zeroedFallback = true;
                }
            }

            auto completeClient = [=](R5900Context &base, bool callbackCompleted)
            {
                {
                    std::lock_guard<std::mutex> lock(g_rpc_mutex);
                    g_rpc_clients[clientPtr].busy = false;
                }
                SifRpcDebugEvent event = makeRpcDebugEvent("CallRpc", &base, runtime);
                event.clientPtr = clientPtr;
                event.serverPtr = serverPtr;
                event.sid = sid;
                event.rpcNum = rpcNum;
                event.mode = mode;
                event.sendBuf = sendBuf;
                event.sendSize = sendSize;
                event.recvBuf = receiveBuffer;
                event.recvSize = receiveSize;
                event.resultPtr = resultPointer;
                event.endFunc = endFunction;
                event.endParam = endParameter;
                event.semaId = completionSemaphore;
                event.flags =
                    ((mode & kSifRpcModeNowait) ? kSifRpcDebugFlagNowait : 0u) |
                    (iopResult.handled ? kSifRpcDebugFlagHandledByHle : 0u) |
                    (callbackCompleted ? kSifRpcDebugFlagCallback : 0u) |
                    (serverDispatched ? kSifRpcDebugFlagServerDispatch : 0u) |
                    (!handled ? kSifRpcDebugFlagUnhandled : 0u) |
                    (copiedFallback ? kSifRpcDebugFlagFallbackCopy : 0u) |
                    (zeroedFallback ? kSifRpcDebugFlagFallbackZero : 0u);
                fillRpcDebugPreview(rdram, sendBuf, sendSize, event.sendPreview, event.sendPreviewSize);
                fillRpcDebugPreview(rdram, receiveBuffer, receiveSize, event.recvPreview, event.recvPreviewSize);
                event.result = 0;
#if PS2X_ENABLE_IOP_RPC_TRACE
                if ((event.flags & kSifRpcDebugFlagUnhandled) != 0u)
                {
                    logUnhandledRpcTrace(event);
                }
#endif
                pushSifRpcDebugEvent(event);
            };

            setReturnS32(&parent, 0);
            if (endFunction == 0u || iopResult.callbackPolicy == ps2x::iop::CallbackPolicy::Suppress)
            {
                completeClient(parent, endFunction != 0u);
                return;
            }

            uint32_t callbackFunction = endFunction;
            if (!runtime->hasFunction(callbackFunction) && callbackFunction >= 0x10000u &&
                runtime->hasFunction(callbackFunction - 0x10000u))
            {
                callbackFunction -= 0x10000u;
            }
            if (!runtime->hasFunction(callbackFunction))
            {
                (void)signalRpcCompletionSema(runtime, completionSemaphore);
                completeClient(parent, false);
                return;
            }

            GuestInvocation callback{};
            callback.kind = GuestInvocationKind::RpcCallback;
            callback.context = parent;
            callback.context.pc = callbackFunction;
            SET_GPR_U32(&callback.context, 4, endParameter);
            SET_GPR_U32(&callback.context, 29, runtime->eeScheduler().invocationStackTop());
            SET_GPR_U32(&callback.context, 31, 0u);
            callback.onComplete = [completeClient](const R5900Context &, R5900Context &base)
            {
                completeClient(base, true);
            };
            runtime->eeScheduler().invokeCurrent(std::move(callback));
        };

        if (serverDispatched)
        {
            GuestInvocation invocation{};
            invocation.kind = GuestInvocationKind::RpcCallback;
            invocation.context = *ctx;
            invocation.context.pc = guestFunction;
            SET_GPR_U32(&invocation.context, 4, guestA0);
            SET_GPR_U32(&invocation.context, 5, guestA1);
            SET_GPR_U32(&invocation.context, 6, guestA2);
            SET_GPR_U32(&invocation.context, 7, guestA3);
            SET_GPR_U32(&invocation.context, 29, runtime->eeScheduler().invocationStackTop());
            SET_GPR_U32(&invocation.context, 31, 0u);
            invocation.onComplete = [finishCall](const R5900Context &completed, R5900Context &parent)
            {
                finishCall(&completed, parent);
            };
            runtime->eeScheduler().invokeCurrent(std::move(invocation));
        }
        finishCall(nullptr, *ctx);
    }

    void SifRegisterRpc(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t sdPtr = getRegU32(ctx, 4);
        uint32_t sid = getRegU32(ctx, 5);
        uint32_t func = getRegU32(ctx, 6);
        uint32_t buf = getRegU32(ctx, 7);
        // arguments 5-7 (cfunc, cbuf, qd) are in $t0-$t2 in the EE calling convention
        uint32_t cfunc = getRegU32(ctx, 8);
        uint32_t cbuf = getRegU32(ctx, 9);
        uint32_t qd = getRegU32(ctx, 10);

        t_SifRpcServerData *sd = reinterpret_cast<t_SifRpcServerData *>(getMemPtr(rdram, sdPtr));
        if (!sd)
        {
            SifRpcDebugEvent event = makeRpcDebugEvent("RegisterRpc", ctx, runtime);
            event.serverPtr = sdPtr;
            event.sid = sid;
            event.sendBuf = buf;
            event.recvBuf = cbuf;
            event.resultPtr = qd;
            event.endFunc = cfunc;
            event.flags = kSifRpcDebugFlagMissingClient;
            event.result = -1;
            pushSifRpcDebugEvent(event);
            setReturnS32(ctx, -1);
            return;
        }

        sd->sid = static_cast<int>(sid);
        sd->func = func;
        sd->buf = buf;
        sd->size = 0;
        sd->cfunc = cfunc;
        sd->cbuf = cbuf;
        sd->size2 = 0;
        sd->client = 0;
        sd->pkt_addr = 0;
        sd->rpc_number = 0;
        sd->recvbuf = 0;
        sd->rsize = 0;
        sd->rmode = 0;
        sd->rid = 0;
        sd->base = qd;
        sd->link = 0;
        sd->next = 0;

        {
            std::lock_guard<std::mutex> lock(g_rpc_mutex);

            if (qd)
            {
                t_SifRpcDataQueue *queue = reinterpret_cast<t_SifRpcDataQueue *>(getMemPtr(rdram, qd));
                if (queue)
                {
                    if (!queue->link)
                    {
                        queue->link = sdPtr;
                    }
                    else
                    {
                        uint32_t curPtr = queue->link;
                        for (int guard = 0; guard < 1024 && curPtr; ++guard)
                        {
                            t_SifRpcServerData *cur = reinterpret_cast<t_SifRpcServerData *>(getMemPtr(rdram, curPtr));
                            if (!cur)
                                break;
                            if (!cur->link)
                            {
                                cur->link = sdPtr;
                                break;
                            }
                            if (cur->link == sdPtr)
                                break;
                            curPtr = cur->link;
                        }
                    }
                }
            }

            g_rpc_servers[sid] = {sid, sdPtr};
            for (auto &entry : g_rpc_clients)
            {
                if (entry.second.sid == sid)
                {
                    t_SifRpcClientData *cd = reinterpret_cast<t_SifRpcClientData *>(getMemPtr(rdram, entry.first));
                    if (cd)
                    {
                        cd->server = sdPtr;
                        cd->buf = sd->buf;
                        cd->cbuf = sd->cbuf;
                    }
                }
            }
        }

        RUNTIME_LOG("[SifRegisterRpc] sid=0x" << std::hex << sid << " sd=0x" << sdPtr << std::dec);
        SifRpcDebugEvent event = makeRpcDebugEvent("RegisterRpc", ctx, runtime);
        event.serverPtr = sdPtr;
        event.sid = sid;
        event.sendBuf = buf;
        event.recvBuf = cbuf;
        event.resultPtr = qd;
        event.endFunc = cfunc;
        event.result = 0;
        pushSifRpcDebugEvent(event);
        setReturnS32(ctx, 0);
    }

    void SifCheckStatRpc(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t clientPtr = getRegU32(ctx, 4);
        std::lock_guard<std::mutex> lock(g_rpc_mutex);
        auto it = g_rpc_clients.find(clientPtr);
        if (it == g_rpc_clients.end())
        {
            setReturnS32(ctx, 0);
            return;
        }
        setReturnS32(ctx, it->second.busy ? 1 : 0);
    }

    void SifSetRpcQueue(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t qdPtr = getRegU32(ctx, 4);
        int threadId = static_cast<int>(getRegU32(ctx, 5));

        t_SifRpcDataQueue *qd = reinterpret_cast<t_SifRpcDataQueue *>(getMemPtr(rdram, qdPtr));
        if (!qd)
        {
            setReturnS32(ctx, -1);
            return;
        }

        qd->thread_id = threadId;
        qd->active = 0;
        qd->link = 0;
        qd->start = 0;
        qd->end = 0;
        qd->next = 0;

        {
            std::lock_guard<std::mutex> lock(g_rpc_mutex);
            if (!g_rpc_active_queue)
            {
                g_rpc_active_queue = qdPtr;
            }
            else
            {
                uint32_t curPtr = g_rpc_active_queue;
                for (int guard = 0; guard < 1024 && curPtr; ++guard)
                {
                    if (curPtr == qdPtr)
                        break;
                    t_SifRpcDataQueue *cur = reinterpret_cast<t_SifRpcDataQueue *>(getMemPtr(rdram, curPtr));
                    if (!cur)
                        break;
                    if (!cur->next)
                    {
                        cur->next = qdPtr;
                        break;
                    }
                    curPtr = cur->next;
                }
            }
        }

        setReturnS32(ctx, 0);
    }

    void SifRemoveRpcQueue(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t qdPtr = getRegU32(ctx, 4);
        if (!qdPtr)
        {
            setReturnU32(ctx, 0);
            return;
        }

        std::lock_guard<std::mutex> lock(g_rpc_mutex);
        if (!g_rpc_active_queue)
        {
            setReturnU32(ctx, 0);
            return;
        }

        if (g_rpc_active_queue == qdPtr)
        {
            t_SifRpcDataQueue *qd = reinterpret_cast<t_SifRpcDataQueue *>(getMemPtr(rdram, qdPtr));
            g_rpc_active_queue = qd ? qd->next : 0;
            setReturnU32(ctx, qdPtr);
            return;
        }

        uint32_t curPtr = g_rpc_active_queue;
        for (int guard = 0; guard < 1024 && curPtr; ++guard)
        {
            t_SifRpcDataQueue *cur = reinterpret_cast<t_SifRpcDataQueue *>(getMemPtr(rdram, curPtr));
            if (!cur)
                break;
            if (cur->next == qdPtr)
            {
                t_SifRpcDataQueue *rem = reinterpret_cast<t_SifRpcDataQueue *>(getMemPtr(rdram, qdPtr));
                cur->next = rem ? rem->next : 0;
                setReturnU32(ctx, qdPtr);
                return;
            }
            curPtr = cur->next;
        }

        setReturnU32(ctx, 0);
    }

    void SifRemoveRpc(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t sdPtr = getRegU32(ctx, 4);
        uint32_t qdPtr = getRegU32(ctx, 5);

        t_SifRpcDataQueue *qd = reinterpret_cast<t_SifRpcDataQueue *>(getMemPtr(rdram, qdPtr));
        if (!qd || !sdPtr)
        {
            setReturnU32(ctx, 0);
            return;
        }

        std::lock_guard<std::mutex> lock(g_rpc_mutex);

        if (qd->link == sdPtr)
        {
            t_SifRpcServerData *sd = reinterpret_cast<t_SifRpcServerData *>(getMemPtr(rdram, sdPtr));
            qd->link = sd ? sd->link : 0;
            if (sd)
                sd->link = 0;
            setReturnU32(ctx, sdPtr);
            return;
        }

        uint32_t curPtr = qd->link;
        for (int guard = 0; guard < 1024 && curPtr; ++guard)
        {
            t_SifRpcServerData *cur = reinterpret_cast<t_SifRpcServerData *>(getMemPtr(rdram, curPtr));
            if (!cur)
                break;
            if (cur->link == sdPtr)
            {
                t_SifRpcServerData *sd = reinterpret_cast<t_SifRpcServerData *>(getMemPtr(rdram, sdPtr));
                cur->link = sd ? sd->link : 0;
                if (sd)
                    sd->link = 0;
                setReturnU32(ctx, sdPtr);
                return;
            }
            curPtr = cur->link;
        }

        setReturnU32(ctx, 0);
    }

    void sceSifCallRpc(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        SifCallRpc(rdram, ctx, runtime);
    }

    void sceSifSendCmd(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t cid = getRegU32(ctx, 4);
        uint32_t packetAddr = getRegU32(ctx, 5);
        uint32_t packetSize = getRegU32(ctx, 6);
        uint32_t srcExtra = getRegU32(ctx, 7);

        // EE calling convention: arguments 5-8 are in $t0-$t3 (the stack holds them only on the IOP)
        uint32_t destExtra = getRegU32(ctx, 8);
        uint32_t sizeExtra = getRegU32(ctx, 9);
        if (sizeExtra > 0x200000u)
        {
            // not a plausible size: fall back to the stack, for code built some other way
            uint32_t sp = getRegU32(ctx, 29);
            uint32_t stackDest = 0, stackSize = 0;
            readStackU32(rdram, sp, 0x10, stackDest);
            readStackU32(rdram, sp, 0x14, stackSize);
            if (stackSize <= 0x200000u)
            {
                destExtra = stackDest;
                sizeExtra = stackSize;
            }
        }

        // port 9500: the game's sound commands (cid 0, RWA's) are answered natively: nothing goes to the IOP
        if (cid == 0u && packetAddr != 0u && packetSize >= 0x30u && ps2xSndCommand9500(rdram, packetAddr, srcExtra, sizeExtra))
        {
            setReturnU32(ctx, 1u);
            return;
        }

        // port 9850: the stop command for a file reading ahead (cid 4, RenderWare's CdStreamSendStop 0x2748C8) went
        // to RTFSSIOP, which isn't loaded; native reads are done at once, so there is nothing to stop
        if (cid == 4u && packetAddr != 0u && packetSize >= 16u && ps2xDiscNative9850())
        {
            uint32_t word = 0;
            for (uint32_t b = 0; b < 4u; ++b)
                if (const uint8_t *src = getConstMemPtr(rdram, packetAddr + 0xCu + b))
                    word |= static_cast<uint32_t>(*src) << (8u * b);
            ps2xDisc9850Stop(word);
            setReturnU32(ctx, 1u);
            return;
        }

        // the extra data goes to IOP memory (destExtra is an IOP address); EE memory only if that fails
        if (sizeExtra > 0 && srcExtra && destExtra)
        {
            std::vector<uint8_t> extra(sizeExtra);
            bool readable = true;
            for (uint32_t i = 0; i < sizeExtra; ++i)
            {
                const uint8_t *src = getConstMemPtr(rdram, srcExtra + i);
                if (!src)
                {
                    readable = false;
                    break;
                }
                extra[i] = *src;
            }
            if (!readable || !runtime || !runtime->writeIopMemory(destExtra, extra.data(), extra.size()))
                rpcCopyToRdram(rdram, destExtra, srcExtra, sizeExtra);
        }

        bool delivered = false;
        // the command itself: to the IRX module that registered a handler for cid (sceSifAddCmdHandler on
        // the IOP). The header is filled in as the EE's sifcmd does: size | extra size << 8, dest, cid.
        if (runtime && packetAddr != 0u && packetSize >= 16u && packetSize <= 112u)
        {
            uint8_t packet[112];
            bool readable = true;
            for (uint32_t i = 0; i < packetSize; ++i)
            {
                const uint8_t *src = getConstMemPtr(rdram, packetAddr + i);
                if (!src)
                {
                    readable = false;
                    break;
                }
                packet[i] = *src;
            }
            if (readable)
            {
                const uint32_t extraSize = (srcExtra && destExtra) ? sizeExtra : 0u;
                const uint32_t sizeWord = (packetSize & 0xFFu) | (extraSize << 8u);
                std::memcpy(packet + 0u, &sizeWord, 4u);
                std::memcpy(packet + 4u, &destExtra, 4u);
                std::memcpy(packet + 8u, &cid, 4u);
                for (uint32_t i = 0; i < 12u; ++i)
                    if (uint8_t *dst = getMemPtr(rdram, packetAddr + i))
                        *dst = packet[i];
                delivered = runtime->deliverIopSifCommand(rdram, ctx, cid, packet, packetSize);
            }
        }

        static int logCount = 0;
        if (logCount < 200)
        {
            RUNTIME_LOG("[sceSifSendCmd] cid=0x" << std::hex << cid
                                                 << " packet=0x" << packetAddr
                                                 << " psize=0x" << packetSize
                                                 << " extra=0x" << destExtra
                                                 << " extraSize=0x" << sizeExtra
                                                 << (delivered ? " -> IOP module" : " (no IOP handler)") << std::dec << std::endl);
            // the packet, for replaying the game's commands against the IOP modules offline
            std::ostringstream hex;
            for (uint32_t i = 0; i < packetSize && i < 112u; i += 4u)
            {
                uint32_t word = 0;
                for (uint32_t b = 0; b < 4u; ++b)
                    if (const uint8_t *src = getConstMemPtr(rdram, packetAddr + i + b))
                        word |= static_cast<uint32_t>(*src) << (8u * b);
                hex << ' ' << std::hex << std::setw(8) << std::setfill('0') << word;
            }
            RUNTIME_LOG("[sceSifSendCmd:packet]" << hex.str() << std::dec << std::endl);
        }
        {
            std::ostringstream event;
            event << "EE->IOP cmd 0x" << std::hex << cid << (delivered ? "" : " (no IOP handler)") << ":";
            for (uint32_t i = 0; i < packetSize && i < 112u; i += 4u)
            {
                uint32_t word = 0;
                for (uint32_t b = 0; b < 4u; ++b)
                    if (const uint8_t *src = getConstMemPtr(rdram, packetAddr + i + b))
                        word |= static_cast<uint32_t>(*src) << (8u * b);
                event << ' ' << std::setw(8) << std::setfill('0') << word;
            }
            PS2Runtime::recordRecentEvent(event.str());
            ++logCount;
        }

        // Return non-zero on success.
        setReturnS32(ctx, 1);
    }

    void sceRpcGetPacket(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        uint32_t queuePtr = getRegU32(ctx, 4);
        setReturnS32(ctx, static_cast<int32_t>(queuePtr));
    }
}
