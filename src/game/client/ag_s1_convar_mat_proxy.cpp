// CConVarMaterialProxy::Init and OnBind.
#include "tier0/platform.h"

namespace ConVarMaterialProxy
{
struct KeyValues;

struct ConVar
{
    u8 m_pad00[0x68];
    float m_flValue;     // +0x68
    s32 m_nValue;        // +0x6c
};

struct ConVarRef
{
    void* m_pParent;     // +0x00
    ConVar* m_pConVar;   // +0x08
};

struct IMaterialVtbl
{
    u8 m_pad00[0x148];
    void (*SetMaterialVarFlag)(void* self, s32 flag, bool on);
    u8 m_pad150[0x1d0];
    s16 (*FindVar)(void* self, const char* name, void* outFound, s32 defaultType, s32 flag, void* outResult);
    u8 m_pad328[0x88];
    void (*SetVarInt)(void* self, u32 varIndex, s32 val);
    void (*SetVarFloat)(void* self, u32 varIndex, float val);
    void* m_pad3c0;
    void (*SetVarVec2)(void* self, u32 varIndex, float x, float y);
    void* m_pad3d0;
    void (*SetVarVec3)(void* self, u32 varIndex, float x, float y, float z);
    void* m_pad3e0;
    void (*SetVarVec4)(void* self, u32 varIndex, float x, float y, float z, float w);
};

struct IMaterial
{
    IMaterialVtbl* vtbl;
};

struct CConVarMaterialProxy
{
    void* vtbl;              // +0x00
    IMaterial* m_pMaterial;  // +0x08
    u16 m_nResultVar;        // +0x10
    u16 m_pad12;
    s32 m_nResultType;       // +0x14
    ConVarRef m_ConVar;      // +0x18
};

struct VarInfo
{
    s32 a, b, c, d, e;
};

extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* key, const char* defaultValue);
extern "C" s32 V_stricmp_140466D30(const char* a, const char* b);
extern "C" void InitConVarRef_140925080(ConVarRef* ref, const char* name);
extern "C" void* g_InvalidConVar_1423323C0;
extern "C" s32 g_nSplitScreenSlot_14D4DCF8C;
} // namespace ConVarMaterialProxy

using namespace ConVarMaterialProxy;

// @decomp va=0x1405d7140 symbol=ConVarMaterialProxy_Init_1405D7140 status=cleaned name=CConVarMaterialProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool ConVarMaterialProxy_Init_1405D7140(CConVarMaterialProxy* self, IMaterial* mat, KeyValues* kv)
{
    const char* varName = KV_GetString_140474AE0(kv, "resultVar", "");
    if (!varName)
        return false;

    VarInfo info;
    info.a = 0;
    info.b = 1;
    info.c = 2;
    info.d = 3;
    info.e = 4;
    s16 varIndex = mat->vtbl->FindVar(mat, varName, &info, 5, 0, &self->m_nResultType);
    self->m_nResultVar = static_cast<u16>(varIndex);
    if (varIndex == -1)
        return false;

    if (V_stricmp_140466D30(varName, "$alpha") == 0)
        mat->vtbl->SetMaterialVarFlag(mat, 8, true);

    const char* convarName = KV_GetString_140474AE0(kv, "convar", "");
    if (!convarName)
        return false;

    InitConVarRef_140925080(&self->m_ConVar, convarName);
    if (self->m_ConVar.m_pParent == &g_InvalidConVar_1423323C0)
        return false;

    self->m_pMaterial = mat;
    return true;
}

// @decomp va=0x1405d7250 symbol=ConVarMaterialProxy_OnBind_1405D7250 status=cleaned name=CConVarMaterialProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void ConVarMaterialProxy_OnBind_1405D7250(CConVarMaterialProxy* self)
{
    switch (self->m_nResultType)
    {
    case 0:
    {
        ConVar* cv = (&self->m_ConVar.m_pConVar)[static_cast<s64>(g_nSplitScreenSlot_14D4DCF8C) * 2];
        self->m_pMaterial->vtbl->SetVarInt(self->m_pMaterial, self->m_nResultVar, cv->m_nValue);
        break;
    }
    case 1:
    {
        ConVar* cv = (&self->m_ConVar.m_pConVar)[static_cast<s64>(g_nSplitScreenSlot_14D4DCF8C) * 2];
        self->m_pMaterial->vtbl->SetVarFloat(self->m_pMaterial, self->m_nResultVar, cv->m_flValue);
        break;
    }
    case 2:
    {
        ConVar* cv = (&self->m_ConVar.m_pConVar)[static_cast<s64>(g_nSplitScreenSlot_14D4DCF8C) * 2];
        float v = cv->m_flValue;
        self->m_pMaterial->vtbl->SetVarVec2(self->m_pMaterial, self->m_nResultVar, v, v);
        break;
    }
    case 3:
    {
        ConVar* cv = (&self->m_ConVar.m_pConVar)[static_cast<s64>(g_nSplitScreenSlot_14D4DCF8C) * 2];
        float v = cv->m_flValue;
        self->m_pMaterial->vtbl->SetVarVec3(self->m_pMaterial, self->m_nResultVar, v, v, v);
        break;
    }
    case 4:
    {
        ConVar* cv = (&self->m_ConVar.m_pConVar)[static_cast<s64>(g_nSplitScreenSlot_14D4DCF8C) * 2];
        float v = cv->m_flValue;
        self->m_pMaterial->vtbl->SetVarVec4(self->m_pMaterial, self->m_nResultVar, v, v, v, v);
        break;
    }
    }
}
