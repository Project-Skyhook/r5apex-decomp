// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Surface
{
    byte pad00[0x10280];
    bool custom;
    byte pad10281[0x3];
    int width;
    int height;
};
struct MaterialSystem
{
    struct Methods
    {
        void* pad00[57];
        void (*GetSize)(MaterialSystem*, int*, int*);
    }* methods;
};
extern "C" MaterialSystem* g_MaterialSystem_14D40B320;
}

// @decomp va=0x1405458f0 symbol=Surface_GetWideScreenSize status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Surface_GetWideScreenSize(Surface* self, int* outW, int* outH)
{
    int w, h;
    if (self->custom)
    {
        w = self->width;
        h = self->height;
    }
    else
    {
        MaterialSystem* system = g_MaterialSystem_14D40B320;
        int width, height;
        system->methods->GetSize(system, &width, &height);
        h = height;
        w = width;
    }
    float sx = 1920.0f / float(w);
    float sy = 1080.0f / float(h);
    if (sx >= sy)
    {
        *outW = w;
        *outH = int(1080.0f / sx);
    }
    else
    {
        *outW = int(1920.0f / sy);
        *outH = h;
    }
}
