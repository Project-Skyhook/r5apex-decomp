#include "tier0/platform.h"

namespace
{
struct Material;
struct RenderContext;
struct ClientRenderable;

extern "C" void DrawScreenRect_1403376A0(Material* material, int dstX, int dstY, int dstWidth, int dstHeight,
                                        bool flag, float srcX0, float srcY0, float srcX1, float srcY1,
                                        int srcWidth, int srcHeight, ClientRenderable* renderable,
                                        int xSegments, int ySegments, float depth, int index);
}

// @decomp va=0x1403d3bb0 symbol=RenderForward_1403D3BB0 status=cleaned name=CMatRenderContext::vfunc_140 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderForward_1403D3BB0(RenderContext*, Material* material,
                                                       int dstX, int dstY, int dstWidth, int dstHeight,
                                                       bool flag, float srcX0, float srcY0, float srcX1, float srcY1,
                                                       int srcWidth, int srcHeight, ClientRenderable* renderable,
                                                       int xSegments, int ySegments, float depth)
{
    int defaultIndex = -1;
    const volatile int& index = defaultIndex;
    DrawScreenRect_1403376A0(material, dstX, dstY, dstWidth, dstHeight, flag, srcX0, srcY0, srcX1, srcY1,
                            srcWidth, srcHeight, renderable, xSegments, ySegments, depth, index);
}
