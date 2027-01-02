#include "tier0/pointer_bits.h"
#include "tier0/wide_bits.h"
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct CaptureRect
{
    int x, y, width, height;
};

struct CaptureContext
{
    struct VTable
    {
        void *pad;
        void (*Release)(CaptureContext *);
        void *pad2[129];
        void (*ReadPixels)(CaptureContext *, const CaptureRect *, const CaptureRect *, void *, int, int);
    } *vt;
};

struct CaptureSurface
{
    struct VTable
    {
        void *pad[12];
        bool (*IsDrawing)(CaptureSurface *);
    } *vt;
};

struct CaptureMaterials
{
    struct VTable
    {
        void *pad[75];
        void (*Flush)(CaptureMaterials *);
        void *pad2[50];
        CaptureContext *(*GetRenderContext)(CaptureMaterials *);
    } *vt;
};

struct PixelFormat
{
    const char *name;
    byte bytesPerPixel;
    byte pad[6];
    byte flags;
};

extern "C" PixelFormat g_CaptureFormats_141716900[];
extern "C" bool g_DisableCapture_14B37D96A;
extern "C" CaptureSurface *g_pCaptureSurface_14D40B340;
extern "C" CaptureMaterials *g_pCaptureMaterials_14D40B378;
extern "C" int ImageMemoryRequired_1401BFCD0(int, int, int, int, int, void*);

}

// @decomp va=0x140280490 symbol=CapturePixels_140280490 status=cleaned name=CapturePixels subsys=engine_core
extern "C" DECOMP_NOINLINE void CapturePixels_140280490(void *, int, int, int width, int height, void *pixels, int format)
{
    if (!g_DisableCapture_14B37D96A)
    {
        bool drawing = g_pCaptureSurface_14D40B340->vt->IsDrawing(g_pCaptureSurface_14D40B340);
        if (drawing)
            g_pCaptureMaterials_14D40B378->vt->Flush(g_pCaptureMaterials_14D40B378);
        auto *context = PointerOps::ThroughCarry(g_pCaptureMaterials_14D40B378->vt->GetRenderContext(g_pCaptureMaterials_14D40B378));
        CaptureRect rect;
        rect.width = width;
        rect.height = height;
        rect.x = rect.y = 0;
        const auto &info = g_CaptureFormats_141716900[WideOps::ThroughCarry(s64(format) + 1)];
        const int bytes = (info.flags & 1) ? 0 : info.bytesPerPixel;
        context->vt->ReadPixels(context, &rect, &rect, pixels, format, width * bytes);
        if (drawing)
            g_pCaptureMaterials_14D40B378->vt->Flush(g_pCaptureMaterials_14D40B378);
        context->vt->Release(context);
    }
    else
    {
        int size = ImageMemoryRequired_1401BFCD0(width, height, 1, 1, format, nullptr);
        memset(pixels, 0, size);
    }
}
