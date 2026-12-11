// port 6627: SPIR-V (from ps2x_glgpu_shader.cpp) made into HLSL shader model 5.1 for SDL_GPU's DirectX 12 driver, then
// into DXBC by Windows' own shader compiler (d3dcompiler_47.dll, part of Windows 10 and 11; nothing shipped with the
// game). The descriptor sets 6620 gives (vertex textures 0, vertex uniforms 1, fragment textures 2, fragment
// uniforms 3) become register spaces 0-3, as SDL_GPU wants them on DirectX 12; vertex inputs are TEXCOORD<location>.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace ps2x::glgpu
{
// fsSpirv (a vertex shader's only): the fragment shader it feeds; outputs it doesn't read are left out (port 6643)
bool spirvToHlsl(const std::vector<uint32_t> &spirv, std::string &hlsl, std::string &log, const std::vector<uint32_t> *fsSpirv = nullptr);
// DXBC from the HLSL (vertex: vs_5_1, else ps_5_1). Windows only (false elsewhere)
bool hlslToDxbc(const std::string &hlsl, bool vertex, std::vector<uint8_t> &dxbc, std::string &log);
// port 6650: the same for any target ("vs_5_1", "ps_3_0", ...); shader model 3 kept as gs_shaders/sm3_<hash>.bin
bool hlslToBytecode(const std::string &hlsl, const char *target, std::vector<uint8_t> &code, std::string &log);

// port 6650: DIRECTX 9 (shader model 3, ps2x_glgpu_sm3.cpp). SPIRV-Cross's shader-model-3 HLSL, made fit for
// D3D9: the uniform block becomes float4 registers ps2xC[] from c0; each texture's sampler register is its SDL_GPU
// slot; gl_HalfPixel (SPIRV-Cross's half-pixel fix) is register c<halfPixelReg>.
// The registers from the std140 block's bytes: identity: the bytes as they are, then each move (its int / uint / bool
// values, which D3D9 holds as floats); else (port 6651: a block too big for the registers, laid out tighter) zeros,
// then each move. src / dst count floats (4 bytes) from the block's / the registers' start
struct Sm3Move
{
    uint32_t src, dst;
    bool isInt;
};
struct Sm3Info
{
    bool identity = true;
    std::vector<Sm3Move> moves;
    uint32_t regs = 0;           // float4 registers the block takes
    uint32_t halfPixelReg = ~0u; // (vertex shaders: ~0u when not used)
    uint32_t viewportReg = ~0u;  // port 6652 (vertex shaders): x scale, y scale, x offset, y offset of the position
};
// port 6651: 6642's loop work on shader model 3 HLSL (tex2D in a loop -> tex2Dlod level 0, loops kept loops)
void loopSafeSm3(std::string &hlsl);
// fsSpirv (a vertex shader's only): the pixel shader it feeds; outputs it doesn't read are left out (port 6651: shader
// model 3 has 10 of them)
bool spirvToHlsl30(const std::vector<uint32_t> &spirv, std::string &hlsl, Sm3Info &info, std::string &log,
                   const std::vector<uint32_t> *fsSpirv = nullptr);
} // namespace ps2x::glgpu
