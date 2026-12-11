// port 6611: the drawing layer's OpenGL backend, part 2 (part 1 = ps2x_gfx_ogl_core.cpp, the batch / matrices /
// shaders / textures underneath). The game-level calls: frames, render targets, shaders, textures, pictures in memory
// (images), shapes, text with the built-in small font, 3D meshes. Each one does what raylib 5.5's function of the
// same name did (rcore.c, rtextures.c, rshapes.c, rtext.c, rmodels.c; zlib licence, Copyright (c) 2013-2024 Ramon
// Santamaria, @raysan5; this is an altered version written for this game, not the original), so the pictures stay
// the same. PNG reading / writing and picture resizing use the same stb versions raylib 5.5 carried (public domain).
#include "ps2x_gfx.h"
#include "ps2x_gfx_ogl.h"
#include "src/gl/glad/glad.h"
#include "ps2x_gfx_vk_gl.h" // port 8501
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cstring>
#include <atomic>
#include <chrono>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#endif
#define STB_IMAGE_STATIC
#define STBI_ONLY_PNG
#define STBI_NO_THREAD_LOCALS
#define STB_IMAGE_IMPLEMENTATION
#include "third_party/stb_image.h"
#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "third_party/stb_image_write.h"
#define STB_IMAGE_RESIZE_STATIC
#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include "third_party/stb_image_resize2.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace gfx = ps2x::gfx;
namespace ogl = ps2x::gfxogl;
using gfx::Color;
using gfx::Image;
using gfx::Matrix;
using gfx::Rectangle;
using gfx::Texture2D;
using gfx::Vector2;
using gfx::Vector3;

