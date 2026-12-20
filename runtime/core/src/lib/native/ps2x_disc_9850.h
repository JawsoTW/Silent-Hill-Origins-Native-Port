/* port 9850 (12-17: disc reading fully native). See ps2x_disc_9850.c. Plain C. */
#ifndef PS2X_DISC_9850_H
#define PS2X_DISC_9850_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* once, at the first question: on = the game's files are native (3101), the sound is native (9500) and the off
   switch is not set. off: 1 = PS2X_9850_OFF=1 or disc=iop in sho_pc.ini. Returns on. */
int ps2xDisc9850Setup(int filesNative, int soundNative, int off);
int ps2xDisc9850On(void);

/* SifLoadModule: 1 = this IOP module is not loaded (RTFSSIOP.IRX, CDVDSTM.IRX while on). leaf: upper case, no
   folder, no ";1". */
int ps2xDisc9850SkipModule(const char *leaf);

/* the RTF server's calls that 3101 still sent to the IOP (1 set up, 7 device type, 9-13 HDD and shut down, and any
   other). in0 = the first word the game sent. out = the reply words (out[0] first), *outWords how many of them to
   write (never more than 8; the rest of the game's reply buffer is left). Returns 1 when answered here. */
int ps2xDisc9850Answer(uint32_t function, uint32_t in0, uint32_t out[8], uint32_t *outWords);

/* the EE's stop command (SIF command 4 to rtfssiop, CdStreamSendStop 0x2748C8): counted, nothing to stop */
void ps2xDisc9850Stop(uint32_t word);

/* the fake address of the file table the set-up reply gives (rtfssiop's own is an IOP address; only RWA used it) */
#define PS2X_DISC_9850_TABLE 0x001FF000u

#ifdef __cplusplus
}
#endif

#endif
