#include <intrin.h>
#include "tier0/platform.h"

extern "C" void SetNextThink_140B5CEC0(u8* entity, float nextThink, const char* context);
extern "C" void sub_140B72A90(u8* pCollision, u32 solidFlags);
extern "C" u8* sub_140FEAFF0(u8* pList, u32 idx, void* a2, void* a3, void* z0, bool z1, bool z2);
extern "C" void sub_14101E370(u8* pEnt, void* a1, u64 a2);

extern "C" void SetWeaponCollision_14101F1D0(u8* weapon);
extern "C" u8 g_Global_14241F1A8[];
extern "C" u8* g_Global_14D4EC368;

static inline u8* ResolveServerEntity(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    const u64 idx = _mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<u16>(h)));
    u64 off = (idx + idx * 2) * 16;
    return (*(u32*)(g_Global_14241F1A8 + off + 8) == (h >> 16)) ? *(u8**)(g_Global_14241F1A8 + off) : nullptr;
}

static inline u8* ResolvePlayer(u32 h)
{
    typedef bool(__fastcall* BoolFn)(void*);
    u8* pEnt = ResolveServerEntity(h);
    if (pEnt && (*(BoolFn**)pEnt)[0x2E8 / 8](pEnt))
        return pEnt;
    return nullptr;
}

static inline void SetEntityHandle(u32* out, u8* pEnt)
{
    u32 h = 0xFFFFFFFFu;
    if (pEnt)
        h = *(u32*)(pEnt + 8);
    *out = h;
}

static inline u32 ClampAmmoU(u32 cur, int maxVal)
{
    u32 m = (maxVal > 0) ? (u32)maxVal : 0u;
    return (cur < m) ? cur : m;
}

static inline void SetNetDirty(u8* pEnt)
{
    s16 entIdx = *(s16*)(pEnt + 0x58);
    if (entIdx != -1)
    {
        short* pFlags = (short*)(*(u8**)(g_Global_14D4EC368 + 0x78) + (s64)entIdx * 2 + 0x40);
        _InterlockedOr16(pFlags, 0x200);
    }
}

// @decomp va=0x14101efa0 size=554 symbol=ThrowWeapon_14101EFA0 status=cleaned name=CWeaponX_ThrowWeapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* ThrowWeapon_14101EFA0(u8* self, void* a1, void* a2, void* a3, u64 a4)
{
    typedef u8* (__fastcall* PtrFn)(void*);
    typedef bool(__fastcall* BoolFn)(void*);

    u8* pSpawned = sub_140FEAFF0(self + 0x15B0, *(u32*)(self + 0x157C), a1, a2, nullptr, false, false);
    if (!pSpawned)
        return nullptr;

    if (self[0x1239] != 1)
    {
        SetNetDirty(self);
        self[0x1239] = 1;
    }

    u8* pEnt = (*(PtrFn**)pSpawned)[0x250 / 8](pSpawned);
    sub_14101E370(pEnt, a3, a4);

    if (pEnt[0x308] == 7)
    {
        u8* pCol = pEnt + 0x328;
        sub_140B72A90(pCol, *(u32*)(pCol + 0x28) & 0xFFFFFFF7u);
        if (*(u32*)(pEnt + 0x3A4) != 14)
        {
            SetNetDirty(pEnt);
            *(u32*)(pEnt + 0x3A4) = 14;
        }
        u8* pOwner = ResolvePlayer(*(u32*)(self + 0x11F0));
        SetEntityHandle((u32*)(pEnt + 0x29E0), pOwner);
        *reinterpret_cast<void (**)(u8*)>(pEnt + 0x38) = SetWeaponCollision_14101F1D0;
        SetNextThink_140B5CEC0(pEnt, *(float*)(g_Global_14D4EC368 + 0x28) + 2.0f, nullptr);
    }

    int mc = *(int*)(pEnt + 0x1AC8);
    u32 lim = (mc <= 0) ? 0u : (u32)mc;
    u32 sc = *(u32*)(self + 0x1224);
    u32 clip = (sc < lim) ? sc : lim;
    if (*(u32*)(pEnt + 0x1224) != clip)
    {
        SetNetDirty(pEnt);
        *(u32*)(pEnt + 0x1224) = clip;
    }

    u32 stock = ClampAmmoU(*(u32*)(self + 0x1228), *(int*)(pEnt + 0x1ACC));
    if (*(u32*)(pEnt + 0x1228) != stock)
    {
        SetNetDirty(pEnt);
        *(u32*)(pEnt + 0x1228) = stock;
    }

    return pEnt;
}
