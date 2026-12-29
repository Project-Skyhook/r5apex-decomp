// CCycleMaterialProxy::Init material proxy initialization.
#include "tier0/platform.h"

namespace CycleMaterialProxy
{
struct KeyValues;

struct IMaterialVtbl
{
    u8 m_pad00[0x148];
    void (*SetMaterialVarFlag)(void* self, s32 flag, bool on);
    u8 m_pad150[0x1d0];
    s16 (*FindVar)(void* self, const char* name, void* outFound, s32 defaultType, s32 flag, void* outResult);
};

struct IMaterial
{
    IMaterialVtbl* vtbl;
};

struct CCycleMaterialProxy
{
    void* vtbl;                  // +0x00
    IMaterial* m_pMaterial;      // +0x08
    s32 m_nResultIndex;          // +0x10
    u16 m_nResultVar;            // +0x14
    bool m_bEaseIn;              // +0x16
    bool m_bEaseOut;             // +0x17
    float m_flStart;             // +0x18
    float m_flEnd;               // +0x1c
};

struct VarInfo
{
    s32 a, b, c, d, e;
};

extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* key, const char* defaultValue);
extern "C" s32 V_stricmp_140466D30(const char* a, const char* b);
extern "C" s32 V_atoi_14047C560(const char* str);
extern "C" float V_atof_14047C650(const char* str);
extern "C" VarInfo g_DefaultVarInfo_1415BCDF0;
} // namespace CycleMaterialProxy

using namespace CycleMaterialProxy;

// @decomp va=0x1405da0a0 symbol=CycleMaterialProxy_Init_1405DA0A0 status=cleaned name=CCycleMaterialProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool CycleMaterialProxy_Init_1405DA0A0(CCycleMaterialProxy* self, IMaterial* material, KeyValues* kv)
{
    self->m_pMaterial = material;
    const char* varName = KV_GetString_140474AE0(kv, "resultVar", nullptr);
    if (!varName)
        return false;

    VarInfo info;
    info.a = 0;
    info.b = 1;
    info.c = 2;
    info.d = 3;
    info.e = 4;
    s16 varIndex = material->vtbl->FindVar(material, varName, &info, 5, 1, &self->m_nResultIndex);
    self->m_nResultVar = static_cast<u16>(varIndex);
    if (varIndex == -1)
        return false;

    if (V_stricmp_140466D30(varName, "$alpha") == 0)
        material->vtbl->SetMaterialVarFlag(material, 8, true);

    const char* easeIn = KV_GetString_140474AE0(kv, "easein", nullptr);
    if (easeIn && V_atoi_14047C560(easeIn))
        self->m_bEaseIn = true;

    const char* easeOut = KV_GetString_140474AE0(kv, "easeout", nullptr);
    if (easeOut && V_atoi_14047C560(easeOut))
        self->m_bEaseOut = true;

    const char* start = KV_GetString_140474AE0(kv, "start", nullptr);
    if (start)
        self->m_flStart = V_atof_14047C650(start);

    const char* end = KV_GetString_140474AE0(kv, "end", nullptr);
    if (end)
        self->m_flEnd = V_atof_14047C650(end);

    return true;
}
