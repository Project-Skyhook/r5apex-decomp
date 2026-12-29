// Client entity exact-matched zero-call helpers: fade cleanup, handle guards,
// intrusive active-list insertion/toggle, flag clearing, and convar toggle save.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntInfo_h1
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8 pad10[0x10];
};

struct FadeEntry_h1
{
    u8 pad00[0x14];
    u32 m_nFlags;
};

struct ViewEffects_h1
{
    u8 pad00[0x10];
    FadeEntry_h1* m_pFades;
    u8 pad18[0x10];
    s32 m_nCount;
};

struct ActiveEnt_h1
{
    u8 pad00[0x3E0];
    u32 m_nState;
    u8 pad3E4[0x594];
    ActiveEnt_h1* m_pNext;
    ActiveEnt_h1* m_pPrev;
    u32 m_nSavedState;
    u8 m_bFlag98C;
    u8 m_bFlag98D;
};

struct FlagObj_h1
{
    u8 pad00[0x6C];
    s32 m_nVal;
};

struct InnerState_822_h1
{
    u8 pad00[0x1A80];
    u8 m_b1A80;
    u8 pad1A81[0xD94];
    bool m_b2815;
    u8 pad2816[0xAB4];
    u8 m_b32CA;
    u8 pad32CB[0x08];
    u8 m_b32D3;
};

struct OuterState_822_h1
{
    u8 pad00[0x08];
    InnerState_822_h1* m_pInner;
};

struct ConVar_789_h1
{
    void (**vtbl)(...);
    u8 pad08[0x64];
    s32 m_nVal;
};

extern "C" {
    extern EntInfo_h1 g_EntList_h1[];
    extern ActiveEnt_h1* g_pActiveHead_h1;
    extern FlagObj_h1* g_pFlag_h1;
    extern ConVar_789_h1* g_pCvar_789_h1;
    extern void* g_pEngine_789_h1;
    void sub_140782370(void* p);
}

static __forceinline u8* ResolveHandle_h1(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfo_h1* info = &g_EntList_h1[h & 0xFFFFu];
    if (info->m_nSerial == static_cast<s32>(h >> 16))
        return info->m_pEntity;
    return nullptr;
}

static __forceinline void LinkActive_h1(ActiveEnt_h1* self)
{
    if (!self->m_pNext && !self->m_pPrev && g_pActiveHead_h1 != self)
    {
        if (g_pActiveHead_h1)
            g_pActiveHead_h1->m_pPrev = self;
        self->m_pNext = g_pActiveHead_h1;
        g_pActiveHead_h1 = self;
        self->m_nSavedState = self->m_nState;
    }
}
} // namespace

// @decomp va=0x140770b40 size=113 status=cleaned symbol=CViewEffects_ClearPermanentFades
extern "C" DECOMP_NOINLINE void CViewEffects_ClearPermanentFades(ViewEffects_h1* self)
{
    for (s32 i = self->m_nCount - 1; i >= 0; --i)
    {
        if (self->m_pFades[i].m_nFlags & 8u)
        {
            if (self->m_nCount > 0)
            {
                s32 last = self->m_nCount - 1;
                if (i != last)
                    self->m_pFades[i] = self->m_pFades[last];
                --self->m_nCount;
            }
        }
    }
}

// @decomp va=0x14086d110 size=70 status=cleaned symbol=GetSubEntIfActive_86d110
extern "C" DECOMP_NOINLINE u8* GetSubEntIfActive_86d110(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x27D4);
    if (ResolveHandle_h1(h) && self[0x2800])
        return ResolveHandle_h1(h);
    return nullptr;
}

// @decomp va=0x1406239b0 size=85 status=cleaned symbol=EnableActiveList_6239b0
extern "C" DECOMP_NOINLINE void EnableActiveList_6239b0(ActiveEnt_h1* self)
{
    self->m_bFlag98D = 1;
    _ReadWriteBarrier();
    LinkActive_h1(self);
}

// @decomp va=0x140623a30 size=110 status=cleaned symbol=ToggleActiveList_623a30
extern "C" DECOMP_NOINLINE void ToggleActiveList_623a30(ActiveEnt_h1* self, bool enable)
{
    if (enable)
    {
        self->m_bFlag98C = 1;
        _ReadWriteBarrier();
        LinkActive_h1(self);
    }
    else
    {
        self->m_bFlag98C = 0;
        if (!self->m_bFlag98D)
            sub_140782370(self);
    }
}

// @decomp va=0x1408220c0 size=68 status=cleaned symbol=ClearFlags_8220c0
extern "C" DECOMP_NOINLINE void ClearFlags_8220c0(OuterState_822_h1* self)
{
    InnerState_822_h1* p = self->m_pInner;
    if (!p->m_b2815)
        return;
    p->m_b2815 = false;
    _ReadWriteBarrier();
    if (p->m_b32CA)
    {
        p->m_b32CA = 0;
        p->m_b32D3 = 1;
    }
    if (g_pFlag_h1->m_nVal)
        self->m_pInner->m_b1A80 = 0;
}

// @decomp va=0x140789520 size=70 status=cleaned symbol=SetCvarAndSave_789520
extern "C" DECOMP_NOINLINE void SetCvarAndSave_789520(bool val)
{
    ConVar_789_h1* cv = g_pCvar_789_h1;
    bool cur = cv->m_nVal != 0;
    if (val != cur)
    {
        using FnSet = void (*)(void*, s32);
        reinterpret_cast<FnSet>(cv->vtbl[0x80 / 8])(cv, val ? 1 : 0);
        using FnCmd = void (*)(void*, const char*);
        reinterpret_cast<FnCmd>((*reinterpret_cast<void***>(g_pEngine_789_h1))[0xB8 / 8])(g_pEngine_789_h1, "savePlayerConfig");
    }
}
