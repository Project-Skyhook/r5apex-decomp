#include "tier0/platform.h"

namespace
{
struct EntInfo
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};

struct LinkedNode16
{
    u32 m_hEnt; // +0x00
    u8  m_pad04[8];
    u16 prev;
    u16 m_wNext; // +0x0E
}; // stride 0x10

struct LinkedList16
{
    LinkedNode16* m_pNodes; // +0x00
    u16 capacity;
    u8 m_pad0A[14];
    u16           m_wHead;  // +0x18 (0x14232f600)
    u16 tail;
    u16 m_wFree, count, allocated, last;  // +0x1C (0x14232f604)
};

struct VisEnt
{
    void** vtbl;
    u8     m_pad08[0x18C - 0x08];
    u32    m_nFlags18C; // +0x18C
    u32    m_nFlags190; // +0x190
    u8     m_bFlag194;  // +0x194
    u8     m_pad195[0x520 - 0x195];
    u8     m_bClientSide520; // +0x520
};

extern "C" {
    extern EntInfo      g_EntityList_141f33f58[];
    extern LinkedList16 g_VisList_14232f5e8;
    extern void  Warning_1408DDB70(const char* fmt);
}
static DECOMP_NOINLINE void UnlinkClientNode_14090D570(LinkedList16* list, u16 index)
{
    const u16 invalid = 0xffff;
    if (index >= list->capacity || index > list->last)
        return;

    if (list->m_pNodes[index].prev == index)
        return;
    LinkedNode16& node = list->m_pNodes[index];

    if (node.prev != invalid)
        list->m_pNodes[node.prev].m_wNext = node.m_wNext;
    else
        list->m_wHead = node.m_wNext;
    if (node.m_wNext != invalid)
        list->m_pNodes[node.m_wNext].prev = node.prev;
    else
        list->tail = node.prev;

    node.prev = node.m_wNext = index;
    --list->count;
}
}

// @decomp va=0x14090baa0 symbol=ClearInvisibleEnts_14090BAA0 status=cleaned name=sub_14090baa0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearInvisibleEnts_14090BAA0()
{
    u32 cursor = g_VisList_14232f5e8.m_wHead;
    while (cursor < 0xFFFFu)
    {
        u16 cur = static_cast<u16>(cursor);
        cursor = g_VisList_14232f5e8.m_pNodes[cur].m_wNext;
        u32 h = g_VisList_14232f5e8.m_pNodes[cur].m_hEnt;
        if (h != 0xFFFFFFFFu)
        {
            EntInfo* info = &g_EntityList_141f33f58[h & 0xFFFFu];
            if (info->m_SerialNumber == static_cast<s32>(h >> 16) && info->m_pEntity)
            {
                VisEnt* ent = static_cast<VisEnt*>(info->m_pEntity);
                if (!ent->m_bClientSide520)
                {
                    Warning_1408DDB70("You can only call SetInvisibleForLocalPlayer() on client-side entities");
                }
                else
                {
                    ent->m_nFlags190 |= 1u;
                    ent->m_nFlags18C &= ~1u;
                    reinterpret_cast<void (*)(VisEnt*)>(ent->vtbl[0x328 / 8])(ent);
                }
                ent->m_bFlag194 = 0;
                reinterpret_cast<void (*)(VisEnt*)>(ent->vtbl[0x328 / 8])(ent);
                reinterpret_cast<void (*)(VisEnt*)>(ent->vtbl[0x3D8 / 8])(ent);
            }
        }
        UnlinkClientNode_14090D570(&g_VisList_14232f5e8, cur);
        g_VisList_14232f5e8.m_pNodes[cur].m_wNext = g_VisList_14232f5e8.m_wFree;
        g_VisList_14232f5e8.m_wFree = cur;
    }
}
