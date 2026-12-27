// port 6611: the drawing layer's OpenGL backend, our own code (raylib is gone from the build). ps2x::gfx keeps the
// calls the game made through raylib (6610), and this file does what raylib 5.5 did for each of them on OpenGL 3.3
// core, step for step, so the pictures stay the same: one batch of quads / triangles / lines (8192 quads, 256 draw
// calls, depth -1 + 1/20000 per rlEnd for flat drawing), the same default shader and attribute slots (0 position,
// 1 texcoord, 2 normal, 3 colour), the same matrix stack, blend modes, texture and render-target set-up, and the same
// points where the batch is drawn. The order of operations follows raylib's rlgl.h / rcore.c / rtextures.c /
// rshapes.c / rtext.c / rmodels.c (zlib licence, Copyright (c) 2013-2024 Ramon Santamaria, @raysan5): this is an
// altered version written for this game, not the original. OpenGL comes through librw's loader (rwglad, the same
// function pointers librw itself uses).
#include "ps2x_gfx.h"
#include "ps2x_gfx_ogl.h"
#include "src/gl/glad/glad.h"
#include "ps2x_gfx_vk_gl.h" // port 8501
#include "../native/ps2x_glstate_9602.h" // port 9602
#include "../native/ps2x_render.h" // port 10510
#if defined(PS2X_GLGPU)
namespace ps2x::glgpu { bool running(); } // port 9602: (ps2x_glgpu.h's: the OpenGL calls answered on SDL_GPU)
#endif
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace gfx = ps2x::gfx;

#ifndef GL_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_TEXTURE_MAX_ANISOTROPY_EXT 0x84FE
#endif
#ifndef GL_TEXTURE_CUBE_MAP_SEAMLESS
#define GL_TEXTURE_CUBE_MAP_SEAMLESS 0x884F
#endif

namespace
{
constexpr int kBatchElements = 8192; // (quads)
constexpr int kBatchDrawCalls = 256;
constexpr int kMaxTextureUnits = 4;
constexpr int kMatrixStack = 32;
constexpr int kMaxShaderLocs = 32;

using gfx::Matrix;

Matrix identity()
{
    Matrix m{};
    m.m0 = m.m5 = m.m10 = m.m15 = 1.0f;
    return m;
}

Matrix multiply(const Matrix &left, const Matrix &right) // (rlMatrixMultiply)
{
    Matrix r{};
    r.m0 = left.m0 * right.m0 + left.m1 * right.m4 + left.m2 * right.m8 + left.m3 * right.m12;
    r.m1 = left.m0 * right.m1 + left.m1 * right.m5 + left.m2 * right.m9 + left.m3 * right.m13;
    r.m2 = left.m0 * right.m2 + left.m1 * right.m6 + left.m2 * right.m10 + left.m3 * right.m14;
    r.m3 = left.m0 * right.m3 + left.m1 * right.m7 + left.m2 * right.m11 + left.m3 * right.m15;
    r.m4 = left.m4 * right.m0 + left.m5 * right.m4 + left.m6 * right.m8 + left.m7 * right.m12;
    r.m5 = left.m4 * right.m1 + left.m5 * right.m5 + left.m6 * right.m9 + left.m7 * right.m13;
    r.m6 = left.m4 * right.m2 + left.m5 * right.m6 + left.m6 * right.m10 + left.m7 * right.m14;
    r.m7 = left.m4 * right.m3 + left.m5 * right.m7 + left.m6 * right.m11 + left.m7 * right.m15;
    r.m8 = left.m8 * right.m0 + left.m9 * right.m4 + left.m10 * right.m8 + left.m11 * right.m12;
    r.m9 = left.m8 * right.m1 + left.m9 * right.m5 + left.m10 * right.m9 + left.m11 * right.m13;
    r.m10 = left.m8 * right.m2 + left.m9 * right.m6 + left.m10 * right.m10 + left.m11 * right.m14;
    r.m11 = left.m8 * right.m3 + left.m9 * right.m7 + left.m10 * right.m11 + left.m11 * right.m15;
    r.m12 = left.m12 * right.m0 + left.m13 * right.m4 + left.m14 * right.m8 + left.m15 * right.m12;
    r.m13 = left.m12 * right.m1 + left.m13 * right.m5 + left.m14 * right.m9 + left.m15 * right.m13;
    r.m14 = left.m12 * right.m2 + left.m13 * right.m6 + left.m14 * right.m10 + left.m15 * right.m14;
    r.m15 = left.m12 * right.m3 + left.m13 * right.m7 + left.m14 * right.m11 + left.m15 * right.m15;
    return r;
}

void toFloat(const Matrix &m, float *f) // (rlMatrixToFloat: column by column)
{
    const float v[16] = {m.m0, m.m1, m.m2, m.m3, m.m4, m.m5, m.m6, m.m7, m.m8, m.m9, m.m10, m.m11, m.m12, m.m13, m.m14, m.m15};
    std::memcpy(f, v, sizeof v);
}

Matrix transpose(const Matrix &m)
{
    Matrix r{};
    r.m0 = m.m0; r.m1 = m.m4; r.m2 = m.m8; r.m3 = m.m12;
    r.m4 = m.m1; r.m5 = m.m5; r.m6 = m.m9; r.m7 = m.m13;
    r.m8 = m.m2; r.m9 = m.m6; r.m10 = m.m10; r.m11 = m.m14;
    r.m12 = m.m3; r.m13 = m.m7; r.m14 = m.m11; r.m15 = m.m15;
    return r;
}

Matrix invert(const Matrix &mat) // (rlMatrixInvert)
{
    Matrix r{};
    const float a00 = mat.m0, a01 = mat.m1, a02 = mat.m2, a03 = mat.m3;
    const float a10 = mat.m4, a11 = mat.m5, a12 = mat.m6, a13 = mat.m7;
    const float a20 = mat.m8, a21 = mat.m9, a22 = mat.m10, a23 = mat.m11;
    const float a30 = mat.m12, a31 = mat.m13, a32 = mat.m14, a33 = mat.m15;
    const float b00 = a00 * a11 - a01 * a10, b01 = a00 * a12 - a02 * a10, b02 = a00 * a13 - a03 * a10;
    const float b03 = a01 * a12 - a02 * a11, b04 = a01 * a13 - a03 * a11, b05 = a02 * a13 - a03 * a12;
    const float b06 = a20 * a31 - a21 * a30, b07 = a20 * a32 - a22 * a30, b08 = a20 * a33 - a23 * a30;
    const float b09 = a21 * a32 - a22 * a31, b10 = a21 * a33 - a23 * a31, b11 = a22 * a33 - a23 * a32;
    const float invDet = 1.0f / (b00 * b11 - b01 * b10 + b02 * b09 + b03 * b08 - b04 * b07 + b05 * b06);
    r.m0 = (a11 * b11 - a12 * b10 + a13 * b09) * invDet;
    r.m1 = (-a01 * b11 + a02 * b10 - a03 * b09) * invDet;
    r.m2 = (a31 * b05 - a32 * b04 + a33 * b03) * invDet;
    r.m3 = (-a21 * b05 + a22 * b04 - a23 * b03) * invDet;
    r.m4 = (-a10 * b11 + a12 * b08 - a13 * b07) * invDet;
    r.m5 = (a00 * b11 - a02 * b08 + a03 * b07) * invDet;
    r.m6 = (-a30 * b05 + a32 * b02 - a33 * b01) * invDet;
    r.m7 = (a20 * b05 - a22 * b02 + a23 * b01) * invDet;
    r.m8 = (a10 * b10 - a11 * b08 + a13 * b06) * invDet;
    r.m9 = (-a00 * b10 + a01 * b08 - a03 * b06) * invDet;
    r.m10 = (a30 * b04 - a31 * b02 + a33 * b00) * invDet;
    r.m11 = (-a20 * b04 + a21 * b02 - a23 * b00) * invDet;
    r.m12 = (-a10 * b09 + a11 * b07 - a12 * b06) * invDet;
    r.m13 = (a00 * b09 - a01 * b07 + a02 * b06) * invDet;
    r.m14 = (-a30 * b03 + a31 * b01 - a32 * b00) * invDet;
    r.m15 = (a20 * b03 - a21 * b01 + a22 * b00) * invDet;
    return r;
}

struct DrawCall
{
    int mode = gfx::RL_QUADS;
    int vertexCount = 0;
    int vertexAlignment = 0;
    unsigned int textureId = 0;
};

struct Batch
{
    float vertices[kBatchElements * 4 * 3];
    float texcoords[kBatchElements * 4 * 2];
    float normals[kBatchElements * 4 * 3];
    unsigned char colors[kBatchElements * 4 * 4];
    unsigned int indices[kBatchElements * 6];
    unsigned int vao = 0;
    unsigned int vbo[5] = {};
    DrawCall draws[kBatchDrawCalls];
    int drawCounter = 1;
    float currentDepth = -1.0f;
};

struct State
{
    bool ready = false;
    Batch *batch = nullptr;
    int vertexCounter = 0;
    float texcoordx = 0.0f, texcoordy = 0.0f;
    float normalx = 0.0f, normaly = 0.0f, normalz = 0.0f;
    unsigned char colorr = 0, colorg = 0, colorb = 0, colora = 0;
    int currentMatrixMode = 0;
    Matrix *currentMatrix = nullptr;
    Matrix modelview = identity(), projection = identity(), transform = identity();
    bool transformRequired = false;
    Matrix stack[kMatrixStack];
    int stackCounter = 0;
    unsigned int defaultTextureId = 0;
    unsigned int activeTextureId[kMaxTextureUnits] = {};
    unsigned int defaultVShaderId = 0, defaultFShaderId = 0, defaultShaderId = 0;
    int *defaultShaderLocs = nullptr;
    unsigned int currentShaderId = 0;
    int *currentShaderLocs = nullptr;
    int currentBlendMode = 0; // (RL_BLEND_ALPHA, set at start)
    int glBlendSrcFactor = 0, glBlendDstFactor = 0, glBlendEquation = 0;
    int glBlendSrcFactorRGB = 0, glBlendDestFactorRGB = 0, glBlendSrcFactorAlpha = 0, glBlendDestFactorAlpha = 0;
    int glBlendEquationRGB = 0, glBlendEquationAlpha = 0;
    bool glCustomBlendModeModified = false;
    int framebufferWidth = 0, framebufferHeight = 0;
};
State S;

DrawCall &lastDraw() { return S.batch->draws[S.batch->drawCounter - 1]; }

void setAlignment(DrawCall &d)
{
    if (d.mode == gfx::RL_LINES)
        d.vertexAlignment = d.vertexCount < 4 ? d.vertexCount : d.vertexCount % 4;
    else if (d.mode == gfx::RL_TRIANGLES)
        d.vertexAlignment = d.vertexCount < 4 ? 1 : 4 - d.vertexCount % 4;
    else
        d.vertexAlignment = 0;
}

unsigned int compileShader(const char *code, unsigned int type)
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::compile(code, type == GL_VERTEX_SHADER);
    unsigned int id = glCreateShader(type);
    glShaderSource(id, 1, &code, nullptr);
    GLint ok = 0;
    glCompileShader(id);
    glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
    if (ok == GL_FALSE)
    {
        GLint len = 0;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &len);
        if (len > 0)
        {
            char *log = static_cast<char *>(std::calloc(static_cast<size_t>(len), 1));
            glGetShaderInfoLog(id, len, nullptr, log);
            std::fprintf(stderr, "[gfx] port 6611: shader %u didn't compile: %s\n", id, log);
            std::free(log);
        }
        vgl8501::DeleteShader(id);
        id = 0;
    }
    return id;
}

