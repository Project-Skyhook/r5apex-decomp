// Source Engine: Resets material system render context state to the provided defaults.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RenderContext
{
    struct Methods
    {
        void* slot0;
        void (*release)(RenderContext*);
        void* reserved[55];
        void (*setMode)(RenderContext*, int);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        RenderContext* (*getContext)(MaterialSystem*);
    }* methods;
};
struct State { float x, y, z; bool disabled; };
}

extern "C" MaterialSystem* g_materialSystem_14D40B378;
extern "C" __m128 g_matrix_16069BD40[4];
extern "C" float g_origin_1606979F8[3];
extern "C" const __m128 g_axis_1415BC9F0, g_axis_1415BCA40, g_axis_1415BCC20, g_axis_1415BD720;

// @decomp va=0x14022ed10 symbol=MaterialState_Reset_14022ED10 status=cleaned name=MaterialState_Reset subsys=engine_core
extern "C" DECOMP_NOINLINE void MaterialState_Reset_14022ED10(const State* state)
{
    if (state->disabled)
        return;
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(g_materialSystem_14D40B378->methods->getContext(g_materialSystem_14D40B378)), 0, &address);
    auto* context = reinterpret_cast<RenderContext*>(address);
    context->methods->setMode(context, 0);
    g_matrix_16069BD40[0] = g_axis_1415BC9F0;
    g_matrix_16069BD40[1] = g_axis_1415BCA40;
    g_matrix_16069BD40[2] = g_axis_1415BCC20;
    g_matrix_16069BD40[3] = g_axis_1415BD720;
    g_origin_1606979F8[0] = state->x;
    g_origin_1606979F8[1] = state->y;
    g_origin_1606979F8[2] = state->z;
    context->methods->release(context);
}
