// port 6610: the game's drawing layer (renderer choices, 6600s). Every texture, render target, shader, mesh and draw
// the game makes goes through ps2x::gfx, so the RENDERER choice can put another graphics system behind it (Vulkan and
// DirectX 12 through SDL_GPU in the 6620s, DirectX 9 in the 6640s) without touching the game code again.
//
// The calls and types keep raylib's names, arguments and layouts on purpose. Port 6611/6613: on PC the backend is our
// own OpenGL code (ps2x_gfx_ogl_core.cpp + ps2x_gfx_ogl.cpp), doing what raylib 5.5 did step for step, so the pictures
// stay the same; ps2x_gfx_gl.cpp (each call handed to raylib) is kept for the Vita / Android builds only. A handle's
// id (Texture::id, RenderTexture::id, Shader::id) belongs to the backend: an OpenGL name today, the backend's own
// number later. The constants (PIXELFORMAT_*, SHADER_UNIFORM_*, RL_*, BLEND_*) are raylib's values for now; the blend
// factor calls take OpenGL's factor numbers, which the other backends translate.
// This header doesn't include raylib: code that draws only through it needs nothing from raylib.
#pragma once
#if defined(DrawText) || defined(LoadImage)
#error "windows.h renames DrawText, LoadImage (A/W): keep windows.h out of files that use this header, as with raylib"
#endif
#if defined(RLGL_H) || defined(RAYLIB_H)
#error "ps2x_gfx.h goes before raylib.h / rlgl.h (its constants have their names)"
#endif

