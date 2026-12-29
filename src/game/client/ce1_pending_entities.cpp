#include "tier0/platform.h"
#include <windows.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: QueuePendingEntity.
// ---------------------------------------------------------------------------

namespace
{
struct ClientNetworkable
{
    byte reserved[0x438];
    bool queued;
    byte reserved439[0x719 - 0x439];
    bool pending;
    byte reserved71A[0x9c4 - 0x71a];
    int queueIndex;
};

struct ClientEntity;

template<class T>
struct List
{
    T* items;
    s64 capacity, growth;
    int count;
};

extern "C" List<ClientEntity*> g_PendingEntities_164201428;
extern "C" CRITICAL_SECTION g_EntityChangeLock_16434FEB8;
extern "C" void GrowEntities_1406B65D0(List<ClientEntity*>*, s64);
extern "C" void UpdatePendingEntity_140A6E650(ClientEntity*);
}

// @decomp va=0x14061e8e0 symbol=QueuePendingEntity_14061E8E0 status=cleaned name=QueuePendingEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void QueuePendingEntity_14061E8E0(ClientNetworkable* networkable)
{
    if (!networkable->pending)
        return;

    EnterCriticalSection(&g_EntityChangeLock_16434FEB8);
    auto* entity = reinterpret_cast<ClientEntity*>(reinterpret_cast<byte*>(networkable) - 0x18);
    if (networkable->queueIndex < 0)
    {
        const int index = g_PendingEntities_164201428.count;
        const s64 growth = s64(index + 1) - g_PendingEntities_164201428.capacity;
        if (growth > 0)
            GrowEntities_1406B65D0(&g_PendingEntities_164201428, growth);
        ++g_PendingEntities_164201428.count;
        g_PendingEntities_164201428.items[index] = entity;
        networkable->queueIndex = index;
    }
    networkable->pending = false;
    networkable->queued = true;
    UpdatePendingEntity_140A6E650(entity);
    LeaveCriticalSection(&g_EntityChangeLock_16434FEB8);
}



