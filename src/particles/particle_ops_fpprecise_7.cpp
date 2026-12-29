// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Offhand weapon slot lookup and particle entity speed scale query.
#include "tier0/platform.h"

namespace OffhandAccess
{
struct HandleEntry
{
    void* m_pEnt;
    u32 m_nSerial;
    u8 pad0C[0x24];
};
static_assert(sizeof(HandleEntry) == 0x30, "HandleEntry size");

struct GadgetEnt
{
    u8 pad000[0x16B4];
    u32 m_hOffhand[6];
};

struct ConVar
{
    u8 m_pad00[0x68];
    float m_fValue;
    s32 m_nValue;
};

struct SpeedScaleEnt
{
    u8 m_pad00[0x3C4];
    u32 m_hParent;
    u8 m_pad3C8[0x5B08 - 0x3C8];
    float m_flMult;
    u8 m_pad5B0C[0x5F08 - 0x5B0C];
    u8* m_pDataTable;
    u8 m_pad5F10[0x67C4 - 0x5F10];
    u8 m_bOverride;
};

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" HandleEntry g_EntityList_14241F1A8[];
extern "C" u32 g_nSpeedOffset_142386F60;
extern "C" ConVar* g_pSpeedEnabled_142317FE8;
extern "C" ConVar* g_pSpeedOverride_142318B28;

static FORCEINLINE void* ResolveEnt(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    HandleEntry* e = &g_EntityList_14241F1A8[static_cast<u16>(h)];
    if (e->m_nSerial != (h >> 16))
        return nullptr;
    return e->m_pEnt;
}
} // namespace OffhandAccess

// @decomp va=0x140b54320 symbol=ParticleEnt_GetOffhandWeapon_140B54320 status=cleaned name=GetOffhandWeapon subsys=particles
extern "C" DECOMP_NOINLINE void* ParticleEnt_GetOffhandWeapon_140B54320(OffhandAccess::GadgetEnt* self, s32 idx)
{
    using namespace OffhandAccess;
    if (idx >= 0 && idx <= 5)
    {
        if (static_cast<u32>(idx) < 6u)
            return ResolveEnt(self->m_hOffhand[idx]);
        return nullptr;
    }
    Warning_1408DDB70("GetOffhandWeapon(): Invalid offhand index [%d].  Range is [0, %d]", idx, 5);
    return nullptr;
}

// @decomp va=0x140bf8fd0 symbol=ParticleEnt_GetSpeedScale_140BF8FD0 status=cleaned name=sub_140bf8fd0 subsys=particles
extern "C" DECOMP_NOINLINE float ParticleEnt_GetSpeedScale_140BF8FD0(OffhandAccess::SpeedScaleEnt* self)
{
    using namespace OffhandAccess;
    if (g_pSpeedEnabled_142317FE8->m_nValue != 0)
    {
        u32 h = self->m_hParent;
        if (h != 0xFFFFFFFFu)
        {
            HandleEntry& info = g_EntityList_14241F1A8[static_cast<u16>(h)];
            if (info.m_nSerial == (h >> 16) && info.m_pEnt)
                return 1.0f;
        }
    }
    if (self->m_bOverride)
        return g_pSpeedOverride_142318B28->m_fValue;
    float base = *reinterpret_cast<float*>(self->m_pDataTable + g_nSpeedOffset_142386F60);
    return (base - 1.0f) * self->m_flMult + 1.0f;
}