namespace ps2x::gfx
{
struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
struct Vector4 { float x, y, z, w; };
struct Matrix // (column-major, as raylib's)
{
    float m0, m4, m8, m12;
    float m1, m5, m9, m13;
    float m2, m6, m10, m14;
    float m3, m7, m11, m15;
};
struct Color { unsigned char r, g, b, a; };
struct Rectangle { float x, y, width, height; };
struct Image // pixels in memory (not on the graphics chip)
{
    void *data;
    int width, height, mipmaps, format;
};
struct Texture
{
    unsigned int id; // (the backend's own handle)
    int width, height, mipmaps, format;
};
using Texture2D = Texture;
struct RenderTexture // a picture the game draws into
{
    unsigned int id; // (the backend's own handle)
    Texture texture, depth;
};
using RenderTexture2D = RenderTexture;
struct Camera3D
{
    Vector3 position, target, up;
    float fovy;
    int projection;
};
using Camera = Camera3D;
struct Mesh
{
    int vertexCount, triangleCount;
    float *vertices, *texcoords, *texcoords2, *normals, *tangents;
    unsigned char *colors;
    unsigned short *indices;
    float *animVertices, *animNormals;
    unsigned char *boneIds;
    float *boneWeights;
    Matrix *boneMatrices;
    int boneCount;
    unsigned int vaoId; // (the backend's own handles)
    unsigned int *vboId;
};
struct Shader
{
    unsigned int id; // (the backend's own handle)
    int *locs;
};
struct MaterialMap
{
    Texture2D texture;
    Color color;
    float value;
};
struct Material
{
    Shader shader;
    MaterialMap *maps;
    float params[4];
};

// raylib's / rlgl's constants, with their values (port 6610): pixel formats, uniform kinds, filters, wraps, blend modes,
// draw modes, matrix modes and frame buffer slots
inline constexpr int BLEND_ADDITIVE = 1;
inline constexpr int BLEND_ADD_COLORS = 3;
inline constexpr int BLEND_ALPHA = 0;
inline constexpr int BLEND_ALPHA_PREMULTIPLY = 5;
inline constexpr int BLEND_CUSTOM = 6;
inline constexpr int BLEND_CUSTOM_SEPARATE = 7;
inline constexpr int BLEND_MULTIPLIED = 2;
inline constexpr int BLEND_SUBTRACT_COLORS = 4;
inline constexpr int CAMERA_CUSTOM = 0;
inline constexpr int CAMERA_FIRST_PERSON = 3;
inline constexpr int CAMERA_FREE = 1;
inline constexpr int CAMERA_ORBITAL = 2;
inline constexpr int CAMERA_ORTHOGRAPHIC = 1;
inline constexpr int CAMERA_PERSPECTIVE = 0;
inline constexpr int CAMERA_THIRD_PERSON = 4;
inline constexpr int MATERIAL_MAP_ALBEDO = 0;
inline constexpr int MATERIAL_MAP_BRDF = 10;
inline constexpr int MATERIAL_MAP_CUBEMAP = 7;
inline constexpr int MATERIAL_MAP_EMISSION = 5;
inline constexpr int MATERIAL_MAP_HEIGHT = 6;
inline constexpr int MATERIAL_MAP_IRRADIANCE = 8;
inline constexpr int MATERIAL_MAP_METALNESS = 1;
inline constexpr int MATERIAL_MAP_NORMAL = 2;
inline constexpr int MATERIAL_MAP_OCCLUSION = 4;
inline constexpr int MATERIAL_MAP_PREFILTER = 9;
inline constexpr int MATERIAL_MAP_ROUGHNESS = 3;
inline constexpr int PIXELFORMAT_COMPRESSED_DXT1_RGB = 14;
inline constexpr int PIXELFORMAT_COMPRESSED_DXT1_RGBA = 15;
inline constexpr int PIXELFORMAT_COMPRESSED_DXT3_RGBA = 16;
inline constexpr int PIXELFORMAT_COMPRESSED_DXT5_RGBA = 17;
inline constexpr int PIXELFORMAT_COMPRESSED_ETC1_RGB = 18;
inline constexpr int PIXELFORMAT_COMPRESSED_ETC2_EAC_RGBA = 20;
inline constexpr int PIXELFORMAT_COMPRESSED_ETC2_RGB = 19;
inline constexpr int PIXELFORMAT_COMPRESSED_PVRT_RGB = 21;
inline constexpr int PIXELFORMAT_COMPRESSED_PVRT_RGBA = 22;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_GRAYSCALE = 1;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA = 2;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R16 = 11;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R16G16B16 = 12;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R16G16B16A16 = 13;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R32 = 8;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R32G32B32 = 9;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R32G32B32A32 = 10;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R4G4B4A4 = 6;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R5G5B5A1 = 5;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R5G6B5 = 3;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R8G8B8 = 4;
inline constexpr int PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 = 7;
inline constexpr int RL_ATTACHMENT_COLOR_CHANNEL0 = 0;
inline constexpr int RL_ATTACHMENT_COLOR_CHANNEL1 = 1;
inline constexpr int RL_ATTACHMENT_COLOR_CHANNEL2 = 2;
inline constexpr int RL_ATTACHMENT_COLOR_CHANNEL3 = 3;
inline constexpr int RL_ATTACHMENT_COLOR_CHANNEL4 = 4;
inline constexpr int RL_ATTACHMENT_COLOR_CHANNEL5 = 5;
inline constexpr int RL_ATTACHMENT_COLOR_CHANNEL6 = 6;
inline constexpr int RL_ATTACHMENT_COLOR_CHANNEL7 = 7;
inline constexpr int RL_ATTACHMENT_CUBEMAP_NEGATIVE_X = 1;
inline constexpr int RL_ATTACHMENT_CUBEMAP_NEGATIVE_Y = 3;
inline constexpr int RL_ATTACHMENT_CUBEMAP_NEGATIVE_Z = 5;
inline constexpr int RL_ATTACHMENT_CUBEMAP_POSITIVE_X = 0;
inline constexpr int RL_ATTACHMENT_CUBEMAP_POSITIVE_Y = 2;
inline constexpr int RL_ATTACHMENT_CUBEMAP_POSITIVE_Z = 4;
inline constexpr int RL_ATTACHMENT_DEPTH = 100;
inline constexpr int RL_ATTACHMENT_RENDERBUFFER = 200;
inline constexpr int RL_ATTACHMENT_STENCIL = 200;
inline constexpr int RL_ATTACHMENT_TEXTURE2D = 100;
inline constexpr int RL_BLEND_ADDITIVE = 1;
inline constexpr int RL_BLEND_ADD_COLORS = 3;
inline constexpr int RL_BLEND_ALPHA = 0;
inline constexpr int RL_BLEND_ALPHA_PREMULTIPLY = 5;
inline constexpr int RL_BLEND_COLOR = 32773;
inline constexpr int RL_BLEND_CUSTOM = 6;
inline constexpr int RL_BLEND_CUSTOM_SEPARATE = 7;
inline constexpr int RL_BLEND_DST_ALPHA = 32970;
inline constexpr int RL_BLEND_DST_RGB = 32968;
inline constexpr int RL_BLEND_EQUATION = 32777;
inline constexpr int RL_BLEND_EQUATION_ALPHA = 34877;
inline constexpr int RL_BLEND_EQUATION_RGB = 32777;
inline constexpr int RL_BLEND_MULTIPLIED = 2;
inline constexpr int RL_BLEND_SRC_ALPHA = 32971;
inline constexpr int RL_BLEND_SRC_RGB = 32969;
inline constexpr int RL_BLEND_SUBTRACT_COLORS = 4;
inline constexpr int RL_COMPUTE_SHADER = 37305;
inline constexpr int RL_CONSTANT_ALPHA = 32771;
inline constexpr int RL_CONSTANT_COLOR = 32769;
inline constexpr int RL_CULL_FACE_BACK = 1;
inline constexpr int RL_CULL_FACE_FRONT = 0;
inline constexpr int RL_DRAW_FRAMEBUFFER = 36009;
inline constexpr int RL_DST_ALPHA = 772;
inline constexpr int RL_DST_COLOR = 774;
inline constexpr int RL_DYNAMIC_COPY = 35050;
inline constexpr int RL_DYNAMIC_DRAW = 35048;
inline constexpr int RL_DYNAMIC_READ = 35049;
inline constexpr int RL_FLOAT = 5126;
inline constexpr int RL_FRAGMENT_SHADER = 35632;
inline constexpr int RL_FUNC_ADD = 32774;
inline constexpr int RL_FUNC_REVERSE_SUBTRACT = 32779;
inline constexpr int RL_FUNC_SUBTRACT = 32778;
inline constexpr int RL_LINES = 1;
inline constexpr int RL_MIN = 32775;
inline constexpr int RL_MODELVIEW = 5888;
inline constexpr int RL_ONE_MINUS_CONSTANT_ALPHA = 32772;
inline constexpr int RL_ONE_MINUS_CONSTANT_COLOR = 32770;
inline constexpr int RL_ONE_MINUS_DST_ALPHA = 773;
inline constexpr int RL_ONE_MINUS_DST_COLOR = 775;
inline constexpr int RL_ONE_MINUS_SRC_ALPHA = 771;
inline constexpr int RL_ONE_MINUS_SRC_COLOR = 769;
inline constexpr int RL_OPENGL_11 = 1;
inline constexpr int RL_OPENGL_21 = 2;
inline constexpr int RL_OPENGL_33 = 3;
inline constexpr int RL_OPENGL_43 = 4;
inline constexpr int RL_OPENGL_ES_20 = 5;
inline constexpr int RL_OPENGL_ES_30 = 6;
inline constexpr int RL_PIXELFORMAT_COMPRESSED_DXT1_RGB = 14;
inline constexpr int RL_PIXELFORMAT_COMPRESSED_DXT1_RGBA = 15;
inline constexpr int RL_PIXELFORMAT_COMPRESSED_DXT3_RGBA = 16;
inline constexpr int RL_PIXELFORMAT_COMPRESSED_DXT5_RGBA = 17;
inline constexpr int RL_PIXELFORMAT_COMPRESSED_ETC1_RGB = 18;
inline constexpr int RL_PIXELFORMAT_COMPRESSED_ETC2_EAC_RGBA = 20;
inline constexpr int RL_PIXELFORMAT_COMPRESSED_ETC2_RGB = 19;
inline constexpr int RL_PIXELFORMAT_COMPRESSED_PVRT_RGB = 21;
inline constexpr int RL_PIXELFORMAT_COMPRESSED_PVRT_RGBA = 22;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_GRAYSCALE = 1;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA = 2;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R16 = 11;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R16G16B16 = 12;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R16G16B16A16 = 13;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R32 = 8;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R32G32B32 = 9;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R32G32B32A32 = 10;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R4G4B4A4 = 6;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R5G5B5A1 = 5;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R5G6B5 = 3;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8 = 4;
inline constexpr int RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 = 7;
inline constexpr int RL_PROJECTION = 5889;
inline constexpr int RL_QUADS = 7;
inline constexpr int RL_READ_FRAMEBUFFER = 36008;
inline constexpr int RL_SHADER_ATTRIB_FLOAT = 0;
inline constexpr int RL_SHADER_ATTRIB_VEC2 = 1;
inline constexpr int RL_SHADER_ATTRIB_VEC3 = 2;
inline constexpr int RL_SHADER_ATTRIB_VEC4 = 3;
inline constexpr int RL_SHADER_LOC_COLOR_AMBIENT = 14;
inline constexpr int RL_SHADER_LOC_COLOR_DIFFUSE = 12;
inline constexpr int RL_SHADER_LOC_COLOR_SPECULAR = 13;
inline constexpr int RL_SHADER_LOC_MAP_ALBEDO = 15;
inline constexpr int RL_SHADER_LOC_MAP_BRDF = 25;
inline constexpr int RL_SHADER_LOC_MAP_CUBEMAP = 22;
inline constexpr int RL_SHADER_LOC_MAP_EMISSION = 20;
inline constexpr int RL_SHADER_LOC_MAP_HEIGHT = 21;
inline constexpr int RL_SHADER_LOC_MAP_IRRADIANCE = 23;
inline constexpr int RL_SHADER_LOC_MAP_METALNESS = 16;
inline constexpr int RL_SHADER_LOC_MAP_NORMAL = 17;
inline constexpr int RL_SHADER_LOC_MAP_OCCLUSION = 19;
inline constexpr int RL_SHADER_LOC_MAP_PREFILTER = 24;
inline constexpr int RL_SHADER_LOC_MAP_ROUGHNESS = 18;
inline constexpr int RL_SHADER_LOC_MATRIX_MODEL = 9;
inline constexpr int RL_SHADER_LOC_MATRIX_MVP = 6;
inline constexpr int RL_SHADER_LOC_MATRIX_NORMAL = 10;
inline constexpr int RL_SHADER_LOC_MATRIX_PROJECTION = 8;
inline constexpr int RL_SHADER_LOC_MATRIX_VIEW = 7;
inline constexpr int RL_SHADER_LOC_VECTOR_VIEW = 11;
inline constexpr int RL_SHADER_LOC_VERTEX_COLOR = 5;
inline constexpr int RL_SHADER_LOC_VERTEX_NORMAL = 3;
inline constexpr int RL_SHADER_LOC_VERTEX_POSITION = 0;
inline constexpr int RL_SHADER_LOC_VERTEX_TANGENT = 4;
inline constexpr int RL_SHADER_LOC_VERTEX_TEXCOORD01 = 1;
inline constexpr int RL_SHADER_LOC_VERTEX_TEXCOORD02 = 2;
inline constexpr int RL_SHADER_UNIFORM_FLOAT = 0;
inline constexpr int RL_SHADER_UNIFORM_INT = 4;
inline constexpr int RL_SHADER_UNIFORM_IVEC2 = 5;
inline constexpr int RL_SHADER_UNIFORM_IVEC3 = 6;
inline constexpr int RL_SHADER_UNIFORM_IVEC4 = 7;
inline constexpr int RL_SHADER_UNIFORM_SAMPLER2D = 12;
inline constexpr int RL_SHADER_UNIFORM_UINT = 8;
inline constexpr int RL_SHADER_UNIFORM_UIVEC2 = 9;
inline constexpr int RL_SHADER_UNIFORM_UIVEC3 = 10;
inline constexpr int RL_SHADER_UNIFORM_UIVEC4 = 11;
inline constexpr int RL_SHADER_UNIFORM_VEC2 = 1;
inline constexpr int RL_SHADER_UNIFORM_VEC3 = 2;
inline constexpr int RL_SHADER_UNIFORM_VEC4 = 3;
inline constexpr int RL_SRC_ALPHA = 770;
inline constexpr int RL_SRC_ALPHA_SATURATE = 776;
inline constexpr int RL_SRC_COLOR = 768;
inline constexpr int RL_STATIC_COPY = 35046;
inline constexpr int RL_STATIC_DRAW = 35044;
inline constexpr int RL_STATIC_READ = 35045;
inline constexpr int RL_STREAM_COPY = 35042;
inline constexpr int RL_STREAM_DRAW = 35040;
inline constexpr int RL_STREAM_READ = 35041;
inline constexpr int RL_TEXTURE = 5890;
inline constexpr int RL_TEXTURE_FILTER_ANISOTROPIC = 12288;
inline constexpr int RL_TEXTURE_FILTER_ANISOTROPIC_16X = 5;
inline constexpr int RL_TEXTURE_FILTER_ANISOTROPIC_4X = 3;
inline constexpr int RL_TEXTURE_FILTER_ANISOTROPIC_8X = 4;
inline constexpr int RL_TEXTURE_FILTER_BILINEAR = 1;
inline constexpr int RL_TEXTURE_FILTER_LINEAR = 9729;
inline constexpr int RL_TEXTURE_FILTER_LINEAR_MIP_NEAREST = 9985;
inline constexpr int RL_TEXTURE_FILTER_MIP_LINEAR = 9987;
inline constexpr int RL_TEXTURE_FILTER_MIP_NEAREST = 9984;
inline constexpr int RL_TEXTURE_FILTER_NEAREST = 9728;
inline constexpr int RL_TEXTURE_FILTER_NEAREST_MIP_LINEAR = 9986;
inline constexpr int RL_TEXTURE_FILTER_POINT = 0;
inline constexpr int RL_TEXTURE_FILTER_TRILINEAR = 2;
inline constexpr int RL_TEXTURE_MAG_FILTER = 10240;
inline constexpr int RL_TEXTURE_MIN_FILTER = 10241;
inline constexpr int RL_TEXTURE_MIPMAP_BIAS_RATIO = 16384;
inline constexpr int RL_TEXTURE_WRAP_CLAMP = 33071;
inline constexpr int RL_TEXTURE_WRAP_MIRROR_CLAMP = 34626;
inline constexpr int RL_TEXTURE_WRAP_MIRROR_REPEAT = 33648;
inline constexpr int RL_TEXTURE_WRAP_REPEAT = 10497;
inline constexpr int RL_TEXTURE_WRAP_S = 10242;
inline constexpr int RL_TEXTURE_WRAP_T = 10243;
inline constexpr int RL_TRIANGLES = 4;
inline constexpr int RL_UNSIGNED_BYTE = 5121;
inline constexpr int RL_VERTEX_SHADER = 35633;
inline constexpr int SHADER_ATTRIB_FLOAT = 0;
inline constexpr int SHADER_ATTRIB_VEC2 = 1;
inline constexpr int SHADER_ATTRIB_VEC3 = 2;
inline constexpr int SHADER_ATTRIB_VEC4 = 3;
inline constexpr int SHADER_LOC_BONE_MATRICES = 28;
inline constexpr int SHADER_LOC_COLOR_AMBIENT = 14;
inline constexpr int SHADER_LOC_COLOR_DIFFUSE = 12;
inline constexpr int SHADER_LOC_COLOR_SPECULAR = 13;
inline constexpr int SHADER_LOC_MAP_ALBEDO = 15;
inline constexpr int SHADER_LOC_MAP_BRDF = 25;
inline constexpr int SHADER_LOC_MAP_CUBEMAP = 22;
inline constexpr int SHADER_LOC_MAP_EMISSION = 20;
inline constexpr int SHADER_LOC_MAP_HEIGHT = 21;
inline constexpr int SHADER_LOC_MAP_IRRADIANCE = 23;
inline constexpr int SHADER_LOC_MAP_METALNESS = 16;
inline constexpr int SHADER_LOC_MAP_NORMAL = 17;
inline constexpr int SHADER_LOC_MAP_OCCLUSION = 19;
inline constexpr int SHADER_LOC_MAP_PREFILTER = 24;
inline constexpr int SHADER_LOC_MAP_ROUGHNESS = 18;
inline constexpr int SHADER_LOC_MATRIX_MODEL = 9;
inline constexpr int SHADER_LOC_MATRIX_MVP = 6;
inline constexpr int SHADER_LOC_MATRIX_NORMAL = 10;
inline constexpr int SHADER_LOC_MATRIX_PROJECTION = 8;
inline constexpr int SHADER_LOC_MATRIX_VIEW = 7;
inline constexpr int SHADER_LOC_VECTOR_VIEW = 11;
inline constexpr int SHADER_LOC_VERTEX_BONEIDS = 26;
inline constexpr int SHADER_LOC_VERTEX_BONEWEIGHTS = 27;
inline constexpr int SHADER_LOC_VERTEX_COLOR = 5;
inline constexpr int SHADER_LOC_VERTEX_NORMAL = 3;
inline constexpr int SHADER_LOC_VERTEX_POSITION = 0;
inline constexpr int SHADER_LOC_VERTEX_TANGENT = 4;
inline constexpr int SHADER_LOC_VERTEX_TEXCOORD01 = 1;
inline constexpr int SHADER_LOC_VERTEX_TEXCOORD02 = 2;
inline constexpr int SHADER_UNIFORM_FLOAT = 0;
inline constexpr int SHADER_UNIFORM_INT = 4;
inline constexpr int SHADER_UNIFORM_IVEC2 = 5;
inline constexpr int SHADER_UNIFORM_IVEC3 = 6;
inline constexpr int SHADER_UNIFORM_IVEC4 = 7;
inline constexpr int SHADER_UNIFORM_SAMPLER2D = 8;
inline constexpr int SHADER_UNIFORM_VEC2 = 1;
inline constexpr int SHADER_UNIFORM_VEC3 = 2;
inline constexpr int SHADER_UNIFORM_VEC4 = 3;
inline constexpr int TEXTURE_FILTER_ANISOTROPIC_16X = 5;
inline constexpr int TEXTURE_FILTER_ANISOTROPIC_4X = 3;
inline constexpr int TEXTURE_FILTER_ANISOTROPIC_8X = 4;
inline constexpr int TEXTURE_FILTER_BILINEAR = 1;
inline constexpr int TEXTURE_FILTER_POINT = 0;
inline constexpr int TEXTURE_FILTER_TRILINEAR = 2;
inline constexpr int TEXTURE_WRAP_CLAMP = 1;
inline constexpr int TEXTURE_WRAP_MIRROR_CLAMP = 3;
inline constexpr int TEXTURE_WRAP_MIRROR_REPEAT = 2;
inline constexpr int TEXTURE_WRAP_REPEAT = 0;
inline constexpr int MATERIAL_MAP_DIFFUSE = 0;
inline constexpr int MATERIAL_MAP_SPECULAR = 1;
inline constexpr int SHADER_LOC_MAP_DIFFUSE = 15;
inline constexpr int SHADER_LOC_MAP_SPECULAR = 16;

// raylib's colours of the same names (WHITE, BLACK, ...), as constants
inline constexpr Color kWhite{255, 255, 255, 255}, kBlack{0, 0, 0, 255}, kBlank{0, 0, 0, 0}, kGray{130, 130, 130, 255},
    kRed{230, 41, 55, 255}, kMagenta{255, 0, 255, 255}, kRayWhite{245, 245, 245, 255};

// the backend's name, for the log ("OpenGL")
const char *backendName();

void SetShaderValue(Shader shader, int locIndex, const void *value, int uniformType);
void SetShaderValueV(Shader shader, int locIndex, const void *value, int uniformType, int count);
void SetShaderValueMatrix(Shader shader, int locIndex, Matrix mat);
void SetShaderValueTexture(Shader shader, int locIndex, Texture2D texture);
int GetShaderLocation(Shader shader, const char *uniformName);
Shader LoadShaderFromMemory(const char *vsCode, const char *fsCode);
void BeginShaderMode(Shader shader);
void EndShaderMode();
void UnloadShader(Shader shader);
RenderTexture2D LoadRenderTexture(int width, int height);
void UnloadRenderTexture(RenderTexture2D target);
void BeginTextureMode(RenderTexture2D target);
void EndTextureMode();
Texture2D LoadTextureFromImage(Image image);
void UnloadTexture(Texture2D texture);
void UpdateTexture(Texture2D texture, const void *pixels);
void SetTextureFilter(Texture2D texture, int filter);
void SetTextureWrap(Texture2D texture, int wrap);
void GenTextureMipmaps(Texture2D *texture);
Image LoadImageFromTexture(Texture2D texture);
Image LoadImageFromScreen();
void BeginDrawing();
void EndDrawing();
void ClearBackground(Color color);
void DrawText(const char *text, int posX, int posY, int fontSize, Color color);
int MeasureText(const char *text, int fontSize);
void DrawRectangle(int posX, int posY, int width, int height, Color color);
void DrawRectangleLinesEx(Rectangle rec, float lineThick, Color color);
void DrawCircleGradient(int centerX, int centerY, float radius, Color inner, Color outer);
void DrawTexturePro(Texture2D texture, Rectangle source, Rectangle dest, Vector2 origin, float rotation, Color tint);
void DrawTextureRec(Texture2D texture, Rectangle source, Vector2 position, Color tint);
void BeginBlendMode(int mode);
void EndBlendMode();
void BeginMode3D(Camera3D camera);
void EndMode3D();
void DrawMesh(Mesh mesh, Material material, Matrix transform);
void UploadMesh(Mesh *mesh, bool dynamic);
void UpdateMeshBuffer(Mesh mesh, int index, const void *data, int dataSize, int offset);
void UnloadMesh(Mesh mesh);
Material LoadMaterialDefault();
Image GenImageColor(int width, int height, Color color);
void UnloadImage(Image image);
void ImageFormat(Image *image, int newFormat);
void ImageFlipVertical(Image *image);
void ImageCrop(Image *image, Rectangle crop);
bool ExportImage(Image image, const char *fileName);
Color * LoadImageColors(Image image);
void UnloadImageColors(Color *colors);
Image LoadImage(const char *fileName);
void ImageResize(Image *image, int newWidth, int newHeight);
void ImageDrawRectangle(Image *dst, int posX, int posY, int width, int height, Color color);
void ImageDrawCircle(Image *dst, int centerX, int centerY, int radius, Color color);
void ImageDrawText(Image *dst, const char *text, int posX, int posY, int fontSize, Color color);
void rlBegin(int mode);
void rlBindFramebuffer(unsigned int target, unsigned int framebuffer);
void rlBlitFramebuffer(int srcX, int srcY, int srcWidth, int srcHeight, int dstX, int dstY, int dstWidth, int dstHeight, int bufferMask);
void rlClearColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
void rlClearScreenBuffers();
void rlColor4ub(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
void rlColorMask(bool r, bool g, bool b, bool a);
void rlDisableBackfaceCulling();
void rlDisableColorBlend();
void rlDisableDepthMask();
void rlDisableDepthTest();
void rlDisableFramebuffer();
void rlDrawRenderBatchActive();
void rlEnableBackfaceCulling();
void rlEnableColorBlend();
void rlEnableDepthMask();
void rlEnableDepthTest();
void rlEnableFramebuffer(unsigned int id);
void rlEnableShader(unsigned int id);
void rlEnd();
void rlFramebufferAttach(unsigned int fboId, unsigned int texId, int attachType, int texType, int mipLevel);
bool rlFramebufferComplete(unsigned int id);
int rlGetLocationUniform(unsigned int shaderId, const char *uniformName);
Matrix rlGetMatrixModelview();
Matrix rlGetMatrixProjection();
Matrix rlGetMatrixTransform();
unsigned int rlGetShaderIdDefault();
int * rlGetShaderLocsDefault();
unsigned int rlGetTextureIdDefault();
unsigned int rlLoadFramebuffer();
void rlLoadIdentity();
unsigned int rlLoadTexture(const void *data, int width, int height, int format, int mipmapCount);
unsigned int rlLoadTextureDepth(int width, int height, bool useRenderBuffer);
void rlMatrixMode(int mode);
void rlNormal3f(float x, float y, float z);
void rlOrtho(double left, double right, double bottom, double top, double znear, double zfar);
void rlPopMatrix();
void rlPushMatrix();
void rlScalef(float x, float y, float z);
void rlSetBlendFactors(int glSrcFactor, int glDstFactor, int glEquation);
void rlSetBlendFactorsSeparate(int glSrcRGB, int glDstRGB, int glSrcAlpha, int glDstAlpha, int glEqRGB, int glEqAlpha);
void rlSetBlendMode(int mode);
void rlSetCullFace(int mode);
void rlSetMatrixModelview(Matrix view);
void rlSetMatrixProjection(Matrix proj);
void rlSetTexture(unsigned int id);
void rlSetUniform(int locIndex, const void *value, int uniformType, int count);
void rlTexCoord2f(float x, float y);
void rlTextureParameters(unsigned int id, int param, int value);
void rlUnloadFramebuffer(unsigned int id);
void rlUnloadTexture(unsigned int id);
void rlVertex2f(float x, float y);
void rlVertex3f(float x, float y, float z);
void rlViewport(int x, int y, int width, int height);
} // namespace ps2x::gfx
