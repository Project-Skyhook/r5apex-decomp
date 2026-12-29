#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// HudAutoText_* deleting destructors and Update implementations
// ---------------------------------------------------------------------------

namespace W13HAT
{

struct IMemAllocHAT
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void  v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void  v4() = 0;
    virtual void  Free(void* pMem) = 0; // +0x28
};

struct HudAutoTextDtorBase
{
    u8    pad_00[0x30];
    void* m_pMemory;  // +0x30
    u64   m_nAlloc;   // +0x38
    s64   m_nGrow;    // +0x40
    u64   m_nCount;   // +0x48
};

struct EntInfo
{
    void* m_pEntity;
    u32   m_SerialNumber;
    u32   m_pad0c;
    EntInfo* m_pPrev;
    EntInfo* m_pNext;
};
static_assert(sizeof(EntInfo) == 0x20, "EntInfo must be 0x20");

struct WeaponEntity
{
    u8          pad_0000[0x08];
    u32         m_hEnt;       // +0x0008
    u8          pad_000c[0x1864];
    const char* m_pszName;    // +0x1870
    const char* m_pszShort;   // +0x1878
};

struct PlayerEntity
{
    u8  pad_0000[0x16dc];
    u32 m_hOffhand0;          // +0x16dc
    u32 m_hOffhand1;          // +0x16e0
    u8  pad_16e4[0x0010];
    u32 m_hWeapons[8];        // +0x16f4
    u8  pad_1714[0x0b2c];
    u8* m_pPlayerFlagsPtr;    // +0x2240
};

struct HudLabelObj
{
    void** vtbl;
    u8     pad_008[0x280];
    void*  m_pTextImage;      // +0x288
    u8     pad_290[0x069];
    u8     m_b2f9;            // +0x2f9
    u8     m_b2fa;            // +0x2fa
    u8     m_b2fb;            // +0x2fb
    u8     m_b2fc;            // +0x2fc

    void InvalidateLayout(bool layoutNow, bool reloadScheme)
    {
        reinterpret_cast<void(*)(HudLabelObj*, bool, bool)>(vtbl[0x240 / 8])(this, layoutNow, reloadScheme);
    }
    void OnTextChanged()
    {
        reinterpret_cast<void(*)(HudLabelObj*)>(vtbl[0x28 / 8])(this);
    }
    u16 SetTextW(const wchar_t* text)
    {
        return reinterpret_cast<u16(*)(HudLabelObj*, const wchar_t*)>(vtbl[0x880 / 8])(this, text);
    }
    u16 SetTextA(const char* text)
    {
        return reinterpret_cast<u16(*)(HudLabelObj*, const char*)>(vtbl[0x888 / 8])(this, text);
    }
    void SetColorOrFlags(u16 v)
    {
        reinterpret_cast<void(*)(HudLabelObj*, u16)>(vtbl[0x800 / 8])(this, v);
    }
};

struct HudAutoTextWeaponObj
{
    u8           pad_00[0x20];
    HudLabelObj* m_pLabel;     // +0x20
    u32          m_hLastWep;   // +0x28
    u32          m_nSlot;      // +0x2c
    u8           m_fmt[0x10];  // +0x30
};

struct ILocalize
{
    void** vtbl;
    const wchar_t* Find(const char* tokenName)
    {
        return reinterpret_cast<const wchar_t*(*)(ILocalize*, const char*)>(vtbl[0x58 / 8])(this, tokenName);
    }
};

} // namespace W13HAT

using namespace W13HAT;

extern "C"
{
    IMemAllocHAT* w13hat_CreateGlobalMemAlloc();
    void w13hat_FreeObj(void* ptr, size_t sz);
    void w13hat_DtorBase(HudAutoTextDtorBase* self);

    extern u32 g_hLocalPlayer_w13hat;
    extern EntInfo g_EntInfoList_w13hat[];
    extern u32 g_nPlayerFlagOffset_w13hat;
    extern ILocalize* g_pLocalize_w13hat;

    WeaponEntity* w13hat_GetActiveWeapon(PlayerEntity* player, u32 slot);
    const char* w13hat_FmtToken(u8* fmtBuf);
    void w13hat_SetTextVarString(void* pTextImg, const char* token, const char** args, int numArgs);
}

static IMemAllocHAT* g_pMemAlloc_w13hat;

template <size_t ObjSize>
static __forceinline HudAutoTextDtorBase* w13hat_ScalarDtor(HudAutoTextDtorBase* __restrict self, u32 flags)
{
    volatile u64* pCount = &self->m_nCount;
    *pCount = 0;
    if (self->m_nGrow >= 0)
    {
        if (self->m_pMemory)
        {
            IMemAllocHAT* pAlloc = g_pMemAlloc_w13hat;
            void* pMem = self->m_pMemory;
            if (!pAlloc)
            {
                pAlloc = w13hat_CreateGlobalMemAlloc();
                g_pMemAlloc_w13hat = pAlloc;
                pMem = self->m_pMemory;
            }
            pAlloc->Free(pMem);
            self->m_pMemory = nullptr;
        }
        self->m_nAlloc = 0;
    }
    w13hat_DtorBase(self);
    if (flags & 1)
        w13hat_FreeObj(self, ObjSize);
    return self;
}

static __forceinline void* ResolveEnt(u32 h)
{
    u32 tmp;
    _addcarry_u32(0, h, 0, &tmp);
    if (tmp == 0xffffffffu)
        return nullptr;
    EntInfo* pInfo = &g_EntInfoList_w13hat[tmp & 0xffffu];
    if (pInfo->m_SerialNumber == (tmp >> 16))
        return pInfo->m_pEntity;
    return nullptr;
}

