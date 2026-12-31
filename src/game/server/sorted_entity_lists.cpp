#include "tier0/memalloc.h"
#include "tier1/utlmemory64.h"
#include "tier0/pointer_bits.h"
#include "game/server/entity_list_iteration.h"
#include "tier0/index_bits.h"
#include "tier1/stricmp.h"
#include "game/server/entity_name_match.h"
#include <cstring>

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

namespace
{
struct Entity
{
    void** methods;
    int handle;
    byte reserved[0x78 - 12];
    const char* className;
    byte gap[0x22c - 0x80];
    unsigned flags;
};

using Entry = ServerEntityIteration::CEntInfo48;
using ServerEntityIteration::g_EntList_14241F1A8;
using ServerEntityIteration::g_pFirstEnt_14271F1A8;

static FORCEINLINE Entity* Next(Entity* previous)
{
    Entry* entry;
    if (!previous)
        entry = g_pFirstEnt_14271F1A8;
    else
    {
        entry = ServerEntityIteration::SlotFor(reinterpret_cast<u8*>(previous));
        if (!entry)
            return nullptr;
        entry = entry->m_pNext;
    }
    return entry ? reinterpret_cast<Entity*>(entry->m_pEntity) : nullptr;
}

struct List
{
    UtlStorage::UtlMem64<sizeof(Entity*)> storage;
    int count;
    void* context;
    bool dirty;
    byte pad[7];
    int invalidLinks;

    List() : storage{nullptr, 0, 0}, count(0), context(nullptr), dirty(false), invalidLinks(0) {}

    FORCEINLINE Entity** Elements() const
    {
        return reinterpret_cast<Entity**>(storage.m_pMemory);
    }

    template<bool Final>
    FORCEINLINE void Purge()
    {
        auto* data = storage.m_pMemory;
        if (Final ? PointerOps::ThroughSimd(data) != nullptr : data != nullptr)
        {
            MemAlloc_Get()->FreeImpl(data);
            storage.m_pMemory = nullptr;
        }
        storage.m_nAllocationCount = 0;
    }

    FORCEINLINE void Destroy()
    {
        if (storage.m_nGrowSize >= 0)
        {
            // The list releases its entries before the backing storage is destroyed.
            Purge<false>();
            Purge<true>();
        }
    }
};

static FORCEINLINE bool Less(Entity* a, Entity* b)
{
    return byte(unsigned(Compare_140466D30(a->className ? a->className : "", b->className ? b->className : "")) >> 31);
}

static FORCEINLINE int Search(const List* list, Entity* const& entity)
{
    int first = 0, last = list->count - 1;
    while (first <= last)
    {
        int mid = (first + last) >> 1;
        if (Less(list->Elements()[mid], entity))
            first = mid + 1;
        else if (Less(entity, list->Elements()[mid]))
            last = mid - 1;
        else
            return mid;
    }
    return last;
}

static FORCEINLINE void Insert(List* __restrict list, Entity* entity)
{
    int index = Search(list, entity) + 1;
    s64 grow = s64(list->count + 1) - list->storage.m_nAllocationCount;
    if (grow > 0)
        CUtlMemory8_Grow(&list->storage, grow);
    ++list->count;
    s64 move = list->count - index - 1;
    if (move > 0)
        memmove(&list->Elements()[index + 1], &list->Elements()[index], move * sizeof(Entity*));
    list->Elements()[index] = entity;
}

struct Command
{
    int reserved, argc;
    byte pad[0x410];
    const char* first;
};

struct Link
{
    u32 handle;
    byte pad[12];
    Link* next;
};

struct TouchSystem
{
    virtual void Reserved() = 0;
    virtual Link* GetHead(Entity*) = 0;
};
extern "C" TouchSystem* g_touch_14238DC90;

static FORCEINLINE bool MatchesClass(const char* name, const char* value)
{
    if (value == name)
        return true;
    if (!value)
        return !*name || (*name == '*' && !name[1]);
    return EntityName::Matches_140CE36B0(name, value);
}
}

// @decomp va=0x140d38730 size=863 symbol=SortTouchingEntities_140D38730 status=cleaned name=SortTouchingEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE void SortTouchingEntities_140D38730(Command* cmd)
{
    List list;
    Entity* entity = !g_pFirstEnt_14271F1A8 ? nullptr : reinterpret_cast<Entity*>(g_pFirstEnt_14271F1A8->m_pEntity);
    const char* filter = nullptr;
    if (cmd->argc > 1)
        filter = cmd->first;
    if (!entity)
        return;
    for (; entity; entity = Next(entity))
    {
        if (filter && !MatchesClass(filter, entity->className))
            continue;
        if (!(byte(entity->flags >> 1) & 1) || !g_touch_14238DC90)
            continue;
        Link* head = g_touch_14238DC90->GetHead(entity);
        if (head)
        {
            for (Link* link = head->next; link != head; link = link->next)
            {
                unsigned handle = link->handle;
                if (IndexOps::ThroughSimd(handle) != ~0u)
                {
                    Entry& entry = g_EntList_14241F1A8[IndexOps::ThroughSimd(handle) & 65535u];
                    if (entry.serial == (handle >> 16) && entry.m_pEntity)
                    {
                        Insert(&list, reinterpret_cast<Entity*>(entry.m_pEntity));
                        continue;
                    }
                }
                ++list.invalidLinks;
            }
        }
    }
    list.Destroy();
}

// @decomp va=0x140d384f0 size=557 symbol=SortEntityClasses_140D384F0 status=cleaned name=SortEntityClasses subsys=server_and_world
extern "C" DECOMP_NOINLINE void SortEntityClasses_140D384F0()
{
    List list;
    Entity* entity = Next(nullptr);
    if (!entity)
        return;
    for (; entity; entity = Next(entity))
        Insert(&list, entity);
    list.Destroy();
}