namespace
{
constexpr float kDeg2Rad = 3.14159265358979323846f / 180.0f;
constexpr double kCullNear = 0.01, kCullFar = 1000.0;
constexpr int kMaxShaderLocs = 32;
constexpr int kMaxMaterialMaps = 12;
constexpr int kMaxMeshBuffers = 9;
constexpr int kFontGlyphs = 224;
constexpr int kTextLineSpacing = 2;
constexpr int kR5G5B5A1AlphaThreshold = 50;

struct FontGlyph
{
    int value;
    Image image; // (offsetX, offsetY, advanceX are 0 for the built-in font)
};
struct DefaultFont // raylib's built-in font (LoadFontDefault): 224 glyphs from U+0020, 10 pixels high
{
    int baseSize = 10;
    Texture2D texture{};
    Rectangle recs[kFontGlyphs]{};
    FontGlyph glyphs[kFontGlyphs]{};
};
DefaultFont F;
Texture2D texShapes{1, 1, 1, 1, 7};
Rectangle texShapesRec{0.0f, 0.0f, 1.0f, 1.0f};
int renderW = 0, renderH = 0; // (the window's drawable size)
int fboW = 0, fboH = 0;       // (the current target's size: the window, or a render texture)
void (*beginHook)() = nullptr;
void (*endHook)() = nullptr;

Matrix identity() { return Matrix{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}; }
Matrix screenScale() { return identity(); } // (raylib's CORE.Window.screenScale: identity, no high-DPI flag)

void setupViewport(int width, int height) // (rcore SetupViewport)
{
    renderW = width;
    renderH = height;
    gfx::rlViewport(0, 0, width, height);
    gfx::rlMatrixMode(gfx::RL_PROJECTION);
    gfx::rlLoadIdentity();
    gfx::rlOrtho(0, width, height, 0, 0.0f, 1.0f);
    gfx::rlMatrixMode(gfx::RL_MODELVIEW);
    gfx::rlLoadIdentity();
}

int pixelSize(int format) { return ogl::pixelDataSize(1, 1, format); }

// ---- pixels (rtextures GetPixelColor / SetPixelColor / ColorAlphaBlend) ----

Color getPixelColor(const void *srcPtr, int format)
{
    const unsigned char *b = static_cast<const unsigned char *>(srcPtr);
    const unsigned short p = (format == gfx::PIXELFORMAT_UNCOMPRESSED_R5G6B5 || format == gfx::PIXELFORMAT_UNCOMPRESSED_R5G5B5A1 ||
                              format == gfx::PIXELFORMAT_UNCOMPRESSED_R4G4B4A4)
                                 ? *static_cast<const unsigned short *>(srcPtr)
                                 : 0;
    const float *f = static_cast<const float *>(srcPtr);
    Color c{0, 0, 0, 0};
    switch (format)
    {
    case gfx::PIXELFORMAT_UNCOMPRESSED_GRAYSCALE: c = Color{b[0], b[0], b[0], 255}; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA: c = Color{b[0], b[0], b[0], b[1]}; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R5G6B5:
        c.r = static_cast<unsigned char>((p >> 11) * 255 / 31);
        c.g = static_cast<unsigned char>(((p >> 5) & 0x3F) * 255 / 63);
        c.b = static_cast<unsigned char>((p & 0x1F) * 255 / 31);
        c.a = 255;
        break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R5G5B5A1:
        c.r = static_cast<unsigned char>((p >> 11) * 255 / 31);
        c.g = static_cast<unsigned char>(((p >> 6) & 0x1F) * 255 / 31);
        c.b = static_cast<unsigned char>((p & 0x1F) * 255 / 31);
        c.a = (p & 1) ? 255 : 0;
        break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R4G4B4A4:
        c.r = static_cast<unsigned char>((p >> 12) * 255 / 15);
        c.g = static_cast<unsigned char>(((p >> 8) & 0xF) * 255 / 15);
        c.b = static_cast<unsigned char>(((p >> 4) & 0xF) * 255 / 15);
        c.a = static_cast<unsigned char>((p & 0xF) * 255 / 15);
        break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8: c = Color{b[0], b[1], b[2], b[3]}; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8: c = Color{b[0], b[1], b[2], 255}; break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R32:
    {
        const unsigned char v = static_cast<unsigned char>(f[0] * 255.0f);
        c = Color{v, v, v, 255};
        break;
    }
    case gfx::PIXELFORMAT_UNCOMPRESSED_R32G32B32:
        c = Color{static_cast<unsigned char>(f[0] * 255.0f), static_cast<unsigned char>(f[1] * 255.0f), static_cast<unsigned char>(f[2] * 255.0f), 255};
        break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R32G32B32A32:
        c = Color{static_cast<unsigned char>(f[0] * 255.0f), static_cast<unsigned char>(f[1] * 255.0f), static_cast<unsigned char>(f[2] * 255.0f),
                  static_cast<unsigned char>(f[3] * 255.0f)};
        break;
    default: break;
    }
    return c;
}

void setPixelColor(void *dstPtr, Color color, int format)
{
    unsigned char *b = static_cast<unsigned char *>(dstPtr);
    switch (format)
    {
    case gfx::PIXELFORMAT_UNCOMPRESSED_GRAYSCALE:
    case gfx::PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA:
    {
        const float x = static_cast<float>(color.r) / 255.0f, y = static_cast<float>(color.g) / 255.0f, z = static_cast<float>(color.b) / 255.0f;
        b[0] = static_cast<unsigned char>((x * 0.299f + y * 0.587f + z * 0.114f) * 255.0f);
        if (format == gfx::PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA)
            b[1] = color.a;
        break;
    }
    case gfx::PIXELFORMAT_UNCOMPRESSED_R5G6B5:
    {
        const unsigned char r = static_cast<unsigned char>(std::round(static_cast<float>(color.r) / 255.0f * 31.0f));
        const unsigned char g = static_cast<unsigned char>(std::round(static_cast<float>(color.g) / 255.0f * 63.0f));
        const unsigned char bl = static_cast<unsigned char>(std::round(static_cast<float>(color.b) / 255.0f * 31.0f));
        *static_cast<unsigned short *>(dstPtr) = static_cast<unsigned short>(r << 11 | g << 5 | bl);
        break;
    }
    case gfx::PIXELFORMAT_UNCOMPRESSED_R5G5B5A1:
    {
        const unsigned char r = static_cast<unsigned char>(std::round(static_cast<float>(color.r) / 255.0f * 31.0f));
        const unsigned char g = static_cast<unsigned char>(std::round(static_cast<float>(color.g) / 255.0f * 31.0f));
        const unsigned char bl = static_cast<unsigned char>(std::round(static_cast<float>(color.b) / 255.0f * 31.0f));
        const unsigned char a = (static_cast<float>(color.a) / 255.0f > static_cast<float>(kR5G5B5A1AlphaThreshold) / 255.0f) ? 1 : 0;
        *static_cast<unsigned short *>(dstPtr) = static_cast<unsigned short>(r << 11 | g << 6 | bl << 1 | a);
        break;
    }
    case gfx::PIXELFORMAT_UNCOMPRESSED_R4G4B4A4:
    {
        const unsigned char r = static_cast<unsigned char>(std::round(static_cast<float>(color.r) / 255.0f * 15.0f));
        const unsigned char g = static_cast<unsigned char>(std::round(static_cast<float>(color.g) / 255.0f * 15.0f));
        const unsigned char bl = static_cast<unsigned char>(std::round(static_cast<float>(color.b) / 255.0f * 15.0f));
        const unsigned char a = static_cast<unsigned char>(std::round(static_cast<float>(color.a) / 255.0f * 15.0f));
        *static_cast<unsigned short *>(dstPtr) = static_cast<unsigned short>(r << 12 | g << 8 | bl << 4 | a);
        break;
    }
    case gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8:
        b[0] = color.r;
        b[1] = color.g;
        b[2] = color.b;
        break;
    case gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8:
        b[0] = color.r;
        b[1] = color.g;
        b[2] = color.b;
        b[3] = color.a;
        break;
    default: break;
    }
}

Color colorAlphaBlend(Color dst, Color src, Color tint) // (the integer version raylib builds)
{
    Color out{255, 255, 255, 255};
    src.r = static_cast<unsigned char>((static_cast<unsigned int>(src.r) * (static_cast<unsigned int>(tint.r) + 1)) >> 8);
    src.g = static_cast<unsigned char>((static_cast<unsigned int>(src.g) * (static_cast<unsigned int>(tint.g) + 1)) >> 8);
    src.b = static_cast<unsigned char>((static_cast<unsigned int>(src.b) * (static_cast<unsigned int>(tint.b) + 1)) >> 8);
    src.a = static_cast<unsigned char>((static_cast<unsigned int>(src.a) * (static_cast<unsigned int>(tint.a) + 1)) >> 8);
    if (src.a == 0)
        out = dst;
    else if (src.a == 255)
        out = src;
    else
    {
        const unsigned int alpha = static_cast<unsigned int>(src.a) + 1;
        out.a = static_cast<unsigned char>((alpha * 256 + static_cast<unsigned int>(dst.a) * (256 - alpha)) >> 8);
        if (out.a > 0)
        {
            out.r = static_cast<unsigned char>(((src.r * alpha * 256 + dst.r * static_cast<unsigned int>(dst.a) * (256 - alpha)) / out.a) >> 8);
            out.g = static_cast<unsigned char>(((src.g * alpha * 256 + dst.g * static_cast<unsigned int>(dst.a) * (256 - alpha)) / out.a) >> 8);
            out.b = static_cast<unsigned char>(((src.b * alpha * 256 + dst.b * static_cast<unsigned int>(dst.a) * (256 - alpha)) / out.a) >> 8);
        }
    }
    return out;
}

struct Vec4
{
    float x, y, z, w;
};

Vec4 *loadImageDataNormalized(const Image &image) // (rtextures LoadImageDataNormalized, 8-bit and 32-bit float formats)
{
    Vec4 *px = static_cast<Vec4 *>(std::malloc(static_cast<size_t>(image.width) * image.height * sizeof(Vec4)));
    const unsigned char *d = static_cast<const unsigned char *>(image.data);
    const unsigned short *s = static_cast<const unsigned short *>(image.data);
    const float *f = static_cast<const float *>(image.data);
    for (int i = 0, k = 0; i < image.width * image.height; ++i)
    {
        Vec4 &p = px[i];
        switch (image.format)
        {
        case gfx::PIXELFORMAT_UNCOMPRESSED_GRAYSCALE:
            p.x = p.y = p.z = static_cast<float>(d[i]) / 255.0f;
            p.w = 1.0f;
            break;
        case gfx::PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA:
            p.x = p.y = p.z = static_cast<float>(d[k]) / 255.0f;
            p.w = static_cast<float>(d[k + 1]) / 255.0f;
            k += 2;
            break;
        case gfx::PIXELFORMAT_UNCOMPRESSED_R5G5B5A1:
            p.x = static_cast<float>((s[i] & 0xF800) >> 11) * (1.0f / 31);
            p.y = static_cast<float>((s[i] & 0x07C0) >> 6) * (1.0f / 31);
            p.z = static_cast<float>((s[i] & 0x003E) >> 1) * (1.0f / 31);
            p.w = (s[i] & 1) == 0 ? 0.0f : 1.0f;
            break;
        case gfx::PIXELFORMAT_UNCOMPRESSED_R5G6B5:
            p.x = static_cast<float>((s[i] & 0xF800) >> 11) * (1.0f / 31);
            p.y = static_cast<float>((s[i] & 0x07E0) >> 5) * (1.0f / 63);
            p.z = static_cast<float>(s[i] & 0x001F) * (1.0f / 31);
            p.w = 1.0f;
            break;
        case gfx::PIXELFORMAT_UNCOMPRESSED_R4G4B4A4:
            p.x = static_cast<float>((s[i] & 0xF000) >> 12) * (1.0f / 15);
            p.y = static_cast<float>((s[i] & 0x0F00) >> 8) * (1.0f / 15);
            p.z = static_cast<float>((s[i] & 0x00F0) >> 4) * (1.0f / 15);
            p.w = static_cast<float>(s[i] & 0x000F) * (1.0f / 15);
            break;
        case gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8:
            p.x = static_cast<float>(d[k]) / 255.0f;
            p.y = static_cast<float>(d[k + 1]) / 255.0f;
            p.z = static_cast<float>(d[k + 2]) / 255.0f;
            p.w = static_cast<float>(d[k + 3]) / 255.0f;
            k += 4;
            break;
        case gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8:
            p.x = static_cast<float>(d[k]) / 255.0f;
            p.y = static_cast<float>(d[k + 1]) / 255.0f;
            p.z = static_cast<float>(d[k + 2]) / 255.0f;
            p.w = 1.0f;
            k += 3;
            break;
        case gfx::PIXELFORMAT_UNCOMPRESSED_R32:
            p = Vec4{f[k], 0.0f, 0.0f, 1.0f}; // (raylib reads [k] without moving on, kept)
            break;
        case gfx::PIXELFORMAT_UNCOMPRESSED_R32G32B32:
            p = Vec4{f[k], f[k + 1], f[k + 2], 1.0f};
            k += 3;
            break;
        case gfx::PIXELFORMAT_UNCOMPRESSED_R32G32B32A32:
            p = Vec4{f[k], f[k + 1], f[k + 2], f[k + 3]};
            k += 4;
            break;
        default: p = Vec4{0, 0, 0, 0}; break;
        }
    }
    return px;
}

Image imageFromImage(const Image &image, Rectangle rec) // (rtextures ImageFromImage)
{
    Image result{};
    const int bpp = pixelSize(image.format);
    result.width = static_cast<int>(rec.width);
    result.height = static_cast<int>(rec.height);
    result.data = std::calloc(static_cast<size_t>(static_cast<int>(rec.width) * static_cast<int>(rec.height) * bpp), 1);
    result.format = image.format;
    result.mipmaps = 1;
    for (int y = 0; y < static_cast<int>(rec.height); ++y)
        std::memcpy(static_cast<unsigned char *>(result.data) + y * static_cast<int>(rec.width) * bpp,
                    static_cast<const unsigned char *>(image.data) + ((y + static_cast<int>(rec.y)) * image.width + static_cast<int>(rec.x)) * bpp,
                    static_cast<size_t>(static_cast<int>(rec.width) * bpp));
    return result;
}

void imageResizeNN(Image *image, int newWidth, int newHeight) // (rtextures ImageResizeNN)
{
    if (image->data == nullptr || image->width == 0 || image->height == 0)
        return;
    Color *pixels = gfx::LoadImageColors(*image);
    Color *output = static_cast<Color *>(std::malloc(static_cast<size_t>(newWidth) * newHeight * sizeof(Color)));
    const int xRatio = static_cast<int>((image->width << 16) / newWidth) + 1;
    const int yRatio = static_cast<int>((image->height << 16) / newHeight) + 1;
    for (int y = 0; y < newHeight; ++y)
        for (int x = 0; x < newWidth; ++x)
        {
            const int x2 = (x * xRatio) >> 16, y2 = (y * yRatio) >> 16;
            output[y * newWidth + x] = pixels[y2 * image->width + x2];
        }
    const int format = image->format;
    std::free(image->data);
    image->data = output;
    image->width = newWidth;
    image->height = newHeight;
    image->format = gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
    gfx::ImageFormat(image, format);
    gfx::UnloadImageColors(pixels);
}

void imageDraw(Image *dst, Image src, Rectangle srcRec, Rectangle dstRec, Color tint) // (rtextures ImageDraw)
{
    if (dst->data == nullptr || dst->width == 0 || dst->height == 0 || src.data == nullptr || src.width == 0 || src.height == 0)
        return;
    if (dst->format >= gfx::PIXELFORMAT_COMPRESSED_DXT1_RGB)
        return;
    Image srcMod{};
    Image *srcPtr = &src;
    bool useSrcMod = false;
    if (srcRec.x < 0) { srcRec.width += srcRec.x; srcRec.x = 0; }
    if (srcRec.y < 0) { srcRec.height += srcRec.y; srcRec.y = 0; }
    if ((srcRec.x + srcRec.width) > src.width) srcRec.width = static_cast<float>(src.width) - srcRec.x;
    if ((srcRec.y + srcRec.height) > src.height) srcRec.height = static_cast<float>(src.height) - srcRec.y;
    if (static_cast<int>(srcRec.width) != static_cast<int>(dstRec.width) || static_cast<int>(srcRec.height) != static_cast<int>(dstRec.height))
    {
        srcMod = imageFromImage(src, srcRec);
        gfx::ImageResize(&srcMod, static_cast<int>(dstRec.width), static_cast<int>(dstRec.height));
        srcRec = Rectangle{0, 0, static_cast<float>(srcMod.width), static_cast<float>(srcMod.height)};
        srcPtr = &srcMod;
        useSrcMod = true;
    }
    if (dstRec.x < 0)
    {
        srcRec.x -= dstRec.x;
        srcRec.width += dstRec.x;
        dstRec.x = 0;
    }
    else if ((dstRec.x + srcRec.width) > dst->width)
        srcRec.width = static_cast<float>(dst->width) - dstRec.x;
    if (dstRec.y < 0)
    {
        srcRec.y -= dstRec.y;
        srcRec.height += dstRec.y;
        dstRec.y = 0;
    }
    else if ((dstRec.y + srcRec.height) > dst->height)
        srcRec.height = static_cast<float>(dst->height) - dstRec.y;
    if (dst->width < srcRec.width) srcRec.width = static_cast<float>(dst->width);
    if (dst->height < srcRec.height) srcRec.height = static_cast<float>(dst->height);

    bool blendRequired = true;
    if (tint.a == 255 && (srcPtr->format == gfx::PIXELFORMAT_UNCOMPRESSED_GRAYSCALE || srcPtr->format == gfx::PIXELFORMAT_UNCOMPRESSED_R5G6B5 ||
                          srcPtr->format == gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8 || srcPtr->format == gfx::PIXELFORMAT_UNCOMPRESSED_R32 ||
                          srcPtr->format == gfx::PIXELFORMAT_UNCOMPRESSED_R32G32B32 || srcPtr->format == gfx::PIXELFORMAT_UNCOMPRESSED_R16 ||
                          srcPtr->format == gfx::PIXELFORMAT_UNCOMPRESSED_R16G16B16))
        blendRequired = false;
    const int strideDst = ogl::pixelDataSize(dst->width, 1, dst->format);
    const int bppDst = strideDst / dst->width;
    const int strideSrc = ogl::pixelDataSize(srcPtr->width, 1, srcPtr->format);
    const int bppSrc = strideSrc / srcPtr->width;
    unsigned char *pSrcBase = static_cast<unsigned char *>(srcPtr->data) + (static_cast<int>(srcRec.y) * srcPtr->width + static_cast<int>(srcRec.x)) * bppSrc;
    unsigned char *pDstBase = static_cast<unsigned char *>(dst->data) + (static_cast<int>(dstRec.y) * dst->width + static_cast<int>(dstRec.x)) * bppDst;
    for (int y = 0; y < static_cast<int>(srcRec.height); ++y)
    {
        unsigned char *pSrc = pSrcBase, *pDst = pDstBase;
        if (!blendRequired && srcPtr->format == dst->format)
            std::memcpy(pDst, pSrc, static_cast<size_t>(static_cast<int>(srcRec.width) * bppSrc));
        else
            for (int x = 0; x < static_cast<int>(srcRec.width); ++x)
            {
                const Color colSrc = getPixelColor(pSrc, srcPtr->format);
                const Color colDst = getPixelColor(pDst, dst->format);
                setPixelColor(pDst, blendRequired ? colorAlphaBlend(colDst, colSrc, tint) : colSrc, dst->format);
                pDst += bppDst;
                pSrc += bppSrc;
            }
        pSrcBase += strideSrc;
        pDstBase += strideDst;
    }
    if (useSrcMod)
        gfx::UnloadImage(srcMod);
    // (raylib also draws into the next mipmap level when both have mipmaps; the game's pictures have one level)
}

// ---- the built-in font (rtext LoadFontDefault / GetCodepointNext / GetGlyphIndex / MeasureTextEx) ----

const unsigned int kDefaultFontData[512] = {
#include "ps2x_gfx_ogl_font.inc"
};
const int kCharsWidth[kFontGlyphs] = {
    3, 1, 4, 6, 5, 7, 6, 2, 3, 3, 5, 5, 2, 4, 1, 7, 5, 2, 5, 5, 5, 5, 5, 5, 5, 5, 1, 1, 3, 4, 3, 6,
    7, 6, 6, 6, 6, 6, 6, 6, 6, 3, 5, 6, 5, 7, 6, 6, 6, 6, 6, 6, 7, 6, 7, 7, 6, 6, 6, 2, 7, 2, 3, 5,
    2, 5, 5, 5, 5, 5, 4, 5, 5, 1, 2, 5, 2, 5, 5, 5, 5, 5, 5, 5, 4, 5, 5, 5, 5, 5, 5, 3, 1, 3, 4, 4,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 5, 5, 5, 7, 1, 5, 3, 7, 3, 5, 4, 1, 7, 4, 3, 5, 3, 3, 2, 5, 6, 1, 2, 2, 3, 5, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 7, 6, 6, 6, 6, 6, 3, 3, 3, 3, 7, 6, 6, 6, 6, 6, 6, 5, 6, 6, 6, 6, 6, 6, 4, 6,
    5, 5, 5, 5, 5, 5, 9, 5, 5, 5, 5, 5, 2, 2, 3, 3, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 3, 5};

void loadFontDefault()
{
    const int charsHeight = 10, charsDivisor = 1;
    Image imFont{std::calloc(128 * 128, 2), 128, 128, 1, gfx::PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA};
    for (int i = 0, counter = 0; i < imFont.width * imFont.height; i += 32)
    {
        for (int j = 31; j >= 0; --j)
        {
            unsigned char *px = static_cast<unsigned char *>(imFont.data) + (i + j) * 2; // (gray, alpha)
            px[0] = 0xff;
            px[1] = (kDefaultFontData[counter] & (1u << j)) ? 0xff : 0x00;
        }
        ++counter;
    }
    F.texture = gfx::LoadTextureFromImage(imFont);
    int currentLine = 0, currentPosX = charsDivisor, testPosX = charsDivisor;
    for (int i = 0; i < kFontGlyphs; ++i)
    {
        F.glyphs[i].value = 32 + i;
        F.recs[i].x = static_cast<float>(currentPosX);
        F.recs[i].y = static_cast<float>(charsDivisor + currentLine * (charsHeight + charsDivisor));
        F.recs[i].width = static_cast<float>(kCharsWidth[i]);
        F.recs[i].height = static_cast<float>(charsHeight);
        testPosX += static_cast<int>(F.recs[i].width + static_cast<float>(charsDivisor));
        if (testPosX >= F.texture.width)
        {
            ++currentLine;
            currentPosX = 2 * charsDivisor + kCharsWidth[i];
            testPosX = currentPosX;
            F.recs[i].x = static_cast<float>(charsDivisor);
            F.recs[i].y = static_cast<float>(charsDivisor + currentLine * (charsHeight + charsDivisor));
        }
        else
            currentPosX = testPosX;
        F.glyphs[i].image = imageFromImage(imFont, F.recs[i]);
    }
    gfx::UnloadImage(imFont);
    F.baseSize = charsHeight;
    // (InitWindow: shapes use a white texel of the font texture, so shapes and text share one batch draw; 1 pixel in
    // from glyph 95's edges, as without the 4x MSAA hint)
    const Rectangle rec = F.recs[95];
    texShapes = F.texture;
    texShapesRec = Rectangle{rec.x + 1, rec.y + 1, rec.width - 2, rec.height - 2};
}

void unloadFontDefault()
{
    for (FontGlyph &g : F.glyphs)
    {
        gfx::UnloadImage(g.image);
        g.image = Image{};
    }
    gfx::UnloadTexture(F.texture);
    F.texture = Texture2D{};
}

int codepointNext(const char *text, int *size) // (rtext GetCodepointNext)
{
    const char *ptr = text;
    int codepoint = 0x3f;
    *size = 1;
    if (0xf0 == (0xf8 & ptr[0]))
    {
        if (((ptr[1] & 0xC0) ^ 0x80) || ((ptr[2] & 0xC0) ^ 0x80) || ((ptr[3] & 0xC0) ^ 0x80))
            return codepoint;
        codepoint = ((0x07 & ptr[0]) << 18) | ((0x3f & ptr[1]) << 12) | ((0x3f & ptr[2]) << 6) | (0x3f & ptr[3]);
        *size = 4;
    }
    else if (0xe0 == (0xf0 & ptr[0]))
    {
        if (((ptr[1] & 0xC0) ^ 0x80) || ((ptr[2] & 0xC0) ^ 0x80))
            return codepoint;
        codepoint = ((0x0f & ptr[0]) << 12) | ((0x3f & ptr[1]) << 6) | (0x3f & ptr[2]);
        *size = 3;
    }
    else if (0xc0 == (0xe0 & ptr[0]))
    {
        if ((ptr[1] & 0xC0) ^ 0x80)
            return codepoint;
        codepoint = ((0x1f & ptr[0]) << 6) | (0x3f & ptr[1]);
        *size = 2;
    }
    else if (0x00 == (0x80 & ptr[0]))
    {
        codepoint = ptr[0];
        *size = 1;
    }
    return codepoint;
}

int glyphIndex(int codepoint) // (rtext GetGlyphIndex, unordered charset)
{
    int index = 0, fallbackIndex = 0;
    for (int i = 0; i < kFontGlyphs; ++i)
    {
        if (F.glyphs[i].value == 63)
            fallbackIndex = i;
        if (F.glyphs[i].value == codepoint)
        {
            index = i;
            break;
        }
    }
    if (index == 0 && F.glyphs[0].value != codepoint)
        index = fallbackIndex;
    return index;
}

int textLength(const char *text)
{
    return text ? static_cast<int>(std::strlen(text)) : 0;
}

Vector2 measureTextEx(const char *text, float fontSize, float spacing) // (rtext MeasureTextEx, built-in font)
{
    Vector2 textSize{0.0f, 0.0f};
    if (F.texture.id == 0 || text == nullptr || text[0] == '\0')
        return textSize;
    const int size = textLength(text);
    int tempByteCounter = 0, byteCounter = 0;
    float textWidth = 0.0f, tempTextWidth = 0.0f, textHeight = fontSize;
    const float scaleFactor = fontSize / static_cast<float>(F.baseSize);
    for (int i = 0; i < size;)
    {
        ++byteCounter;
        int n = 0;
        const int letter = codepointNext(&text[i], &n);
        const int index = glyphIndex(letter);
        i += n;
        if (letter != '\n')
            textWidth += F.recs[index].width; // (advanceX and offsetX are 0)
        else
        {
            if (tempTextWidth < textWidth)
                tempTextWidth = textWidth;
            byteCounter = 0;
            textWidth = 0;
            textHeight += (fontSize + kTextLineSpacing);
        }
        if (tempByteCounter < byteCounter)
            tempByteCounter = byteCounter;
    }
    if (tempTextWidth < textWidth)
        tempTextWidth = textWidth;
    textSize.x = tempTextWidth * scaleFactor + static_cast<float>((tempByteCounter - 1) * spacing);
    textSize.y = textHeight;
    return textSize;
}

void drawTextCodepoint(int codepoint, Vector2 position, float fontSize, Color tint) // (rtext DrawTextCodepoint)
{
    const int index = glyphIndex(codepoint);
    const float scaleFactor = fontSize / static_cast<float>(F.baseSize);
    const Rectangle dstRec{position.x, position.y, F.recs[index].width * scaleFactor, F.recs[index].height * scaleFactor};
    const Rectangle srcRec{F.recs[index].x, F.recs[index].y, F.recs[index].width, F.recs[index].height};
    gfx::DrawTexturePro(F.texture, srcRec, dstRec, Vector2{0, 0}, 0.0f, tint);
}

void drawTextEx(const char *text, Vector2 position, float fontSize, float spacing, Color tint) // (rtext DrawTextEx)
{
    const int size = textLength(text);
    float textOffsetY = 0.0f, textOffsetX = 0.0f;
    const float scaleFactor = fontSize / static_cast<float>(F.baseSize);
    for (int i = 0; i < size;)
    {
        int n = 0;
        const int codepoint = codepointNext(&text[i], &n);
        const int index = glyphIndex(codepoint);
        if (codepoint == '\n')
        {
            textOffsetY += (fontSize + kTextLineSpacing);
            textOffsetX = 0.0f;
        }
        else
        {
            if (codepoint != ' ' && codepoint != '\t')
                drawTextCodepoint(codepoint, Vector2{position.x + textOffsetX, position.y + textOffsetY}, fontSize, tint);
            textOffsetX += (F.recs[index].width * scaleFactor + spacing);
        }
        i += n;
    }
}

Image imageTextEx(const char *text, float fontSize, float spacing, Color tint) // (rtextures ImageTextEx, built-in font)
{
    const int size = textLength(text);
    int textOffsetX = 0, textOffsetY = 0;
    const Vector2 imSize = measureTextEx(text, static_cast<float>(F.baseSize), spacing);
    const Vector2 textSize = measureTextEx(text, fontSize, spacing);
    Image imText = gfx::GenImageColor(static_cast<int>(imSize.x), static_cast<int>(imSize.y), Color{0, 0, 0, 0});
    for (int i = 0; i < size;)
    {
        int n = 0;
        const int codepoint = codepointNext(&text[i], &n);
        const int index = glyphIndex(codepoint);
        if (codepoint == '\n')
        {
            textOffsetY += (F.baseSize + F.baseSize / 2);
            textOffsetX = 0;
        }
        else
        {
            if (codepoint != ' ' && codepoint != '\t')
            {
                const Rectangle rec{static_cast<float>(textOffsetX), static_cast<float>(textOffsetY), F.recs[index].width, F.recs[index].height};
                imageDraw(&imText, F.glyphs[index].image,
                          Rectangle{0, 0, static_cast<float>(F.glyphs[index].image.width), static_cast<float>(F.glyphs[index].image.height)}, rec, tint);
            }
            textOffsetX += static_cast<int>(F.recs[index].width + spacing);
        }
        i += n;
    }
    if (textSize.y != imSize.y)
    {
        const float scaleFactor = textSize.y / imSize.y;
        imageResizeNN(&imText, static_cast<int>(imSize.x * scaleFactor), static_cast<int>(imSize.y * scaleFactor));
    }
    return imText;
}

unsigned char *loadFileData(const char *fileName, int *dataSize)
{
    *dataSize = 0;
    std::FILE *f = std::fopen(fileName, "rb");
    if (!f)
        return nullptr;
    std::fseek(f, 0, SEEK_END);
    const long size = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    unsigned char *data = nullptr;
    if (size > 0)
    {
        data = static_cast<unsigned char *>(std::malloc(static_cast<size_t>(size)));
        if (data && std::fread(data, 1, static_cast<size_t>(size), f) == static_cast<size_t>(size))
            *dataSize = static_cast<int>(size);
        else
        {
            std::free(data);
            data = nullptr;
        }
    }
    std::fclose(f);
    return data;
}

bool saveFileData(const char *fileName, const void *data, int dataSize)
{
    std::FILE *f = std::fopen(fileName, "wb");
    if (!f)
        return false;
    const size_t n = std::fwrite(data, 1, static_cast<size_t>(dataSize), f);
    std::fclose(f);
    return n == static_cast<size_t>(dataSize);
}

bool hasExtension(const char *fileName, const char *ext) // (case-insensitive, as raylib's IsFileExtension)
{
    const char *dot = std::strrchr(fileName, '.');
    if (!dot)
        return false;
    for (; *dot && *ext; ++dot, ++ext)
        if (std::tolower(static_cast<unsigned char>(*dot)) != *ext)
            return false;
    return *dot == 0 && *ext == 0;
}

// ---- mesh helpers (rlgl's vertex array calls) ----
unsigned int loadVertexBuffer(const void *buffer, int size, bool dynamic, unsigned int target = GL_ARRAY_BUFFER)
{
    unsigned int id = 0;
    glGenBuffers(1, &id);
    glBindBuffer(target, id);
    glBufferData(target, size, buffer, dynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);
    return id;
}
void setVertexAttribute(int index, int compSize, int type, bool normalized)
{
    glVertexAttribPointer(static_cast<GLuint>(index), compSize, static_cast<GLenum>(type), normalized, 0, nullptr);
}
} // namespace

