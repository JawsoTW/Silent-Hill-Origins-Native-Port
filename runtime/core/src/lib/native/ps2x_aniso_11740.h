/* port 11740 (12-24: "we could do them all"): TEXTURE FILTERING in PC SETTINGS > Graphics: OFF (the default:
   each texture as the game asks for it), 2x, 4x, 8x, 16x. Floors, roads and walls seen at a shallow angle stay sharp
   further away (anisotropic filtering). Never locked, never set by GRAPHICS MODE. Only for textures the game draws
   smooth (linear): pixel-sharp ones (nearest) keep their PS2 look. Clamped to what the GPU can do. Every renderer
   gets it the same way: librw's OpenGL calls set it (cmake/LibrwGl3.cmake: setFilterMode), and OpenGL, Vulkan and
   DirectX 9 already pass it through (texParams). The joined meshes' texture arrays (8147) get it too.
   PS2X_11740_OFF=1: never applied (the line still shows). Log lines "[librw] port 11740:". Plain C. */
#ifndef PS2X_ANISO_11740_H
#define PS2X_ANISO_11740_H

#ifdef __cplusplus
extern "C" {
#endif

enum { kAniso11740Off = 0, kAniso11740X2 = 1, kAniso11740X4 = 2, kAniso11740X8 = 3, kAniso11740X16 = 4, kAniso11740Count = 5 };
/* the option (ini texture_filtering=off|2x|4x|8x|16x) */
int ps2xAniso11740Level(void);
void ps2xAniso11740SetLevel(int level);
int ps2xAniso11740Parse(const char *text);
const char *ps2xAniso11740IniName(int level);
const char *ps2xAniso11740MenuName(int level);
int ps2xAniso11740Available(void);
/* the anisotropy to use for a texture: its own (texAniso, 1 = none) when the option is OFF or the filter is not a
   smooth one, else the larger of its own and the option's (2..16). The caller clamps to the GPU's most */
int ps2xAniso11740For(int texAniso, int linear);

#ifdef __cplusplus
}
#endif

#endif
