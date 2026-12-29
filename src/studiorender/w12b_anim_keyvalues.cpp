// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace AnimKeyValues
{

struct DataMap
{
    void*    m_pDataDesc;       // +0x00
    s32      m_nDataNumFields;  // +0x08
    u8       pad0C[0x1C];
    DataMap* m_pBaseMap;        // +0x28
};

struct Vec3
{
    f32 x, y, z;
};

struct EntityBase
{
    void* m_pVtbl;                  // +0x00
    u8    pad08[0x48];
    u8    m_clrRenderR;             // +0x50
    u8    m_clrRenderG;             // +0x51
    u8    m_clrRenderB;             // +0x52
    u8    m_clrRenderA;             // +0x53
    u8    m_nIntensity;             // +0x54
    u8    pad55[0x397];
    u32   m_fEffects;               // +0x3EC
    u8    pad3F0[0x240];
    char  m_szScriptName[0x40];     // +0x630
    char  m_szInstanceName[0x40];   // +0x670
};

extern "C" s32    Q_stricmp_140466D30(const char* a, const char* b);
extern "C" s32    Q_snprintf_14047CBE0(char* dst, s64 size, const char* fmt, ...);
extern "C" double atof_1411B2F0C(const char* s);
extern "C" bool   GetDataMapKeyValue_140885150(
    void* self, void* desc, s32 count, const char* key, char* buf, s32 maxLen);

FORCEINLINE Vec3* GetAbsAngles(EntityBase* e)
{
    using Fn = Vec3* (*)(EntityBase*);
    return (*reinterpret_cast<Fn**>(e))[0x48 / 8](e);
}

FORCEINLINE Vec3* GetAbsOrigin(EntityBase* e)
{
    using Fn = Vec3* (*)(EntityBase*);
    return (*reinterpret_cast<Fn**>(e))[0x40 / 8](e);
}

FORCEINLINE DataMap* GetPredDescMap(EntityBase* e)
{
    using Fn = DataMap* (*)(EntityBase*);
    return (*reinterpret_cast<Fn**>(e))[0x60 / 8](e);
}

} // namespace AnimKeyValues

// Queries common entity keyvalues (rendercolor, intensity, renderamt, disableshadows,
// angles, origin, script_name, instance_name), falling back to the entity's datamap chain.
// @decomp va=0x1407d65c0 symbol=C_BaseEntity_GetKeyValue status=cleaned name=C_BaseEntity::GetKeyValue subsys=animation
extern "C" bool C_BaseEntity_GetKeyValue(
    AnimKeyValues::EntityBase* self, const char* szKeyName, char* szValue, s32 iMaxLen)
{
    using namespace AnimKeyValues;
    if (Q_stricmp_140466D30(szKeyName, "rendercolor") == 0 ||
        Q_stricmp_140466D30(szKeyName, "rendercolor32") == 0)
    {
        Q_snprintf_14047CBE0(szValue, iMaxLen, "%d %d %d %d",
            self->m_clrRenderR, self->m_clrRenderG, self->m_clrRenderB, self->m_clrRenderA);
        return true;
    }

    if (Q_stricmp_140466D30(szKeyName, "intensity") == 0)
    {
        atof_1411B2F0C(szValue);
        Q_snprintf_14047CBE0(szValue, iMaxLen, "%f",
            (static_cast<f32>(self->m_nIntensity) / 255.0f) * 20.0f);
        return true;
    }

    if (Q_stricmp_140466D30(szKeyName, "renderamt") == 0)
    {
        Q_snprintf_14047CBE0(szValue, iMaxLen, "%d", self->m_clrRenderA);
        return true;
    }

    if (Q_stricmp_140466D30(szKeyName, "disableshadows") == 0)
    {
        Q_snprintf_14047CBE0(szValue, iMaxLen, "%d", (self->m_fEffects >> 4) & 1);
        return true;
    }

    if (Q_stricmp_140466D30(szKeyName, "angles") == 0)
    {
        Vec3 ang = *GetAbsAngles(self);
        Q_snprintf_14047CBE0(szValue, iMaxLen, "%f %f %f", ang.x, ang.y, ang.z);
        return true;
    }

    if (Q_stricmp_140466D30(szKeyName, "origin") == 0)
    {
        Vec3 org = *GetAbsOrigin(self);
        Q_snprintf_14047CBE0(szValue, iMaxLen, "%f %f %f", org.x, org.y, org.z);
        return true;
    }

    if (Q_stricmp_140466D30(szKeyName, "script_name") == 0)
    {
        Q_snprintf_14047CBE0(szValue, iMaxLen, "%s", self->m_szScriptName);
        return true;
    }

    if (Q_stricmp_140466D30(szKeyName, "instance_name") == 0)
    {
        Q_snprintf_14047CBE0(szValue, iMaxLen, "%s", self->m_szInstanceName);
        return true;
    }

    for (DataMap* dmap = GetPredDescMap(self); dmap != nullptr; dmap = dmap->m_pBaseMap)
    {
        if (GetDataMapKeyValue_140885150(
                self, dmap->m_pDataDesc, dmap->m_nDataNumFields, szKeyName, szValue, iMaxLen))
            return true;
    }
    return false;
}
