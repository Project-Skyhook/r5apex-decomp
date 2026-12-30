#include "tier0/platform.h"

namespace
{
struct IModelInfo
{
    void* vtbl;

    FORCEINLINE u8* GetStudioHdr(void* model)
    {
        using Fn = u8* (*)(IModelInfo*, void*);
        return (*reinterpret_cast<Fn**>(this))[248 / 8](this, model);
    }
};
}

extern "C" IModelInfo* g_pModelInfo_14D413E20;

extern "C" s32 C_BaseEntity_GetEffectiveTeamField0(u32* victim);
extern "C" s32 C_BaseEntity_GetEffectiveTeamField1(u32* victim);

// @decomp va=0x1409c8040 size=329 symbol=ClientIsCriticalHit_1409C8040 status=cleaned name=ClientIsCriticalHit subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientIsCriticalHit_1409C8040(u32* attacker, u32* victim, s32 hitgroup, s32 damageType, u8 flags)
{
    if (!attacker || !victim || damageType <= 1 || (flags & 0x20))
        return false;

    using BoolFn = bool (*)(u32*);
    using PtrFn = u8* (*)(u32*);

    if (!(*reinterpret_cast<BoolFn**>(attacker))[0x4b8 / 8](attacker))
        return false;
    if (attacker == victim)
        return false;
    if (u8(victim[0x394 / 4] >> 11) & 1)
        return false;

    if ((*reinterpret_cast<BoolFn**>(victim))[0x4c0 / 8](victim))
    {
        u8* sub = (*reinterpret_cast<PtrFn**>(victim))[0x3b0 / 8](victim);
        if (sub && (u8(*reinterpret_cast<u32*>(sub + 0x394) >> 11) & 1))
            return false;
    }

    if (C_BaseEntity_GetEffectiveTeamField1(victim) > 0 && C_BaseEntity_GetEffectiveTeamField0(victim) > 0)
        return false;
    if (hitgroup < 0)
        return false;

    u32* renderable = victim + 4;
    void* model = (*reinterpret_cast<PtrFn**>(renderable))[0x58 / 8](renderable);
    if (!model)
        return false;
    u8* studio = g_pModelInfo_14D413E20->GetStudioHdr(model);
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
