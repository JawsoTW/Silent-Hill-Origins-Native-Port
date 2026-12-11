// port 6650: RENDERER DIRECTX 9. The SDL_GPU calls ps2x_glgpu.cpp makes (the part of SDL_GPU it uses) answered on
// Direct3D 9Ex instead of SDL's own drivers (SDL 3 has no DirectX 9 one): ps2x_glgpu.cpp includes this with
// PS2X_GPU9_REDIRECT defined, and each SDL_GPU call there goes here while ps2x::gpu9::g_on (the device is DirectX 9's),
// to SDL as before otherwise. Shaders are shader model 3 (ps2x_glgpu_sm3.cpp). Windows only (elsewhere: nothing here).
#pragma once
#include <SDL3/SDL.h>
#include <cstdint>
#include <vector>

namespace ps2x::glgpu
{
struct Sm3Info;
}

#if defined(_WIN32)
namespace ps2x::gpu9
{
extern bool g_on;

// the device on the window (null, and why in SDL_GetError, when DirectX 9 can't start on it)
SDL_GPUDevice *CreateDevice(SDL_Window *window, bool vsync);
// a shader-model-3 shader (vs_3_0 / ps_3_0 bytecode)
SDL_GPUShader *CreateShaderSm3(SDL_GPUDevice *dev, const std::vector<uint8_t> &code, bool vertex, const ps2x::glgpu::Sm3Info &info);
// draws left out because a vertex format has no DirectX 9 match (for the log)
uint64_t unsupportedDraws();

void DestroyGPUDevice(SDL_GPUDevice *dev);
bool ClaimWindowForGPUDevice(SDL_GPUDevice *dev, SDL_Window *w);
void ReleaseWindowFromGPUDevice(SDL_GPUDevice *dev, SDL_Window *w);
const char *GetGPUDeviceDriver(SDL_GPUDevice *dev);
SDL_GPUShaderFormat GetGPUShaderFormats(SDL_GPUDevice *dev);
bool GPUTextureSupportsFormat(SDL_GPUDevice *dev, SDL_GPUTextureFormat f, SDL_GPUTextureType t, SDL_GPUTextureUsageFlags u);
bool WindowSupportsGPUPresentMode(SDL_GPUDevice *dev, SDL_Window *w, SDL_GPUPresentMode m);
bool SetGPUSwapchainParameters(SDL_GPUDevice *dev, SDL_Window *w, SDL_GPUSwapchainComposition c, SDL_GPUPresentMode m);
bool WaitForGPUIdle(SDL_GPUDevice *dev);

SDL_GPUTexture *CreateGPUTexture(SDL_GPUDevice *dev, const SDL_GPUTextureCreateInfo *ci);
void ReleaseGPUTexture(SDL_GPUDevice *dev, SDL_GPUTexture *t);
SDL_GPUBuffer *CreateGPUBuffer(SDL_GPUDevice *dev, const SDL_GPUBufferCreateInfo *ci);
void ReleaseGPUBuffer(SDL_GPUDevice *dev, SDL_GPUBuffer *b);
SDL_GPUTransferBuffer *CreateGPUTransferBuffer(SDL_GPUDevice *dev, const SDL_GPUTransferBufferCreateInfo *ci);
void *MapGPUTransferBuffer(SDL_GPUDevice *dev, SDL_GPUTransferBuffer *tb, bool cycle);
void UnmapGPUTransferBuffer(SDL_GPUDevice *dev, SDL_GPUTransferBuffer *tb);
void ReleaseGPUTransferBuffer(SDL_GPUDevice *dev, SDL_GPUTransferBuffer *tb);
SDL_GPUSampler *CreateGPUSampler(SDL_GPUDevice *dev, const SDL_GPUSamplerCreateInfo *ci);
void ReleaseGPUSampler(SDL_GPUDevice *dev, SDL_GPUSampler *s);
SDL_GPUShader *CreateGPUShader(SDL_GPUDevice *dev, const SDL_GPUShaderCreateInfo *ci);
void ReleaseGPUShader(SDL_GPUDevice *dev, SDL_GPUShader *s);
SDL_GPUGraphicsPipeline *CreateGPUGraphicsPipeline(SDL_GPUDevice *dev, const SDL_GPUGraphicsPipelineCreateInfo *ci);
void ReleaseGPUGraphicsPipeline(SDL_GPUDevice *dev, SDL_GPUGraphicsPipeline *p);

SDL_GPUCommandBuffer *AcquireGPUCommandBuffer(SDL_GPUDevice *dev);
bool SubmitGPUCommandBuffer(SDL_GPUCommandBuffer *cb);
SDL_GPUFence *SubmitGPUCommandBufferAndAcquireFence(SDL_GPUCommandBuffer *cb);
bool WaitForGPUFences(SDL_GPUDevice *dev, bool all, SDL_GPUFence *const *f, Uint32 n);
void ReleaseGPUFence(SDL_GPUDevice *dev, SDL_GPUFence *f);
bool WaitAndAcquireGPUSwapchainTexture(SDL_GPUCommandBuffer *cb, SDL_Window *w, SDL_GPUTexture **tex, Uint32 *tw, Uint32 *th);

SDL_GPUCopyPass *BeginGPUCopyPass(SDL_GPUCommandBuffer *cb);
void EndGPUCopyPass(SDL_GPUCopyPass *cp);
void UploadToGPUTexture(SDL_GPUCopyPass *cp, const SDL_GPUTextureTransferInfo *src, const SDL_GPUTextureRegion *dst, bool cycle);
void UploadToGPUBuffer(SDL_GPUCopyPass *cp, const SDL_GPUTransferBufferLocation *src, const SDL_GPUBufferRegion *dst, bool cycle);
void CopyGPUTextureToTexture(SDL_GPUCopyPass *cp, const SDL_GPUTextureLocation *src, const SDL_GPUTextureLocation *dst, Uint32 w, Uint32 h, Uint32 d,
                             bool cycle);
void DownloadFromGPUTexture(SDL_GPUCopyPass *cp, const SDL_GPUTextureRegion *src, const SDL_GPUTextureTransferInfo *dst);
void BlitGPUTexture(SDL_GPUCommandBuffer *cb, const SDL_GPUBlitInfo *bi);
void GenerateMipmapsForGPUTexture(SDL_GPUCommandBuffer *cb, SDL_GPUTexture *t);

SDL_GPURenderPass *BeginGPURenderPass(SDL_GPUCommandBuffer *cb, const SDL_GPUColorTargetInfo *ct, Uint32 n, const SDL_GPUDepthStencilTargetInfo *dt);
void EndGPURenderPass(SDL_GPURenderPass *rp);
void BindGPUGraphicsPipeline(SDL_GPURenderPass *rp, SDL_GPUGraphicsPipeline *p);
void SetGPUViewport(SDL_GPURenderPass *rp, const SDL_GPUViewport *vp);
void SetGPUScissor(SDL_GPURenderPass *rp, const SDL_Rect *r);
void SetGPUStencilReference(SDL_GPURenderPass *rp, Uint8 ref);
void BindGPUVertexBuffers(SDL_GPURenderPass *rp, Uint32 first, const SDL_GPUBufferBinding *b, Uint32 n);
void BindGPUIndexBuffer(SDL_GPURenderPass *rp, const SDL_GPUBufferBinding *b, SDL_GPUIndexElementSize s);
void BindGPUVertexSamplers(SDL_GPURenderPass *rp, Uint32 first, const SDL_GPUTextureSamplerBinding *b, Uint32 n);
void BindGPUFragmentSamplers(SDL_GPURenderPass *rp, Uint32 first, const SDL_GPUTextureSamplerBinding *b, Uint32 n);
void PushGPUVertexUniformData(SDL_GPUCommandBuffer *cb, Uint32 slot, const void *data, Uint32 len);
void PushGPUFragmentUniformData(SDL_GPUCommandBuffer *cb, Uint32 slot, const void *data, Uint32 len);
void DrawGPUPrimitives(SDL_GPURenderPass *rp, Uint32 verts, Uint32 inst, Uint32 first, Uint32 firstInst);
void DrawGPUIndexedPrimitives(SDL_GPURenderPass *rp, Uint32 idx, Uint32 inst, Uint32 first, Sint32 vertexOffset, Uint32 firstInst);
} // namespace ps2x::gpu9