unsigned int linkProgram(unsigned int vs, unsigned int fs) // (rlLoadShaderProgram: the attribute slots by name)
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::link(vs, fs);
    unsigned int program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glBindAttribLocation(program, 0, "vertexPosition");
    glBindAttribLocation(program, 1, "vertexTexCoord");
    glBindAttribLocation(program, 2, "vertexNormal");
    glBindAttribLocation(program, 3, "vertexColor");
    glBindAttribLocation(program, 4, "vertexTangent");
    glBindAttribLocation(program, 5, "vertexTexCoord2");
    glBindAttribLocation(program, 7, "vertexBoneIds");
    glBindAttribLocation(program, 8, "vertexBoneWeights");
    glLinkProgram(program);
    GLint ok = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (ok == GL_FALSE)
    {
        GLint len = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &len);
        if (len > 0)
        {
            char *log = static_cast<char *>(std::calloc(static_cast<size_t>(len), 1));
            glGetProgramInfoLog(program, len, nullptr, log);
            std::fprintf(stderr, "[gfx] port 6611: shader program didn't link: %s\n", log);
            std::free(log);
        }
        vgl8501::DeleteProgram(program);
        program = 0;
    }
    return program;
}

const char *kDefaultVs = "#version 330                       \n"
                         "in vec3 vertexPosition;            \n"
                         "in vec2 vertexTexCoord;            \n"
                         "in vec4 vertexColor;               \n"
                         "out vec2 fragTexCoord;             \n"
                         "out vec4 fragColor;                \n"
                         "uniform mat4 mvp;                  \n"
                         "void main()                        \n"
                         "{                                  \n"
                         "    fragTexCoord = vertexTexCoord; \n"
                         "    fragColor = vertexColor;       \n"
                         "    gl_Position = mvp*vec4(vertexPosition, 1.0); \n"
                         "}                                  \n";
const char *kDefaultFs = "#version 330       \n"
                         "in vec2 fragTexCoord;              \n"
                         "in vec4 fragColor;                 \n"
                         "out vec4 finalColor;               \n"
                         "uniform sampler2D texture0;        \n"
                         "uniform vec4 colDiffuse;           \n"
                         "void main()                        \n"
                         "{                                  \n"
                         "    vec4 texelColor = texture(texture0, fragTexCoord);   \n"
                         "    finalColor = texelColor*colDiffuse*fragColor;        \n"
                         "}                                  \n";

