#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include "mathlib/vmatrix.h"
#include <cmath>

namespace
{
struct MaterialParam
{
    byte data[0x18];
};

struct GlobalVars
{
    byte pad_00[0x10];
    float curtime; // +0x10
};

struct MaterialVar
{
    struct VTable
    {
        void* pad0[0x3c8 / 8];
        void (*SetFloatValue)(MaterialVar*, u16 handle, float val);
        void* pad1[(0x3d8 - 0x3d0) / 8];
        void (*SetVec3Value)(MaterialVar*, u16 handle, float x, float y, float z);
        void* pad2[(0x3f0 - 0x3e0) / 8];
        void (*SetMatrixValue)(MaterialVar*, u16 handle, const VMatrix* mat);
    }* vtable;
};

struct CTextureScrollMaterialProxy
{
    void* vtable;
    MaterialVar* m_pResult;    // +0x08
    u16 m_hResult;             // +0x10
    u16 pad_12;
    int m_nVarType;            // +0x14
    MaterialParam m_Rate;      // +0x18
    MaterialParam m_Angle;     // +0x30
    MaterialParam m_Scale;     // +0x48
};

extern "C" GlobalVars* g_pGlobalVars_14171F448;
extern "C" float ReadMaterialParam_1406E76A0(MaterialParam* param);
extern "C" double cos_141200A70(double x);
extern "C" double sin_141202DF0(double x);
}

// @decomp va=0x140747440 symbol=CTextureScrollMaterialProxy_OnBind_140747440 status=cleaned name=CTextureScrollMaterialProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void CTextureScrollMaterialProxy_OnBind_140747440(CTextureScrollMaterialProxy* self)
{
    float rate = ReadMaterialParam_1406E76A0(&self->m_Rate);
    float angle = ReadMaterialParam_1406E76A0(&self->m_Angle);
    float scale = ReadMaterialParam_1406E76A0(&self->m_Scale);

    double rad = static_cast<double>(angle) * (3.14159265358979323846 / 180.0);
    double curtime = static_cast<double>(g_pGlobalVars_14171F448->curtime);
    double drate = static_cast<double>(rate);
    float sOffset = static_cast<float>(cos_141200A70(rad) * curtime * drate);
    float tOffset = static_cast<float>(sin_141202DF0(rad) * curtime * drate);

    if (sOffset < 0.0f)
        sOffset += 1.0f - static_cast<float>(static_cast<int>(sOffset));
    if (tOffset < 0.0f)
        tOffset += 1.0f - static_cast<float>(static_cast<int>(tOffset));

    sOffset -= static_cast<float>(static_cast<int>(sOffset));
    tOffset -= static_cast<float>(static_cast<int>(tOffset));

    if (self->m_nVarType == 6)
    {
        VMatrix mat;
        mat.m[0][0] = scale; mat.m[0][1] = 0.0f;  mat.m[0][2] = 0.0f; mat.m[0][3] = sOffset;
        mat.m[1][0] = 0.0f;  mat.m[1][1] = scale; mat.m[1][2] = 0.0f; mat.m[1][3] = tOffset;
        mat.m[2][0] = 0.0f;  mat.m[2][1] = 0.0f;  mat.m[2][2] = 1.0f; mat.m[2][3] = 0.0f;
        mat.m[3][0] = 0.0f;  mat.m[3][1] = 0.0f;  mat.m[3][2] = 0.0f; mat.m[3][3] = 1.0f;
        self->m_pResult->vtable->SetMatrixValue(self->m_pResult, self->m_hResult, &mat);
    }
    else if (self->m_nVarType == 3)
    {
        self->m_pResult->vtable->SetVec3Value(self->m_pResult, self->m_hResult, sOffset, tOffset, 0.0f);
    }
    else
    {
        self->m_pResult->vtable->SetFloatValue(self->m_pResult, PointerOps::ThroughCarry(self)->m_hResult, sOffset);
    }
}
