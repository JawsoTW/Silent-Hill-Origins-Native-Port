// port 6610: the drawing layer's raylib backend (see ps2x_gfx.h). Each call is the raylib / rlgl call the game made
// before 6610, with the same arguments, so nothing drawn changes. Port 6613: Vita / Android builds only (PC: our own
// OpenGL code, ps2x_gfx_ogl_core.cpp + ps2x_gfx_ogl.cpp). The gfx types have raylib's layouts (checked below)
// and are copied across bit for bit.
#include "ps2x_gfx.h"
#include "raylib.h"
#include "rlgl.h"
#include <cstddef>
#include <cstring>
#include <type_traits>

namespace gfx = ps2x::gfx;

namespace
{
template <class To, class From> inline To gfxAs6610(const From &f)
{
    static_assert(sizeof(To) == sizeof(From) && std::is_trivially_copyable<From>::value, "gfx type layout");
    To t;
    std::memcpy(&t, &f, sizeof t);
    return t;
}
#define PS2X_GFX_SAME(T, F) static_assert(sizeof(gfx::T) == sizeof(::T) && alignof(gfx::T) == alignof(::T) && offsetof(gfx::T, F) == offsetof(::T, F), #T)
PS2X_GFX_SAME(Vector2, y); PS2X_GFX_SAME(Vector3, z); PS2X_GFX_SAME(Vector4, w); PS2X_GFX_SAME(Matrix, m15);
PS2X_GFX_SAME(Color, a); PS2X_GFX_SAME(Rectangle, height); PS2X_GFX_SAME(Image, format); PS2X_GFX_SAME(Texture, format);
PS2X_GFX_SAME(RenderTexture, depth); PS2X_GFX_SAME(Camera3D, projection); PS2X_GFX_SAME(Mesh, vboId);
PS2X_GFX_SAME(Mesh, boneMatrices); PS2X_GFX_SAME(Shader, locs); PS2X_GFX_SAME(MaterialMap, value);
PS2X_GFX_SAME(Material, params);
#undef PS2X_GFX_SAME
} // namespace

const char *gfx::backendName() { return "OpenGL"; }