void loadDefaultShader()
{
    S.defaultShaderLocs = static_cast<int *>(std::calloc(kMaxShaderLocs, sizeof(int)));
    for (int i = 0; i < kMaxShaderLocs; ++i)
        S.defaultShaderLocs[i] = -1;
    S.defaultVShaderId = compileShader(kDefaultVs, GL_VERTEX_SHADER);
    S.defaultFShaderId = compileShader(kDefaultFs, GL_FRAGMENT_SHADER);
    S.defaultShaderId = linkProgram(S.defaultVShaderId, S.defaultFShaderId);
    if (S.defaultShaderId > 0)
    {
        int *l = S.defaultShaderLocs;
        l[gfx::SHADER_LOC_VERTEX_POSITION] = vgl8501::GetAttribLocation(S.defaultShaderId, "vertexPosition");
        l[gfx::SHADER_LOC_VERTEX_TEXCOORD01] = vgl8501::GetAttribLocation(S.defaultShaderId, "vertexTexCoord");
        l[gfx::SHADER_LOC_VERTEX_COLOR] = vgl8501::GetAttribLocation(S.defaultShaderId, "vertexColor");
        l[gfx::SHADER_LOC_MATRIX_MVP] = vgl8501::GetUniformLocation(S.defaultShaderId, "mvp");
        l[gfx::SHADER_LOC_COLOR_DIFFUSE] = vgl8501::GetUniformLocation(S.defaultShaderId, "colDiffuse");
        l[gfx::SHADER_LOC_MAP_DIFFUSE] = vgl8501::GetUniformLocation(S.defaultShaderId, "texture0");
    }
}

