// sho-decomp-clean port 6000: librw's immediate 3D drawn from a vertex buffer kept on the GPU (ps2x_librw_draw.cpp).
// The function is librw's own im3DTransform (gl3immed.cpp, added by cmake/LibrwGl3.cmake) without its upload: the
// vertices are already in vbo, in librw's Im3DVertex layout. rw::im3d::RenderPrimitive and rw::im3d::End then draw
// and finish as after rw::im3d::Transform.
#pragma once

#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#include <emmintrin.h> // (the vertex sums in ps2x_librw_draw.cpp)
#endif

namespace rw
{
struct Matrix;
namespace gl3
{
void ps2xIm3DTransformKept6000(unsigned int vbo, int numVertices, Matrix *world, unsigned int flags);
}
}
