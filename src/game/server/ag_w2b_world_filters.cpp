// @decomp-flags /fp:precise
// Server trace filters, toggleable entity state, and edict-notified short setters.

#include <intrin.h>
#include "tier0/platform.h"

namespace AgW2BWorldFilters
{
struct CBaseEntity
{
    void** vftable;             // +0x00
};

struct EdictTable
{
    u8 pad00[0x40];
    s16 m_flags[1];             // +0x40
};

struct CGlobalVarsBase
{
    u8 pad00[0x78];
    EdictTable* m_pEdicts;      // +0x78
};

struct ToggleEnt
{
    void** vftable;             // +0x00
    u8 pad08[0x3b0];
    CBaseEntity* m_pSub;        // +0x3b8
    u8 pad3c0[0x750];
    u8 m_bOn;                   // +0xb10
};

struct ShortNetEnt
{
    u8 pad00[0x58];
    s16 m_nEdict;               // +0x58
    u8 pad5a[0xad6];
    u16 m_nVal;                 // +0xb30
};

struct TraceFilterUse
{
    void** vftable;             // +0x00
    u8 pad08[0x08];
    void* m_p10;                // +0x10
    void* m_p18;                // +0x18
    u32 m_n20;                  // +0x20
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;

    u16 ConvShortA_14046CD60(u64 val);
    u16 ConvShortB_14046CD70(u64 val);
    bool TraceFilterUseCheck_140C412D0(CBaseEntity* ent, void* p10, void* p18, u32 mask, u32 n20);
}

static __forceinline void MarkEdictOr(s16 idx, s16 bit)
{
    _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals_14D4EC368->m_pEdicts->m_flags[idx]), bit);
}

typedef bool (*FnBool)(void*);
typedef void (*FnVoid)(void*);
typedef void (*FnVoidPtr)(void*, void*);
typedef void (*FnVoidInt)(void*, s32);

// @decomp va=0x140d41810 size=62 symbol=CTraceFilterPlayersNPCs_vfunc_1_140D41810 status=cleaned name=CTraceFilterPlayersNPCs::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterPlayersNPCs_vfunc_1_140D41810(void* self, CBaseEntity* ent)
{
    return ent && (reinterpret_cast<FnBool>(ent->vftable[0x2e8 / 8])(ent) || reinterpret_cast<FnBool>(ent->vftable[0x230 / 8])(ent));
}

// @decomp va=0x140e315e0 size=93 symbol=ToggleOrEnableEnt_140E315E0 status=cleaned name=sub_140e315e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ToggleOrEnableEnt_140E315E0(ToggleEnt* self)
{
    if (self->m_bOn != 0)
    {
        reinterpret_cast<FnVoid>(self->vftable[0x898 / 8])(self);
        return;
    }
    u8* pOn = &self->m_bOn;
    reinterpret_cast<FnVoidPtr>(self->vftable[0x8a0 / 8])(self, pOn);
    *pOn = 1;
    if (self->m_pSub)
        reinterpret_cast<FnVoidInt>(self->m_pSub->vftable[0x48 / 8])(self->m_pSub, 0);
}

// @decomp va=0x140ccb6d0 size=95 symbol=SetConvertedShort_140CCB6D0 status=cleaned name=sub_140ccb6d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetConvertedShort_140CCB6D0(ShortNetEnt* self, u64 val)
{
    u16 (*fn)(u64) = ((val & 3u) != 0) ? ConvShortB_14046CD70 : ConvShortA_14046CD60;
    u16 converted = fn(val);
    if (self->m_nVal != converted)
    {
        if (self->m_nEdict != -1)
            MarkEdictOr(self->m_nEdict, 0x200);
        self->m_nVal = converted;
    }
}

// @decomp va=0x140c41390 size=105 symbol=CTraceFilterUse_vfunc_1_140C41390 status=cleaned name=CTraceFilterUse::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterUse_vfunc_1_140C41390(TraceFilterUse* self, CBaseEntity* ent, u32 mask)
{
    if (!ent || reinterpret_cast<FnBool>(ent->vftable[0x370 / 8])(ent))
        return false;
    return TraceFilterUseCheck_140C412D0(ent, self->m_p10, self->m_p18, mask, self->m_n20);
}

} // namespace AgW2BWorldFilters