void loadBatch()
{
    S.batch = new Batch();
    Batch &b = *S.batch;
    std::memset(b.vertices, 0, sizeof b.vertices);
    std::memset(b.texcoords, 0, sizeof b.texcoords);
    std::memset(b.normals, 0, sizeof b.normals);
    std::memset(b.colors, 0, sizeof b.colors);
    for (int j = 0, k = 0; j < 6 * kBatchElements; j += 6, ++k)
    {
        b.indices[j] = 4 * k;
        b.indices[j + 1] = 4 * k + 1;
        b.indices[j + 2] = 4 * k + 2;
        b.indices[j + 3] = 4 * k;
        b.indices[j + 4] = 4 * k + 2;
        b.indices[j + 5] = 4 * k + 3;
    }
    S.vertexCounter = 0;
    if (!ps2x::gfxvk::layer()) // port 8501: Vulkan streams the batch's arrays each time it is drawn
    {
    glGenVertexArrays(1, &b.vao);
    glBindVertexArray(b.vao);
    const int *l = S.currentShaderLocs; // (the default shader's, normal slot 2 while the batch is made)
    glGenBuffers(1, &b.vbo[0]);
    glBindBuffer(GL_ARRAY_BUFFER, b.vbo[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof b.vertices, b.vertices, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(l[gfx::SHADER_LOC_VERTEX_POSITION]);
    glVertexAttribPointer(l[gfx::SHADER_LOC_VERTEX_POSITION], 3, GL_FLOAT, 0, 0, nullptr);
    glGenBuffers(1, &b.vbo[1]);
    glBindBuffer(GL_ARRAY_BUFFER, b.vbo[1]);
    glBufferData(GL_ARRAY_BUFFER, sizeof b.texcoords, b.texcoords, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(l[gfx::SHADER_LOC_VERTEX_TEXCOORD01]);
    glVertexAttribPointer(l[gfx::SHADER_LOC_VERTEX_TEXCOORD01], 2, GL_FLOAT, 0, 0, nullptr);
    glGenBuffers(1, &b.vbo[2]);
    glBindBuffer(GL_ARRAY_BUFFER, b.vbo[2]);
    glBufferData(GL_ARRAY_BUFFER, sizeof b.normals, b.normals, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(l[gfx::SHADER_LOC_VERTEX_NORMAL]);
    glVertexAttribPointer(l[gfx::SHADER_LOC_VERTEX_NORMAL], 3, GL_FLOAT, 0, 0, nullptr);
    glGenBuffers(1, &b.vbo[3]);
    glBindBuffer(GL_ARRAY_BUFFER, b.vbo[3]);
    glBufferData(GL_ARRAY_BUFFER, sizeof b.colors, b.colors, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(l[gfx::SHADER_LOC_VERTEX_COLOR]);
    glVertexAttribPointer(l[gfx::SHADER_LOC_VERTEX_COLOR], 4, GL_UNSIGNED_BYTE, GL_TRUE, 0, nullptr);
    glGenBuffers(1, &b.vbo[4]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, b.vbo[4]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof b.indices, b.indices, GL_STATIC_DRAW);
    glBindVertexArray(0);
    }
    for (DrawCall &d : b.draws)
        d = DrawCall{gfx::RL_QUADS, 0, 0, S.defaultTextureId};
    b.drawCounter = 1;
    b.currentDepth = -1.0f;
}

void drawBatch() // (rlDrawRenderBatch)
{
    Batch &b = *S.batch;
    if (ps2x::gfxvk::layer() && S.vertexCounter > 0) // port 8501: the same batch drawn with Vulkan
    {
        float mvp[16], proj[16], view[16], model[16], normal[16];
        toFloat(multiply(S.modelview, S.projection), mvp);
        toFloat(S.projection, proj);
        toFloat(S.modelview, view);
        toFloat(S.transform, model);
        toFloat(transpose(invert(S.transform)), normal);
        static_assert(sizeof(DrawCall) == sizeof(ps2x::gfxvk::BatchDraw), "DrawCall layout");
        ps2x::gfxvk::BatchView v{b.vertices, b.texcoords, b.normals, b.colors, S.vertexCounter,
                                 reinterpret_cast<const ps2x::gfxvk::BatchDraw *>(b.draws), b.drawCounter, S.currentShaderId,
                                 S.currentShaderLocs, mvp, proj, view, model, normal, S.activeTextureId};
        ps2x::gfxvk::drawBatch(v);
    }
    if (!ps2x::gfxvk::layer() && S.vertexCounter > 0)
    {
        glBindVertexArray(b.vao);
        glBindBuffer(GL_ARRAY_BUFFER, b.vbo[0]);
        glBufferSubData(GL_ARRAY_BUFFER, 0, S.vertexCounter * 3 * sizeof(float), b.vertices);
        glBindBuffer(GL_ARRAY_BUFFER, b.vbo[1]);
        glBufferSubData(GL_ARRAY_BUFFER, 0, S.vertexCounter * 2 * sizeof(float), b.texcoords);
        glBindBuffer(GL_ARRAY_BUFFER, b.vbo[2]);
        glBufferSubData(GL_ARRAY_BUFFER, 0, S.vertexCounter * 3 * sizeof(float), b.normals);
        glBindBuffer(GL_ARRAY_BUFFER, b.vbo[3]);
        glBufferSubData(GL_ARRAY_BUFFER, 0, S.vertexCounter * 4 * sizeof(unsigned char), b.colors);
        glBindVertexArray(0);
    }
    const Matrix matProjection = S.projection, matModelView = S.modelview;
    if (!ps2x::gfxvk::layer() && S.vertexCounter > 0)
    {
        vgl8501::UseProgram(S.currentShaderId);
        const int *l = S.currentShaderLocs;
        float f[16];
        toFloat(multiply(S.modelview, S.projection), f);
        vgl8501::UniformMatrix4fv(l[gfx::SHADER_LOC_MATRIX_MVP], 1, false, f);
        if (l[gfx::SHADER_LOC_MATRIX_PROJECTION] != -1)
        {
            toFloat(S.projection, f);
            vgl8501::UniformMatrix4fv(l[gfx::SHADER_LOC_MATRIX_PROJECTION], 1, false, f);
        }
        if (l[gfx::SHADER_LOC_MATRIX_VIEW] != -1)
        {
            toFloat(S.modelview, f);
            vgl8501::UniformMatrix4fv(l[gfx::SHADER_LOC_MATRIX_VIEW], 1, false, f);
        }
        if (l[gfx::SHADER_LOC_MATRIX_MODEL] != -1)
        {
            toFloat(S.transform, f);
            vgl8501::UniformMatrix4fv(l[gfx::SHADER_LOC_MATRIX_MODEL], 1, false, f);
        }
        if (l[gfx::SHADER_LOC_MATRIX_NORMAL] != -1)
        {
            toFloat(transpose(invert(S.transform)), f);
            vgl8501::UniformMatrix4fv(l[gfx::SHADER_LOC_MATRIX_NORMAL], 1, false, f);
        }
        glBindVertexArray(b.vao);
        glUniform4f(l[gfx::SHADER_LOC_COLOR_DIFFUSE], 1.0f, 1.0f, 1.0f, 1.0f);
        vgl8501::Uniform1i(l[gfx::SHADER_LOC_MAP_DIFFUSE], 0);
        for (int i = 0; i < kMaxTextureUnits; ++i)
            if (S.activeTextureId[i] > 0)
            {
                glActiveTexture(GL_TEXTURE0 + 1 + i);
                glBindTexture(GL_TEXTURE_2D, S.activeTextureId[i]);
            }
        glActiveTexture(GL_TEXTURE0);
        for (int i = 0, vertexOffset = 0; i < b.drawCounter; ++i)
        {
            glBindTexture(GL_TEXTURE_2D, b.draws[i].textureId);
            if (b.draws[i].mode == gfx::RL_LINES || b.draws[i].mode == gfx::RL_TRIANGLES)
                glDrawArrays(b.draws[i].mode, vertexOffset, b.draws[i].vertexCount);
            else
                glDrawElements(GL_TRIANGLES, b.draws[i].vertexCount / 4 * 6, GL_UNSIGNED_INT,
                               reinterpret_cast<const void *>(static_cast<uintptr_t>(vertexOffset / 4 * 6 * sizeof(GLuint))));
            vertexOffset += b.draws[i].vertexCount + b.draws[i].vertexAlignment;
        }
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    if (!ps2x::gfxvk::layer())
        glBindVertexArray(0);
    vgl8501::UseProgram(0);
    S.vertexCounter = 0;
    b.currentDepth = -1.0f;
    S.projection = matProjection;
    S.modelview = matModelView;
    for (DrawCall &d : b.draws)
    {
        d.mode = gfx::RL_QUADS;
        d.vertexCount = 0;
        d.textureId = S.defaultTextureId;
    }
    for (unsigned int &t : S.activeTextureId)
        t = 0;
    b.drawCounter = 1;
}

bool checkLimit(int vCount) // (rlCheckRenderBatchLimit)
{
    if (S.vertexCounter + vCount >= kBatchElements * 4)
    {
        const int mode = lastDraw().mode;
        const unsigned int tex = lastDraw().textureId;
        drawBatch();
        lastDraw().mode = mode;
        lastDraw().textureId = tex;
        return true;
    }
    return false;
}

void getGlFormats(int format, unsigned int *internalFormat, unsigned int *glFormat, unsigned int *glType)
{
    *internalFormat = *glFormat = *glType = 0;
    switch (format)
    {
    case gfx::PIXELFORMAT_UNCOMPRESSED_GRAYSCALE: *internalFormat = GL_R8; *glFormat = GL_RED; *glType = GL_UNSIGNED_BYTE; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA: *internalFormat = GL_RG8; *glFormat = GL_RG; *glType = GL_UNSIGNED_BYTE; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R5G6B5: *internalFormat = GL_RGB565; *glFormat = GL_RGB; *glType = GL_UNSIGNED_SHORT_5_6_5; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8: *internalFormat = GL_RGB8; *glFormat = GL_RGB; *glType = GL_UNSIGNED_BYTE; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R5G5B5A1: *internalFormat = GL_RGB5_A1; *glFormat = GL_RGBA; *glType = GL_UNSIGNED_SHORT_5_5_5_1; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R4G4B4A4: *internalFormat = GL_RGBA4; *glFormat = GL_RGBA; *glType = GL_UNSIGNED_SHORT_4_4_4_4; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8: *internalFormat = GL_RGBA8; *glFormat = GL_RGBA; *glType = GL_UNSIGNED_BYTE; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R32: *internalFormat = GL_R32F; *glFormat = GL_RED; *glType = GL_FLOAT; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R32G32B32: *internalFormat = GL_RGB32F; *glFormat = GL_RGB; *glType = GL_FLOAT; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R32G32B32A32: *internalFormat = GL_RGBA32F; *glFormat = GL_RGBA; *glType = GL_FLOAT; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R16: *internalFormat = GL_R16F; *glFormat = GL_RED; *glType = GL_HALF_FLOAT; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R16G16B16: *internalFormat = GL_RGB16F; *glFormat = GL_RGB; *glType = GL_HALF_FLOAT; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R16G16B16A16: *internalFormat = GL_RGBA16F; *glFormat = GL_RGBA; *glType = GL_HALF_FLOAT; break;
    default: break; // (compressed formats: not used by the game)
    }
}
} // namespace

// ---- start-up (the window layer calls this once the window's OpenGL context is current) ----

bool ps2x::gfxogl::initCore(void *(*getProc)(const char *), int width, int height)
{
    // port 13901: up to OpenGL 4.6 loaded (the loader stops at what the context really is: 3.3 on the shared base's own
    // OpenGL answers, the driver's version straight on the driver)
    if (!ps2x::gfxvk::layer() && !rwgladLoadGLLoader(reinterpret_cast<GLADloadproc>(getProc), 46)) // (port 8501: Vulkan has none)
    {
        std::fprintf(stderr, "[gfx] port 6611: OpenGL functions could not be loaded\n");
        return false;
    }
    { // port 9602: on a real OpenGL context, the state functions wrapped so their values are kept (not asked)
        bool realGl = !ps2x::gfxvk::on(); // (port 10514: no OpenGL on native VULKAN either way)
#if !defined(PS2X_LAUNCHER_9624)
        realGl = realGl && !pxrGlBaseOn10510(); // port 10510: OpenGL through the base: it keeps OpenGL's state itself
#endif
#if defined(PS2X_GLGPU)
        realGl = realGl && !ps2x::glgpu::running();
#endif
#if defined(PS2X_LAUNCHER_9624)
        // port 9624 (12-17 7:07 PM CT: the launcher "slow to click around"; with PS2X_9602_OFF=1 "it works fine"):
        // 9602 was made for the game's window thread; the launcher (ImGui, a full redraw every frame) only got slower
        // from it, so the launcher never wraps the state functions. The game is unchanged
        realGl = false;
#endif
        if (realGl)
            ps2xGl9602Install();
    }
    const unsigned char white[4] = {255, 255, 255, 255};
    S.defaultTextureId = gfx::rlLoadTexture(white, 1, 1, gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1);
    loadDefaultShader();
    S.currentShaderId = S.defaultShaderId;
    S.currentShaderLocs = S.defaultShaderLocs;
    S.currentShaderLocs[gfx::SHADER_LOC_VERTEX_NORMAL] = 2;
    loadBatch();
    S.currentShaderLocs[gfx::SHADER_LOC_VERTEX_NORMAL] = -1;
    for (Matrix &m : S.stack)
        m = identity();
    S.transform = S.projection = S.modelview = identity();
    S.currentMatrix = &S.modelview;
    vgl8501::DepthFunc(GL_LEQUAL);
    vgl8501::Disable(GL_DEPTH_TEST);
    vgl8501::BlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    vgl8501::Enable(GL_BLEND);
    vgl8501::CullFace(GL_BACK);
    vgl8501::FrontFace(GL_CCW);
    vgl8501::Enable(GL_CULL_FACE);
    vgl8501::Enable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
    S.framebufferWidth = width;
    S.framebufferHeight = height;
    vgl8501::ClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    if (!ps2x::gfxvk::layer())
        glClearDepth(1.0f);
    vgl8501::Clear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    S.ready = true;
    if (ps2x::gfxvk::layer()) // port 8501
    {
        std::fprintf(stderr, "[gfx] port 8501: the drawing layer is on Vulkan\n");
        return true;
    }
    std::fprintf(stderr, "[gfx] port 6611: OpenGL %s (%s), our own drawing code\n",
                 reinterpret_cast<const char *>(glGetString(GL_VERSION)), reinterpret_cast<const char *>(glGetString(GL_RENDERER)));
    return true;
}

bool ps2x::gfxogl::ready() { return S.ready; }
gfx::Matrix ps2x::gfxogl::matrixMultiply(const gfx::Matrix &left, const gfx::Matrix &right) { return multiply(left, right); }
gfx::Matrix ps2x::gfxogl::matrixTranspose(const gfx::Matrix &m) { return transpose(m); }
gfx::Matrix ps2x::gfxogl::matrixInvert(const gfx::Matrix &m) { return invert(m); }
void ps2x::gfxogl::unloadCore() // (rlglClose)
{
    if (!S.ready)
        return;
    drawBatch();
    Batch &b = *S.batch;
    if (ps2x::gfxvk::layer()) // port 8501
    {
        delete S.batch;
        S.batch = nullptr;
        ps2x::gfxvk::deleteProgram(S.defaultShaderId);
        std::free(S.defaultShaderLocs);
        S.defaultShaderLocs = S.currentShaderLocs = nullptr;
        ps2x::gfxvk::deleteTexture(S.defaultTextureId);
        S.ready = false;
        return;
    }
    glBindVertexArray(0);
    for (int i = 0; i < 4; ++i)
        glDisableVertexAttribArray(static_cast<GLuint>(i));
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glDeleteBuffers(5, b.vbo);
    glDeleteVertexArrays(1, &b.vao);
    delete S.batch;
    S.batch = nullptr;
    vgl8501::UseProgram(0);
    vgl8501::DetachShader(S.defaultShaderId, S.defaultVShaderId);
    vgl8501::DetachShader(S.defaultShaderId, S.defaultFShaderId);
    vgl8501::DeleteShader(S.defaultVShaderId);
    vgl8501::DeleteShader(S.defaultFShaderId);
    vgl8501::DeleteProgram(S.defaultShaderId);
    std::free(S.defaultShaderLocs);
    S.defaultShaderLocs = S.currentShaderLocs = nullptr;
    vgl8501::DeleteTextures(1, &S.defaultTextureId);
    S.ready = false;
}
void ps2x::gfxogl::setFramebufferSize(int w, int h)
{
    S.framebufferWidth = w;
    S.framebufferHeight = h;
}
void ps2x::gfxogl::setShader(unsigned int id, int *locs) // (rlSetShader)
{
    if (S.currentShaderId != id)
    {
        drawBatch();
        S.currentShaderId = id;
        S.currentShaderLocs = locs;
    }
}
unsigned int ps2x::gfxogl::defaultVShader() { return S.defaultVShaderId; }
unsigned int ps2x::gfxogl::defaultFShader() { return S.defaultFShaderId; }
unsigned int ps2x::gfxogl::compile(const char *code, bool vertex) { return compileShader(code, vertex ? GL_VERTEX_SHADER : GL_FRAGMENT_SHADER); }
unsigned int ps2x::gfxogl::link(unsigned int vs, unsigned int fs) { return linkProgram(vs, fs); }
void ps2x::gfxogl::multMatrix(const gfx::Matrix &m) { *S.currentMatrix = multiply(m, *S.currentMatrix); }
void ps2x::gfxogl::frustum(double left, double right, double bottom, double top, double znear, double zfar)
{
    Matrix f{};
    const float rl = static_cast<float>(right - left), tb = static_cast<float>(top - bottom), fn = static_cast<float>(zfar - znear);
    f.m0 = (static_cast<float>(znear) * 2.0f) / rl;
    f.m5 = (static_cast<float>(znear) * 2.0f) / tb;
    f.m8 = (static_cast<float>(right) + static_cast<float>(left)) / rl;
    f.m9 = (static_cast<float>(top) + static_cast<float>(bottom)) / tb;
    f.m10 = -(static_cast<float>(zfar) + static_cast<float>(znear)) / fn;
    f.m11 = -1.0f;
    f.m14 = -(static_cast<float>(zfar) * static_cast<float>(znear) * 2.0f) / fn;
    *S.currentMatrix = multiply(*S.currentMatrix, f);
}
unsigned int ps2x::gfxogl::activeFramebuffer()
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::boundFramebuffer();
    GLint fbo = 0;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &fbo);
    return static_cast<unsigned int>(fbo);
}
void ps2x::gfxogl::setUniformMatrix(int loc, const gfx::Matrix &m)
{
    float f[16];
    toFloat(m, f);
    vgl8501::UniformMatrix4fv(loc, 1, false, f);
}
void ps2x::gfxogl::setUniformSampler(int loc, unsigned int textureId) // (rlSetUniformSampler)
{
    for (int i = 0; i < kMaxTextureUnits; ++i)
        if (S.activeTextureId[i] == textureId)
        {
            vgl8501::Uniform1i(loc, 1 + i);
            return;
        }
    for (int i = 0; i < kMaxTextureUnits; ++i)
        if (S.activeTextureId[i] == 0)
        {
            vgl8501::Uniform1i(loc, 1 + i);
            S.activeTextureId[i] = textureId;
            break;
        }
}
int ps2x::gfxogl::pixelDataSize(int width, int height, int format)
{
    int bpp = 0;
    switch (format)
    {
    case gfx::PIXELFORMAT_UNCOMPRESSED_GRAYSCALE: bpp = 8; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA:
    case gfx::PIXELFORMAT_UNCOMPRESSED_R5G6B5:
    case gfx::PIXELFORMAT_UNCOMPRESSED_R5G5B5A1:
    case gfx::PIXELFORMAT_UNCOMPRESSED_R4G4B4A4:
    case gfx::PIXELFORMAT_UNCOMPRESSED_R16: bpp = 16; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8: bpp = 32; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8: bpp = 24; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R32: bpp = 32; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R32G32B32: bpp = 32 * 3; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R32G32B32A32: bpp = 32 * 4; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R16G16B16: bpp = 16 * 3; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R16G16B16A16: bpp = 16 * 4; break;
    default: break;
    }
    return static_cast<int>(static_cast<double>(width) * height * bpp / 8);
}
void ps2x::gfxogl::glFormats(int format, unsigned int *internalFormat, unsigned int *glFormat, unsigned int *glType)
{
    getGlFormats(format, internalFormat, glFormat, glType);
}

// ---- rlgl's calls ----

void gfx::rlBegin(int mode)
{
    DrawCall &d = lastDraw();
    if (d.mode != mode)
    {
        if (d.vertexCount > 0)
        {
            setAlignment(d);
            if (!checkLimit(d.vertexAlignment))
            {
                S.vertexCounter += d.vertexAlignment;
                S.batch->drawCounter++;
            }
        }
        if (S.batch->drawCounter >= kBatchDrawCalls)
            drawBatch();
        lastDraw().mode = mode;
        lastDraw().vertexCount = 0;
        lastDraw().textureId = S.defaultTextureId;
    }
}
void gfx::rlEnd() { S.batch->currentDepth += 1.0f / 20000.0f; }
void gfx::rlVertex3f(float x, float y, float z)
{
    float tx = x, ty = y, tz = z;
    if (S.transformRequired)
    {
        const Matrix &t = S.transform;
        tx = t.m0 * x + t.m4 * y + t.m8 * z + t.m12;
        ty = t.m1 * x + t.m5 * y + t.m9 * z + t.m13;
        tz = t.m2 * x + t.m6 * y + t.m10 * z + t.m14;
    }
    if (S.vertexCounter > kBatchElements * 4 - 4)
    {
        const DrawCall &d = lastDraw();
        if (d.mode == RL_LINES && d.vertexCount % 2 == 0)
            checkLimit(2 + 1);
        else if (d.mode == RL_TRIANGLES && d.vertexCount % 3 == 0)
            checkLimit(3 + 1);
        else if (d.mode == RL_QUADS && d.vertexCount % 4 == 0)
            checkLimit(4 + 1);
    }
    Batch &b = *S.batch;
    const int v = S.vertexCounter;
    b.vertices[3 * v] = tx;
    b.vertices[3 * v + 1] = ty;
    b.vertices[3 * v + 2] = tz;
    b.texcoords[2 * v] = S.texcoordx;
    b.texcoords[2 * v + 1] = S.texcoordy;
    b.normals[3 * v] = S.normalx;
    b.normals[3 * v + 1] = S.normaly;
    b.normals[3 * v + 2] = S.normalz;
    b.colors[4 * v] = S.colorr;
    b.colors[4 * v + 1] = S.colorg;
    b.colors[4 * v + 2] = S.colorb;
    b.colors[4 * v + 3] = S.colora;
    S.vertexCounter++;
    lastDraw().vertexCount++;
}
void gfx::rlVertex2f(float x, float y) { rlVertex3f(x, y, S.batch->currentDepth); }
void gfx::rlTexCoord2f(float x, float y)
{
    S.texcoordx = x;
    S.texcoordy = y;
}
void gfx::rlNormal3f(float x, float y, float z)
{
    float nx = x, ny = y, nz = z;
    if (S.transformRequired)
    {
        const Matrix &t = S.transform;
        nx = t.m0 * x + t.m4 * y + t.m8 * z;
        ny = t.m1 * x + t.m5 * y + t.m9 * z;
        nz = t.m2 * x + t.m6 * y + t.m10 * z;
    }
    const float length = std::sqrt(nx * nx + ny * ny + nz * nz);
    if (length != 0.0f)
    {
        const float il = 1.0f / length;
        nx *= il;
        ny *= il;
        nz *= il;
    }
    S.normalx = nx;
    S.normaly = ny;
    S.normalz = nz;
}
void gfx::rlColor4ub(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    S.colorr = r;
    S.colorg = g;
    S.colorb = b;
    S.colora = a;
}
void gfx::rlSetTexture(unsigned int id)
{
    if (id == 0)
    {
        if (S.vertexCounter >= kBatchElements * 4)
            drawBatch();
        return;
    }
    DrawCall &d = lastDraw();
    if (d.textureId != id)
    {
        if (d.vertexCount > 0)
        {
            setAlignment(d);
            if (!checkLimit(d.vertexAlignment))
            {
                S.vertexCounter += d.vertexAlignment;
                S.batch->drawCounter++;
            }
        }
        if (S.batch->drawCounter >= kBatchDrawCalls)
            drawBatch();
        lastDraw().textureId = id;
        lastDraw().vertexCount = 0;
    }
}
void gfx::rlDrawRenderBatchActive() { drawBatch(); }

void gfx::rlMatrixMode(int mode)
{
    if (mode == RL_PROJECTION)
        S.currentMatrix = &S.projection;
    else if (mode == RL_MODELVIEW)
        S.currentMatrix = &S.modelview;
    S.currentMatrixMode = mode;
}
void gfx::rlPushMatrix()
{
    if (S.stackCounter >= kMatrixStack)
    {
        std::fprintf(stderr, "[gfx] port 6611: matrix stack overflow\n");
        return;
    }
    if (S.currentMatrixMode == RL_MODELVIEW)
    {
        S.transformRequired = true;
        S.currentMatrix = &S.transform;
    }
    S.stack[S.stackCounter++] = *S.currentMatrix;
}
void gfx::rlPopMatrix()
{
    if (S.stackCounter > 0)
    {
        *S.currentMatrix = S.stack[S.stackCounter - 1];
        S.stackCounter--;
    }
    if (S.stackCounter == 0 && S.currentMatrixMode == RL_MODELVIEW)
    {
        S.currentMatrix = &S.modelview;
        S.transformRequired = false;
    }
}
void gfx::rlLoadIdentity() { *S.currentMatrix = identity(); }
void gfx::rlScalef(float x, float y, float z)
{
    Matrix s{};
    s.m0 = x;
    s.m5 = y;
    s.m10 = z;
    s.m15 = 1.0f;
    *S.currentMatrix = multiply(s, *S.currentMatrix);
}
void gfx::rlOrtho(double left, double right, double bottom, double top, double znear, double zfar)
{
    Matrix o{};
    const float rl = static_cast<float>(right - left), tb = static_cast<float>(top - bottom), fn = static_cast<float>(zfar - znear);
    o.m0 = 2.0f / rl;
    o.m5 = 2.0f / tb;
    o.m10 = -2.0f / fn;
    o.m12 = -(static_cast<float>(left) + static_cast<float>(right)) / rl;
    o.m13 = -(static_cast<float>(top) + static_cast<float>(bottom)) / tb;
    o.m14 = -(static_cast<float>(zfar) + static_cast<float>(znear)) / fn;
    o.m15 = 1.0f;
    *S.currentMatrix = multiply(*S.currentMatrix, o);
}
gfx::Matrix gfx::rlGetMatrixModelview() { return S.modelview; }
gfx::Matrix gfx::rlGetMatrixProjection() { return S.projection; }
gfx::Matrix gfx::rlGetMatrixTransform() { return S.transform; }
void gfx::rlSetMatrixProjection(gfx::Matrix proj) { S.projection = proj; }
void gfx::rlSetMatrixModelview(gfx::Matrix view) { S.modelview = view; }
void gfx::rlViewport(int x, int y, int width, int height) { vgl8501::Viewport(x, y, width, height); }

void gfx::rlSetBlendMode(int mode)
{
    if (S.currentBlendMode != mode || ((mode == RL_BLEND_CUSTOM || mode == RL_BLEND_CUSTOM_SEPARATE) && S.glCustomBlendModeModified))
    {
        drawBatch();
        switch (mode)
        {
        case RL_BLEND_ALPHA: vgl8501::BlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); vgl8501::BlendEquation(GL_FUNC_ADD); break;
        case RL_BLEND_ADDITIVE: vgl8501::BlendFunc(GL_SRC_ALPHA, GL_ONE); vgl8501::BlendEquation(GL_FUNC_ADD); break;
        case RL_BLEND_MULTIPLIED: vgl8501::BlendFunc(GL_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA); vgl8501::BlendEquation(GL_FUNC_ADD); break;
        case RL_BLEND_ADD_COLORS: vgl8501::BlendFunc(GL_ONE, GL_ONE); vgl8501::BlendEquation(GL_FUNC_ADD); break;
        case RL_BLEND_SUBTRACT_COLORS: vgl8501::BlendFunc(GL_ONE, GL_ONE); vgl8501::BlendEquation(GL_FUNC_SUBTRACT); break;
        case RL_BLEND_ALPHA_PREMULTIPLY: vgl8501::BlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA); vgl8501::BlendEquation(GL_FUNC_ADD); break;
        case RL_BLEND_CUSTOM:
            vgl8501::BlendFunc(S.glBlendSrcFactor, S.glBlendDstFactor);
            vgl8501::BlendEquation(S.glBlendEquation);
            break;
        case RL_BLEND_CUSTOM_SEPARATE:
            vgl8501::BlendFuncSeparate(S.glBlendSrcFactorRGB, S.glBlendDestFactorRGB, S.glBlendSrcFactorAlpha, S.glBlendDestFactorAlpha);
            vgl8501::BlendEquationSeparate(S.glBlendEquationRGB, S.glBlendEquationAlpha);
            break;
        default: break;
        }
        S.currentBlendMode = mode;
        S.glCustomBlendModeModified = false;
    }
}
void gfx::rlSetBlendFactors(int glSrcFactor, int glDstFactor, int glEquation)
{
    if (S.glBlendSrcFactor != glSrcFactor || S.glBlendDstFactor != glDstFactor || S.glBlendEquation != glEquation)
    {
        S.glBlendSrcFactor = glSrcFactor;
        S.glBlendDstFactor = glDstFactor;
        S.glBlendEquation = glEquation;
        S.glCustomBlendModeModified = true;
    }
}
void gfx::rlSetBlendFactorsSeparate(int glSrcRGB, int glDstRGB, int glSrcAlpha, int glDstAlpha, int glEqRGB, int glEqAlpha)
{
    if (S.glBlendSrcFactorRGB != glSrcRGB || S.glBlendDestFactorRGB != glDstRGB || S.glBlendSrcFactorAlpha != glSrcAlpha ||
        S.glBlendDestFactorAlpha != glDstAlpha || S.glBlendEquationRGB != glEqRGB || S.glBlendEquationAlpha != glEqAlpha)
    {
        S.glBlendSrcFactorRGB = glSrcRGB;
        S.glBlendDestFactorRGB = glDstRGB;
        S.glBlendSrcFactorAlpha = glSrcAlpha;
        S.glBlendDestFactorAlpha = glDstAlpha;
        S.glBlendEquationRGB = glEqRGB;
        S.glBlendEquationAlpha = glEqAlpha;
        S.glCustomBlendModeModified = true;
    }
}
void gfx::rlEnableColorBlend() { vgl8501::Enable(GL_BLEND); }
void gfx::rlDisableColorBlend() { vgl8501::Disable(GL_BLEND); }
void gfx::rlEnableDepthTest() { vgl8501::Enable(GL_DEPTH_TEST); }
void gfx::rlDisableDepthTest() { vgl8501::Disable(GL_DEPTH_TEST); }
void gfx::rlEnableDepthMask() { vgl8501::DepthMask(GL_TRUE); }
void gfx::rlDisableDepthMask() { vgl8501::DepthMask(GL_FALSE); }
void gfx::rlEnableBackfaceCulling() { vgl8501::Enable(GL_CULL_FACE); }
void gfx::rlDisableBackfaceCulling() { vgl8501::Disable(GL_CULL_FACE); }
void gfx::rlSetCullFace(int mode)
{
    if (mode == RL_CULL_FACE_BACK)
        vgl8501::CullFace(GL_BACK);
    else if (mode == RL_CULL_FACE_FRONT)
        vgl8501::CullFace(GL_FRONT);
}
void gfx::rlColorMask(bool r, bool g, bool b, bool a) { vgl8501::ColorMask(r, g, b, a); }
void gfx::rlClearColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    vgl8501::ClearColor(static_cast<float>(r) / 255, static_cast<float>(g) / 255, static_cast<float>(b) / 255, static_cast<float>(a) / 255);
}
void gfx::rlClearScreenBuffers() { vgl8501::Clear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); }