void gfx::SetShaderValue(gfx::Shader shader, int locIndex, const void * value, int uniformType) { ::SetShaderValue(gfxAs6610<::Shader>(shader), locIndex, value, uniformType); }
void gfx::SetShaderValueV(gfx::Shader shader, int locIndex, const void * value, int uniformType, int count) { ::SetShaderValueV(gfxAs6610<::Shader>(shader), locIndex, value, uniformType, count); }
void gfx::SetShaderValueMatrix(gfx::Shader shader, int locIndex, gfx::Matrix mat) { ::SetShaderValueMatrix(gfxAs6610<::Shader>(shader), locIndex, gfxAs6610<::Matrix>(mat)); }
void gfx::SetShaderValueTexture(gfx::Shader shader, int locIndex, gfx::Texture2D texture) { ::SetShaderValueTexture(gfxAs6610<::Shader>(shader), locIndex, gfxAs6610<::Texture2D>(texture)); }
int gfx::GetShaderLocation(gfx::Shader shader, const char * uniformName) { return ::GetShaderLocation(gfxAs6610<::Shader>(shader), uniformName); }
gfx::Shader gfx::LoadShaderFromMemory(const char * vsCode, const char * fsCode) { return gfxAs6610<gfx::Shader>(::LoadShaderFromMemory(vsCode, fsCode)); }
void gfx::BeginShaderMode(gfx::Shader shader) { ::BeginShaderMode(gfxAs6610<::Shader>(shader)); }
void gfx::EndShaderMode() { ::EndShaderMode(); }
void gfx::UnloadShader(gfx::Shader shader) { ::UnloadShader(gfxAs6610<::Shader>(shader)); }
gfx::RenderTexture2D gfx::LoadRenderTexture(int width, int height) { return gfxAs6610<gfx::RenderTexture2D>(::LoadRenderTexture(width, height)); }
void gfx::UnloadRenderTexture(gfx::RenderTexture2D target) { ::UnloadRenderTexture(gfxAs6610<::RenderTexture2D>(target)); }
void gfx::BeginTextureMode(gfx::RenderTexture2D target) { ::BeginTextureMode(gfxAs6610<::RenderTexture2D>(target)); }
void gfx::EndTextureMode() { ::EndTextureMode(); }
gfx::Texture2D gfx::LoadTextureFromImage(gfx::Image image) { return gfxAs6610<gfx::Texture2D>(::LoadTextureFromImage(gfxAs6610<::Image>(image))); }
void gfx::UnloadTexture(gfx::Texture2D texture) { ::UnloadTexture(gfxAs6610<::Texture2D>(texture)); }
void gfx::UpdateTexture(gfx::Texture2D texture, const void * pixels) { ::UpdateTexture(gfxAs6610<::Texture2D>(texture), pixels); }
void gfx::SetTextureFilter(gfx::Texture2D texture, int filter) { ::SetTextureFilter(gfxAs6610<::Texture2D>(texture), filter); }
void gfx::SetTextureWrap(gfx::Texture2D texture, int wrap) { ::SetTextureWrap(gfxAs6610<::Texture2D>(texture), wrap); }
void gfx::GenTextureMipmaps(gfx::Texture2D * texture) { ::GenTextureMipmaps(reinterpret_cast<::Texture2D *>(texture)); }
gfx::Image gfx::LoadImageFromTexture(gfx::Texture2D texture) { return gfxAs6610<gfx::Image>(::LoadImageFromTexture(gfxAs6610<::Texture2D>(texture))); }
gfx::Image gfx::LoadImageFromScreen() { return gfxAs6610<gfx::Image>(::LoadImageFromScreen()); }
void gfx::BeginDrawing() { ::BeginDrawing(); }
void gfx::EndDrawing() { ::EndDrawing(); }
void gfx::ClearBackground(gfx::Color color) { ::ClearBackground(gfxAs6610<::Color>(color)); }
void gfx::DrawText(const char * text, int posX, int posY, int fontSize, gfx::Color color) { ::DrawText(text, posX, posY, fontSize, gfxAs6610<::Color>(color)); }
int gfx::MeasureText(const char * text, int fontSize) { return ::MeasureText(text, fontSize); }
void gfx::DrawRectangle(int posX, int posY, int width, int height, gfx::Color color) { ::DrawRectangle(posX, posY, width, height, gfxAs6610<::Color>(color)); }
void gfx::DrawRectangleLinesEx(gfx::Rectangle rec, float lineThick, gfx::Color color) { ::DrawRectangleLinesEx(gfxAs6610<::Rectangle>(rec), lineThick, gfxAs6610<::Color>(color)); }
void gfx::DrawCircleGradient(int centerX, int centerY, float radius, gfx::Color inner, gfx::Color outer) { ::DrawCircleGradient(centerX, centerY, radius, gfxAs6610<::Color>(inner), gfxAs6610<::Color>(outer)); }
void gfx::DrawTexturePro(gfx::Texture2D texture, gfx::Rectangle source, gfx::Rectangle dest, gfx::Vector2 origin, float rotation, gfx::Color tint) { ::DrawTexturePro(gfxAs6610<::Texture2D>(texture), gfxAs6610<::Rectangle>(source), gfxAs6610<::Rectangle>(dest), gfxAs6610<::Vector2>(origin), rotation, gfxAs6610<::Color>(tint)); }
void gfx::DrawTextureRec(gfx::Texture2D texture, gfx::Rectangle source, gfx::Vector2 position, gfx::Color tint) { ::DrawTextureRec(gfxAs6610<::Texture2D>(texture), gfxAs6610<::Rectangle>(source), gfxAs6610<::Vector2>(position), gfxAs6610<::Color>(tint)); }
void gfx::BeginBlendMode(int mode) { ::BeginBlendMode(mode); }
void gfx::EndBlendMode() { ::EndBlendMode(); }
void gfx::BeginMode3D(gfx::Camera3D camera) { ::BeginMode3D(gfxAs6610<::Camera3D>(camera)); }
void gfx::EndMode3D() { ::EndMode3D(); }
void gfx::DrawMesh(gfx::Mesh mesh, gfx::Material material, gfx::Matrix transform) { ::DrawMesh(gfxAs6610<::Mesh>(mesh), gfxAs6610<::Material>(material), gfxAs6610<::Matrix>(transform)); }
void gfx::UploadMesh(gfx::Mesh * mesh, bool dynamic) { ::UploadMesh(reinterpret_cast<::Mesh *>(mesh), dynamic); }
void gfx::UpdateMeshBuffer(gfx::Mesh mesh, int index, const void * data, int dataSize, int offset) { ::UpdateMeshBuffer(gfxAs6610<::Mesh>(mesh), index, data, dataSize, offset); }
void gfx::UnloadMesh(gfx::Mesh mesh) { ::UnloadMesh(gfxAs6610<::Mesh>(mesh)); }
gfx::Material gfx::LoadMaterialDefault() { return gfxAs6610<gfx::Material>(::LoadMaterialDefault()); }
gfx::Image gfx::GenImageColor(int width, int height, gfx::Color color) { return gfxAs6610<gfx::Image>(::GenImageColor(width, height, gfxAs6610<::Color>(color))); }
void gfx::UnloadImage(gfx::Image image) { ::UnloadImage(gfxAs6610<::Image>(image)); }
void gfx::ImageFormat(gfx::Image * image, int newFormat) { ::ImageFormat(reinterpret_cast<::Image *>(image), newFormat); }
void gfx::ImageFlipVertical(gfx::Image * image) { ::ImageFlipVertical(reinterpret_cast<::Image *>(image)); }
void gfx::ImageCrop(gfx::Image * image, gfx::Rectangle crop) { ::ImageCrop(reinterpret_cast<::Image *>(image), gfxAs6610<::Rectangle>(crop)); }
bool gfx::ExportImage(gfx::Image image, const char * fileName) { return ::ExportImage(gfxAs6610<::Image>(image), fileName); }
gfx::Color * gfx::LoadImageColors(gfx::Image image) { return reinterpret_cast<gfx::Color *>(::LoadImageColors(gfxAs6610<::Image>(image))); }
void gfx::UnloadImageColors(gfx::Color * colors) { ::UnloadImageColors(reinterpret_cast<::Color *>(colors)); }
gfx::Image gfx::LoadImage(const char * fileName) { return gfxAs6610<gfx::Image>(::LoadImage(fileName)); }
void gfx::ImageResize(gfx::Image * image, int newWidth, int newHeight) { ::ImageResize(reinterpret_cast<::Image *>(image), newWidth, newHeight); }
void gfx::ImageDrawRectangle(gfx::Image * dst, int posX, int posY, int width, int height, gfx::Color color) { ::ImageDrawRectangle(reinterpret_cast<::Image *>(dst), posX, posY, width, height, gfxAs6610<::Color>(color)); }
void gfx::ImageDrawCircle(gfx::Image * dst, int centerX, int centerY, int radius, gfx::Color color) { ::ImageDrawCircle(reinterpret_cast<::Image *>(dst), centerX, centerY, radius, gfxAs6610<::Color>(color)); }
void gfx::ImageDrawText(gfx::Image * dst, const char * text, int posX, int posY, int fontSize, gfx::Color color) { ::ImageDrawText(reinterpret_cast<::Image *>(dst), text, posX, posY, fontSize, gfxAs6610<::Color>(color)); }
void gfx::rlBegin(int mode) { ::rlBegin(mode); }
void gfx::rlBindFramebuffer(unsigned int target, unsigned int framebuffer) { ::rlBindFramebuffer(target, framebuffer); }
void gfx::rlBlitFramebuffer(int srcX, int srcY, int srcWidth, int srcHeight, int dstX, int dstY, int dstWidth, int dstHeight, int bufferMask) { ::rlBlitFramebuffer(srcX, srcY, srcWidth, srcHeight, dstX, dstY, dstWidth, dstHeight, bufferMask); }
void gfx::rlClearColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { ::rlClearColor(r, g, b, a); }
void gfx::rlClearScreenBuffers() { ::rlClearScreenBuffers(); }
void gfx::rlColor4ub(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { ::rlColor4ub(r, g, b, a); }
void gfx::rlColorMask(bool r, bool g, bool b, bool a) { ::rlColorMask(r, g, b, a); }
void gfx::rlDisableBackfaceCulling() { ::rlDisableBackfaceCulling(); }
void gfx::rlDisableColorBlend() { ::rlDisableColorBlend(); }
void gfx::rlDisableDepthMask() { ::rlDisableDepthMask(); }
void gfx::rlDisableDepthTest() { ::rlDisableDepthTest(); }
void gfx::rlDisableFramebuffer() { ::rlDisableFramebuffer(); }
void gfx::rlDrawRenderBatchActive() { ::rlDrawRenderBatchActive(); }
void gfx::rlEnableBackfaceCulling() { ::rlEnableBackfaceCulling(); }
void gfx::rlEnableColorBlend() { ::rlEnableColorBlend(); }
void gfx::rlEnableDepthMask() { ::rlEnableDepthMask(); }
void gfx::rlEnableDepthTest() { ::rlEnableDepthTest(); }
void gfx::rlEnableFramebuffer(unsigned int id) { ::rlEnableFramebuffer(id); }
void gfx::rlEnableShader(unsigned int id) { ::rlEnableShader(id); }
void gfx::rlEnd() { ::rlEnd(); }
void gfx::rlFramebufferAttach(unsigned int fboId, unsigned int texId, int attachType, int texType, int mipLevel) { ::rlFramebufferAttach(fboId, texId, attachType, texType, mipLevel); }
bool gfx::rlFramebufferComplete(unsigned int id) { return ::rlFramebufferComplete(id); }
int gfx::rlGetLocationUniform(unsigned int shaderId, const char * uniformName) { return ::rlGetLocationUniform(shaderId, uniformName); }
gfx::Matrix gfx::rlGetMatrixModelview() { return gfxAs6610<gfx::Matrix>(::rlGetMatrixModelview()); }
gfx::Matrix gfx::rlGetMatrixProjection() { return gfxAs6610<gfx::Matrix>(::rlGetMatrixProjection()); }
gfx::Matrix gfx::rlGetMatrixTransform() { return gfxAs6610<gfx::Matrix>(::rlGetMatrixTransform()); }
unsigned int gfx::rlGetShaderIdDefault() { return ::rlGetShaderIdDefault(); }
int * gfx::rlGetShaderLocsDefault() { return ::rlGetShaderLocsDefault(); }
unsigned int gfx::rlGetTextureIdDefault() { return ::rlGetTextureIdDefault(); }
unsigned int gfx::rlLoadFramebuffer() { return ::rlLoadFramebuffer(); }
void gfx::rlLoadIdentity() { ::rlLoadIdentity(); }
unsigned int gfx::rlLoadTexture(const void * data, int width, int height, int format, int mipmapCount) { return ::rlLoadTexture(data, width, height, format, mipmapCount); }
unsigned int gfx::rlLoadTextureDepth(int width, int height, bool useRenderBuffer) { return ::rlLoadTextureDepth(width, height, useRenderBuffer); }
void gfx::rlMatrixMode(int mode) { ::rlMatrixMode(mode); }
void gfx::rlNormal3f(float x, float y, float z) { ::rlNormal3f(x, y, z); }
void gfx::rlOrtho(double left, double right, double bottom, double top, double znear, double zfar) { ::rlOrtho(left, right, bottom, top, znear, zfar); }
void gfx::rlPopMatrix() { ::rlPopMatrix(); }
void gfx::rlPushMatrix() { ::rlPushMatrix(); }
void gfx::rlScalef(float x, float y, float z) { ::rlScalef(x, y, z); }
void gfx::rlSetBlendFactors(int glSrcFactor, int glDstFactor, int glEquation) { ::rlSetBlendFactors(glSrcFactor, glDstFactor, glEquation); }
void gfx::rlSetBlendFactorsSeparate(int glSrcRGB, int glDstRGB, int glSrcAlpha, int glDstAlpha, int glEqRGB, int glEqAlpha) { ::rlSetBlendFactorsSeparate(glSrcRGB, glDstRGB, glSrcAlpha, glDstAlpha, glEqRGB, glEqAlpha); }
void gfx::rlSetBlendMode(int mode) { ::rlSetBlendMode(mode); }
void gfx::rlSetCullFace(int mode) { ::rlSetCullFace(mode); }
void gfx::rlSetMatrixModelview(gfx::Matrix view) { ::rlSetMatrixModelview(gfxAs6610<::Matrix>(view)); }
void gfx::rlSetMatrixProjection(gfx::Matrix proj) { ::rlSetMatrixProjection(gfxAs6610<::Matrix>(proj)); }
void gfx::rlSetTexture(unsigned int id) { ::rlSetTexture(id); }
void gfx::rlSetUniform(int locIndex, const void * value, int uniformType, int count) { ::rlSetUniform(locIndex, value, uniformType, count); }
void gfx::rlTexCoord2f(float x, float y) { ::rlTexCoord2f(x, y); }
void gfx::rlTextureParameters(unsigned int id, int param, int value) { ::rlTextureParameters(id, param, value); }
void gfx::rlUnloadFramebuffer(unsigned int id) { ::rlUnloadFramebuffer(id); }
void gfx::rlUnloadTexture(unsigned int id) { ::rlUnloadTexture(id); }
void gfx::rlVertex2f(float x, float y) { ::rlVertex2f(x, y); }
void gfx::rlVertex3f(float x, float y, float z) { ::rlVertex3f(x, y, z); }
void gfx::rlViewport(int x, int y, int width, int height) { ::rlViewport(x, y, width, height); }
