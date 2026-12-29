// @decomp-remove-flags /GT
// @decomp-flags /GA /fp:precise /d2SSAOptimizer-
// Source Engine filesystem: CMaterial::GetMatrixParam accessor.
#include "tier0/platform.h"

namespace
{
struct MaterialParam
{
    u16 id;
    u16 offset;
    u8  type;
    u8  flags;
};

struct MaterialData
{
    u8             pad_00[0x26];
    u8             flags26;
    u8             pad_27[0x11];
    MaterialParam* params;
    u8*            data[2];
};

struct MatMatrix
{
    float m[4][4];
};
} // namespace

extern "C" {
extern __declspec(thread) int g_MaterialMode;
extern MatMatrix g_TempMat_1699ef290[2];

void __fastcall sub_1403ad7e0(void* mat, s32 a, s32 b, s32 c);
}

static FORCEINLINE void EnsureLoaded(MaterialData* mat)
{
    if ((mat->flags26 & 0x18) == 0)
        sub_1403ad7e0(mat, 0, 0, 0);
}

// @decomp va=0x1403b0990 symbol=CMaterial_vfunc_114 status=cleaned name=CMaterial::vfunc_114 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const MatMatrix* CMaterial_vfunc_114(MaterialData* mat, s16 idx)
{
    EnsureLoaded(mat);
    s32 mode = g_MaterialMode;
    MaterialParam* param = &mat->params[idx];
    u8* val = mat->data[mode] + param->offset;
    if (param->type == 6)
        return reinterpret_cast<const MatMatrix*>(val);

    MatMatrix* out = &g_TempMat_1699ef290[mode];
    const float* src = reinterpret_cast<const float*>(val);
    out->m[0][0] = src[0];
    out->m[0][1] = src[1];
    out->m[0][2] = 0.0f;
    out->m[0][3] = src[4];
    out->m[1][0] = src[2];
    out->m[1][1] = src[3];
    out->m[1][2] = 0.0f;
    out->m[1][3] = src[5];
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f;
    out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
    return out;
}
