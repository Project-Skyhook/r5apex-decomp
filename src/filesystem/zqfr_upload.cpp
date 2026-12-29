// Material system: uploads material constant parameters to the render context.
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Mapping
{
    struct Data* data;
    unsigned pitch;
    unsigned depthPitch;
};
struct Context;
struct Methods
{
    void* pad[14];
    void (*map)(Context*, void*, unsigned, unsigned, unsigned, Mapping*);
    void (*unmap)(Context*, void*, unsigned);
};
struct Context { Methods* methods; };
struct Vec { float x, y, z; };
struct __declspec(align(16)) Header { __m128 values[2]; };
struct Params
{
    Vec color;
    float scale;
    Vec position;
    float amount;
    Vec direction;
    Vec offset;
    bool useDefault;
};
struct Data
{
    Header header;
    Vec color;
    float scale;
    Vec position;
    float amount;
    Vec direction;
    float pad;
    Vec offset;
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" void* g_Buffer_167173D68;
extern "C" Header g_Default_1635A63D0;
extern "C" Header* g_Current_14171AE88;

__forceinline Data* MapMaterialConstants()
{
    Mapping mapping;
    g_Context_14D3F7F10->methods->map(g_Context_14D3F7F10, g_Buffer_167173D68, 0, 4, 0, &mapping);
    return mapping.data;
}
}

// @decomp va=0x1403b37f0 symbol=UploadMaterialConstants status=cleaned name=UploadMaterialConstants subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UploadMaterialConstants(const Params* params)
{
    auto* data = MapMaterialConstants();
    data->header = !params->useDefault ? *g_Current_14171AE88 : g_Default_1635A63D0;
    data->color = params->color;
    data->scale = params->scale;
    data->position = params->position;
    data->amount = params->amount;
    data->direction = params->direction;
    data->offset = params->offset;
    g_Context_14D3F7F10->methods->unmap(g_Context_14D3F7F10, g_Buffer_167173D68, 0);
}