void gfx::rlEnableShader(unsigned int id) { vgl8501::UseProgram(id); }
unsigned int gfx::rlGetShaderIdDefault() { return S.defaultShaderId; }
int *gfx::rlGetShaderLocsDefault() { return S.defaultShaderLocs; }
unsigned int gfx::rlGetTextureIdDefault() { return S.defaultTextureId; }
int gfx::rlGetLocationUniform(unsigned int shaderId, const char *uniformName) { return vgl8501::GetUniformLocation(shaderId, uniformName); }
void gfx::rlSetUniform(int locIndex, const void *value, int uniformType, int count)
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::uniform(locIndex, uniformType, count, value);
    switch (uniformType)
    {
    case RL_SHADER_UNIFORM_FLOAT: glUniform1fv(locIndex, count, static_cast<const float *>(value)); break;
    case RL_SHADER_UNIFORM_VEC2: glUniform2fv(locIndex, count, static_cast<const float *>(value)); break;
    case RL_SHADER_UNIFORM_VEC3: glUniform3fv(locIndex, count, static_cast<const float *>(value)); break;
    case RL_SHADER_UNIFORM_VEC4: glUniform4fv(locIndex, count, static_cast<const float *>(value)); break;
    case RL_SHADER_UNIFORM_INT: glUniform1iv(locIndex, count, static_cast<const int *>(value)); break;
    case RL_SHADER_UNIFORM_IVEC2: glUniform2iv(locIndex, count, static_cast<const int *>(value)); break;
    case RL_SHADER_UNIFORM_IVEC3: glUniform3iv(locIndex, count, static_cast<const int *>(value)); break;
    case RL_SHADER_UNIFORM_IVEC4: glUniform4iv(locIndex, count, static_cast<const int *>(value)); break;
    case RL_SHADER_UNIFORM_UINT: glUniform1uiv(locIndex, count, static_cast<const unsigned int *>(value)); break;
    case RL_SHADER_UNIFORM_UIVEC2: glUniform2uiv(locIndex, count, static_cast<const unsigned int *>(value)); break;
    case RL_SHADER_UNIFORM_UIVEC3: glUniform3uiv(locIndex, count, static_cast<const unsigned int *>(value)); break;
    case RL_SHADER_UNIFORM_UIVEC4: glUniform4uiv(locIndex, count, static_cast<const unsigned int *>(value)); break;
    case RL_SHADER_UNIFORM_SAMPLER2D: glUniform1iv(locIndex, count, static_cast<const int *>(value)); break;
    default: break;
    }
}

