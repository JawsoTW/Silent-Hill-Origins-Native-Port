// port 4100: what each psp_tool output is made by, written into its .stamp. Raise a number when psp_tool makes that
// output differently. The launcher includes this too, so its Play only starts psp_tool --quick when a stamp is from
// another version (or a disc changed, or a file is missing).
#pragma once

#define PSP_TOOL_V2 "psp_tool 3500: SH_psp_v2.pak 7" // 2: ports 4429-4431, 4436 (models paired by shape, items at the PS2 size and the PSP places); 3: 4440 (item size by vertex box); 4: 4443-4445 (untextured props, narrow / 16 / 32-bit textures, model textures from every TXD); 5: 8304 (characters refitted to the PS2's bind pose, the PSP tongue picture, items on the PS2's bones / size / spot); 6: 8305 (zone props with PSP ITEMS alone, the drip stand made rigid); 7: 8307 (the PSP rooms' breakable / animated pieces)

#define PSP_TOOL_LIGHT "psp_tool 3500: psp_lighting.txt 1"
#define PSP_TOOL_ROOM "psp_tool 3500: psp_room_light.bin 1"
#define PSP_TOOL_MOVIES "psp_tool 3500: movies 1"
