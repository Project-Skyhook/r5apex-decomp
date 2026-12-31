// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

#include <algorithm>

namespace
{
struct VisibilityParams
{
    byte reserved[72];
    int quality;
};
struct VisibilityInput
{
    const VisibilityParams* params;
};
struct DrawState
{
    byte reserved[8];
    u32 result;
};
struct MaterialConfig
{
    struct Methods
    {
        void* slots[45];
        bool (*UsesVisibilityQuality)(MaterialConfig*);
    }* methods;
};
struct Context
{
    struct Methods
    {
        void* slots[9];
        void (*SetPixelShader)(Context*, void*, void*, u32);
    }* methods;
};

extern "C" void SetVisibilityVertexShader_140418A80(int);
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" Context* g_Context_14D3F7F10;
extern "C" MaterialConfig g_MaterialConfig_141F03730;
extern "C" void* g_CurrentPsShader_163F151D0;
struct DrawStateRef { DrawState* value; };
}

// @decomp va=0x140425e10 symbol=DrawVisibilityQuery_140425E10 status=cleaned name=VisQuery::CShader::vfunc_4 subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawVisibilityQuery_140425E10(void*, void*, const VisibilityInput* input, DrawStateRef stateArg)
{
    DrawState* state = stateArg.value;
    const int quality = std::min(input->params->quality >> 1, 2);
    SetVisibilityVertexShader_140418A80(quality != 0);
    bool changed;
    if (g_MaterialConfig_141F03730.methods->UsesVisibilityQuality(&g_MaterialConfig_141F03730))
        changed = Shader_SelectPS_1404189A0(0, quality, nullptr);
    else
        changed = Shader_SelectPS_1404189A0(0, 0, nullptr);
    if (changed)
        g_Context_14D3F7F10->methods->SetPixelShader(g_Context_14D3F7F10, g_CurrentPsShader_163F151D0, nullptr, 0);
    return state->result;
}
