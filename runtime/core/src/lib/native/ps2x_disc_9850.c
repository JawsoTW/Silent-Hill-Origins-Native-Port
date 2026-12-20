/* port 9850 (12-17: "make disc reading fully native"). Plain C.

   Since port 3101 the game's file opens, reads, seeks and closes on RenderWare's "RTF" server (0x525446) are
   answered on the PC the moment the game asks, straight from the disc image into game memory. What was still left
   on the emulated IOP:
     - RTFSSIOP.IRX itself, with its RPC thread and its async file thread (that thread spun for IOP time), and
       CDVDSTM.IRX (IOP-side disc streaming). Only RWA used them (music streams, its TkSky reads); RWA is native
       since 9500, so nothing calls them any more.
     - call 1 "set up" (once, CdDeviceCreate 0x2742F8): rtfssiop makes its table of files and replies with its
       address. The EE only checks it is not 0 and hands it to RWA (InitSound 0x1D9270 -> 0x2EB7C8 -> RWA command
       0x30), which 9500 answers without looking at it.
     - call 7 "device type" (CdStreamOpen 0x273A90, before EVERY file open, blocking): rtfssiop only notes it. This
       was a full EE -> IOP -> EE round trip per file.
     - calls 9-12 (HDD; the game never sends them) and 13 (shut down, CloseRpcDevice 0x2749A8).
     - the EE's stop command (SIF command 4, CdStreamSendStop 0x2748C8; not seen in logs: native reads finish at once).

   Side by side (ours / PS2Recomp / real PS2):
     1  reply {table != 0}, handles noted        / rtfssiop run on the IOP CPU: same reply / same, after IOP threads run
     7  device noted, nothing sent back          / same, through an IOP RPC thread turn  / same, ~1 IOP RPC round trip
     9-13 reply words 0                          / rtfssiop's answers (HDD: fails)      / same
     stop: nothing to stop (reads are done)      / rtfssiop: no read in flight -> nothing/ stops the read-ahead
   The calls are blocking with no callback, so the game sees the same replies, only without the wait.

   Off: PS2X_9850_OFF=1 or disc=iop in sho_pc.ini, and always when files=iop (3101 off) or the sound runs on the IOP
   (9500 off): then RTFSSIOP and CDVDSTM load and get these calls as before. */
#include "ps2x_disc_9850.h"

#include <stdio.h>
#include <string.h>

static struct
{
    int setUp, on;
    uint32_t handles, device;
    uint32_t setups, devices, others, stops, shutdowns;
} g9850;

int ps2xDisc9850Setup(int filesNative, int soundNative, int off)
{
    if (g9850.setUp)
        return g9850.on;
    g9850.setUp = 1;
    g9850.device = 2u;
    g9850.on = filesNative && soundNative && !off;
    if (g9850.on)
        fprintf(stderr, "[files] port 9850: disc reading fully native: RTFSSIOP and CDVDSTM not loaded into the emulated IOP; "
                        "set up, device type and shut down answered by the PC (PS2X_9850_OFF=1 or disc=iop: as before)\n");
    else
        fprintf(stderr, "[files] port 9850 off (%s): RTFSSIOP and CDVDSTM load into the emulated IOP as before\n",
                off ? "PS2X_9850_OFF=1 or disc=iop" : !filesNative ? "files=iop" : "the sound runs on the IOP (9500 off)");
    return g9850.on;
}

int ps2xDisc9850On(void) { return g9850.on; }

int ps2xDisc9850SkipModule(const char *leaf)
{
    if (!g9850.on || !leaf)
        return 0;
    return strcmp(leaf, "RTFSSIOP.IRX") == 0 || strcmp(leaf, "CDVDSTM.IRX") == 0;
}

int ps2xDisc9850Answer(uint32_t function, uint32_t in0, uint32_t out[8], uint32_t *outWords)
{
    uint32_t i;
    if (!g9850.on || !out || !outWords)
        return 0;
    for (i = 0; i < 8u; ++i)
        out[i] = 0u;
    *outWords = 0u;
    switch (function)
    {
    case 1: /* set up {count, open word, 0x30, 0x10, flag, word}: reply 0x20 bytes, word 0 = the table (not 0) */
        g9850.handles = in0;
        out[0] = PS2X_DISC_9850_TABLE;
        *outWords = 8u;
        if (g9850.setups++ == 0u)
            fprintf(stderr, "[files] port 9850: set up for %u files answered natively (rtfssiop's table not needed)\n", in0);
        return 1;
    case 7: /* device type {type}: no reply */
        if (in0 != 2u && in0 != g9850.device)
            fprintf(stderr, "[files] port 9850: the game set device %u (not the disc); its files are still read natively\n", in0);
        g9850.device = in0;
        ++g9850.devices;
        return 1;
    case 13: /* shut down: reply 0x10 bytes of 0 */
        *outWords = 4u;
        ++g9850.shutdowns;
        fprintf(stderr, "[files] port 9850: shut down: %u set ups, %u device calls and %u stops answered without the IOP\n",
                g9850.setups, g9850.devices, g9850.stops);
        return 1;
    default: /* 9-12 HDD and anything else: rtfssiop's would fail; 0s, logged */
        *outWords = 4u;
        if (g9850.others++ < 20u)
            fprintf(stderr, "[files] port 9850: RTF call %u (not expected) answered with 0s\n", function);
        return 1;
    }
}

void ps2xDisc9850Stop(uint32_t word)
{
    if (g9850.stops++ < 10u)
        fprintf(stderr, "[files] port 9850: stop for file %u: nothing reading ahead (native reads finish at once)\n", word & 0xFFu);
}