#if defined(PS2X_GPU9_REDIRECT)
#define PS2X_GPU9_CALL(fn, ...) (ps2x::gpu9::g_on ? ps2x::gpu9::fn(__VA_ARGS__) : SDL_##fn(__VA_ARGS__))
#define SDL_DestroyGPUDevice(...) PS2X_GPU9_CALL(DestroyGPUDevice, __VA_ARGS__)
#define SDL_ClaimWindowForGPUDevice(...) PS2X_GPU9_CALL(ClaimWindowForGPUDevice, __VA_ARGS__)
#define SDL_ReleaseWindowFromGPUDevice(...) PS2X_GPU9_CALL(ReleaseWindowFromGPUDevice, __VA_ARGS__)
#define SDL_GetGPUDeviceDriver(...) PS2X_GPU9_CALL(GetGPUDeviceDriver, __VA_ARGS__)
#define SDL_GetGPUShaderFormats(...) PS2X_GPU9_CALL(GetGPUShaderFormats, __VA_ARGS__)
#define SDL_GPUTextureSupportsFormat(...) PS2X_GPU9_CALL(GPUTextureSupportsFormat, __VA_ARGS__)
#define SDL_WindowSupportsGPUPresentMode(...) PS2X_GPU9_CALL(WindowSupportsGPUPresentMode, __VA_ARGS__)
#define SDL_SetGPUSwapchainParameters(...) PS2X_GPU9_CALL(SetGPUSwapchainParameters, __VA_ARGS__)
#define SDL_WaitForGPUIdle(...) PS2X_GPU9_CALL(WaitForGPUIdle, __VA_ARGS__)
#define SDL_CreateGPUTexture(...) PS2X_GPU9_CALL(CreateGPUTexture, __VA_ARGS__)
#define SDL_ReleaseGPUTexture(...) PS2X_GPU9_CALL(ReleaseGPUTexture, __VA_ARGS__)
#define SDL_CreateGPUBuffer(...) PS2X_GPU9_CALL(CreateGPUBuffer, __VA_ARGS__)
#define SDL_ReleaseGPUBuffer(...) PS2X_GPU9_CALL(ReleaseGPUBuffer, __VA_ARGS__)
#define SDL_CreateGPUTransferBuffer(...) PS2X_GPU9_CALL(CreateGPUTransferBuffer, __VA_ARGS__)
#define SDL_MapGPUTransferBuffer(...) PS2X_GPU9_CALL(MapGPUTransferBuffer, __VA_ARGS__)
#define SDL_UnmapGPUTransferBuffer(...) PS2X_GPU9_CALL(UnmapGPUTransferBuffer, __VA_ARGS__)
#define SDL_ReleaseGPUTransferBuffer(...) PS2X_GPU9_CALL(ReleaseGPUTransferBuffer, __VA_ARGS__)
#define SDL_CreateGPUSampler(...) PS2X_GPU9_CALL(CreateGPUSampler, __VA_ARGS__)
#define SDL_ReleaseGPUSampler(...) PS2X_GPU9_CALL(ReleaseGPUSampler, __VA_ARGS__)
#define SDL_CreateGPUShader(...) PS2X_GPU9_CALL(CreateGPUShader, __VA_ARGS__)
#define SDL_ReleaseGPUShader(...) PS2X_GPU9_CALL(ReleaseGPUShader, __VA_ARGS__)
#define SDL_CreateGPUGraphicsPipeline(...) PS2X_GPU9_CALL(CreateGPUGraphicsPipeline, __VA_ARGS__)
#define SDL_ReleaseGPUGraphicsPipeline(...) PS2X_GPU9_CALL(ReleaseGPUGraphicsPipeline, __VA_ARGS__)
#define SDL_AcquireGPUCommandBuffer(...) PS2X_GPU9_CALL(AcquireGPUCommandBuffer, __VA_ARGS__)
#define SDL_SubmitGPUCommandBuffer(...) PS2X_GPU9_CALL(SubmitGPUCommandBuffer, __VA_ARGS__)
#define SDL_SubmitGPUCommandBufferAndAcquireFence(...) PS2X_GPU9_CALL(SubmitGPUCommandBufferAndAcquireFence, __VA_ARGS__)
#define SDL_WaitForGPUFences(...) PS2X_GPU9_CALL(WaitForGPUFences, __VA_ARGS__)
#define SDL_ReleaseGPUFence(...) PS2X_GPU9_CALL(ReleaseGPUFence, __VA_ARGS__)
#define SDL_WaitAndAcquireGPUSwapchainTexture(...) PS2X_GPU9_CALL(WaitAndAcquireGPUSwapchainTexture, __VA_ARGS__)
#define SDL_BeginGPUCopyPass(...) PS2X_GPU9_CALL(BeginGPUCopyPass, __VA_ARGS__)
#define SDL_EndGPUCopyPass(...) PS2X_GPU9_CALL(EndGPUCopyPass, __VA_ARGS__)
#define SDL_UploadToGPUTexture(...) PS2X_GPU9_CALL(UploadToGPUTexture, __VA_ARGS__)
#define SDL_UploadToGPUBuffer(...) PS2X_GPU9_CALL(UploadToGPUBuffer, __VA_ARGS__)
#define SDL_CopyGPUTextureToTexture(...) PS2X_GPU9_CALL(CopyGPUTextureToTexture, __VA_ARGS__)
#define SDL_DownloadFromGPUTexture(...) PS2X_GPU9_CALL(DownloadFromGPUTexture, __VA_ARGS__)
#define SDL_BlitGPUTexture(...) PS2X_GPU9_CALL(BlitGPUTexture, __VA_ARGS__)
#define SDL_GenerateMipmapsForGPUTexture(...) PS2X_GPU9_CALL(GenerateMipmapsForGPUTexture, __VA_ARGS__)
#define SDL_BeginGPURenderPass(...) PS2X_GPU9_CALL(BeginGPURenderPass, __VA_ARGS__)
#define SDL_EndGPURenderPass(...) PS2X_GPU9_CALL(EndGPURenderPass, __VA_ARGS__)
#define SDL_BindGPUGraphicsPipeline(...) PS2X_GPU9_CALL(BindGPUGraphicsPipeline, __VA_ARGS__)
#define SDL_SetGPUViewport(...) PS2X_GPU9_CALL(SetGPUViewport, __VA_ARGS__)
#define SDL_SetGPUScissor(...) PS2X_GPU9_CALL(SetGPUScissor, __VA_ARGS__)
#define SDL_SetGPUStencilReference(...) PS2X_GPU9_CALL(SetGPUStencilReference, __VA_ARGS__)
#define SDL_BindGPUVertexBuffers(...) PS2X_GPU9_CALL(BindGPUVertexBuffers, __VA_ARGS__)
#define SDL_BindGPUIndexBuffer(...) PS2X_GPU9_CALL(BindGPUIndexBuffer, __VA_ARGS__)
#define SDL_BindGPUVertexSamplers(...) PS2X_GPU9_CALL(BindGPUVertexSamplers, __VA_ARGS__)
#define SDL_BindGPUFragmentSamplers(...) PS2X_GPU9_CALL(BindGPUFragmentSamplers, __VA_ARGS__)
#define SDL_PushGPUVertexUniformData(...) PS2X_GPU9_CALL(PushGPUVertexUniformData, __VA_ARGS__)
#define SDL_PushGPUFragmentUniformData(...) PS2X_GPU9_CALL(PushGPUFragmentUniformData, __VA_ARGS__)
#define SDL_DrawGPUPrimitives(...) PS2X_GPU9_CALL(DrawGPUPrimitives, __VA_ARGS__)
#define SDL_DrawGPUIndexedPrimitives(...) PS2X_GPU9_CALL(DrawGPUIndexedPrimitives, __VA_ARGS__)
#endif // PS2X_GPU9_REDIRECT
#endif // _WIN32
