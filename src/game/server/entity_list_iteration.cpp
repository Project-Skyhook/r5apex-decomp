#include "entity_list_iteration.h"

using namespace ServerEntityIteration;

// @decomp va=0x140d37120 size=74 symbol=Ent_GetNextEntity_140D37120 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Ent_GetNextEntity_140D37120(u8* self, u8* startEnt)
{
    CEntInfo48* info;
    if (!startEnt)
    {
        info = g_pFirstEnt_14271F1A8;
        if (info)
            return info->m_pEntity;
    }
    else
    {
        auto* cur = SlotFor(startEnt);
        if (cur)
        {
            info = cur->m_pNext;
            if (info)
                return info->m_pEntity;
        }
    }
    return nullptr;
}

extern "C" u8* Cast_14119FA5C(u8*, int, const void*, const void*, int);
extern "C" const u8 g_BaseEntity_142895798[];
extern "C" const u8 g_BaseProp_142895EF8[];

// @decomp va=0x140df06f0 size=177 symbol=TogglePropDebug_140DF06F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void TogglePropDebug_140DF06F0()
{
    auto* info = g_pFirstEnt_14271F1A8;
    auto* entity = info ? info->m_pEntity : nullptr;
    while (entity)
    {
        u8* prop = Cast_14119FA5C(entity, 0, g_BaseEntity_142895798, g_BaseProp_142895EF8, 0);
        if (prop)
        {
            u32& flags = *reinterpret_cast<u32*>(prop + 0x5e0);
            if (flags & (1u << 28))
                flags &= ~(1u << 28);
            else
                flags |= 1u << 28;
        }
        auto* current = SlotFor(entity);
        if (!current)
            break;
        info = current->m_pNext;
        if (!info)
            break;
        entity = info->m_pEntity;
    }
}
extern "C" void* g_EntityService_14D4ECC50;

// @decomp va=0x140d6e8e0 size=109 symbol=ClearEntityDebugFlags_140D6E8E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearEntityDebugFlags_140D6E8E0()
{
    auto* info = g_pFirstEnt_14271F1A8;
    auto* entity = info ? info->m_pEntity : nullptr;
    while (entity)
    {
        reinterpret_cast<Entity*>(entity)->flags = 0;
        auto* current = SlotFor(entity);
        if (!current)
            break;
        info = current->m_pNext;
        if (!info)
            break;
        entity = info->m_pEntity;
    }
    using Finish = void (*)(void*);
    if (g_EntityService_14D4ECC50)
        (*reinterpret_cast<Finish**>(g_EntityService_14D4ECC50))[19](g_EntityService_14D4ECC50);
}
