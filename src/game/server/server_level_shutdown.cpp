#include "game/server/entity_list_iteration.h"

namespace ServerShutdown
{
struct Entity
{
    void** methods;
    unsigned handle;
    byte pad[0x230 - 0xc];
    unsigned flags;
};
struct Heap
{
    struct Table { byte pad[0x28]; void (*Free)(Heap*, void*); }* table;
};
struct Setting { byte pad[0x6c]; int enabled; };
struct Server { byte pad[0x48]; Setting* setting; };
struct System
{
    struct Table { byte pad[0x80]; void (*Toggle)(System*, bool); }* table;
};
extern "C" bool ready_14D4ECBDC;
extern "C" unsigned* removalHandles_165C55770;
extern "C" void* removalStorage_165C55778;
extern "C" long long removalCapacity_165C55780;
extern "C" int removalCount_165C55788;
extern "C" int count_165C55768;

extern "C" Heap* heap_14D40B538;
extern "C" void** listeners_142371A98;
extern "C" int listenerCount_142371AB0;
extern "C" Server* server_14D4ECBE8;
extern "C" System* system_14232C938;
extern "C" bool shuttingDown_14D4E6F1B;
extern "C" Heap* GetHeap_140462930();
extern "C" void BeginShutdown_1403B201C(void*);
extern "C" void ShutdownEntities_140D36D50();
extern "C" void EndShutdown_1403CC600(void*);

struct Handle
{
    unsigned value;

    unsigned Index() const
    {
        return value == ~0u ? 65535 : int(value & 65535);
    }

    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        const auto& entry = ServerEntityIteration::g_EntList_14241F1A8[Index()];
        if (entry.serial != (value >> 16))
            return nullptr;
        return reinterpret_cast<Entity*>(entry.m_pEntity);
    }
};
}
using namespace ServerShutdown;

// @decomp va=0x140d55d30 size=509 symbol=ShutdownServerLevel_140D55D30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ShutdownServerLevel_140D55D30()
{
    if (!ready_14D4ECBDC)
        return;
    long long index = removalCount_165C55788 - 1;
    for (; index >= 0; --index)
    {
        const auto* handle = reinterpret_cast<const Handle*>(&removalHandles_165C55770[index]);
        Entity* entity = handle->Get();
        if (entity && !(static_cast<byte>(entity->flags >> 1) & 1))
            reinterpret_cast<void (*)(Entity*)>(entity->methods[0x140 / 8])(entity);
    }
    removalCount_165C55788 = 0;
    if (removalCapacity_165C55780 >= 0)
    {
        if (removalHandles_165C55770)
        {
            auto* heap = heap_14D40B538;
            if (!heap)
                heap_14D40B538 = heap = GetHeap_140462930();
            heap->table->Free(heap, removalHandles_165C55770);
            removalHandles_165C55770 = nullptr;
        }
        removalStorage_165C55778 = nullptr;
    }

    const long long count = listenerCount_142371AB0;
    if (count > 0)
    {
        long long i = 0;
        do
        {
            BeginShutdown_1403B201C(listeners_142371A98[i]);
        } while (++i < count);
    }
    ready_14D4ECBDC = false;
    ShutdownEntities_140D36D50();
    if (!ready_14D4ECBDC)
    {
        count_165C55768 = 0;
        auto* info = ServerEntityIteration::g_pFirstEnt_14271F1A8;
        auto* entity = info ? info->m_pEntity : nullptr;
        while (entity)
        {
            auto* current = reinterpret_cast<Entity*>(entity);
            if (!(static_cast<byte>(current->flags >> 1) & 1))
                reinterpret_cast<void (*)(Entity*)>(current->methods[0xe8 / 8])(current);
            const int slotIndex = current->handle == ~0u ? 65535 : int(current->handle & 65535);
            info = &ServerEntityIteration::g_EntList_14241F1A8[slotIndex];
            if (!info)
                break;
            info = info->m_pNext;
            if (!info)
                break;
            entity = info->m_pEntity;
        }
        const long long remaining = listenerCount_142371AB0;
        for (long long i = 0; i < remaining; ++i)
            EndShutdown_1403CC600(listeners_142371A98[i]);
        shuttingDown_14D4E6F1B = false;
        if (!server_14D4ECBE8->setting->enabled)
            system_14232C938->table->Toggle(system_14232C938, false);
    }
    shuttingDown_14D4E6F1B = false;
}
