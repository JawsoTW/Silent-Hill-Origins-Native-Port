/* port 9600 (12-16: "the native graphics list"): the game's 3D goes to our renderer only. Every RenderWare 3D
   draw (models, level, Im3D effects, the object pipe, Rt2d) passes through RxPipelineExecute 0x249038, which builds
   the PS2's VIF/GIF packets and DMA chains for the VU1. With LIBRW ALONE the VU1 programs no longer run (5502) and the
   GS draws nothing (4887), so those packets went nowhere: librw already draws all of it from the game's own calls
   (0141 models, 0237 level, 0144/5400 Im3D). Now the pipe itself is not run: the call is answered "drawn" right away.
   Plain C. PS2X_9600_OFF=1: the pipe runs as before; PS2X_9600_KEEP=atomic,sector,im3d,object,rt2d keeps those. */
#ifndef PS2X_DRAW_9600_H
#define PS2X_DRAW_9600_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
enum
{
    kDraw9600Atomic = 0, /* AtomicDefaultRenderCallBack 0x2544B8 (models, characters, items) */
    kDraw9600Sector = 1, /* the world sector render callback 0x25C078 (the level) */
    kDraw9600Im3D = 2,   /* RwIm3DTransform 0x247FA8, RenderIndexedPrimitive 0x2480A8, RenderPrimitive 0x248250 */
    kDraw9600Object = 3, /* ExecuteObjectPipeline 0x25EDD0 */
    kDraw9600Rt2d = 4,   /* Rt2d 0x308990 / 0x308BE0 */
    kDraw9600Kinds = 5
};
/* which of the 8 callers a call to 0x249038 comes from (its call site), -1 another */
int ps2xDraw9600Kind(uint32_t sourcePc);
/* whether this call to 0x249038 is answered "drawn" without running the PS2 pipe: only with the VU1 programs off
   (vu1Off, 5502: the pipe's packets go nowhere) and that kind not kept. rdram / object (a1) for the geometry's
   "changed since instanced" flag, which the pipe would have cleared (RpGeometry +0x0C, see 0234) */
int ps2xDraw9600Skip(uint8_t *rdram, uint32_t sourcePc, uint32_t object, int vu1Off);
/* the log line (once a minute, from the game thread): calls answered and run, by kind */
void ps2xDraw9600Log(int64_t nowMs);
#ifdef __cplusplus
}
#endif
#endif
