// rwa 0x12A70 Object *SampleSuspend(Object *o): the SPU2 sample voice class's per-pass step (its suspend slot).
// Nothing happens unless o[0x64] > 0. The state o[0x68] (3-8, by a jump table at 0x1DA54) moves on by the
// request o[0x60] (1 stop, 2 play, 3 pause); p = o + 0x40:
//   3 stopped: the volumes set once (p[0x110]); unless asked to stop, becomes 4 and goes on as 4
//   4 starting: the pitch zeroed once; when the stream has data (SampleStreamTick): on pause and the stream held,
//     5; on play, the voices started (fresh: pitch, start addresses, key on) or resumed (volumes, pitch) and 6.
//     Without data p[0x104] = (played slot == filled slot). Asked to stop: 3
//   5 paused: on stop the voices are keyed off, 3 (p[0x110] cleared); on play, started or resumed as in 4, 6
//   6 playing: the next loop address queued (unless p[0x10C]); stream tick; when the voices reached their end
//     (SampleVoicesCheck): stream tick, the pitch set again when p[0x118] asked, and when the played slot caught
//     up the volumes are muted (0x27614) and 7; then on pause muted and 4, on stop keyed off and 8
//   7 starved: the pitch zeroed once; with data again and asked to play: volumes and pitch back, 6; on pause 4;
//     on stop keyed off and 8
//   8 stopping: when the voices are silent, 3
// Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SampleVolumesSet = 0x11F08, SamplePitchZero = 0x11D4C, SampleStreamTick = 0x1160C;
static constexpr uint32_t SampleStreamHeld = 0x11764, SamplePitchSet = 0x11E00, SampleStartAddrsSet = 0x11C00;
static constexpr uint32_t SampleVoicesKeyOn = 0x11CAC, SampleVoicesKeyOff = 0x11D14, SamplePitchRestore = 0x11D54;
static constexpr uint32_t SampleQueueNext = 0x11A10, SampleVoicesCheck = 0x11770, SampleVoicesSilent = 0x11D64;
static constexpr uint32_t g_mutedVolumes = 0x27614;

IOP_DECOMP(rwa, 0x12A70, SampleSuspend)
{
    const uint32_t o = arg(c, 0), p = o + 0x40;
    frame(c, 0x20);
    auto state = [&](uint32_t s) { st32(c, o + 0x68, s); };
    // start the voices fresh, or resume them (shared by states 4 and 5)
    auto startOrResume = [&]() {
        if (ld32(c, p + 0x10C) == 0)
        {
            call(c, mod(c, SamplePitchSet), o, ld32(c, p + 0x38));
            call(c, mod(c, SampleStartAddrsSet), o);
            call(c, mod(c, SampleVoicesKeyOn), o);
        }
        else
        {
            call(c, mod(c, SampleVolumesSet), o, ld32(c, p + 0x40));
            call(c, mod(c, SamplePitchRestore), o);
        }
    };
    if (static_cast<int32_t>(ld32(c, o + 0x64)) > 0)
    {
        const uint32_t request = ld32(c, o + 0x60);
        switch (ld32(c, o + 0x68))
        {
        case 3:
            if (ld32(c, p + 0x110) == 0)
            {
                call(c, mod(c, SampleVolumesSet), o, ld32(c, p + 0x40));
                st32(c, p + 0x110, 1);
            }
            if (request == 1)
                break;
            state(4);
            [[fallthrough]];
        case 4:
            if (ld32(c, p + 0x110) == 0)
            {
                call(c, mod(c, SamplePitchZero), o);
                st32(c, p + 0x110, 1);
            }
            if (call(c, mod(c, SampleStreamTick), o) != 0)
            {
                if (request == 3)
                {
                    if (call(c, mod(c, SampleStreamHeld), o) != 0)
                        state(5);
                }
                else if (request == 2)
                {
                    startOrResume();
                    state(6);
                }
            }
            else
                st32(c, p + 0x104, ld32(c, p + 0xFC) == ld32(c, p + 0xF8) ? 1 : 0);
            if (request == 1)
                state(3);
            break;
        case 5:
            if (request == 1)
            {
                call(c, mod(c, SampleVoicesKeyOff), o);
                state(3);
                st32(c, p + 0x110, 0);
            }
            else if (request == 2)
            {
                startOrResume();
                state(6);
            }
            break;
        case 6:
            if (ld32(c, p + 0x10C) == 0)
                call(c, mod(c, SampleQueueNext), o);
            call(c, mod(c, SampleStreamTick), o);
            if (call(c, mod(c, SampleVoicesCheck), o) == 0)
                break;
            call(c, mod(c, SampleStreamTick), o);
            if (ld32(c, p + 0x118) != 0)
            {
                call(c, mod(c, SamplePitchSet), o, ld32(c, p + 0x38));
                st32(c, p + 0x118, 0);
            }
            if (ld32(c, p + 0x104) != 0)
            {
                call(c, mod(c, SampleVolumesSet), o, mod(c, g_mutedVolumes));
                state(7);
            }
            if (request == 3)
            {
                call(c, mod(c, SampleVolumesSet), o, mod(c, g_mutedVolumes));
                state(4);
            }
            else if (request == 1)
            {
                call(c, mod(c, SampleVoicesKeyOff), o);
                state(8);
            }
            break;
        case 7:
            if (ld32(c, p + 0x110) == 0)
            {
                call(c, mod(c, SamplePitchZero), o);
                st32(c, p + 0x110, 1);
            }
            if (call(c, mod(c, SampleStreamTick), o) != 0 && request == 2)
            {
                call(c, mod(c, SampleVolumesSet), o, ld32(c, p + 0x40));
                call(c, mod(c, SamplePitchRestore), o);
                st32(c, p + 0x104, 0);
                state(6);
            }
            if (request == 3)
                state(4);
            if (request == 1)
            {
                call(c, mod(c, SampleVoicesKeyOff), o);
                state(8);
            }
            break;
        case 8:
            if (call(c, mod(c, SampleVoicesSilent), o) != 0)
                state(3);
            break;
        default:
            break;
        }
    }
    ret(c, o);
}
