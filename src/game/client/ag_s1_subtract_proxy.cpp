// Client subtract material proxy binding.
// @decomp-flags /d2SSAOptimizer- /GA
#include "tier0/platform.h"
#include <intrin.h>

namespace MaterialProxySubtract
{
struct IMaterialVtbl
{
    u8 m_pad00[0x358];
    s32 (*GetInt)(void* self, u32 varIndex);
    float (*GetFloat)(void* self, u32 varIndex);
    void* m_pad368;
    void (*GetVec2)(void* self, u32 varIndex, float* out);
    void (*GetVec3)(void* self, u32 varIndex, float* out);
    void (*GetVec4)(void* self, u32 varIndex, float* out);
};

struct IMaterial
{
    IMaterialVtbl* vtbl;
};

struct CMaterialProxy
{
    void* vtbl;                  // +0x00
    IMaterial* m_pMaterial;      // +0x08
    u8 m_pad10[0x08];
    s32 m_nResultComponent;      // +0x18
    u8 m_pad1c[0x04];
    u16 m_nSrcVar1;              // +0x20
    u16 m_nSrcVar2;              // +0x22
    s32 m_nSrcType1;             // +0x24
    s32 m_nSrcType2;             // +0x28
};

extern "C" void SetFloatResult_1406E7A50(CMaterialProxy* self, float value);
extern "C" void SetVecResult_1406E7C30(CMaterialProxy* self, float x, float y, float z, float w);

static FORCEINLINE void ReadOperand(IMaterial* mat, u32 varIndex, s32 type, float (&out)[4])
{
    switch (type)
    {
    case 0:
    {
        float v = static_cast<float>(mat->vtbl->GetInt(mat, varIndex));
        _mm_storeu_ps(out, _mm_set1_ps(v));
        break;
    }
    case 1:
    {
        float v = mat->vtbl->GetFloat(mat, varIndex);
        _mm_storeu_ps(out, _mm_set1_ps(v));
        break;
    }
    case 2:
        mat->vtbl->GetVec2(mat, varIndex, out);
        out[2] = 0.0f;
        out[3] = 0.0f;
        break;
    case 3:
        mat->vtbl->GetVec3(mat, varIndex, out);
        out[3] = 0.0f;
        break;
    case 4:
        mat->vtbl->GetVec4(mat, varIndex, out);
        break;
    }
}
} // namespace MaterialProxySubtract

using namespace MaterialProxySubtract;

// @decomp va=0x140707510 symbol=SubtractProxy_OnBind_140707510 status=cleaned name=CSubtractProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void SubtractProxy_OnBind_140707510(CMaterialProxy* self)
{
    float lhs[4];
    float rhs[4];
    ReadOperand(self->m_pMaterial, self->m_nSrcVar1, self->m_nSrcType1, lhs);
    ReadOperand(self->m_pMaterial, self->m_nSrcVar2, self->m_nSrcType2, rhs);

    __m128 lhsVec = _mm_loadu_ps(lhs);
    __m128 rhsVec = _mm_loadu_ps(rhs);
    _mm_storeu_ps(lhs, _mm_sub_ps(lhsVec, rhsVec));

    if (self->m_nResultComponent >= 0)
        SetFloatResult_1406E7A50(self, lhs[0]);
    else
        SetVecResult_1406E7C30(self, lhs[0], lhs[1], lhs[2], lhs[3]);
}
