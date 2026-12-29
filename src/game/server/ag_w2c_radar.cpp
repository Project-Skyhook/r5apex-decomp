// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Server radar ping entry updater.

#include "tier0/platform.h"
#include <intrin.h>

namespace AgW2CRadar
{

struct Vector
{
    float x, y, z;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime; // +0x10
};

struct CBaseEnt
{
    u8 pad00[0x08];
    s32 m_iHandle;      // +0x08
    u8 pad0C[0x4c];
    s16 m_edict;        // +0x58
    u8 pad5A[0x1d6];
    u32 m_iEFlags;      // +0x230
    u32 m_nNetFlags;    // +0x234
    u8 pad238[0x218];
    Vector m_absOrigin; // +0x450
};

struct RadarEntry
{
    s32 hEnt;      // +0x00
    u32 pad04;     // +0x04
    float f1;      // +0x08
    float expire;  // +0x0c
    u32 pad10;     // +0x10
    s32 type;      // +0x14
    Vector origin; // +0x18
    u32 pad24;     // +0x24
};
static_assert(sizeof(RadarEntry) == 0x28, "RadarEntry size");

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern u8* g_pRadarEntries_14D4ECC58;
    void CalcAbsOrigin_140D00790(CBaseEnt* self);
}

// @decomp va=0x140dbed50 symbol=UpdateRadarPing_140DBED50 status=cleaned name=sub_140dbed50 subsys=server_and_world
// Updates the radar ping entry for an entity unless it is suppressed or a longer ping is active.
extern "C" DECOMP_NOINLINE void UpdateRadarPing_140DBED50(CBaseEnt* self, float f1, float duration, bool force)
{
    if (!g_pRadarEntries_14D4ECC58)
        return;
    RadarEntry* entry = reinterpret_cast<RadarEntry*>(g_pRadarEntries_14D4ECC58) + (self->m_edict + 0x46);
    if (!entry)
        return;
    if (self->m_nNetFlags & 0x8000u)
        return;
    float expire = duration + gpGlobals_14D4EC368->curtime;
    if (!force && entry->expire > expire)
        return;
    if (u8(self->m_iEFlags >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    entry->origin.x = self->m_absOrigin.x;
    entry->origin.y = self->m_absOrigin.y;
    entry->origin.z = self->m_absOrigin.z;
    entry->hEnt = self->m_iHandle;
    _ReadWriteBarrier();
    entry->f1 = f1;
    entry->expire = expire;
    entry->type = 0x4000002;
}

} // namespace AgW2CRadar
