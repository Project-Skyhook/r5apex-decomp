#include "tier0/platform.h"

struct IModelInfo
{
    void* vtbl;

    FORCEINLINE void* GetModel(s32 modelIndex)
    {
        using Fn = void* (*)(IModelInfo*, s32);
        return (*reinterpret_cast<Fn**>(this))[8 / 8](this, modelIndex);
    }

    FORCEINLINE u8* GetStudioHdr(void* model)
    {
        using Fn = u8* (*)(IModelInfo*, void*);
        return (*reinterpret_cast<Fn**>(this))[248 / 8](this, model);
    }
};

extern "C" IModelInfo* g_pModelInfo_14D4EC360;

extern "C" s32 CBaseEntity_GetFieldAB8(u32* victim);
extern "C" s32 CBaseEntity_GetFieldABC(u32* victim);

// @decomp va=0x140f924a0 size=343 symbol=IsCriticalHit_Impl_140F924A0 status=cleaned name=IsCriticalHit_Impl subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool IsCriticalHit_Impl_140F924A0(u32* attacker, u32* victim, s32 hitgroup, s32 damageType, u8 flags)
{
    if (!attacker || !victim || damageType <= 1 || (flags & 0x20))
        return false;

    using BoolFn = bool (*)(u32*);
    using PtrFn = u8* (*)(u32*);

    if (!(*reinterpret_cast<BoolFn**>(attacker))[744 / 8](attacker))
        return false;
    if (attacker == victim)
        return false;
    if (u8(victim[54] >> 11) & 1)
        return false;

    if ((*reinterpret_cast<BoolFn**>(victim))[752 / 8](victim))
    {
        u8* sub = (*reinterpret_cast<PtrFn**>(victim))[1152 / 8](victim);
        if (sub && (u8(*reinterpret_cast<u32*>(sub + 216) >> 11) & 1))
            return false;
    }

    if (CBaseEntity_GetFieldABC(victim) > 0 && CBaseEntity_GetFieldAB8(victim) > 0)
        return false;
    if (hitgroup < 0)
        return false;

    void* model = g_pModelInfo_14D4EC360->GetModel(*reinterpret_cast<s16*>(reinterpret_cast<u8*>(victim) + 222));
    if (!model)
        return false;
    u8* studio = g_pModelInfo_14D4EC360->GetStudioHdr(model);
    if (!studio)
        return false;

    s32 numSets = *reinterpret_cast<s32*>(studio + 176);
    if (numSets <= 0)
        return false;

    s64 i = 0;
    s32* setPtr = reinterpret_cast<s32*>(studio + 8 + *reinterpret_cast<s32*>(studio + 180));
    s64 limit = numSets;
    while (setPtr[-1] <= hitgroup || (reinterpret_cast<u8*>(&setPtr[11LL * hitgroup + 7])[static_cast<s64>(setPtr[0])] & 1) == 0)
    {
        ++i;
        setPtr += 3;
        if (i >= limit)
            return false;
    }
    return true;
}
