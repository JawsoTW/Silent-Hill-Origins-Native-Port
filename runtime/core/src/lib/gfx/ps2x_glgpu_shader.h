// port 6620: the game's OpenGL shaders (GLSL 330, as written for OpenGL) made into SPIR-V for SDL_GPU (Vulkan; DirectX 12
// through SPIRV-Cross later), with what the OpenGL-on-SDL_GPU layer (ps2x_glgpu.cpp) needs to know about each stage:
// where each loose uniform sits in the stage's uniform block, which sampler slot each texture uniform has, and which
// location each vertex input has. glslang compiles both stages as one program (inputs and outputs matched by name,
// as OpenGL links them) with Vulkan's relaxed rules (loose uniforms gathered into one uniform block per stage); the
// SPIR-V is then renumbered to SDL_GPU's slots: vertex textures set 0, vertex uniforms set 1, fragment textures set
// 2, fragment uniforms set 3.
#pragma once
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace ps2x::glgpu
{
enum class UKind : uint8_t
{
    Float,
    Int,
    UInt,
    Bool
};

struct UMember // a loose uniform in a stage's uniform block (std140 offsets)
{
    std::string name;      // as declared ("uClamp", "lights" for an array)
    uint32_t offset = 0;   // bytes into the block
    uint32_t arraySize = 1;
    uint32_t arrayStride = 0;
    uint32_t matrixStride = 0; // 0: not a matrix
    uint32_t columns = 1, rows = 1; // a vec3 = 1 column of 3 rows; a mat4 = 4 columns of 4
    UKind kind = UKind::Float;
};

struct UBlock // an explicit uniform block (librw's "layout(std140) uniform State {...}")
{
    std::string name;
    uint32_t size = 0;
    uint32_t slot = 0; // SDL_GPU uniform slot (the loose uniforms' block is slot 0)
    int glBinding = -1; // its "layout(binding = n)" if it had one
};

struct Stage
{
    std::vector<uint32_t> spirv;
    uint32_t uniformSize = 0; // the loose uniforms' block (0: none)
    std::vector<UMember> members;
    std::vector<std::pair<std::string, uint32_t>> samplers; // texture uniform -> sampler slot
    std::vector<bool> samplerIsInt;                        // usampler2D / isampler2D (by slot)
    std::vector<bool> samplerIsArr9951;                    // port 9951: sampler2DArray (by slot)
    std::vector<UBlock> blocks;
    uint32_t numUniformBuffers = 0;
};

struct Program
{
    Stage vs, fs;
    std::vector<std::pair<std::string, int>> inputs; // vertex inputs: name -> location
};

// attribs: names given glBindAttribLocation before linking (location forced to that number)
bool compileProgram(const std::string &vsSrc, const std::string &fsSrc, const std::vector<std::pair<std::string, int>> &attribs, Program &out,
                    std::string &log);
// port 6651: DIRECTX 9: texelFetch / textureSize made shader-model-3 reads (each texture read so gets a uniform
// vec4 ps2x9Size_<name>: width, height, 1 / width, 1 / height, for the caller to fill)
void setShaderModel3(bool on);
} // namespace ps2x::glgpu
