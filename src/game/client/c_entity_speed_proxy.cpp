// @decomp-remove-flag /fp:fast
// @decomp-flags /d2SSAOptimizer- /GA /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Material;
struct MaterialParam
{
    Material* material;
    short id;
    int type;
    float fallback;
    int component;
};

struct CEntitySpeedProxy
{
    u8              m_pad00[0x20];
    MaterialParam m_minResult;    // +0x20
    MaterialParam m_maxResult;    // +0x38
    MaterialParam m_maxSpeed;     // +0x50
    MaterialParam m_invertResult; // +0x68
};

struct EntVel
{
    u8   m_pad00[0x41C];
    Vector m_vecVelocity; // +0x41C
};

struct RenderableRefVtbl
{
    void* m_pad00;
    void* (*GetUnknown)(void* self);
};

struct RenderableRef
{
    RenderableRefVtbl* vtbl;
};

struct UnknownRefVtbl
{
    u8    m_pad00[0x30];
    void* (*GetEntity)(void* self);
};

struct UnknownRef
{
    UnknownRefVtbl* vtbl;
};

static_assert(sizeof(MaterialParam) == 0x18, "Material input size");
extern "C" float ReadMaterialParam_1406E76A0(MaterialParam*);
extern "C" void MatProxy_SetVecComp_6E7A50(void*, float);
}

// @decomp va=0x14073b950 symbol=CEntitySpeedProxy_OnBind_14073B950 status=cleaned name=CEntitySpeedProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void CEntitySpeedProxy_OnBind_14073B950(CEntitySpeedProxy* self, RenderableRef* ref)
{
    if (!ref)
        return;
    UnknownRef* unk = static_cast<UnknownRef*>(ref->vtbl->GetUnknown(ref));
    EntVel* ent = static_cast<EntVel*>(unk->vtbl->GetEntity(unk));
    float lenSq = ent->m_vecVelocity.x * ent->m_vecVelocity.x +
                  ent->m_vecVelocity.y * ent->m_vecVelocity.y +
                  ent->m_vecVelocity.z * ent->m_vecVelocity.z;
    float speed = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lenSq)));
    float maxSpeed = ReadMaterialParam_1406E76A0(&self->m_maxSpeed);
    float t = (0.0f - speed) / (0.0f - maxSpeed);
    if (t < 0.0f)
        t = 0.0f;
    else if (t > 1.0f)
        t = 1.0f;
    if (ReadMaterialParam_1406E76A0(&self->m_invertResult) - 0.0f > 0.01f)
        t = 1.0f - t;
    const float minR = ReadMaterialParam_1406E76A0(&self->m_minResult);
    const float res = minR > t ? minR : t;
    const float maxR = ReadMaterialParam_1406E76A0(&self->m_maxResult);
    MatProxy_SetVecComp_6E7A50(self, maxR < res ? maxR : res);
}
