#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    void** methods;
    FORCEINLINE bool IsPlayer()
    {
        return reinterpret_cast<bool (*)(Entity*)>(methods[0x2e8 / 8])(this);
    }
    FORCEINLINE Entity* GetSource()
    {
        return reinterpret_cast<Entity* (*)(Entity*)>(methods[0x248 / 8])(this);
    }
};

struct EntInfo
{
    Entity* m_pEntity;
    u32 m_SerialNumber;
    u32 pad;
    u8 rest[0x20];
};

extern "C" EntInfo g_EntList_14241F1A8[];
extern "C" u8 g_bOverridePlayer_14D4EBF4D;

static inline Entity* ResolveEHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfo* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
    return (info->m_SerialNumber == (h >> 16)) ? info->m_pEntity : nullptr;
}
}

// @decomp va=0x140cbf6e0 symbol=Entity_GetAttackerPlayerIndex_140CBF6E0 status=cleaned name=GetAttackerPlayerIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Entity_GetAttackerPlayerIndex_140CBF6E0(void* self, u8* dmg, void* out, s32* outIdx)
{
    using GetAttacker = Entity* (*)(u8*);
    Entity* attacker = reinterpret_cast<GetAttacker>((*reinterpret_cast<void***>(dmg))[0x180 / 8])(dmg);
    if (g_bOverridePlayer_14D4EBF4D)
        return out;
    if (!attacker || !attacker->IsPlayer())
    {
        Entity* source = attacker->GetSource();
        if (source)
        {
            Entity* owner = ResolveEHandle(*reinterpret_cast<u32*>(reinterpret_cast<byte*>(source) + 0x11f0));
            if (owner && owner->IsPlayer())
            {
                attacker = owner;
                goto found;
            }
        }
        attacker = ResolveEHandle(*reinterpret_cast<u32*>(reinterpret_cast<byte*>(attacker) + 0x3a0));
        if (!attacker || !attacker->IsPlayer())
            return nullptr;
    }
found:
    byte* ent = reinterpret_cast<byte*>(attacker);
    if (!ent[0x6106])
        return nullptr;
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    *outIdx = edict != -1 ? edict : 0;
    return out;
}