unsigned int gfx::rlLoadTexture(const void *data, int width, int height, int format, int mipmapCount)
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::loadTexture(data, width, height, format, mipmapCount);
    unsigned int id = 0;
    glBindTexture(GL_TEXTURE_2D, 0);
    if (format >= PIXELFORMAT_COMPRESSED_DXT1_RGB)
        return id; // (compressed: not used by the game)
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    int mipWidth = width, mipHeight = height;
    const unsigned char *dataPtr = static_cast<const unsigned char *>(data);
    for (int i = 0; i < mipmapCount; ++i)
    {
        const int mipSize = ps2x::gfxogl::pixelDataSize(mipWidth, mipHeight, format);
        unsigned int internalFormat, glFormat, glType;
        getGlFormats(format, &internalFormat, &glFormat, &glType);
        if (internalFormat != 0)
        {
            glTexImage2D(GL_TEXTURE_2D, i, internalFormat, mipWidth, mipHeight, 0, glFormat, glType, dataPtr);
            if (format == PIXELFORMAT_UNCOMPRESSED_GRAYSCALE)
            {
                const GLint swizzle[] = {GL_RED, GL_RED, GL_RED, GL_ONE};
                glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
            }
            else if (format == PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA)
            {
                const GLint swizzle[] = {GL_RED, GL_RED, GL_RED, GL_GREEN};
                glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
            }
        }
        mipWidth /= 2;
        mipHeight /= 2;
        if (dataPtr)
            dataPtr += mipSize;
        if (mipWidth < 1)
            mipWidth = 1;
        if (mipHeight < 1)
            mipHeight = 1;
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    if (mipmapCount > 1)
    {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    return id;
}
unsigned int gfx::rlLoadTextureDepth(int width, int height, bool useRenderBuffer)
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::loadDepth(width, height, useRenderBuffer);
    unsigned int id = 0;
    const unsigned int internalFormat = GL_DEPTH_COMPONENT32;
    if (!useRenderBuffer)
    {
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);
        glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    else
    {
        glGenRenderbuffers(1, &id);
        glBindRenderbuffer(GL_RENDERBUFFER, id);
        glRenderbufferStorage(GL_RENDERBUFFER, internalFormat, width, height);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);
    }
    return id;
}
void gfx::rlUnloadTexture(unsigned int id) { vgl8501::DeleteTextures(1, &id); }
void gfx::rlTextureParameters(unsigned int id, int param, int value)
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::textureParameter(id, param, value);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 1.0f);
    switch (param)
    {
    case RL_TEXTURE_WRAP_S:
    case RL_TEXTURE_WRAP_T:
    case RL_TEXTURE_MAG_FILTER:
    case RL_TEXTURE_MIN_FILTER: glTexParameteri(GL_TEXTURE_2D, param, value); break;
    case RL_TEXTURE_FILTER_ANISOTROPIC: glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, static_cast<float>(value)); break;
    case RL_TEXTURE_MIPMAP_BIAS_RATIO: glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, value / 100.0f); break;
    default: break;
    }
    glBindTexture(GL_TEXTURE_2D, 0);
}
unsigned int gfx::rlLoadFramebuffer()
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::loadFramebuffer();
    unsigned int fbo = 0;
    glGenFramebuffers(1, &fbo);
    vgl8501::BindFramebuffer(GL_FRAMEBUFFER, 0);
    return fbo;
}
void gfx::rlFramebufferAttach(unsigned int fboId, unsigned int texId, int attachType, int texType, int mipLevel)
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::attach(fboId, texId, attachType, texType);
    vgl8501::BindFramebuffer(GL_FRAMEBUFFER, fboId);
    if (attachType >= RL_ATTACHMENT_COLOR_CHANNEL0 && attachType <= RL_ATTACHMENT_COLOR_CHANNEL7)
    {
        if (texType == RL_ATTACHMENT_TEXTURE2D)
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + attachType, GL_TEXTURE_2D, texId, mipLevel);
        else if (texType == RL_ATTACHMENT_RENDERBUFFER)
            glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + attachType, GL_RENDERBUFFER, texId);
        else if (texType >= RL_ATTACHMENT_CUBEMAP_POSITIVE_X)
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + attachType, GL_TEXTURE_CUBE_MAP_POSITIVE_X + texType, texId, mipLevel);
    }
    else if (attachType == RL_ATTACHMENT_DEPTH)
    {
        if (texType == RL_ATTACHMENT_TEXTURE2D)
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, texId, mipLevel);
        else if (texType == RL_ATTACHMENT_RENDERBUFFER)
            glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, texId);
    }
    else if (attachType == RL_ATTACHMENT_STENCIL)
    {
        if (texType == RL_ATTACHMENT_TEXTURE2D)
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_TEXTURE_2D, texId, mipLevel);
        else if (texType == RL_ATTACHMENT_RENDERBUFFER)
            glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_RENDERBUFFER, texId);
    }
    vgl8501::BindFramebuffer(GL_FRAMEBUFFER, 0);
}
bool gfx::rlFramebufferComplete(unsigned int id)
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::framebufferComplete(id);
    vgl8501::BindFramebuffer(GL_FRAMEBUFFER, id);
    const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE)
        std::fprintf(stderr, "[gfx] port 6611: frame buffer %u incomplete (0x%x)\n", id, status);
    vgl8501::BindFramebuffer(GL_FRAMEBUFFER, 0);
    return status == GL_FRAMEBUFFER_COMPLETE;
}
void gfx::rlUnloadFramebuffer(unsigned int id)
{
    if (ps2x::gfxvk::layer()) // port 8501
        return ps2x::gfxvk::unloadFramebuffer(id);
    GLint depthType = 0, depthId = 0;
    vgl8501::BindFramebuffer(GL_FRAMEBUFFER, id);
    glGetFramebufferAttachmentParameteriv(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE, &depthType);
    glGetFramebufferAttachmentParameteriv(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME, &depthId);
    unsigned int depth = static_cast<unsigned int>(depthId);
    if (depthType == GL_RENDERBUFFER)
        glDeleteRenderbuffers(1, &depth);
    else if (depthType == GL_TEXTURE)
        vgl8501::DeleteTextures(1, &depth);
    vgl8501::BindFramebuffer(GL_FRAMEBUFFER, 0);
    glDeleteFramebuffers(1, &id);
}
void gfx::rlEnableFramebuffer(unsigned int id) { vgl8501::BindFramebuffer(GL_FRAMEBUFFER, id); }
void gfx::rlDisableFramebuffer() { vgl8501::BindFramebuffer(GL_FRAMEBUFFER, 0); }
void gfx::rlBindFramebuffer(unsigned int target, unsigned int framebuffer) { vgl8501::BindFramebuffer(target, framebuffer); }
void gfx::rlBlitFramebuffer(int srcX, int srcY, int srcWidth, int srcHeight, int dstX, int dstY, int dstWidth, int dstHeight, int bufferMask)
{
    vgl8501::BlitFramebuffer(srcX, srcY, srcWidth, srcHeight, dstX, dstY, dstWidth, dstHeight, bufferMask, GL_NEAREST);
}