// ---- start-up / window (InitWindow's drawing part, SetupViewport) ----

bool ps2x::gfxogl::init(void *(*getProc)(const char *), int width, int height)
{
    if (!initCore(getProc, width, height))
        return false;
    fboW = width;
    fboH = height;
    setupViewport(width, height);
    loadFontDefault();
    return true;
}
void ps2x::gfxogl::shutdown()
{
    if (!ready())
        return;
    unloadFontDefault();
    unloadCore();
}
void ps2x::gfxogl::setRenderSize(int width, int height)
{
    setupViewport(width, height);
    fboW = width;
    fboH = height;
    setFramebufferSize(width, height);
}
int ps2x::gfxogl::renderWidth() { return renderW; }
int ps2x::gfxogl::renderHeight() { return renderH; }
void ps2x::gfxogl::setFrameHooks(void (*beginFrame)(), void (*endFrame)())
{
    beginHook = beginFrame;
    endHook = endFrame;
}

const char *gfx::backendName() { return "OpenGL (own code)"; }

// ---- shaders (rcore) ----

void gfx::SetShaderValue(Shader shader, int locIndex, const void *value, int uniformType) { SetShaderValueV(shader, locIndex, value, uniformType, 1); }
void gfx::SetShaderValueV(Shader shader, int locIndex, const void *value, int uniformType, int count)
{
    if (locIndex > -1)
    {
        rlEnableShader(shader.id);
        rlSetUniform(locIndex, value, uniformType, count);
    }
}
void gfx::SetShaderValueMatrix(Shader shader, int locIndex, Matrix mat)
{
    if (locIndex > -1)
    {
        rlEnableShader(shader.id);
        ogl::setUniformMatrix(locIndex, mat);
    }
}
void gfx::SetShaderValueTexture(Shader shader, int locIndex, Texture2D texture)
{
    if (locIndex > -1)
    {
        rlEnableShader(shader.id);
        ogl::setUniformSampler(locIndex, texture.id);
    }
}
int gfx::GetShaderLocation(Shader shader, const char *uniformName) { return rlGetLocationUniform(shader.id, uniformName); }

// ---- port 7608: every program the game has ever built, built again at boot ----
// (12-06: shader compiles should be done "behind the initial loading screen before it hits the checking save
// files screen".) Each program the game asks for (this file's LoadShaderFromMemory = kind 0, librw's lit programs from
// ps2x_librw_draw's linkProgram4438 = kind 1) has its texts kept in gs_shaders/warm_7608.bin. At the next boot the
// window's thread builds them all again (gfx::EndDrawing, a few ms a frame, more while the game waits) and keeps them;
// the game's first card check waits for that (ps2x_save_files). Asking for one then takes the kept program instead of
// compiling. A program not asked for in 10 runs is dropped from the file. PS2X_7608_OFF=1: off (built when asked, as
// before). Vulkan / DirectX 12 pipelines stay made at their first draw.
namespace
{
struct Warm7608
{
    int kind = 0;
    std::vector<std::string> vs, fs;
    uint64_t key = 0;
    uint32_t lastRun = 0;
    int state = 0; // 0 waiting to be built, 1 built and kept, 2 asked for / dropped, 3 being built
    unsigned prog = 0;
};
struct Pool7608
{
    std::mutex m;
    std::vector<Warm7608> list;
    bool loaded = false, dirty = false;
    uint32_t run = 0;
    unsigned (*build[2])(const char *const *, int, const char *const *, int) = {nullptr, nullptr};
    bool (*ready[2])() = {nullptr, nullptr};
    std::atomic<int> waiting0{0}, waiting1{0};
    std::atomic<bool> gameWaits{false}, readySeen1{false};
    std::atomic<uint64_t> steps{0};
    std::chrono::steady_clock::time_point lastSave{};
    double builtMs = 0.0;
    int built = 0, failed = 0;
    bool saidDone = false;
};
Pool7608 &pool7608()
{
    static Pool7608 *p = new Pool7608(); // (never freed: the window thread may still use it at exit)
    return *p;
}
bool off7608()
{
    static const bool kOff = []
    {
        const char *e = std::getenv("PS2X_7608_OFF");
        return e && *e == '1';
    }();
    return kOff;
}
uint64_t key7608(int kind, const char *const *vs, int nvs, const char *const *fs, int nfs)
{
    uint64_t h = 1469598103934665603ull;
    auto byte = [&h](unsigned char c)
    {
        h ^= c;
        h *= 1099511628211ull;
    };
    auto text = [&](const char *t)
    {
        for (; t && *t; ++t)
            byte(static_cast<unsigned char>(*t));
        byte(0xFFu);
    };
    byte(static_cast<unsigned char>(kind));
    byte(static_cast<unsigned char>(nvs));
    for (int i = 0; i < nvs; ++i)
        text(vs[i]);
    byte(0xFEu);
    byte(static_cast<unsigned char>(nfs));
    for (int i = 0; i < nfs; ++i)
        text(fs[i]);
    return h;
}
const char *kFile7608 = "gs_shaders/warm_7608.bin";
constexpr uint32_t kMagic7608 = 0x38363057u; // "W068"
constexpr uint32_t kKeepRuns7608 = 10;
bool get7608(std::FILE *f, uint32_t &v) { return std::fread(&v, 4, 1, f) == 1; }
bool getText7608(std::FILE *f, std::string &s)
{
    uint32_t n = 0;
    if (!get7608(f, n) || n > (8u << 20))
        return false;
    s.resize(n);
    return n == 0 || std::fread(&s[0], 1, n, f) == n;
}
// (window thread, first step) the list from the last runs; this run's number
void load7608(Pool7608 &p)
{
    p.loaded = true;
    uint32_t lastRun = 0;
    if (std::FILE *f = std::fopen(kFile7608, "rb"))
    {
        uint32_t magic = 0, count = 0;
        if (get7608(f, magic) && magic == kMagic7608 && get7608(f, lastRun) && get7608(f, count))
            for (uint32_t i = 0; i < count; ++i)
            {
                Warm7608 w;
                uint32_t kind = 0, nvs = 0, nfs = 0;
                if (!get7608(f, kind) || kind > 1 || !get7608(f, w.lastRun) || !get7608(f, nvs) || nvs > 64)
                    break;
                w.vs.resize(nvs);
                bool ok = true;
                for (auto &s : w.vs)
                    ok = ok && getText7608(f, s);
                if (!ok || !get7608(f, nfs) || nfs > 64)
                    break;
                w.fs.resize(nfs);
                for (auto &s : w.fs)
                    ok = ok && getText7608(f, s);
                if (!ok)
                    break;
                w.kind = static_cast<int>(kind);
                if (lastRun - w.lastRun >= kKeepRuns7608)
                {
                    p.dirty = true; // (not asked for in 10 runs: left out of the next save)
                    continue;
                }
                std::vector<const char *> v, fr;
                for (auto &s : w.vs)
                    v.push_back(s.c_str());
                for (auto &s : w.fs)
                    fr.push_back(s.c_str());
                w.key = key7608(w.kind, v.data(), static_cast<int>(v.size()), fr.data(), static_cast<int>(fr.size()));
                bool dup = false;
                for (auto &o : p.list)
                    dup = dup || o.key == w.key;
                if (!dup)
                    p.list.push_back(std::move(w));
            }
        std::fclose(f);
    }
    p.run = lastRun + 1;
    p.dirty = true; // (the run number moves on)
    int n0 = 0, n1 = 0;
    for (auto &w : p.list)
        (w.kind == 0 ? n0 : n1)++;
    p.waiting0 = n0;
    p.waiting1 = n1;
    std::fprintf(stderr, "[gfx] port 7608: %d game programs and %d lit 3D programs to build before play (run %u)\n", n0, n1, p.run);
}
void save7608(Pool7608 &p)
{
    std::vector<char> out;
    auto put = [&out](uint32_t v)
    {
        const char *b = reinterpret_cast<const char *>(&v);
        out.insert(out.end(), b, b + 4);
    };
    auto putText = [&](const std::string &s)
    {
        put(static_cast<uint32_t>(s.size()));
        out.insert(out.end(), s.begin(), s.end());
    };
    uint32_t count = 0;
    for (auto &w : p.list)
        count += (w.state != 2 || w.lastRun != 0) ? 1u : 0u;
    put(kMagic7608);
    put(p.run);
    put(count);
    for (auto &w : p.list)
    {
        if (w.state == 2 && w.lastRun == 0)
            continue; // (a failed one)
        put(static_cast<uint32_t>(w.kind));
        put(w.lastRun);
        put(static_cast<uint32_t>(w.vs.size()));
        for (auto &s : w.vs)
            putText(s);
        put(static_cast<uint32_t>(w.fs.size()));
        for (auto &s : w.fs)
            putText(s);
    }
    const std::string tmp = std::string(kFile7608) + ".tmp";
    std::FILE *f = std::fopen(tmp.c_str(), "wb");
    if (!f)
        return; // (no gs_shaders folder yet: the next save)
    const bool ok = std::fwrite(out.data(), 1, out.size(), f) == out.size();
    std::fclose(f);
    std::remove(kFile7608);
    if (!ok || std::rename(tmp.c_str(), kFile7608) != 0)
        std::remove(tmp.c_str());
    else
        p.dirty = false;
}
void count7608(Pool7608 &p)
{
    int n0 = 0, n1 = 0;
    for (auto &w : p.list)
        if (w.state == 0 || w.state == 3)
            (w.kind == 0 ? n0 : n1)++;
    p.waiting0 = n0;
    p.waiting1 = n1;
}
// kind 0: this file's compile + link, as LoadShaderFromMemory did it (0: failed)
unsigned build0_7608(const char *const *vs, int nvs, const char *const *fs, int nfs)
{
    const unsigned int v = nvs > 0 ? ogl::compile(vs[0], true) : ogl::defaultVShader();
    const unsigned int f = nfs > 0 ? ogl::compile(fs[0], false) : ogl::defaultFShader();
    unsigned id = 0;
    if (v > 0 && f > 0)
        id = ogl::link(v, f);
    if (v > 0 && v != ogl::defaultVShader())
    {
        if (id > 0)
            vgl8501::DetachShader(id, v);
        vgl8501::DeleteShader(v);
    }
    if (f > 0 && f != ogl::defaultFShader())
    {
        if (id > 0)
            vgl8501::DetachShader(id, f);
        vgl8501::DeleteShader(f);
    }
    return id;
}
// (window thread, each frame after the swap) builds waiting programs for a few ms; more while the game waits
void step7608()
{
    if (off7608())
        return;
    Pool7608 &p = pool7608();
    p.steps.fetch_add(1);
    std::unique_lock<std::mutex> lock(p.m);
    if (!p.loaded)
        load7608(p);
    if (!p.build[0])
        p.build[0] = build0_7608;
    const auto t0 = std::chrono::steady_clock::now();
    const double budget = p.gameWaits.load() ? 40.0 : 3.0;
    const bool ready1 = p.ready[1] && p.build[1] && p.ready[1]();
    if (ready1)
        p.readySeen1 = true;
    for (size_t i = 0; i < p.list.size(); ++i)
    {
        if (std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() >= budget)
            break;
        Warm7608 &w = p.list[i];
        if (w.state != 0 || (w.kind == 1 && !ready1))
            continue;
        w.state = 3;
        const int kind = w.kind;
        std::vector<std::string> vs = w.vs, fs = w.fs; // (the list may grow while the lock is off)
        auto build = p.build[kind];
        lock.unlock();
        std::vector<const char *> v, f;
        for (auto &s : vs)
            v.push_back(s.c_str());
        for (auto &s : fs)
            f.push_back(s.c_str());
        const auto b0 = std::chrono::steady_clock::now();
        const unsigned prog = build(v.data(), static_cast<int>(v.size()), f.data(), static_cast<int>(f.size()));
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - b0).count();
        lock.lock();
        Warm7608 &w2 = p.list[i];
        p.builtMs += ms;
        if (w2.state != 3) // (asked for while it was built: the asker built its own)
        {
            if (prog)
                vgl8501::DeleteProgram(prog);
        }
        else if (prog)
        {
            w2.state = 1;
            w2.prog = prog;
            ++p.built;
        }
        else
        {
            w2.state = 2;
            w2.lastRun = 0; // (left out of the next save)
            p.dirty = true;
            ++p.failed;
            std::fprintf(stderr, "[gfx] port 7608: a kept %s program didn't build: dropped\n", kind == 0 ? "game" : "lit 3D");
        }
    }
    count7608(p);
    if (!p.saidDone && p.waiting0 == 0 && p.waiting1 == 0)
    {
        p.saidDone = true;
        std::fprintf(stderr, "[gfx] port 7608: %d programs built before play in %.0f ms (%d failed)\n", p.built, p.builtMs, p.failed);
    }
    const auto now = std::chrono::steady_clock::now();
    if (p.dirty && (p.lastSave.time_since_epoch().count() == 0 || now - p.lastSave >= std::chrono::seconds(5)))
    {
        p.lastSave = now;
        save7608(p);
    }
}
} // namespace

