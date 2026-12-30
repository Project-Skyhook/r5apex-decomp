#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast

extern "C" void sub_14042C150(const Vector* angles, Vector* forward);
extern "C" void sub_140BF4C00(void* pOwner, Vector* outPos);
extern "C" void sub_140BF4FC0(void* pOwner, Vector* outAngles);
extern "C" float sub_140FB5A90(void* self, void* pTarget);
extern "C" bool sub_140FB7D80(void* self, void* pTarget);
extern "C" bool sub_140FBB040(void* self, void* pTarget);
extern "C" int sub_140FBBCB0(void* self, void* pTarget);
extern "C" float sub_140FBBD50(void* self, void* pTarget);

extern "C" u8 g_Global_14241F1A8[];
extern "C" u8* g_Global_14D4EC368;

struct ServerEntInfo
{
    void* m_pEntity;
    u32 m_serial;
    u32 pad0C;
    u8 pad10[0x20];
};

static inline u8* ResolveServerEntity(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        ServerEntInfo* info = (ServerEntInfo*)(g_Global_14241F1A8 + (u64)(u16)h * 0x30);
        if (info->m_serial == (h >> 16))
            return (u8*)info->m_pEntity;
    }
    return nullptr;
}

static inline bool CheckLockRange(u8* self, u8* pTarget)
{
    float maxRange = *(float*)(self + 0x2344);
    int slot = sub_140FBBCB0(self, pTarget);
    if (slot >= 0 && *(float*)(self + (s64)slot * 4 + 0x138C) <= *(float*)(self + (s64)slot * 4 + 0x136C))
        maxRange = *(float*)(self + 0x2344) + 50.0f;
    if (sub_140FBBD50(self, pTarget) > maxRange)
        return false;
    return true;
}

// Checks whether a server-side smart weapon can acquire or maintain lock on a target entity.
// @decomp va=0x140fb7f50 symbol=Func_140FB7F50 status=cleaned name=WeaponX_CanAutoLock_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Func_140FB7F50(u8* self, u8* pEnt)
{
    typedef u8* (__fastcall* GetTargetFn)(void*);
    typedef bool(__fastcall* BoolFn)(void*);
    typedef Vector* (__fastcall* VecOutFn)(void*, Vector*);

    u8* pAlt = (*(GetTargetFn**)pEnt)[0x488 / 8](pEnt);
    u8* pTarget = pAlt ? pAlt : pEnt;

    bool bFriendly = sub_140FBB040(self, pTarget);
    if (!bFriendly)
    {
        if ((*(BoolFn**)pTarget)[0x5D](pTarget))
        {
            if (self[0x23DC])
                return false;
        }
        else if ((*(BoolFn**)pTarget)[0x230 / 8](pTarget))
        {
            if (self[0x23DD])
                return false;
        }
        else
        {
            if (self[0x23DE])
                return false;
        }
    }

    if (!sub_140FB7D80(self, pTarget))
        return false;

    u8* pOwner = ResolveServerEntity(*(u32*)(self + 0x11F0));
    if ((*(BoolFn**)pTarget)[0x6D](pTarget) && (*(BoolFn**)pOwner)[0x2E8 / 8](pOwner))
    {
        u8* pTargetOwner = ResolveServerEntity(*(u32*)(pTarget + 0x3A0));
        if (pTargetOwner == pOwner)
        {
            u8* pData = *(u8**)(self + 0x15A8);
            if (*(float*)(pData + 0x2AC) + *(float*)(pTarget + 0x1220) > *(float*)(g_Global_14D4EC368 + 0x10))
                goto pass_range;
        }
    }
    if (!CheckLockRange(self, pTarget))
        return false;

pass_range:
    if (!bFriendly || self[0x23DF])
    {
        if (!pOwner || !(*(BoolFn**)pOwner)[0x2E8 / 8](pOwner))
            pOwner = nullptr;

        Vector eyeAngles, forward, eyePos;
        sub_140BF4FC0(pOwner, &eyeAngles);
        sub_14042C150(&eyeAngles, &forward);
        sub_140BF4C00(pOwner, &eyePos);
        Vector* pCenter = (*(VecOutFn**)pTarget)[0x540 / 8](pTarget, &eyeAngles);

        float dx = pCenter->x - eyePos.x;
        float dy = pCenter->y - eyePos.y;
        float dz = pCenter->z - eyePos.z;
        if (0.0f > dx * forward.x + dy * forward.y + dz * forward.z)
            return false;

        float frac = sub_140FB5A90(self, pTarget);
        if (frac >= 1.0f)
            return false;

        float maxFrac = 0.8500000238418579f;
        int slot = sub_140FBBCB0(self, pTarget);
        if (slot >= 0 && *(float*)(self + (s64)slot * 4 + 0x138C) <= *(float*)(self + (s64)slot * 4 + 0x136C))
            maxFrac = 1.0f;
        if (frac > maxFrac)
            return false;
    }
    return true;
}
