#include "tier0/platform.h"

namespace
{
// Reuse the incoming context slot for the handle passed to the map lookup.
union HandleQuery { void* owner; u32 handle; };
struct Entity { void** methods; u32 m_hEnt; };
struct MapEntry
{
    u64 m_pad00;            // +0x00
    u64 m_pad08;            // +0x08
    u8* m_pVal;             // +0x10
};
static_assert(sizeof(MapEntry) == 0x18, "MapEntry stride");

struct HandleMap
{
    u64 m_pad00;            // +0x00
    MapEntry* m_pEntries;   // +0x08
    u8 pad10[0x78];
    u8 m_bValid;            // +0x88
};

extern "C" HandleMap g_HandleMap_1427BCB20;
extern "C" u16 FindPair_140E5AF70(HandleMap*, const u32*);
}

// @decomp va=0x140de8460 size=102 symbol=HasActiveHandleMapEntry_140DE8460 status=cleaned name=sub_140de8460 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HasActiveHandleMapEntry_140DE8460(HandleQuery query, Entity* ent)
{
    if (!g_HandleMap_1427BCB20.m_bValid)
        return false;
    u32 handle = ent ? ent->m_hEnt : 0xffffffffu;
    query.handle = handle;
    u32 idx = FindPair_140E5AF70(&g_HandleMap_1427BCB20, &query.handle);
    if (idx == 0xffffu)
        return false;
    return *reinterpret_cast<s32*>(g_HandleMap_1427BCB20.m_pEntries[idx].m_pVal + 0x5f18) != 0;
}
