// sdrdrv 0x0588 SdrRpcDispatch(command, data, size): the RPC server's function. The command's low 4 bits are a
// small argument (the core, for the effect calls); the rest picks the libsd call, made with the words of data
// (data[1], data[2], ... at +4, +8, ...). Returns the reply: g_result (set to the call's result, 0 otherwise), or
// for 0x8140 the effect attributes and for 0x81C0/0x81D0 the batch result followed by the batch's values.
//   0x8000 Init           0x8010 SetParam      0x8020 GetParam      0x8030 SetSwitch    0x8040 GetSwitch
//   0x8050 SetAddr        0x8060 GetAddr       0x8070 SetCoreAttr   0x8080 GetCoreAttr  0x8090 Note2Pitch
//   0x80A0 Pitch2Note     0x80B0 ProcBatch     0x80C0 ProcBatchEx   0x80D0 VoiceTrans   0x80E0 BlockTrans
//   0x80F0 VoiceTransStatus 0x8100 BlockTransStatus 0x8130 SetEffectAttr 0x8140 GetEffectAttr
//   0x8150 ClearEffectWorkArea 0x8160 SetTransIntrHandler 0x8170 SetSpu2IntrHandler 0x8180 StopTrans
//   0x8190 CleanEffectWorkArea 0x81A0 SetEffectMode 0x81B0 SetEffectModeParams 0x81C0/0x81D0 ProcBatch(Ex) with the
//   batch in the request, 0x8F10 sceSdrChangeThreadPriority, 0x9000-0x90F0 user commands, 0xE620/0xE630 start/stop
//   the callback thread. Anything else prints "unknown command".
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0588, SdrRpcDispatch)
{
    const uint32_t command = arg(c, 0);
    const uint32_t data = arg(c, 1);
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x38);
    const uint32_t result = mod(c, g_result);
    auto w = [&](uint32_t i) { return ld32(c, data + 4 * i); };
    auto h = [&](uint32_t i) { return static_cast<uint32_t>(ld16(c, data + 4 * i)); };
    auto sh = [&](uint32_t i) { return static_cast<uint32_t>(static_cast<int32_t>(lds16(c, data + 4 * i))); };

    st32(c, result, 0);
    switch (command & 0xFFF0)
    {
    case 0x8000: st32(c, result, call(c, mod(c, stub::sceSdInit), w(1))); break;
    case 0x8010: call(c, mod(c, stub::sceSdSetParam), h(1), h(2)); break;
    case 0x8020: st32(c, result, call(c, mod(c, stub::sceSdGetParam), h(1)) & 0xFFFF); break;
    case 0x8030: call(c, mod(c, stub::sceSdSetSwitch), h(1), w(2)); break;
    case 0x8040: st32(c, result, call(c, mod(c, stub::sceSdGetSwitch), h(1))); break;
    case 0x8050: call(c, mod(c, stub::sceSdSetAddr), h(1), w(2)); break;
    case 0x8060: st32(c, result, call(c, mod(c, stub::sceSdGetAddr), h(1))); break;
    case 0x8070: call(c, mod(c, stub::sceSdSetCoreAttr), h(1), h(2)); break;
    case 0x8080: st32(c, result, call(c, mod(c, stub::sceSdGetCoreAttr), h(1)) & 0xFFFF); break;
    case 0x8090:
        st32(c, result, call(c, mod(c, stub::sceSdNote2Pitch), h(1), h(2), h(3), sh(4)) & 0xFFFF);
        break;
    case 0x80A0: st32(c, result, call(c, mod(c, stub::sceSdPitch2Note), h(1), h(2), h(3)) & 0xFFFF); break;
    case 0x80B0: st32(c, result, call(c, mod(c, stub::sceSdProcBatch), w(1), w(2), w(3))); break;
    case 0x80C0: st32(c, result, call(c, mod(c, stub::sceSdProcBatchEx), w(1), w(2), w(3), w(4))); break;
    case 0x80D0: st32(c, result, call(c, mod(c, stub::sceSdVoiceTrans), sh(1), h(2), w(3), w(4), w(5))); break;
    case 0x80E0: st32(c, result, call(c, mod(c, stub::sceSdBlockTrans), sh(1), h(2), w(3), w(4), w(5))); break;
    case 0x80F0: st32(c, result, call(c, mod(c, stub::sceSdVoiceTransStatus), sh(1), sh(2))); break;
    case 0x8100: st32(c, result, call(c, mod(c, stub::sceSdBlockTransStatus), sh(1), sh(2))); break;
    case 0x8180: st32(c, result, call(c, mod(c, stub::sceSdStopTrans), w(1))); break;
    case 0x8160:
    {
        // data[1]: the DMA channel (0, anything else = 1); data[2]: install (non-zero) or remove the handler
        const uint32_t channel = w(1) != 0 ? 1 : 0;
        const uint32_t handler = w(2) == 0 ? 0 : mod(c, channel ? fn_SdrTrans1Handler : fn_SdrTrans0Handler);
        st32(c, result, call(c, mod(c, stub::sceSdSetTransIntrHandler), channel, handler, 0));
        break;
    }
    case 0x8170:
        st32(c, result, call(c, mod(c, stub::sceSdSetSpu2IntrHandler), w(1) != 0 ? mod(c, fn_SdrSpu2IrqHandler) : 0, 0));
        break;
    case 0x8130: st32(c, result, call(c, mod(c, stub::sceSdSetEffectAttr), command & 0xF, data)); break;
    case 0x8140: call(c, mod(c, stub::sceSdGetEffectAttr), command & 0xF, mod(c, g_effectAttr)); break;
    case 0x81A0: st32(c, result, call(c, mod(c, stub::sceSdSetEffectMode), command & 0xF, data)); break;
    case 0x81B0: st32(c, result, call(c, mod(c, stub::sceSdSetEffectModeParams), command & 0xF, data)); break;
    case 0x8150: st32(c, result, call(c, mod(c, stub::sceSdClearEffectWorkArea), w(1), w(2), w(3))); break;
    case 0x8190: st32(c, result, call(c, mod(c, stub::sceSdCleanEffectWorkArea), w(1), w(2), w(3))); break;
    case 0x81C0:
    case 0x81D0:
    {
        // the batch (sceSdBatch entries) is in the request from data+8; its count is data's second halfword
        const uint32_t v = (command & 0xFFF0) == 0x81C0
                               ? call(c, mod(c, stub::sceSdProcBatch), data + 8, mod(c, g_batchResults), ld16(c, data + 2))
                               : call(c, mod(c, stub::sceSdProcBatchEx), data + 8, mod(c, g_batchResults),
                                      ld16(c, data + 2), w(1));
        st32(c, result, v);
        st32(c, mod(c, g_batchCount), v);
        break;
    }
    case 0x8F10: st32(c, result, call(c, mod(c, fn_sceSdrChangeThreadPriority), w(1), w(2))); break;
    case 0x9000: case 0x9010: case 0x9020: case 0x9030: case 0x9040: case 0x9050: case 0x9060: case 0x9070:
    case 0x9080: case 0x9090: case 0x90A0: case 0x90B0: case 0x90C0: case 0x90D0: case 0x90E0: case 0x90F0:
    {
        const uint32_t slot = mod(c, g_userCommands) + ((command & 0xF0) >> 2);
        if (ld32(c, slot) != 0)
        {
            c.v0 = ld32(c, slot); // jalr v0: a function that sets no v0 hands back its own address
            st32(c, result, call(c, c.v0, command, data));
        }
        break;
    }
    case 0xE620:
    {
        const uint32_t t = f + 0x18; // iop_thread_t
        st32(c, t + thread::attr, TH_C);
        st32(c, t + thread::entry, mod(c, fn_SdrCallbackThread));
        st32(c, t + thread::stackSize, 0x800);
        st32(c, t + thread::option, 0);
        st32(c, t + thread::priority, ld32(c, mod(c, g_callbackPriority)));
        st32(c, mod(c, g_callbackThread), call(c, mod(c, stub::CreateThread), t));
        call(c, mod(c, stub::StartThread), ld32(c, mod(c, g_callbackThread)), 0);
        call(c, mod(c, stub::Kprintf), mod(c, s_cbCreated));
        break;
    }
    case 0xE630:
        if (static_cast<int32_t>(ld32(c, mod(c, g_callbackThread))) > 0)
        {
            call(c, mod(c, stub::TerminateThread), ld32(c, mod(c, g_callbackThread)));
            call(c, mod(c, stub::DeleteThread), ld32(c, mod(c, g_callbackThread)));
            st32(c, mod(c, g_callbackThread), 0);
            call(c, mod(c, stub::Kprintf), mod(c, s_cbDeleted));
        }
        break;
    default:
        call(c, mod(c, stub::Kprintf), mod(c, s_unknownCmd), command & 0xFFF0);
        break;
    }

    switch (command & 0xFFF0)
    {
    case 0x81C0:
    case 0x81D0: ret(c, mod(c, g_batchCount)); break;
    case 0x8140: ret(c, mod(c, g_effectAttr)); break;
    default: ret(c, result); break;
    }
}
