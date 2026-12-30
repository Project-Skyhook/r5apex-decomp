#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast

extern "C" void sub_14042C150(const Vector* angles, Vector* forward);
extern "C" void sub_140869640(void* pOwner, Vector* outPos);
extern "C" void sub_1408697B0(void* pOwner, Vector* outAngles);
extern "C" float sub_1409F30A0(void* self, void* pTarget);
extern "C" bool sub_1409F4E60(void* self, void* pTarget);
extern "C" bool sub_1409F8560(void* self, void* pTarget);
extern "C" int sub_1409F8F80(void* self, void* pTarget);
extern "C" float sub_1409F9020(void* self, void* pTarget);

extern "C" u8* g_Global_14171F448;
extern "C" u8 g_Global_141F33F58[];

struct EntInfoRaw
{
    void* m_pEntity;
    u32 m_serial;
    u32 pad0C;
    u8 pad10[0x10];
};

static inline u8* ResolveClientEntity(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfoRaw* info = (EntInfoRaw*)(g_Global_141F33F58 + ((u64)(u16)h << 5));
    return (info->m_serial == (h >> 16)) ? (u8*)info->m_pEntity : nullptr;
}

static inline bool CheckLockRange(u8* self, u8* pTarget)
{
    float maxRange = *(float*)(self + 0x23D4);
    int slot = sub_1409F8F80(self, pTarget);
    if (slot >= 0 && *(float*)(self + (s64)slot * 4 + 0x149C) <= *(float*)(self + (s64)slot * 4 + 0x147C))
        maxRange = *(float*)(self + 0x23D4) + 50.0f;
    if (sub_1409F9020(self, pTarget) > maxRange)
        return false;
    return true;
}

// Checks whether a client-side smart weapon can acquire or maintain lock on a target entity.
// @decomp va=0x1409f5060 symbol=Func_1409F5060 status=cleaned name=WeaponX_CanAutoLock_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Func_1409F5060(u8* self, u8* pEnt)
{
    typedef u8* (__fastcall* GetTargetFn)(void*);
    typedef bool(__fastcall* BoolFn)(void*);
    typedef void* (__fastcall* PtrFn)(void*);
    typedef Vector* (__fastcall* VecOutFn)(void*, Vector*);

    u8* pAlt = (*(GetTargetFn**)pEnt)[0x3B8 / 8](pEnt);
    u8* pTarget = pAlt ? pAlt : pEnt;

    bool bFriendly = sub_1409F8560(self, pTarget);
    if (!bFriendly)
    {
        if ((*(BoolFn**)pTarget)[0x97](pTarget))
        {
            if (self[0x246C])
                return false;
        }
        else if ((*(BoolFn**)pTarget)[0x598 / 8](pTarget))
        {
            if (self[0x246D])
                return false;
        }
        else
        {
            if (self[0x246E])
                return false;
        }
    }

    if (!sub_1409F4E60(self, pTarget))
        return false;

    u8* pOwner = ResolveClientEntity(*(u32*)(self + 0x1300));
    if ((*(BoolFn**)pTarget)[0xC4](pTarget) && (*(BoolFn**)pOwner)[0x4B8 / 8](pOwner))
    {
        u8* pTargetOwner = ResolveClientEntity(*(u32*)(pTarget + 0x43C));
        if (pTargetOwner == pOwner)
        {
            u8* pData = *(u8**)(self + 0x16B8);
            if (*(float*)(pData + 0x2AC) + *(float*)(pTarget + 0x1324) > *(float*)(g_Global_14171F448 + 0x10))
                goto pass_range;
        }
    }
    if (!CheckLockRange(self, pTarget))
        return false;

pass_range:
    if (!bFriendly || self[0x246F])
    {
        void* pViewEnt = pOwner ? (*(PtrFn**)pOwner)[0x550 / 8](pOwner) : nullptr;
        Vector eyeAngles, forward, targetPos;
        sub_1408697B0(pViewEnt, &eyeAngles);
        sub_14042C150(&eyeAngles, &forward);
        sub_140869640(pViewEnt, &eyeAngles);
        Vector* pCenter = (*(VecOutFn**)pTarget)[0x270 / 8](pTarget, &targetPos);

        float dx = pCenter->x - eyeAngles.x;
        float dy = pCenter->y - eyeAngles.y;
        float dz = pCenter->z - eyeAngles.z;
        if (0.0f > dx * forward.x + dy * forward.y + dz * forward.z)
            return false;

        float frac = sub_1409F30A0(self, pTarget);
        if (frac >= 1.0f)
            return false;

        float maxFrac = 0.8500000238418579f;
        int slot = sub_1409F8F80(self, pTarget);
        if (slot >= 0 && *(float*)(self + (s64)slot * 4 + 0x149C) <= *(float*)(self + (s64)slot * 4 + 0x147C))
            maxFrac = 1.0f;
        if (frac > maxFrac)
            return false;
    }
    return true;
}
