#include "tier0/platform.h"
#include <malloc.h>

namespace
{
struct Entity;
extern "C" int g_PendingCount_14239EB98;
extern "C" Entity** g_PendingList_14239EB80;
extern "C" void PendingUpdate_140BCC2A0(Entity*);
extern "C" void* MemCpy_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140d380f0 size=171 symbol=Server_ProcessPendingEntities_140D380F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_ProcessPendingEntities_140D380F0()
{
    int count = g_PendingCount_14239EB98;
    if (count == 0)
        return;

    const s64 n = count;
    size_t bytes = size_t(count) * sizeof(Entity*);
    Entity** copy = static_cast<Entity**>(_alloca((bytes + 15) & ~size_t(15)));
    MemCpy_14119E100(copy, g_PendingList_14239EB80, bytes);
    g_PendingCount_14239EB98 = 0;
    for (s64 i = 0; i < n; ++i)
    {
        Entity* ent = copy[i];
        if (reinterpret_cast<u8*>(ent)[0x233] & 1)
            PendingUpdate_140BCC2A0(ent);
    }
}
