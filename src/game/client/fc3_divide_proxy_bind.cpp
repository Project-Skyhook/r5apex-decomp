// Material proxy: divides srcVar1 components by srcVar2 components, guarding zero divisors.
#include "tier0/platform.h"
#include <cfloat>

namespace
{
struct IMaterial
{
    struct VTable
    {
        void* pad0[0x358 / 8];
        int (*GetInt)(IMaterial*, u16 handle);
        float (*GetFloat)(IMaterial*, u16 handle);
        void* pad1;
        void (*GetVec2)(IMaterial*, u16 handle, float* out);
        void (*GetVec3)(IMaterial*, u16 handle, float* out);
        void (*GetVec4)(IMaterial*, u16 handle, float* out);
    }* vtable;
};

struct CDivideProxy
{
    void* vtable;
    IMaterial* m_pMaterial; // +0x08
    byte pad_10[8];
    int m_nResultComp;      // +0x18
    int pad_1c;
    u16 m_hSrcVar1;         // +0x20
    u16 m_hSrcVar2;         // +0x22
    u32 m_nSrcVar1Type;     // +0x24
    u32 m_nSrcVar2Type;     // +0x28
};

extern "C" void SetProxyValue_1406E7A50(CDivideProxy* self, float val);
extern "C" void SetProxyVec_1406E7C30(CDivideProxy* self, float x, float y, float z, float w);
static FORCEINLINE void ReadVar(IMaterial* mat, u16 h, u32 type, float out[4])
{
    switch (type)
    {
    case 0:
    {
        float v = static_cast<float>(mat->vtable->GetInt(mat, h));
        out[0] = out[1] = out[2] = out[3] = v;
        break;
    }
    case 1:
    {
        float v = mat->vtable->GetFloat(mat, h);
        out[0] = out[1] = out[2] = out[3] = v;
        break;
    }
    case 2:
        mat->vtable->GetVec2(mat, h, out);
        out[2] = out[3] = 0.0f;
        break;
    case 3:
        mat->vtable->GetVec3(mat, h, out);
        out[3] = 0.0f;
        break;
    case 4:
        mat->vtable->GetVec4(mat, h, out);
        break;
    }
}
}

// @decomp-flags /fp:precise
// @decomp va=0x1407078d0 symbol=CDivideProxy_OnBind_1407078D0 status=cleaned name=CDivideProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void CDivideProxy_OnBind_1407078D0(CDivideProxy* self)
{
    float src1[4];
    float src2[4];
    ReadVar(self->m_pMaterial, self->m_hSrcVar1, self->m_nSrcVar1Type, src1);
    ReadVar(self->m_pMaterial, self->m_hSrcVar2, self->m_nSrcVar2Type, src2);

    for (int i = 0; i < 4; ++i)
    {
        float denom = src2[i] != 0.0f ? src2[i] : FLT_MIN;
        src1[i] /= denom;
    }

    if (self->m_nResultComp >= 0)
        SetProxyValue_1406E7A50(self, src1[0]);
    else
        SetProxyVec_1406E7C30(self, src1[0], src1[1], src1[2], src1[3]);
}