// a kept program for these texts (0: none; the caller builds it, and it is kept on the list for the next boot)
unsigned ps2xWarmTake7608(int kind, const char *const *vs, int nvs, const char *const *fs, int nfs)
{
    if (off7608() || kind < 0 || kind > 1)
        return 0;
    Pool7608 &p = pool7608();
    const uint64_t key = key7608(kind, vs, nvs, fs, nfs);
    std::lock_guard<std::mutex> lock(p.m);
    for (auto &w : p.list)
        if (w.key == key)
        {
            const unsigned prog = w.state == 1 ? w.prog : 0u;
            if (w.lastRun != p.run || w.state == 2)
                p.dirty = true;
            w.state = 2;
            w.prog = 0;
            w.lastRun = p.run ? p.run : 1u;
            count7608(p);
            return prog;
        }
    Warm7608 w;
    w.kind = kind;
    for (int i = 0; i < nvs; ++i)
        w.vs.emplace_back(vs[i] ? vs[i] : "");
    for (int i = 0; i < nfs; ++i)
        w.fs.emplace_back(fs[i] ? fs[i] : "");
    w.key = key;
    w.state = 2;
    w.lastRun = p.run ? p.run : 1u;
    p.list.push_back(std::move(w));
    p.dirty = true;
    if (p.loaded)
        std::fprintf(stderr, "[gfx] port 7608: a %s program was built during play (kept for the next boot)\n", kind == 0 ? "game" : "lit 3D");
    return 0;
}
// ps2x_librw_draw: how to build kind 1 (its 4438 program, any thread with librw's context) and whether it can now
void ps2xWarmSetBuilder7608(int kind, unsigned (*build)(const char *const *, int, const char *const *, int), bool (*ready)())
{
    if (kind < 0 || kind > 1)
        return;
    Pool7608 &p = pool7608();
    std::lock_guard<std::mutex> lock(p.m);
    p.build[kind] = build;
    p.ready[kind] = ready;
}
// (game thread, its first card check) waits until every kept program is built; gives up when the window doesn't step
// for 10 s, when librw's programs can't be built 5 s after the rest, or after 60 s
void ps2xWarmWait7608()
{
    if (off7608())
        return;
    Pool7608 &p = pool7608();
    p.gameWaits = true;
    const auto t0 = std::chrono::steady_clock::now();
    auto lastStepAt = t0;
    uint64_t lastSteps = p.steps.load();
    std::chrono::steady_clock::time_point only1At{};
    auto said = t0;
    const char *why = "done";
    for (;;)
    {
        const auto now = std::chrono::steady_clock::now();
        const uint64_t s = p.steps.load();
        if (s != lastSteps)
        {
            lastSteps = s;
            lastStepAt = now;
        }
        if (s > 0 && p.waiting0.load() == 0 && p.waiting1.load() == 0)
            break;
        if (now - lastStepAt >= std::chrono::seconds(10))
        {
            why = "the window isn't drawing";
            break;
        }
        if (s > 0 && p.waiting0.load() == 0 && !p.readySeen1.load())
        {
            if (only1At.time_since_epoch().count() == 0)
                only1At = now;
            else if (now - only1At >= std::chrono::seconds(5))
            {
                why = "librw isn't running (its programs are built once it is)";
                break;
            }
        }
        if (now - t0 >= std::chrono::seconds(60))
        {
            why = "60 s passed";
            break;
        }
        if (now - said >= std::chrono::seconds(5))
        {
            said = now;
            std::fprintf(stderr, "[gfx] port 7608: the game waits for %d programs to build\n", p.waiting0.load() + p.waiting1.load());
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    p.gameWaits = false;
    std::fprintf(stderr, "[gfx] port 7608: the game waited %.0f ms for the programs (%s)\n",
                 std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count(), why);
}

gfx::Shader gfx::LoadShaderFromMemory(const char *vsCode, const char *fsCode)
{
    Shader shader{0, nullptr};
    // (rlLoadShaderCode)
    unsigned int id = 0;
    if (vsCode || fsCode) // port 7608: built at boot already?
    {
        id = ps2xWarmTake7608(0, &vsCode, vsCode ? 1 : 0, &fsCode, fsCode ? 1 : 0);
        if (id)
            goto built7608;
    }
    {
    const unsigned int vs = vsCode ? ogl::compile(vsCode, true) : ogl::defaultVShader();
    const unsigned int fs = fsCode ? ogl::compile(fsCode, false) : ogl::defaultFShader();
    if (vs == ogl::defaultVShader() && fs == ogl::defaultFShader())
        id = rlGetShaderIdDefault();
    else if (vs > 0 && fs > 0)
    {
        id = ogl::link(vs, fs);
        if (vs != ogl::defaultVShader())
        {
            if (id > 0)
                vgl8501::DetachShader(id, vs);
            vgl8501::DeleteShader(vs);
        }
        if (fs != ogl::defaultFShader())
        {
            if (id > 0)
                vgl8501::DetachShader(id, fs);
            vgl8501::DeleteShader(fs);
        }
        if (id == 0)
        {
            std::fprintf(stderr, "[gfx] port 6611: a shader didn't link, the default shader is used in its place\n");
            id = rlGetShaderIdDefault();
        }
    }
    }
built7608:
    shader.id = id;
    if (shader.id > 0)
    {
        shader.locs = static_cast<int *>(std::calloc(kMaxShaderLocs, sizeof(int)));
        for (int i = 0; i < kMaxShaderLocs; ++i)
            shader.locs[i] = -1;
        int *l = shader.locs;
        l[SHADER_LOC_VERTEX_POSITION] = vgl8501::GetAttribLocation(id, "vertexPosition");
        l[SHADER_LOC_VERTEX_TEXCOORD01] = vgl8501::GetAttribLocation(id, "vertexTexCoord");
        l[SHADER_LOC_VERTEX_TEXCOORD02] = vgl8501::GetAttribLocation(id, "vertexTexCoord2");
        l[SHADER_LOC_VERTEX_NORMAL] = vgl8501::GetAttribLocation(id, "vertexNormal");
        l[SHADER_LOC_VERTEX_TANGENT] = vgl8501::GetAttribLocation(id, "vertexTangent");
        l[SHADER_LOC_VERTEX_COLOR] = vgl8501::GetAttribLocation(id, "vertexColor");
        l[SHADER_LOC_VERTEX_BONEIDS] = vgl8501::GetAttribLocation(id, "vertexBoneIds");
        l[SHADER_LOC_VERTEX_BONEWEIGHTS] = vgl8501::GetAttribLocation(id, "vertexBoneWeights");
        l[SHADER_LOC_MATRIX_MVP] = vgl8501::GetUniformLocation(id, "mvp");
        l[SHADER_LOC_MATRIX_VIEW] = vgl8501::GetUniformLocation(id, "matView");
        l[SHADER_LOC_MATRIX_PROJECTION] = vgl8501::GetUniformLocation(id, "matProjection");
        l[SHADER_LOC_MATRIX_MODEL] = vgl8501::GetUniformLocation(id, "matModel");
        l[SHADER_LOC_MATRIX_NORMAL] = vgl8501::GetUniformLocation(id, "matNormal");
        l[SHADER_LOC_BONE_MATRICES] = vgl8501::GetUniformLocation(id, "boneMatrices");
        l[SHADER_LOC_COLOR_DIFFUSE] = vgl8501::GetUniformLocation(id, "colDiffuse");
        l[SHADER_LOC_MAP_DIFFUSE] = vgl8501::GetUniformLocation(id, "texture0");
        l[SHADER_LOC_MAP_SPECULAR] = vgl8501::GetUniformLocation(id, "texture1");
        l[SHADER_LOC_MAP_NORMAL] = vgl8501::GetUniformLocation(id, "texture2");
    }
    return shader;
}
void gfx::BeginShaderMode(Shader shader) { ogl::setShader(shader.id, shader.locs); }
void gfx::EndShaderMode() { ogl::setShader(rlGetShaderIdDefault(), rlGetShaderLocsDefault()); }
void gfx::UnloadShader(Shader shader)
{
    if (shader.id != rlGetShaderIdDefault())
    {
        vgl8501::DeleteProgram(shader.id);
        std::free(shader.locs);
    }
}

// ---- render targets and textures (rtextures) ----

gfx::RenderTexture2D gfx::LoadRenderTexture(int width, int height)
{
    RenderTexture2D target{};
    target.id = rlLoadFramebuffer();
    if (target.id > 0)
    {
        rlEnableFramebuffer(target.id);
        target.texture.id = rlLoadTexture(nullptr, width, height, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1);
        target.texture.width = width;
        target.texture.height = height;
        target.texture.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        target.texture.mipmaps = 1;
        target.depth.id = rlLoadTextureDepth(width, height, true);
        target.depth.width = width;
        target.depth.height = height;
        target.depth.format = 19;
        target.depth.mipmaps = 1;
        rlFramebufferAttach(target.id, target.texture.id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_TEXTURE2D, 0);
        rlFramebufferAttach(target.id, target.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_RENDERBUFFER, 0);
        rlFramebufferComplete(target.id);
        rlDisableFramebuffer();
    }
    else
        std::fprintf(stderr, "[gfx] port 6611: a render target (%dx%d) couldn't be made\n", width, height);
    return target;
}
void gfx::UnloadRenderTexture(RenderTexture2D target)
{
    if (target.id > 0)
    {
        if (target.texture.id > 0)
            rlUnloadTexture(target.texture.id);
        rlUnloadFramebuffer(target.id);
    }
}
void gfx::BeginTextureMode(RenderTexture2D target)
{
    rlDrawRenderBatchActive();
    rlEnableFramebuffer(target.id);
    rlViewport(0, 0, target.texture.width, target.texture.height);
    ogl::setFramebufferSize(target.texture.width, target.texture.height);
    rlMatrixMode(RL_PROJECTION);
    rlLoadIdentity();
    rlOrtho(0, target.texture.width, target.texture.height, 0, 0.0f, 1.0f);
    rlMatrixMode(RL_MODELVIEW);
    rlLoadIdentity();
    fboW = target.texture.width;
    fboH = target.texture.height;
}
void gfx::EndTextureMode()
{
    rlDrawRenderBatchActive();
    rlDisableFramebuffer();
    setupViewport(renderW, renderH);
    rlMatrixMode(RL_MODELVIEW);
    rlLoadIdentity();
    ogl::multMatrix(screenScale());
    fboW = renderW;
    fboH = renderH;
}
gfx::Texture2D gfx::LoadTextureFromImage(Image image)
{
    Texture2D texture{};
    if (image.width != 0 && image.height != 0)
        texture.id = rlLoadTexture(image.data, image.width, image.height, image.format, image.mipmaps);
    texture.width = image.width;
    texture.height = image.height;
    texture.mipmaps = image.mipmaps;
    texture.format = image.format;
    return texture;
}
void gfx::UnloadTexture(Texture2D texture)
{
    if (texture.id > 0)
        rlUnloadTexture(texture.id);
}
void gfx::UpdateTexture(Texture2D texture, const void *pixels) // (rlUpdateTexture)
{
    if (ps2x::gfxvk::on()) // port 8501
        return ps2x::gfxvk::updateTexture(texture.id, texture.width, texture.height, texture.format, pixels);
    glBindTexture(GL_TEXTURE_2D, texture.id);
    unsigned int internalFormat = 0, glFormat = 0, glType = 0;
    ogl::glFormats(texture.format, &internalFormat, &glFormat, &glType);
    if (internalFormat != 0 && texture.format < PIXELFORMAT_COMPRESSED_DXT1_RGB)
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, texture.width, texture.height, glFormat, glType, pixels);
}
void gfx::SetTextureFilter(Texture2D texture, int filter)
{
    switch (filter)
    {
    case TEXTURE_FILTER_POINT:
        rlTextureParameters(texture.id, RL_TEXTURE_MIN_FILTER, texture.mipmaps > 1 ? RL_TEXTURE_FILTER_MIP_NEAREST : RL_TEXTURE_FILTER_NEAREST);
        rlTextureParameters(texture.id, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_NEAREST);
        break;
    case TEXTURE_FILTER_BILINEAR:
        rlTextureParameters(texture.id, RL_TEXTURE_MIN_FILTER, texture.mipmaps > 1 ? RL_TEXTURE_FILTER_LINEAR_MIP_NEAREST : RL_TEXTURE_FILTER_LINEAR);
        rlTextureParameters(texture.id, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_LINEAR);
        break;
    case TEXTURE_FILTER_TRILINEAR:
        rlTextureParameters(texture.id, RL_TEXTURE_MIN_FILTER, texture.mipmaps > 1 ? RL_TEXTURE_FILTER_MIP_LINEAR : RL_TEXTURE_FILTER_LINEAR);
        rlTextureParameters(texture.id, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_LINEAR);
        break;
    case TEXTURE_FILTER_ANISOTROPIC_4X: rlTextureParameters(texture.id, RL_TEXTURE_FILTER_ANISOTROPIC, 4); break;
    case TEXTURE_FILTER_ANISOTROPIC_8X: rlTextureParameters(texture.id, RL_TEXTURE_FILTER_ANISOTROPIC, 8); break;
    case TEXTURE_FILTER_ANISOTROPIC_16X: rlTextureParameters(texture.id, RL_TEXTURE_FILTER_ANISOTROPIC, 16); break;
    default: break;
    }
}
void gfx::SetTextureWrap(Texture2D texture, int wrap)
{
    int mode = -1;
    switch (wrap)
    {
    case TEXTURE_WRAP_REPEAT: mode = RL_TEXTURE_WRAP_REPEAT; break;
    case TEXTURE_WRAP_CLAMP: mode = RL_TEXTURE_WRAP_CLAMP; break;
    case TEXTURE_WRAP_MIRROR_REPEAT: mode = RL_TEXTURE_WRAP_MIRROR_REPEAT; break;
    case TEXTURE_WRAP_MIRROR_CLAMP: mode = RL_TEXTURE_WRAP_MIRROR_CLAMP; break;
    default: return;
    }
    rlTextureParameters(texture.id, RL_TEXTURE_WRAP_S, mode);
    rlTextureParameters(texture.id, RL_TEXTURE_WRAP_T, mode);
}
void gfx::GenTextureMipmaps(Texture2D *texture) // (rlGenTextureMipmaps: OpenGL 3.3 takes any size)
{
    if (ps2x::gfxvk::on()) // port 8501
    {
        ps2x::gfxvk::generateMipmaps(texture->id);
        const int m = texture->width > texture->height ? texture->width : texture->height;
        texture->mipmaps = 1 + static_cast<int>(std::floor(std::log(m) / std::log(2)));
        return;
    }
    glBindTexture(GL_TEXTURE_2D, texture->id);
    glGenerateMipmap(GL_TEXTURE_2D);
    const int m = texture->width > texture->height ? texture->width : texture->height;
    texture->mipmaps = 1 + static_cast<int>(std::floor(std::log(m) / std::log(2)));
    glBindTexture(GL_TEXTURE_2D, 0);
}
gfx::Image gfx::LoadImageFromTexture(Texture2D texture) // (rlReadTexturePixels)
{
    if (ps2x::gfxvk::on()) // port 8501
    {
        Image image{};
        image.data = ps2x::gfxvk::readTexture(texture.id, texture.width, texture.height, texture.format);
        if (image.data)
        {
            image.width = texture.width;
            image.height = texture.height;
            image.format = texture.format;
            image.mipmaps = 1;
        }
        return image;
    }
    Image image{};
    if (texture.format >= PIXELFORMAT_COMPRESSED_DXT1_RGB)
        return image;
    glBindTexture(GL_TEXTURE_2D, texture.id);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    unsigned int internalFormat = 0, glFormat = 0, glType = 0;
    ogl::glFormats(texture.format, &internalFormat, &glFormat, &glType);
    if (internalFormat != 0)
    {
        image.data = std::malloc(static_cast<size_t>(ogl::pixelDataSize(texture.width, texture.height, texture.format)));
        glGetTexImage(GL_TEXTURE_2D, 0, glFormat, glType, image.data);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    if (image.data)
    {
        image.width = texture.width;
        image.height = texture.height;
        image.format = texture.format;
        image.mipmaps = 1;
    }
    return image;
}
gfx::Image gfx::LoadImageFromScreen() // (rlReadScreenPixels: rows flipped to top-first, alpha 255)
{
    Image image{};
    image.width = renderW;
    image.height = renderH;
    image.mipmaps = 1;
    image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
    const int w = image.width, h = image.height;
    unsigned char *screenData = static_cast<unsigned char *>(std::calloc(static_cast<size_t>(w) * h * 4, 1));
    if (ps2x::gfxvk::on()) // port 8501
    {
        std::free(screenData);
        screenData = ps2x::gfxvk::readScreen(w, h);
    }
    else
        glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, screenData);
    unsigned char *imgData = static_cast<unsigned char *>(std::malloc(static_cast<size_t>(w) * h * 4));
    for (int y = h - 1; y >= 0; --y)
        for (int x = 0; x < w * 4; ++x)
        {
            imgData[((h - 1) - y) * w * 4 + x] = screenData[y * w * 4 + x];
            if ((x + 1) % 4 == 0)
                imgData[((h - 1) - y) * w * 4 + x] = 255;
        }
    std::free(screenData);
    image.data = imgData;
    return image;
}

// ---- frames (rcore) ----

void gfx::BeginDrawing()
{
    if (beginHook)
        beginHook();
    rlLoadIdentity();
    ogl::multMatrix(screenScale());
}
void gfx::EndDrawing()
{
    rlDrawRenderBatchActive();
    if (endHook)
        endHook(); // (the window layer: swap, frame wait, events)
    step7608(); // port 7608: kept programs built (at boot)
}
void gfx::ClearBackground(Color color)
{
    rlClearColor(color.r, color.g, color.b, color.a);
    rlClearScreenBuffers();
}
void gfx::BeginBlendMode(int mode) { rlSetBlendMode(mode); }
void gfx::EndBlendMode() { rlSetBlendMode(BLEND_ALPHA); }

void gfx::BeginMode3D(Camera3D camera)
{
    rlDrawRenderBatchActive();
    rlMatrixMode(RL_PROJECTION);
    rlPushMatrix();
    rlLoadIdentity();
    const float aspect = static_cast<float>(fboW) / static_cast<float>(fboH);
    if (camera.projection == CAMERA_PERSPECTIVE)
    {
        const double top = kCullNear * std::tan(camera.fovy * 0.5 * kDeg2Rad);
        const double right = top * aspect;
        ogl::frustum(-right, right, -top, top, kCullNear, kCullFar);
    }
    else if (camera.projection == CAMERA_ORTHOGRAPHIC)
    {
        const double top = camera.fovy / 2.0;
        const double right = top * aspect;
        rlOrtho(-right, right, -top, top, kCullNear, kCullFar);
    }
    rlMatrixMode(RL_MODELVIEW);
    rlLoadIdentity();
    // (raymath MatrixLookAt)
    const Vector3 eye = camera.position, target = camera.target, up = camera.up;
    Vector3 vz{eye.x - target.x, eye.y - target.y, eye.z - target.z};
    float length = std::sqrt(vz.x * vz.x + vz.y * vz.y + vz.z * vz.z);
    if (length == 0.0f)
        length = 1.0f;
    float ilength = 1.0f / length;
    vz.x *= ilength;
    vz.y *= ilength;
    vz.z *= ilength;
    Vector3 vx{up.y * vz.z - up.z * vz.y, up.z * vz.x - up.x * vz.z, up.x * vz.y - up.y * vz.x};
    length = std::sqrt(vx.x * vx.x + vx.y * vx.y + vx.z * vx.z);
    if (length == 0.0f)
        length = 1.0f;
    ilength = 1.0f / length;
    vx.x *= ilength;
    vx.y *= ilength;
    vx.z *= ilength;
    const Vector3 vy{vz.y * vx.z - vz.z * vx.y, vz.z * vx.x - vz.x * vx.z, vz.x * vx.y - vz.y * vx.x};
    Matrix view{};
    view.m0 = vx.x;
    view.m1 = vy.x;
    view.m2 = vz.x;
    view.m3 = 0.0f;
    view.m4 = vx.y;
    view.m5 = vy.y;
    view.m6 = vz.y;
    view.m7 = 0.0f;
    view.m8 = vx.z;
    view.m9 = vy.z;
    view.m10 = vz.z;
    view.m11 = 0.0f;
    view.m12 = -(vx.x * eye.x + vx.y * eye.y + vx.z * eye.z);
    view.m13 = -(vy.x * eye.x + vy.y * eye.y + vy.z * eye.z);
    view.m14 = -(vz.x * eye.x + vz.y * eye.y + vz.z * eye.z);
    view.m15 = 1.0f;
    ogl::multMatrix(view);
    rlEnableDepthTest();
}
void gfx::EndMode3D()
{
    rlDrawRenderBatchActive();
    rlMatrixMode(RL_PROJECTION);
    rlPopMatrix();
    rlMatrixMode(RL_MODELVIEW);
    rlLoadIdentity();
    if (ogl::activeFramebuffer() == 0)
        ogl::multMatrix(screenScale());
    rlDisableDepthTest();
}

// ---- text and shapes (rtext, rshapes) ----

void gfx::DrawText(const char *text, int posX, int posY, int fontSize, Color color)
{
    if (F.texture.id == 0)
        return;
    if (fontSize < 10)
        fontSize = 10;
    const int spacing = fontSize / 10;
    drawTextEx(text, Vector2{static_cast<float>(posX), static_cast<float>(posY)}, static_cast<float>(fontSize), static_cast<float>(spacing), color);
}
int gfx::MeasureText(const char *text, int fontSize)
{
    Vector2 textSize{0.0f, 0.0f};
    if (F.texture.id != 0)
    {
        if (fontSize < 10)
            fontSize = 10;
        const int spacing = fontSize / 10;
        textSize = measureTextEx(text, static_cast<float>(fontSize), static_cast<float>(spacing));
    }
    return static_cast<int>(textSize.x);
}
static void drawRectangleRec(Rectangle rec, Color color) // (DrawRectanglePro with no origin / rotation, quads mode)
{
    const float x = rec.x, y = rec.y;
    const Vector2 topLeft{x, y}, topRight{x + rec.width, y}, bottomLeft{x, y + rec.height}, bottomRight{x + rec.width, y + rec.height};
    gfx::rlSetTexture(texShapes.id);
    const Rectangle s = texShapesRec;
    const float tw = static_cast<float>(texShapes.width), th = static_cast<float>(texShapes.height);
    gfx::rlBegin(gfx::RL_QUADS);
    gfx::rlNormal3f(0.0f, 0.0f, 1.0f);
    gfx::rlColor4ub(color.r, color.g, color.b, color.a);
    gfx::rlTexCoord2f(s.x / tw, s.y / th);
    gfx::rlVertex2f(topLeft.x, topLeft.y);
    gfx::rlTexCoord2f(s.x / tw, (s.y + s.height) / th);
    gfx::rlVertex2f(bottomLeft.x, bottomLeft.y);
    gfx::rlTexCoord2f((s.x + s.width) / tw, (s.y + s.height) / th);
    gfx::rlVertex2f(bottomRight.x, bottomRight.y);
    gfx::rlTexCoord2f((s.x + s.width) / tw, s.y / th);
    gfx::rlVertex2f(topRight.x, topRight.y);
    gfx::rlEnd();
    gfx::rlSetTexture(0);
}
void gfx::DrawRectangle(int posX, int posY, int width, int height, Color color)
{
    drawRectangleRec(Rectangle{static_cast<float>(posX), static_cast<float>(posY), static_cast<float>(width), static_cast<float>(height)}, color);
}
void gfx::DrawRectangleLinesEx(Rectangle rec, float lineThick, Color color)
{
    if (lineThick > rec.width || lineThick > rec.height)
    {
        if (rec.width >= rec.height)
            lineThick = rec.height / 2;
        else if (rec.width <= rec.height)
            lineThick = rec.width / 2;
    }
    drawRectangleRec(Rectangle{rec.x, rec.y, rec.width, lineThick}, color);
    drawRectangleRec(Rectangle{rec.x, rec.y - lineThick + rec.height, rec.width, lineThick}, color);
    drawRectangleRec(Rectangle{rec.x, rec.y + lineThick, lineThick, rec.height - lineThick * 2.0f}, color);
    drawRectangleRec(Rectangle{rec.x - lineThick + rec.width, rec.y + lineThick, lineThick, rec.height - lineThick * 2.0f}, color);
}
void gfx::DrawCircleGradient(int centerX, int centerY, float radius, Color inner, Color outer)
{
    rlBegin(RL_TRIANGLES);
    for (int i = 0; i < 360; i += 10)
    {
        rlColor4ub(inner.r, inner.g, inner.b, inner.a);
        rlVertex2f(static_cast<float>(centerX), static_cast<float>(centerY));
        rlColor4ub(outer.r, outer.g, outer.b, outer.a);
        rlVertex2f(static_cast<float>(centerX) + std::cos(kDeg2Rad * static_cast<float>(i + 10)) * radius,
                   static_cast<float>(centerY) + std::sin(kDeg2Rad * static_cast<float>(i + 10)) * radius);
        rlColor4ub(outer.r, outer.g, outer.b, outer.a);
        rlVertex2f(static_cast<float>(centerX) + std::cos(kDeg2Rad * static_cast<float>(i)) * radius,
                   static_cast<float>(centerY) + std::sin(kDeg2Rad * static_cast<float>(i)) * radius);
    }
    rlEnd();
}
void gfx::DrawTexturePro(Texture2D texture, Rectangle source, Rectangle dest, Vector2 origin, float rotation, Color tint)
{
    if (texture.id == 0)
        return;
    const float width = static_cast<float>(texture.width), height = static_cast<float>(texture.height);
    bool flipX = false;
    if (source.width < 0)
    {
        flipX = true;
        source.width *= -1;
    }
    if (source.height < 0)
        source.y -= source.height;
    if (dest.width < 0)
        dest.width *= -1;
    if (dest.height < 0)
        dest.height *= -1;
    Vector2 topLeft{}, topRight{}, bottomLeft{}, bottomRight{};
    if (rotation == 0.0f)
    {
        const float x = dest.x - origin.x, y = dest.y - origin.y;
        topLeft = Vector2{x, y};
        topRight = Vector2{x + dest.width, y};
        bottomLeft = Vector2{x, y + dest.height};
        bottomRight = Vector2{x + dest.width, y + dest.height};
    }
    else
    {
        const float sinR = std::sin(rotation * kDeg2Rad), cosR = std::cos(rotation * kDeg2Rad);
        const float x = dest.x, y = dest.y, dx = -origin.x, dy = -origin.y;
        topLeft.x = x + dx * cosR - dy * sinR;
        topLeft.y = y + dx * sinR + dy * cosR;
        topRight.x = x + (dx + dest.width) * cosR - dy * sinR;
        topRight.y = y + (dx + dest.width) * sinR + dy * cosR;
        bottomLeft.x = x + dx * cosR - (dy + dest.height) * sinR;
        bottomLeft.y = y + dx * sinR + (dy + dest.height) * cosR;
        bottomRight.x = x + (dx + dest.width) * cosR - (dy + dest.height) * sinR;
        bottomRight.y = y + (dx + dest.width) * sinR + (dy + dest.height) * cosR;
    }
    rlSetTexture(texture.id);
    rlBegin(RL_QUADS);
    rlColor4ub(tint.r, tint.g, tint.b, tint.a);
    rlNormal3f(0.0f, 0.0f, 1.0f);
    if (flipX)
        rlTexCoord2f((source.x + source.width) / width, source.y / height);
    else
        rlTexCoord2f(source.x / width, source.y / height);
    rlVertex2f(topLeft.x, topLeft.y);
    if (flipX)
        rlTexCoord2f((source.x + source.width) / width, (source.y + source.height) / height);
    else
        rlTexCoord2f(source.x / width, (source.y + source.height) / height);
    rlVertex2f(bottomLeft.x, bottomLeft.y);
    if (flipX)
        rlTexCoord2f(source.x / width, (source.y + source.height) / height);
    else
        rlTexCoord2f((source.x + source.width) / width, (source.y + source.height) / height);
    rlVertex2f(bottomRight.x, bottomRight.y);
    if (flipX)
        rlTexCoord2f(source.x / width, source.y / height);
    else
        rlTexCoord2f((source.x + source.width) / width, source.y / height);
    rlVertex2f(topRight.x, topRight.y);
    rlEnd();
    rlSetTexture(0);
}
void gfx::DrawTextureRec(Texture2D texture, Rectangle source, Vector2 position, Color tint)
{
    const Rectangle dest{position.x, position.y, std::fabs(source.width), std::fabs(source.height)};
    DrawTexturePro(texture, source, dest, Vector2{0.0f, 0.0f}, 0.0f, tint);
}

// ---- meshes (rmodels) ----

void gfx::UploadMesh(Mesh *mesh, bool dynamic)
{
    if (ps2x::gfxvk::on()) // port 8501: the mesh's arrays kept on the GPU (Vulkan); ids in vboId as on OpenGL
    {
        (void)dynamic;
        if (mesh->vboId)
            return;
        mesh->vboId = static_cast<unsigned int *>(std::calloc(kMaxMeshBuffers, sizeof(unsigned int)));
        mesh->vaoId = 1; // (has buffers)
        const size_t n = static_cast<size_t>(mesh->vertexCount);
        mesh->vboId[0] = ps2x::gfxvk::loadBuffer(mesh->animVertices ? mesh->animVertices : mesh->vertices, n * 12);
        mesh->vboId[1] = mesh->texcoords ? ps2x::gfxvk::loadBuffer(mesh->texcoords, n * 8) : 0;
        mesh->vboId[2] = mesh->normals ? ps2x::gfxvk::loadBuffer(mesh->animNormals ? mesh->animNormals : mesh->normals, n * 12) : 0;
        mesh->vboId[3] = mesh->colors ? ps2x::gfxvk::loadBuffer(mesh->colors, n * 4) : 0;
        mesh->vboId[4] = mesh->tangents ? ps2x::gfxvk::loadBuffer(mesh->tangents, n * 16) : 0;
        mesh->vboId[5] = mesh->texcoords2 ? ps2x::gfxvk::loadBuffer(mesh->texcoords2, n * 8) : 0;
        mesh->vboId[7] = mesh->boneIds ? ps2x::gfxvk::loadBuffer(mesh->boneIds, n * 4) : 0;
        mesh->vboId[8] = mesh->boneWeights ? ps2x::gfxvk::loadBuffer(mesh->boneWeights, n * 16) : 0;
        mesh->vboId[6] = mesh->indices ? ps2x::gfxvk::loadBuffer(mesh->indices, static_cast<size_t>(mesh->triangleCount) * 3 * sizeof(unsigned short)) : 0;
        return;
    }
    if (mesh->vaoId > 0)
        return;
    mesh->vboId = static_cast<unsigned int *>(std::calloc(kMaxMeshBuffers, sizeof(unsigned int)));
    glGenVertexArrays(1, &mesh->vaoId);
    glBindVertexArray(mesh->vaoId);
    const void *vertices = mesh->animVertices ? mesh->animVertices : mesh->vertices;
    mesh->vboId[0] = loadVertexBuffer(vertices, mesh->vertexCount * 3 * static_cast<int>(sizeof(float)), dynamic);
    setVertexAttribute(0, 3, GL_FLOAT, false);
    glEnableVertexAttribArray(0);
    mesh->vboId[1] = loadVertexBuffer(mesh->texcoords, mesh->vertexCount * 2 * static_cast<int>(sizeof(float)), dynamic);
    setVertexAttribute(1, 2, GL_FLOAT, false);
    glEnableVertexAttribArray(1);
    if (mesh->normals)
    {
        const void *normals = mesh->animNormals ? mesh->animNormals : mesh->normals;
        mesh->vboId[2] = loadVertexBuffer(normals, mesh->vertexCount * 3 * static_cast<int>(sizeof(float)), dynamic);
        setVertexAttribute(2, 3, GL_FLOAT, false);
        glEnableVertexAttribArray(2);
    }
    else
    {
        const float value[3] = {1.0f, 1.0f, 1.0f};
        glVertexAttrib3fv(2, value);
        glDisableVertexAttribArray(2);
    }
    if (mesh->colors)
    {
        mesh->vboId[3] = loadVertexBuffer(mesh->colors, mesh->vertexCount * 4 * static_cast<int>(sizeof(unsigned char)), dynamic);
        setVertexAttribute(3, 4, GL_UNSIGNED_BYTE, true);
        glEnableVertexAttribArray(3);
    }
    else
    {
        const float value[4] = {1.0f, 1.0f, 1.0f, 1.0f};
        glVertexAttrib4fv(3, value);
        glDisableVertexAttribArray(3);
    }
    if (mesh->tangents)
    {
        mesh->vboId[4] = loadVertexBuffer(mesh->tangents, mesh->vertexCount * 4 * static_cast<int>(sizeof(float)), dynamic);
        setVertexAttribute(4, 4, GL_FLOAT, false);
        glEnableVertexAttribArray(4);
    }
    else
    {
        const float value[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        glVertexAttrib4fv(4, value);
        glDisableVertexAttribArray(4);
    }
    if (mesh->texcoords2)
    {
        mesh->vboId[5] = loadVertexBuffer(mesh->texcoords2, mesh->vertexCount * 2 * static_cast<int>(sizeof(float)), dynamic);
        setVertexAttribute(5, 2, GL_FLOAT, false);
        glEnableVertexAttribArray(5);
    }
    else
    {
        const float value[2] = {0.0f, 0.0f};
        glVertexAttrib2fv(5, value);
        glDisableVertexAttribArray(5);
    }
    if (mesh->boneIds)
    {
        mesh->vboId[7] = loadVertexBuffer(mesh->boneIds, mesh->vertexCount * 4 * static_cast<int>(sizeof(unsigned char)), dynamic);
        setVertexAttribute(7, 4, GL_UNSIGNED_BYTE, false);
        glEnableVertexAttribArray(7);
    }
    else
    {
        const float value[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        glVertexAttrib4fv(7, value);
        glDisableVertexAttribArray(7);
    }
    if (mesh->boneWeights)
    {
        mesh->vboId[8] = loadVertexBuffer(mesh->boneWeights, mesh->vertexCount * 4 * static_cast<int>(sizeof(float)), dynamic);
        setVertexAttribute(8, 4, GL_FLOAT, false);
        glEnableVertexAttribArray(8);
    }
    else
        glDisableVertexAttribArray(8); // (raylib asks for a default with a wrong count here, which sets nothing)
    if (mesh->indices)
        mesh->vboId[6] = loadVertexBuffer(mesh->indices, mesh->triangleCount * 3 * static_cast<int>(sizeof(unsigned short)), dynamic, GL_ELEMENT_ARRAY_BUFFER);
    glBindVertexArray(0);
}
void gfx::UpdateMeshBuffer(Mesh mesh, int index, const void *data, int dataSize, int offset) // (rlUpdateVertexBuffer)
{
    if (ps2x::gfxvk::on()) // port 8501
    {
        if (mesh.vboId && index >= 0 && index < kMaxMeshBuffers && dataSize > 0 && offset >= 0)
            ps2x::gfxvk::updateBuffer(mesh.vboId[index], data, static_cast<size_t>(dataSize), static_cast<size_t>(offset));
        return;
    }
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vboId[index]);
    glBufferSubData(GL_ARRAY_BUFFER, offset, dataSize, data);
}
void gfx::UnloadMesh(Mesh mesh)
{
    if (ps2x::gfxvk::on()) // port 8501
    {
        if (mesh.vboId)
            for (int i = 0; i < kMaxMeshBuffers; ++i)
                ps2x::gfxvk::deleteBuffer(mesh.vboId[i]);
    }
    else
    {
    glBindVertexArray(0);
    glDeleteVertexArrays(1, &mesh.vaoId);
    if (mesh.vboId)
        for (int i = 0; i < kMaxMeshBuffers; ++i)
            glDeleteBuffers(1, &mesh.vboId[i]);
    }
    std::free(mesh.vboId);
    std::free(mesh.vertices);
    std::free(mesh.texcoords);
    std::free(mesh.normals);
    std::free(mesh.colors);
    std::free(mesh.tangents);
    std::free(mesh.texcoords2);
    std::free(mesh.indices);
    std::free(mesh.animVertices);
    std::free(mesh.animNormals);
    std::free(mesh.boneWeights);
    std::free(mesh.boneIds);
    std::free(mesh.boneMatrices);
}
gfx::Material gfx::LoadMaterialDefault()
{
    Material material{};
    material.maps = static_cast<MaterialMap *>(std::calloc(kMaxMaterialMaps, sizeof(MaterialMap)));
    material.shader.id = rlGetShaderIdDefault();
    material.shader.locs = rlGetShaderLocsDefault();
    material.maps[MATERIAL_MAP_DIFFUSE].texture = Texture2D{rlGetTextureIdDefault(), 1, 1, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    material.maps[MATERIAL_MAP_DIFFUSE].color = Color{255, 255, 255, 255};
    material.maps[MATERIAL_MAP_SPECULAR].color = Color{255, 255, 255, 255};
    return material;
}
void gfx::DrawMesh(Mesh mesh, Material material, Matrix transform)
{
    const int *locs = material.shader.locs;
    const bool vk8501 = ps2x::gfxvk::on(); // port 8501: the same uniforms, drawn by Vulkan
    if (vk8501)
        ps2x::gfxvk::useProgram(material.shader.id);
    else
    glUseProgram(material.shader.id);
    if (locs[SHADER_LOC_COLOR_DIFFUSE] != -1)
    {
        const Color c = material.maps[MATERIAL_MAP_DIFFUSE].color;
        const float values[4] = {static_cast<float>(c.r) / 255.0f, static_cast<float>(c.g) / 255.0f, static_cast<float>(c.b) / 255.0f,
                                 static_cast<float>(c.a) / 255.0f};
        rlSetUniform(locs[SHADER_LOC_COLOR_DIFFUSE], values, SHADER_UNIFORM_VEC4, 1);
    }
    if (locs[SHADER_LOC_COLOR_SPECULAR] != -1)
    {
        const Color c = material.maps[MATERIAL_MAP_SPECULAR].color;
        const float values[4] = {static_cast<float>(c.r) / 255.0f, static_cast<float>(c.g) / 255.0f, static_cast<float>(c.b) / 255.0f,
                                 static_cast<float>(c.a) / 255.0f};
        rlSetUniform(locs[SHADER_LOC_COLOR_SPECULAR], values, SHADER_UNIFORM_VEC4, 1);
    }
    const Matrix matView = rlGetMatrixModelview();
    const Matrix matProjection = rlGetMatrixProjection();
    if (locs[SHADER_LOC_MATRIX_VIEW] != -1)
        ogl::setUniformMatrix(locs[SHADER_LOC_MATRIX_VIEW], matView);
    if (locs[SHADER_LOC_MATRIX_PROJECTION] != -1)
        ogl::setUniformMatrix(locs[SHADER_LOC_MATRIX_PROJECTION], matProjection);
    const Matrix matModel = ogl::matrixMultiply(transform, rlGetMatrixTransform());
    if (locs[SHADER_LOC_MATRIX_MODEL] != -1)
        ogl::setUniformMatrix(locs[SHADER_LOC_MATRIX_MODEL], matModel);
    const Matrix matModelView = ogl::matrixMultiply(matModel, matView);
    if (locs[SHADER_LOC_MATRIX_NORMAL] != -1)
        ogl::setUniformMatrix(locs[SHADER_LOC_MATRIX_NORMAL], ogl::matrixTranspose(ogl::matrixInvert(matModel)));
    if (locs[SHADER_LOC_BONE_MATRICES] != -1 && mesh.boneMatrices)
    {
        float *f = static_cast<float *>(std::malloc(static_cast<size_t>(mesh.boneCount) * 16 * sizeof(float)));
        for (int i = 0; i < mesh.boneCount; ++i)
        {
            const Matrix &m = mesh.boneMatrices[i];
            const float v[16] = {m.m0, m.m1, m.m2, m.m3, m.m4, m.m5, m.m6, m.m7, m.m8, m.m9, m.m10, m.m11, m.m12, m.m13, m.m14, m.m15};
            std::memcpy(f + i * 16, v, sizeof v);
        }
        if (vk8501)
            ps2x::gfxvk::uniformMatrix(locs[SHADER_LOC_BONE_MATRICES], f, mesh.boneCount);
        else
        glUniformMatrix4fv(locs[SHADER_LOC_BONE_MATRICES], mesh.boneCount, false, f);
        std::free(f);
    }
    if (vk8501)
    {
        unsigned maps[kMaxMaterialMaps] = {};
        for (int i = 0; i < kMaxMaterialMaps; ++i)
            if (material.maps[i].texture.id > 0)
            {
                maps[i] = material.maps[i].texture.id;
                rlSetUniform(locs[SHADER_LOC_MAP_DIFFUSE + i], &i, SHADER_UNIFORM_INT, 1);
            }
        const Matrix mvp = ogl::matrixMultiply(matModelView, matProjection);
        ogl::setUniformMatrix(locs[SHADER_LOC_MATRIX_MVP], mvp);
        ps2x::gfxvk::drawMesh(mesh.vboId, mesh.vertexCount, mesh.vboId ? mesh.vboId[6] : 0, mesh.triangleCount * 3, maps, kMaxMaterialMaps);
        ps2x::gfxvk::useProgram(0);
        rlSetMatrixModelview(matView);
        rlSetMatrixProjection(matProjection);
        return;
    }
    for (int i = 0; i < kMaxMaterialMaps; ++i)
        if (material.maps[i].texture.id > 0)
        {
            glActiveTexture(GL_TEXTURE0 + static_cast<GLenum>(i));
            if (i == MATERIAL_MAP_IRRADIANCE || i == MATERIAL_MAP_PREFILTER || i == MATERIAL_MAP_CUBEMAP)
                glBindTexture(GL_TEXTURE_CUBE_MAP, material.maps[i].texture.id);
            else
                glBindTexture(GL_TEXTURE_2D, material.maps[i].texture.id);
            rlSetUniform(locs[SHADER_LOC_MAP_DIFFUSE + i], &i, SHADER_UNIFORM_INT, 1);
        }
    glBindVertexArray(mesh.vaoId); // (OpenGL 3.3 always has vertex arrays: raylib's other branch never runs)
    const Matrix mvp = ogl::matrixMultiply(matModelView, matProjection);
    ogl::setUniformMatrix(locs[SHADER_LOC_MATRIX_MVP], mvp);
    if (mesh.indices)
        glDrawElements(GL_TRIANGLES, mesh.triangleCount * 3, GL_UNSIGNED_SHORT, nullptr);
    else
        glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount);
    for (int i = 0; i < kMaxMaterialMaps; ++i)
        if (material.maps[i].texture.id > 0)
        {
            glActiveTexture(GL_TEXTURE0 + static_cast<GLenum>(i));
            if (i == MATERIAL_MAP_IRRADIANCE || i == MATERIAL_MAP_PREFILTER || i == MATERIAL_MAP_CUBEMAP)
                glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
            else
                glBindTexture(GL_TEXTURE_2D, 0);
        }
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glUseProgram(0);
    rlSetMatrixModelview(matView);
    rlSetMatrixProjection(matProjection);
}

// ---- pictures in memory (rtextures) ----

gfx::Image gfx::GenImageColor(int width, int height, Color color)
{
    Color *pixels = static_cast<Color *>(std::calloc(static_cast<size_t>(width) * height, sizeof(Color)));
    for (int i = 0; i < width * height; ++i)
        pixels[i] = color;
    return Image{pixels, width, height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
}
void gfx::UnloadImage(Image image) { std::free(image.data); }
void gfx::ImageFormat(Image *image, int newFormat)
{
    if (image->data == nullptr || image->width == 0 || image->height == 0)
        return;
    if (newFormat == 0 || image->format == newFormat)
        return;
    if (image->format >= PIXELFORMAT_COMPRESSED_DXT1_RGB || newFormat >= PIXELFORMAT_COMPRESSED_DXT1_RGB)
        return;
    if (image->format == PIXELFORMAT_UNCOMPRESSED_R16 || image->format == PIXELFORMAT_UNCOMPRESSED_R16G16B16 ||
        image->format == PIXELFORMAT_UNCOMPRESSED_R16G16B16A16 || newFormat == PIXELFORMAT_UNCOMPRESSED_R16 ||
        newFormat == PIXELFORMAT_UNCOMPRESSED_R16G16B16 || newFormat == PIXELFORMAT_UNCOMPRESSED_R16G16B16A16)
    {
        std::fprintf(stderr, "[gfx] port 6611: 16-bit float pictures aren't converted (the game makes none)\n");
        return;
    }
    Vec4 *pixels = loadImageDataNormalized(*image);
    std::free(image->data);
    image->data = nullptr;
    image->format = newFormat;
    const int n = image->width * image->height;
    switch (newFormat)
    {
    case PIXELFORMAT_UNCOMPRESSED_GRAYSCALE:
    {
        unsigned char *d = static_cast<unsigned char *>(std::malloc(static_cast<size_t>(n)));
        for (int i = 0; i < n; ++i)
            d[i] = static_cast<unsigned char>((pixels[i].x * 0.299f + pixels[i].y * 0.587f + pixels[i].z * 0.114f) * 255.0f);
        image->data = d;
        break;
    }
    case PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA:
    {
        unsigned char *d = static_cast<unsigned char *>(std::malloc(static_cast<size_t>(n) * 2));
        for (int i = 0, k = 0; i < n * 2; i += 2, ++k)
        {
            d[i] = static_cast<unsigned char>((pixels[k].x * 0.299f + pixels[k].y * 0.587f + pixels[k].z * 0.114f) * 255.0f);
            d[i + 1] = static_cast<unsigned char>(pixels[k].w * 255.0f);
        }
        image->data = d;
        break;
    }
    case PIXELFORMAT_UNCOMPRESSED_R5G6B5:
    {
        unsigned short *d = static_cast<unsigned short *>(std::malloc(static_cast<size_t>(n) * 2));
        for (int i = 0; i < n; ++i)
        {
            const unsigned char r = static_cast<unsigned char>(std::round(pixels[i].x * 31.0f));
            const unsigned char g = static_cast<unsigned char>(std::round(pixels[i].y * 63.0f));
            const unsigned char b = static_cast<unsigned char>(std::round(pixels[i].z * 31.0f));
            d[i] = static_cast<unsigned short>(r << 11 | g << 5 | b);
        }
        image->data = d;
        break;
    }
    case PIXELFORMAT_UNCOMPRESSED_R8G8B8:
    {
        unsigned char *d = static_cast<unsigned char *>(std::malloc(static_cast<size_t>(n) * 3));
        for (int i = 0, k = 0; i < n * 3; i += 3, ++k)
        {
            d[i] = static_cast<unsigned char>(pixels[k].x * 255.0f);
            d[i + 1] = static_cast<unsigned char>(pixels[k].y * 255.0f);
            d[i + 2] = static_cast<unsigned char>(pixels[k].z * 255.0f);
        }
        image->data = d;
        break;
    }
    case PIXELFORMAT_UNCOMPRESSED_R5G5B5A1:
    {
        unsigned short *d = static_cast<unsigned short *>(std::malloc(static_cast<size_t>(n) * 2));
        for (int i = 0; i < n; ++i)
        {
            const unsigned char r = static_cast<unsigned char>(std::round(pixels[i].x * 31.0f));
            const unsigned char g = static_cast<unsigned char>(std::round(pixels[i].y * 31.0f));
            const unsigned char b = static_cast<unsigned char>(std::round(pixels[i].z * 31.0f));
            const unsigned char a = (pixels[i].w > static_cast<float>(kR5G5B5A1AlphaThreshold) / 255.0f) ? 1 : 0;
            d[i] = static_cast<unsigned short>(r << 11 | g << 6 | b << 1 | a);
        }
        image->data = d;
        break;
    }
    case PIXELFORMAT_UNCOMPRESSED_R4G4B4A4:
    {
        unsigned short *d = static_cast<unsigned short *>(std::malloc(static_cast<size_t>(n) * 2));
        for (int i = 0; i < n; ++i)
        {
            const unsigned char r = static_cast<unsigned char>(std::round(pixels[i].x * 15.0f));
            const unsigned char g = static_cast<unsigned char>(std::round(pixels[i].y * 15.0f));
            const unsigned char b = static_cast<unsigned char>(std::round(pixels[i].z * 15.0f));
            const unsigned char a = static_cast<unsigned char>(std::round(pixels[i].w * 15.0f));
            d[i] = static_cast<unsigned short>(r << 12 | g << 8 | b << 4 | a);
        }
        image->data = d;
        break;
    }
    case PIXELFORMAT_UNCOMPRESSED_R8G8B8A8:
    {
        unsigned char *d = static_cast<unsigned char *>(std::malloc(static_cast<size_t>(n) * 4));
        for (int i = 0, k = 0; i < n * 4; i += 4, ++k)
        {
            d[i] = static_cast<unsigned char>(pixels[k].x * 255.0f);
            d[i + 1] = static_cast<unsigned char>(pixels[k].y * 255.0f);
            d[i + 2] = static_cast<unsigned char>(pixels[k].z * 255.0f);
            d[i + 3] = static_cast<unsigned char>(pixels[k].w * 255.0f);
        }
        image->data = d;
        break;
    }
    case PIXELFORMAT_UNCOMPRESSED_R32:
    {
        float *d = static_cast<float *>(std::malloc(static_cast<size_t>(n) * sizeof(float)));
        for (int i = 0; i < n; ++i)
            d[i] = pixels[i].x * 0.299f + pixels[i].y * 0.587f + pixels[i].z * 0.114f;
        image->data = d;
        break;
    }
    case PIXELFORMAT_UNCOMPRESSED_R32G32B32:
    {
        float *d = static_cast<float *>(std::malloc(static_cast<size_t>(n) * 3 * sizeof(float)));
        for (int i = 0, k = 0; i < n * 3; i += 3, ++k)
        {
            d[i] = pixels[k].x;
            d[i + 1] = pixels[k].y;
            d[i + 2] = pixels[k].z;
        }
        image->data = d;
        break;
    }
    case PIXELFORMAT_UNCOMPRESSED_R32G32B32A32:
    {
        float *d = static_cast<float *>(std::malloc(static_cast<size_t>(n) * 4 * sizeof(float)));
        for (int i = 0, k = 0; i < n * 4; i += 4, ++k)
        {
            d[i] = pixels[k].x;
            d[i + 1] = pixels[k].y;
            d[i + 2] = pixels[k].z;
            d[i + 3] = pixels[k].w;
        }
        image->data = d;
        break;
    }
    default: break;
    }
    std::free(pixels);
    if (image->mipmaps > 1)
    {
        image->mipmaps = 1; // (raylib makes the mipmaps again here; the game converts one-level pictures only)
        std::fprintf(stderr, "[gfx] port 6611: a picture's mipmaps were dropped when its format changed\n");
    }
}
void gfx::ImageFlipVertical(Image *image)
{
    if (image->data == nullptr || image->width == 0 || image->height == 0 || image->format >= PIXELFORMAT_COMPRESSED_DXT1_RGB)
        return;
    const int bpp = pixelSize(image->format);
    unsigned char *flipped = static_cast<unsigned char *>(std::malloc(static_cast<size_t>(image->width) * image->height * bpp));
    for (int i = image->height - 1, offset = 0; i >= 0; --i)
    {
        std::memcpy(flipped + offset, static_cast<unsigned char *>(image->data) + i * image->width * bpp, static_cast<size_t>(image->width * bpp));
        offset += image->width * bpp;
    }
    std::free(image->data);
    image->data = flipped;
}
void gfx::ImageCrop(Image *image, Rectangle crop)
{
    if (image->data == nullptr || image->width == 0 || image->height == 0)
        return;
    if (crop.x < 0) { crop.width += crop.x; crop.x = 0; }
    if (crop.y < 0) { crop.height += crop.y; crop.y = 0; }
    if ((crop.x + crop.width) > image->width) crop.width = static_cast<float>(image->width) - crop.x;
    if ((crop.y + crop.height) > image->height) crop.height = static_cast<float>(image->height) - crop.y;
    if (crop.x > image->width || crop.y > image->height)
        return;
    if (image->format >= PIXELFORMAT_COMPRESSED_DXT1_RGB)
        return;
    const int bpp = pixelSize(image->format);
    unsigned char *cropped = static_cast<unsigned char *>(std::malloc(static_cast<size_t>(static_cast<int>(crop.width * crop.height) * bpp)));
    for (int y = static_cast<int>(crop.y), offset = 0; y < static_cast<int>(crop.y + crop.height); ++y)
    {
        std::memcpy(cropped + offset, static_cast<unsigned char *>(image->data) + (y * image->width + static_cast<int>(crop.x)) * bpp,
                    static_cast<size_t>(static_cast<int>(crop.width) * bpp));
        offset += static_cast<int>(crop.width) * bpp;
    }
    std::free(image->data);
    image->data = cropped;
    image->width = static_cast<int>(crop.width);
    image->height = static_cast<int>(crop.height);
}
bool gfx::ExportImage(Image image, const char *fileName)
{
    if (image.width == 0 || image.height == 0 || image.data == nullptr)
        return false;
    int channels = 4;
    bool allocated = false;
    unsigned char *imgData = static_cast<unsigned char *>(image.data);
    if (image.format == PIXELFORMAT_UNCOMPRESSED_GRAYSCALE)
        channels = 1;
    else if (image.format == PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA)
        channels = 2;
    else if (image.format == PIXELFORMAT_UNCOMPRESSED_R8G8B8)
        channels = 3;
    else if (image.format != PIXELFORMAT_UNCOMPRESSED_R8G8B8A8)
    {
        imgData = reinterpret_cast<unsigned char *>(LoadImageColors(image));
        allocated = true;
    }
    bool ok = false;
    if (hasExtension(fileName, ".png"))
    {
        int size = 0;
        unsigned char *fileData = stbi_write_png_to_mem(imgData, image.width * channels, image.width, image.height, channels, &size);
        ok = fileData && saveFileData(fileName, fileData, size);
        STBIW_FREE(fileData);
    }
    else if (hasExtension(fileName, ".raw"))
        ok = saveFileData(fileName, image.data, ogl::pixelDataSize(image.width, image.height, image.format));
    else
        std::fprintf(stderr, "[gfx] port 6611: pictures are saved as .png or .raw only (%s)\n", fileName);
    if (allocated)
        std::free(imgData);
    return ok;
}
gfx::Color *gfx::LoadImageColors(Image image)
{
    if (image.width == 0 || image.height == 0)
        return nullptr;
    Color *pixels = static_cast<Color *>(std::malloc(static_cast<size_t>(image.width) * image.height * sizeof(Color)));
    if (image.format >= PIXELFORMAT_COMPRESSED_DXT1_RGB)
        return pixels;
    const unsigned char *d = static_cast<const unsigned char *>(image.data);
    const unsigned short *s = static_cast<const unsigned short *>(image.data);
    const float *f = static_cast<const float *>(image.data);
    for (int i = 0, k = 0; i < image.width * image.height; ++i)
    {
        Color &p = pixels[i];
        switch (image.format)
        {
        case PIXELFORMAT_UNCOMPRESSED_GRAYSCALE: p = Color{d[i], d[i], d[i], 255}; break;
        case PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA:
            p = Color{d[k], d[k], d[k], d[k + 1]};
            k += 2;
            break;
        case PIXELFORMAT_UNCOMPRESSED_R5G5B5A1: // (raylib multiplies by 255/31 in whole numbers, = 8; kept)
            p.r = static_cast<unsigned char>(static_cast<float>((s[i] & 0xF800) >> 11) * (255 / 31));
            p.g = static_cast<unsigned char>(static_cast<float>((s[i] & 0x07C0) >> 6) * (255 / 31));
            p.b = static_cast<unsigned char>(static_cast<float>((s[i] & 0x003E) >> 1) * (255 / 31));
            p.a = static_cast<unsigned char>((s[i] & 1) * 255);
            break;
        case PIXELFORMAT_UNCOMPRESSED_R5G6B5:
            p.r = static_cast<unsigned char>(static_cast<float>((s[i] & 0xF800) >> 11) * (255 / 31));
            p.g = static_cast<unsigned char>(static_cast<float>((s[i] & 0x07E0) >> 5) * (255 / 63));
            p.b = static_cast<unsigned char>(static_cast<float>(s[i] & 0x001F) * (255 / 31));
            p.a = 255;
            break;
        case PIXELFORMAT_UNCOMPRESSED_R4G4B4A4:
            p.r = static_cast<unsigned char>(static_cast<float>((s[i] & 0xF000) >> 12) * (255 / 15));
            p.g = static_cast<unsigned char>(static_cast<float>((s[i] & 0x0F00) >> 8) * (255 / 15));
            p.b = static_cast<unsigned char>(static_cast<float>((s[i] & 0x00F0) >> 4) * (255 / 15));
            p.a = static_cast<unsigned char>(static_cast<float>(s[i] & 0x000F) * (255 / 15));
            break;
        case PIXELFORMAT_UNCOMPRESSED_R8G8B8A8:
            p = Color{d[k], d[k + 1], d[k + 2], d[k + 3]};
            k += 4;
            break;
        case PIXELFORMAT_UNCOMPRESSED_R8G8B8:
            p = Color{d[k], d[k + 1], d[k + 2], 255};
            k += 3;
            break;
        case PIXELFORMAT_UNCOMPRESSED_R32:
            p = Color{static_cast<unsigned char>(f[k] * 255.0f), 0, 0, 255};
            k += 1;
            break;
        case PIXELFORMAT_UNCOMPRESSED_R32G32B32:
            p = Color{static_cast<unsigned char>(f[k] * 255.0f), static_cast<unsigned char>(f[k + 1] * 255.0f), static_cast<unsigned char>(f[k + 2] * 255.0f), 255};
            k += 3;
            break;
        case PIXELFORMAT_UNCOMPRESSED_R32G32B32A32:
            p = Color{static_cast<unsigned char>(f[k] * 255.0f), static_cast<unsigned char>(f[k + 1] * 255.0f), static_cast<unsigned char>(f[k + 2] * 255.0f),
                      static_cast<unsigned char>(f[k + 3] * 255.0f)};
            k += 4;
            break;
        default: p = Color{0, 0, 0, 0}; break;
        }
    }
    return pixels;
}
void gfx::UnloadImageColors(Color *colors) { std::free(colors); }
// port 7404: a PNG (an imported .ico's picture) as RGBA bytes for the window icon; free with std::free
unsigned char *ps2xDecodePngRgba7404(const unsigned char *data, int size, int *w, int *h)
{
    int comp = 0;
    return stbi_load_from_memory(data, size, w, h, &comp, 4);
}
gfx::Image gfx::LoadImage(const char *fileName)
{
    Image image{};
    int dataSize = 0;
    unsigned char *fileData = loadFileData(fileName, &dataSize);
    if (fileData == nullptr)
        return image;
    const char *ext = std::strrchr(fileName, '.');
    if (ext && (std::strcmp(ext, ".png") == 0 || std::strcmp(ext, ".PNG") == 0))
    {
        int comp = 0;
        image.data = stbi_load_from_memory(fileData, dataSize, &image.width, &image.height, &comp, 0);
        if (image.data)
        {
            image.mipmaps = 1;
            if (comp == 1)
                image.format = PIXELFORMAT_UNCOMPRESSED_GRAYSCALE;
            else if (comp == 2)
                image.format = PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA;
            else if (comp == 3)
                image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8;
            else if (comp == 4)
                image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        }
    }
    else
        std::fprintf(stderr, "[gfx] port 6611: only .png pictures are read (%s)\n", fileName);
    std::free(fileData);
    return image;
}
void gfx::ImageResize(Image *image, int newWidth, int newHeight)
{
    if (image->data == nullptr || image->width == 0 || image->height == 0)
        return;
    const int f = image->format;
    if (f == PIXELFORMAT_UNCOMPRESSED_GRAYSCALE || f == PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA || f == PIXELFORMAT_UNCOMPRESSED_R8G8B8 ||
        f == PIXELFORMAT_UNCOMPRESSED_R8G8B8A8)
    {
        const int bpp = pixelSize(f);
        unsigned char *output = static_cast<unsigned char *>(std::malloc(static_cast<size_t>(newWidth) * newHeight * bpp));
        const int layout = f == PIXELFORMAT_UNCOMPRESSED_GRAYSCALE ? 1 : f == PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA ? 2 : f == PIXELFORMAT_UNCOMPRESSED_R8G8B8 ? 3 : 4;
        stbir_resize_uint8_linear(static_cast<unsigned char *>(image->data), image->width, image->height, 0, output, newWidth, newHeight, 0,
                                  static_cast<stbir_pixel_layout>(layout));
        std::free(image->data);
        image->data = output;
        image->width = newWidth;
        image->height = newHeight;
    }
    else
    {
        Color *pixels = LoadImageColors(*image);
        Color *output = static_cast<Color *>(std::malloc(static_cast<size_t>(newWidth) * newHeight * sizeof(Color)));
        stbir_resize_uint8_linear(reinterpret_cast<unsigned char *>(pixels), image->width, image->height, 0, reinterpret_cast<unsigned char *>(output), newWidth,
                                  newHeight, 0, static_cast<stbir_pixel_layout>(4));
        UnloadImageColors(pixels);
        std::free(image->data);
        image->data = output;
        image->width = newWidth;
        image->height = newHeight;
        image->format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        ImageFormat(image, f);
    }
}
void gfx::ImageDrawRectangle(Image *dst, int posX, int posY, int width, int height, Color color) // (ImageDrawRectangleRec)
{
    Rectangle rec{static_cast<float>(posX), static_cast<float>(posY), static_cast<float>(width), static_cast<float>(height)};
    if (dst->data == nullptr || dst->width == 0 || dst->height == 0)
        return;
    if (rec.x < 0) { rec.width += rec.x; rec.x = 0; }
    if (rec.y < 0) { rec.height += rec.y; rec.y = 0; }
    if (rec.width < 0) rec.width = 0;
    if (rec.height < 0) rec.height = 0;
    if ((rec.x + rec.width) >= dst->width) rec.width = static_cast<float>(dst->width) - rec.x;
    if ((rec.y + rec.height) >= dst->height) rec.height = static_cast<float>(dst->height) - rec.y;
    if (rec.x >= dst->width || rec.y >= dst->height)
        return;
    if ((rec.x + rec.width) <= 0 || (rec.y + rec.height) <= 0)
        return;
    const int sy = static_cast<int>(rec.y), sx = static_cast<int>(rec.x);
    const int bpp = pixelSize(dst->format);
    // (ImageDrawPixel: the first pixel, even when the width is 0, as raylib)
    if (sx >= 0 && sx < dst->width && sy >= 0 && sy < dst->height)
        setPixelColor(static_cast<unsigned char *>(dst->data) + (sy * dst->width + sx) * bpp, color, dst->format);
    unsigned char *pSrcPixel = static_cast<unsigned char *>(dst->data) + (sy * dst->width + sx) * bpp;
    for (int x = 1; x < static_cast<int>(rec.width); ++x)
        std::memcpy(pSrcPixel + x * bpp, pSrcPixel, static_cast<size_t>(bpp));
    const int bytesPerRow = bpp * static_cast<int>(rec.width);
    for (int y = 1; y < static_cast<int>(rec.height); ++y)
        std::memcpy(pSrcPixel + (y * dst->width) * bpp, pSrcPixel, static_cast<size_t>(bytesPerRow));
}
void gfx::ImageDrawCircle(Image *dst, int centerX, int centerY, int radius, Color color)
{
    int x = 0, y = radius;
    int decision = 3 - 2 * radius;
    while (y >= x)
    {
        ImageDrawRectangle(dst, centerX - x, centerY + y, x * 2, 1, color);
        ImageDrawRectangle(dst, centerX - x, centerY - y, x * 2, 1, color);
        ImageDrawRectangle(dst, centerX - y, centerY + x, y * 2, 1, color);
        ImageDrawRectangle(dst, centerX - y, centerY - x, y * 2, 1, color);
        ++x;
        if (decision > 0)
        {
            --y;
            decision = decision + 4 * (x - y) + 10;
        }
        else
            decision = decision + 4 * x + 6;
    }
}
void gfx::ImageDrawText(Image *dst, const char *text, int posX, int posY, int fontSize, Color color) // (ImageDrawTextEx, spacing 1)
{
    Image imText = imageTextEx(text, static_cast<float>(fontSize), 1.0f, color);
    const Rectangle srcRec{0.0f, 0.0f, static_cast<float>(imText.width), static_cast<float>(imText.height)};
    const Rectangle dstRec{static_cast<float>(posX), static_cast<float>(posY), static_cast<float>(imText.width), static_cast<float>(imText.height)};
    imageDraw(dst, imText, srcRec, dstRec, Color{255, 255, 255, 255});
    UnloadImage(imText);
}
