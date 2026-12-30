#include "tier0/platform.h"
#include <intrin.h>

namespace ClientPending
{
struct EntHandleEntry
{
    void* m_pEntity;
    s32 m_nSerialNumber;
    u8 m_pad0C[0x14];
};

struct EntitySub
{
    u8 m_pad00[0xDE0];
    u32 m_hTargetDE0;
    u8 m_padDE4[0xED1 - 0xDE4];
    u8 m_nFlagsED1;
};

struct EntityOwner
{
    u8 m_pad00[0x2A44];
    u32 m_hSub2A44;
};

struct EntityVtbl
{
    u8 m_pad00[0x6D8];
    bool (*Apply)(void* self, s32 zero, struct EntityTarget* tgt);
};
struct Entity
{
    EntityVtbl* vtbl;
    s32 m_nEntIdx08;
    u8 m_pad0C[0x394 - 0x0C];
    long m_nFlags394;
    u8 m_pad398[0x764 - 0x398];
    u32 m_nFlags764;
};

struct EntitySub18Vtbl
{
    u8 m_pad00[0x10];
    void (*Notify)(void* self);
};
struct EntitySub18 { EntitySub18Vtbl* vtbl; };

struct EntityTarget
{
    u8 m_pad00[0x18];
    EntitySub18 m_sub18;
    u8 m_pad20[0x764 - 0x20];
    u32 m_nFlags764;
};
extern "C"
{
extern s32 g_nPendingCount_167F50824;
extern u32 g_PendingHandles_1422B65E0[];
extern EntHandleEntry g_EntityList_141F33F58[];
extern EntityTarget* Ent_GetTarget_140609F60(u32* pFlags);
extern EntityOwner* Ent_GetOwner_1407DBCC0(Entity* ent);
extern void Ent_MarkDirty_1406C3880(EntitySub* sub);
}

static FORCEINLINE void* ResolveHandle(const u32& h)
{
    if (h == ~0u)
        return nullptr;
    return g_EntityList_141F33F58[h & 0xffffu].m_nSerialNumber == s32(h >> 16)
        ? g_EntityList_141F33F58[h & 0xffffu].m_pEntity : nullptr;
}

// @decomp va=0x14061bfc0 symbol=DrainPending_14061BFC0 status=cleaned name=DrainPending subsys=client_entities
extern "C" DECOMP_NOINLINE void DrainPending_14061BFC0()
{
    if (g_nPendingCount_167F50824 > 0x40)
        g_nPendingCount_167F50824 = 0x40;
    for (s32 i = 0; i < g_nPendingCount_167F50824; ++i)
    {
        Entity* ent = static_cast<Entity*>(ResolveHandle(g_PendingHandles_1422B65E0[i]));
        if (!ent)
            continue;
        ent->m_nFlags764 |= 1;
        EntityTarget* tgt = Ent_GetTarget_140609F60(&ent->m_nFlags764);
        if (!tgt)
            continue;
        tgt->m_nFlags764 |= 1;
        if (_bittest(&ent->m_nFlags394, 18))
        {
            EntityOwner* owner = Ent_GetOwner_1407DBCC0(ent);
            if (owner)
            {
                // An owner in this queue must have a live child handle.
                EntitySub* sub = static_cast<EntitySub*>(ResolveHandle(owner->m_hSub2A44));
                if (ResolveHandle(sub->m_hTargetDE0) == tgt)
                {
                    sub->m_hTargetDE0 = ent->m_nEntIdx08;
                    sub->m_nFlagsED1 |= 1;
                    Ent_MarkDirty_1406C3880(sub);
                }
            }
        }
        if (ent->vtbl->Apply(ent, 0, tgt))
            tgt->m_sub18.vtbl->Notify(&tgt->m_sub18);
    }
    g_nPendingCount_167F50824 = 0;
}
}