static __forceinline bool IsTitanPlayer(PlayerEntity* pPlayer)
{
    int flag = *reinterpret_cast<int*>(pPlayer->m_pPlayerFlagsPtr + g_nPlayerFlagOffset_w13hat);
    return ((flag - 1) & 0xfffffffd) == 0;
}

template <size_t NameOffset>
static __forceinline void UpdateActiveWeaponName(HudAutoTextWeaponObj* self)
{
    PlayerEntity* pPlayer = reinterpret_cast<PlayerEntity*>(ResolveEnt(g_hLocalPlayer_w13hat));
    if (!pPlayer)
        return;

    WeaponEntity* pWep = w13hat_GetActiveWeapon(pPlayer, self->m_nSlot);
    if (!pWep)
        pWep = reinterpret_cast<WeaponEntity*>(ResolveEnt(pPlayer->m_hWeapons[self->m_nSlot]));

    WeaponEntity* pLast = reinterpret_cast<WeaponEntity*>(ResolveEnt(self->m_hLastWep));
    if (pLast == pWep)
        return;

    self->m_hLastWep = pWep ? pWep->m_hEnt : 0xffffffffu;
    if (pWep)
    {
        const char* wepName = *reinterpret_cast<const char**>(reinterpret_cast<u8*>(pWep) + NameOffset);
        const char* fmt = w13hat_FmtToken(self->m_fmt);
        HudLabelObj* pLabel = self->m_pLabel;
        w13hat_SetTextVarString(pLabel->m_pTextImage, fmt, &wepName, 1);
        u16 res;
        if (fmt[0] == '#')
            res = pLabel->SetTextW(g_pLocalize_w13hat->Find(fmt));
        else
            res = pLabel->SetTextA(fmt);
        pLabel->SetColorOrFlags(res);
        pLabel->m_b2fa = pLabel->m_b2f9;
        pLabel->m_b2fc = pLabel->m_b2fb;
        pLabel->InvalidateLayout(false, false);
        pLabel->OnTextChanged();
    }
    else
    {
        bool bTitan = IsTitanPlayer(pPlayer);
        HudLabelObj* pLabel = self->m_pLabel;
        const char* token;
        if (bTitan)
        {
            w13hat_SetTextVarString(pLabel->m_pTextImage, "#HudAutoText_TitanNoWeaponName", nullptr, 0);
            token = "#HudAutoText_TitanNoWeaponName";
        }
        else
        {
            w13hat_SetTextVarString(pLabel->m_pTextImage, "#HudAutoText_PilotNoWeaponName", nullptr, 0);
            token = "#HudAutoText_PilotNoWeaponName";
        }
        u16 res = pLabel->SetTextW(g_pLocalize_w13hat->Find(token));
        pLabel->SetColorOrFlags(res);
        pLabel->m_b2fa = pLabel->m_b2f9;
        pLabel->m_b2fc = pLabel->m_b2fb;
        pLabel->InvalidateLayout(false, false);
        pLabel->OnTextChanged();
    }
}

template <size_t OffhandOffset>
static __forceinline void UpdateOffhandWeaponName(HudAutoTextWeaponObj* self, const char* offhandToken)
{
    PlayerEntity* pPlayer = reinterpret_cast<PlayerEntity*>(ResolveEnt(g_hLocalPlayer_w13hat));
    if (!pPlayer)
        return;

    WeaponEntity* pWep = reinterpret_cast<WeaponEntity*>(ResolveEnt(*reinterpret_cast<u32*>(reinterpret_cast<u8*>(pPlayer) + OffhandOffset)));
    WeaponEntity* pLast = reinterpret_cast<WeaponEntity*>(ResolveEnt(self->m_hLastWep));
    if (pLast == pWep)
        return;

    self->m_hLastWep = pWep ? pWep->m_hEnt : 0xffffffffu;
    HudLabelObj* pLabel = self->m_pLabel;
    const char* token;
    if (pWep)
    {
        const char* wepName = pWep->m_pszName;
        w13hat_SetTextVarString(pLabel->m_pTextImage, offhandToken, &wepName, 1);
        token = offhandToken;
    }
    else if (IsTitanPlayer(pPlayer))
    {
        w13hat_SetTextVarString(pLabel->m_pTextImage, "#HudAutoText_TitanNoWeaponName", nullptr, 0);
        token = "#HudAutoText_TitanNoWeaponName";
    }
    else
    {
        w13hat_SetTextVarString(pLabel->m_pTextImage, "#HudAutoText_PilotNoWeaponName", nullptr, 0);
        token = "#HudAutoText_PilotNoWeaponName";
    }
    u16 res = pLabel->SetTextW(g_pLocalize_w13hat->Find(token));
    pLabel->SetColorOrFlags(res);
    pLabel->m_b2fa = pLabel->m_b2f9;
    pLabel->m_b2fc = pLabel->m_b2fb;
    pLabel->InvalidateLayout(false, false);
    pLabel->OnTextChanged();
}

// @decomp va=0x140970e00 symbol=W13HAT_ActiveWeaponName_Dtor status=matched name=HudAutoText_ActiveWeaponName::`vector_deleting_destructor' subsys=hud_and_rui
extern "C" HudAutoTextDtorBase* W13HAT_ActiveWeaponName_Dtor(HudAutoTextDtorBase* __restrict self, u32 flags) { return w13hat_ScalarDtor<0x50>(self, flags); }

// @decomp va=0x140972910 symbol=W13HAT_LocalizedCountTo_Dtor status=matched name=HudAutoText_LocalizedCountTo::`scalar_deleting_destructor' subsys=hud_and_rui
extern "C" HudAutoTextDtorBase* W13HAT_LocalizedCountTo_Dtor(HudAutoTextDtorBase* __restrict self, u32 flags) { return w13hat_ScalarDtor<0x68>(self, flags); }
