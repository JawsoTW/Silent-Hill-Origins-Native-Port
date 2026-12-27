// port 8501: the few plain OpenGL calls of the drawing layer's OpenGL backend (ps2x_gfx_ogl_core.cpp,
// ps2x_gfx_ogl.cpp) that have a Vulkan twin: each goes to OpenGL as before, or to the Vulkan backend
// (ps2x_gfx_vk.h) while it runs. Included after librw's OpenGL loader (glad.h).
#pragma once
#include "ps2x_gfx_vk.h"

namespace vgl8501
{
namespace vkg = ps2x::gfxvk;
inline void Enable(GLenum cap)
{
    if (!vkg::layer())
        return glEnable(cap);
    if (cap == GL_BLEND)
        vkg::blend(true);
    else if (cap == GL_DEPTH_TEST)
        vkg::depthTest(true);
    else if (cap == GL_CULL_FACE)
        vkg::cull(true);
}
inline void Disable(GLenum cap)
{
    if (!vkg::layer())
        return glDisable(cap);
    if (cap == GL_BLEND)
        vkg::blend(false);
    else if (cap == GL_DEPTH_TEST)
        vkg::depthTest(false);
    else if (cap == GL_CULL_FACE)
        vkg::cull(false);
}
inline void DepthMask(GLboolean m) { vkg::layer() ? vkg::depthMask(m) : glDepthMask(m); }
inline void DepthFunc(GLenum f) { vkg::layer() ? vkg::depthFunc(static_cast<int>(f)) : glDepthFunc(f); }
inline void CullFace(GLenum m) { vkg::layer() ? vkg::cullFace(static_cast<int>(m)) : glCullFace(m); }
inline void FrontFace(GLenum m) { if (!vkg::layer()) glFrontFace(m); } // (always CCW, as rlgl sets it)
inline void ColorMask(GLboolean r, GLboolean g, GLboolean b, GLboolean a) { vkg::layer() ? vkg::colorMask(r, g, b, a) : glColorMask(r, g, b, a); }
inline void ClearColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) { vkg::layer() ? vkg::clearColor(r, g, b, a) : glClearColor(r, g, b, a); }
inline void Clear(GLbitfield m) { vkg::layer() ? vkg::clear((m & GL_COLOR_BUFFER_BIT) != 0, (m & GL_DEPTH_BUFFER_BIT) != 0) : glClear(m); }
inline void UseProgram(GLuint p) { vkg::layer() ? vkg::useProgram(p) : glUseProgram(p); }
inline void Viewport(GLint x, GLint y, GLsizei w, GLsizei h) { vkg::layer() ? vkg::viewport(x, y, w, h) : glViewport(x, y, w, h); }
inline void BlendFunc(GLenum s, GLenum d) { vkg::layer() ? vkg::blendFunc(static_cast<int>(s), static_cast<int>(d)) : glBlendFunc(s, d); }
inline void BlendFuncSeparate(GLenum a, GLenum b, GLenum c, GLenum d)
{
    vkg::layer() ? vkg::blendFuncSeparate(static_cast<int>(a), static_cast<int>(b), static_cast<int>(c), static_cast<int>(d)) : glBlendFuncSeparate(a, b, c, d);
}
inline void BlendEquation(GLenum e) { vkg::layer() ? vkg::blendEquation(static_cast<int>(e)) : glBlendEquation(e); }
inline void BlendEquationSeparate(GLenum e, GLenum a) { vkg::layer() ? vkg::blendEquationSeparate(static_cast<int>(e), static_cast<int>(a)) : glBlendEquationSeparate(e, a); }
inline void BindFramebuffer(GLenum t, GLuint id) { vkg::layer() ? vkg::bindFramebuffer(static_cast<int>(t), id) : glBindFramebuffer(t, id); }
inline void BlitFramebuffer(GLint a, GLint b, GLint c, GLint d, GLint e, GLint f, GLint g, GLint h, GLbitfield m, GLenum filter)
{
    vkg::layer() ? vkg::blit(a, b, c, d, e, f, g, h, static_cast<int>(m)) : glBlitFramebuffer(a, b, c, d, e, f, g, h, m, filter);
}
inline void Uniform1i(GLint l, GLint v) { vkg::layer() ? vkg::uniform(l, 4 /*RL_SHADER_UNIFORM_INT*/, 1, &v) : glUniform1i(l, v); }
inline void UniformMatrix4fv(GLint l, GLsizei n, GLboolean t, const GLfloat *v) { vkg::layer() ? vkg::uniformMatrix(l, v) : glUniformMatrix4fv(l, n, t, v); }
inline void DeleteTextures(GLsizei n, const GLuint *ids)
{
    if (!vkg::layer())
        return glDeleteTextures(n, ids);
    for (GLsizei i = 0; i < n; ++i)
        vkg::deleteTexture(ids[i]);
}
inline void DetachShader(GLuint p, GLuint s) { if (!vkg::layer()) glDetachShader(p, s); }
inline void DeleteShader(GLuint s) { vkg::layer() ? vkg::deleteShader(s) : glDeleteShader(s); }
inline void DeleteProgram(GLuint p) { vkg::layer() ? vkg::deleteProgram(p) : glDeleteProgram(p); }
inline GLint GetAttribLocation(GLuint p, const GLchar *n) { return vkg::layer() ? vkg::attribLocation(p, n) : glGetAttribLocation(p, n); }
inline GLint GetUniformLocation(GLuint p, const GLchar *n) { return vkg::layer() ? vkg::uniformLocation(p, n) : glGetUniformLocation(p, n); }
} // namespace vgl8501
