// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_instance.h"
#include <cstdlib>
#include "tier1/utl_buffer_purge.h"
#include <cstring>
#include <intrin.h>

// --- Merged from an3_accept_node.cpp ---
namespace src_u0 {
// Server AI CNodeFilter helper: accept node.

namespace
{
struct Navigator
{
    byte pad[0x18];
    int mode;
};
struct Actor
{
    byte pad[0x5c28];
    Navigator* navigator;
};
struct NodeFilter
{
    void* methods;
    Actor* actor;
    byte pad[0x0c];
    unsigned flags;
};
struct Node
{
    byte pad[0x28];
    int type;
};
}

// @decomp va=0x140f1adc0 symbol=AcceptNode_140F1ADC0 status=cleaned name=CNodeFilter::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AcceptNode_140F1ADC0(NodeFilter* filter, const Node* node)
{
    int type = node->type;
    if (type == 1)
        return false;
    if ((type == 3 && !(filter->flags & 4)) || (type == 2 && !(filter->flags & 1)))
        return false;

    Actor* actor = filter->actor;
    if (actor && actor->navigator->mode == 2 && type != 3)
        return false;
    return true;
}
} // namespace src_u0

// --- Merged from an3_ai_script_instance_vector.cpp ---
namespace src_u1 {
// Server AI apply script AI instance vector.

namespace
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_InstanceType_1423A29D0;
extern "C" void ApplyAIInstanceVector_140EC0E50(void*, void*, const void*);
}

// @decomp va=0x140f3adf0 symbol=ApplyScriptAIInstanceVector_140F3ADF0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int ApplyScriptAIInstanceVector_140F3ADF0(VM* vm)
{
    void* object;
    if (!SQ_GetReceiver_1410586E0(vm, &object))
        return -1;
    Value* stack = vm->args;
    Value argument = stack[1];
    void* instance = CastType(argument.tagLane, &argument, &g_InstanceType_1423A29D0);
    ApplyAIInstanceVector_140EC0E50(object, instance, reinterpret_cast<byte*>(&stack[2]) + 4);
    return Finish(vm, 0);
}
} // namespace src_u1

// --- Merged from an3_check_navigation_entity.cpp ---
namespace src_u2 {
// Server AI check navigation entity.

namespace
{
struct Vector
{
    float x;
    float y;
    float z;
};
struct Entity
{
    struct Methods
    {
        void* pad1[0x240 / sizeof(void*)];
        Entity* (*GetActor)(Entity*);
        void* pad2[(0xb48 - 0x248) / sizeof(void*)];
        float (*GetTolerance)(Entity*);
    }* methods;
    byte pad1[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector position;
};
extern "C" void UpdateAbsPosition_140D00790(Entity*);
extern "C" bool CheckNavigationPosition_140EFE6A0(void*, const Vector&, float, float);
}

// @decomp va=0x140efe7b0 symbol=CheckNavigationEntity_140EFE7B0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckNavigationEntity_140EFE7B0(void* navigation, Entity* entity)
{
    Entity* actor = entity->methods->GetActor(entity);
    bool dirty = (entity->flags >> 11) & 1;
    if (actor)
    {
        if (dirty)
            UpdateAbsPosition_140D00790(entity);
        float toleranceY = actor->methods->GetTolerance(actor);
        float toleranceX = actor->methods->GetTolerance(actor);
        return CheckNavigationPosition_140EFE6A0(navigation, entity->position, toleranceX, toleranceY);
    }
    if (dirty)
        UpdateAbsPosition_140D00790(entity);
    return CheckNavigationPosition_140EFE6A0(navigation, entity->position, 1.0f, 1.0f);
}
} // namespace src_u2

// --- Merged from an3_clear_cache_large.cpp ---
namespace src_u3 {
// Server AI clear cache.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Vector
{
    void* elements;
    size_t capacity;
    intptr_t grow;
    int count;

    FORCEINLINE void PurgeStorage()
    {
        if (grow < 0)
            return;
        if (elements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, elements);
            elements = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Purge()
    {
        count = 0;
        PurgeStorage();
    }

    FORCEINLINE void Shutdown()
    {
        Purge();
        PurgeStorage();
    }
};
struct Cache
{
    Vector entries;
    byte reserved[32];
    Vector active;
    Vector pending;
};
}

// @decomp va=0x140efb380 symbol=ClearCache_140EFB380 status=cleaned name=ClearCache subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearCache_140EFB380(Cache* cache)
{
    cache->active.Purge();
    cache->pending.Purge();
    cache->entries.Purge();
    cache->pending.Shutdown();
    cache->active.Shutdown();
    cache->entries.Shutdown();
}
} // namespace src_u3

// --- Merged from an3_clear_enemies_large.cpp ---
namespace src_u4 {
// Server AI CAI_EnemiesListSaveRestoreOps helper: clear enemies.

namespace
{
struct EnemyInfo
{
    byte data[0x6c];
};
struct Links
{
    byte left, right, parent, tag;
};
struct Entry
{
    Links links;
    byte key[12];
    EnemyInfo* info;
};
struct EnemyList
{
    void* compare;
    Entry* elements;
    size_t capacity, grow;
    byte root, count;
};
struct Field
{
    EnemyList* list;
};
extern "C" const Links* GetLinks_140F3F8A0(EnemyList*, byte);
extern "C" void RemoveAll_140F35B90(EnemyList*);
extern "C" void Delete_14117FCF0(void*, size_t);

static FORCEINLINE byte First(EnemyList* list)
{
    byte i = list->root;
    while (GetLinks_140F3F8A0(list, i)->left != 0xff)
        i = GetLinks_140F3F8A0(list, i)->left;
    return i;
}

static FORCEINLINE byte Next(EnemyList* list, byte i)
{
    if (GetLinks_140F3F8A0(list, i)->right != 0xff)
    {
        i = GetLinks_140F3F8A0(list, i)->right;
        while (GetLinks_140F3F8A0(list, i)->left != 0xff)
            i = GetLinks_140F3F8A0(list, i)->left;
        return i;
    }
    byte parent = GetLinks_140F3F8A0(list, i)->parent;
    while (GetLinks_140F3F8A0(list, GetLinks_140F3F8A0(list, i)->parent)->right == i)
    {
        i = parent;
        if (i == 0xff)
            break;
        parent = GetLinks_140F3F8A0(list, i)->parent;
    }
    return parent;
}
}

// @decomp va=0x140f02010 symbol=ClearEnemies_140F02010 status=cleaned name=CAI_EnemiesListSaveRestoreOps::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearEnemies_140F02010(void*, Field* field)
{
    EnemyList* list = field->list;
    for (byte i = First(list); i != 0xff; i = Next(list, i))
        Delete_14117FCF0(list->elements[i].info, sizeof(EnemyInfo));
    RemoveAll_140F35B90(list);
}
} // namespace src_u4

// --- Merged from an3_destroy_nav_vectors.cpp ---
namespace src_u5 {
// Server AI destroy navigation vectors.

namespace NavVectorCleanup
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage;
extern "C" void ClearRecords_140F3FEC0(Storage*);

struct Storage
{
    void* data;
    u64 capacity;
    s64 growSize;
    int count;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                Allocator* allocator = g_allocator_14D40B538;
                if (!allocator)
                    g_allocator_14D40B538 = allocator = GetAllocator_140462930();
                allocator->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }

    FORCEINLINE void Destroy()
    {
        ClearRecords_140F3FEC0(this);
        Purge(); // Vector teardown
        Purge(); // Backing storage teardown
    }
};

extern "C" Storage g_storage_165DAD7A0;
extern "C" Storage g_storage_165DAD780;
extern "C" Storage g_storage_165DAD760;
extern "C" Storage g_storage_165DAD740;
extern "C" u16 g_sharedCount_165DAD7C2;
extern "C" void* g_sharedStorage_165DAD7C8;
}
using namespace NavVectorCleanup;

// @decomp va=0x140f243a0 symbol=DestroyNavigationVectors_140F243A0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void DestroyNavigationVectors_140F243A0()
{
    if (g_sharedCount_165DAD7C2 > 1)
    {
        Allocator* allocator = g_allocator_14D40B538;
        if (!allocator)
            g_allocator_14D40B538 = allocator = GetAllocator_140462930();
        allocator->Free(g_sharedStorage_165DAD7C8);
    }
    g_sharedStorage_165DAD7C8 = nullptr;

    g_storage_165DAD7A0.Destroy();
    g_storage_165DAD780.Destroy();
    g_storage_165DAD760.Destroy();
    g_storage_165DAD740.Destroy();
}
} // namespace src_u5

// --- Merged from an3_enabled_node_link.cpp ---
namespace src_u6 {
// Server AI has enabled node link.

namespace
{
struct Link
{
    short from;
    short to;
    byte pad[6];
    bool enabled;
};
struct Node
{
    int id;
    byte pad[0x38 - 4];
    int* links;
    byte tail[0x50 - 0x40];
    int linkCount;
};
extern "C" Link** g_links_165DB18D0;
}

// @decomp va=0x140f28910 symbol=HasEnabledNodeLink_140F28910 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool HasEnabledNodeLink_140F28910(const Node* node, const Node* destination)
{
    int linkCount = node->linkCount;
    if (linkCount > 0)
    {
        ptrdiff_t count = linkCount;
        const int* links = node->links;
        Link** table = g_links_165DB18D0;
        ptrdiff_t i = 0;
        do
        {
            const Link* link = table[*links];
            if (link->enabled)
            {
                short target = link->from;
                if (node->id == target)
                    target = link->to;
                if (target == destination->id)
                    return true;
            }
            ++i;
            ++links;
        } while (i < count);
    }
    return false;
}
} // namespace src_u6

// --- Merged from an3_has_navigation_object.cpp ---
namespace src_u7 {
// Server AI has navigation object.

namespace
{
struct Actor
{
    byte pad[0x5bf8];
    unsigned capabilities;
    byte tail[0x63f3 - 0x5bfc];
    bool enabled;
};
struct Navigation
{
    void* methods;
    Actor* actor;
};
extern "C" void* FindNavigationObject_140B54880(Actor*);

}

// @decomp va=0x140f0b530 symbol=HasNavigationObject_140F0B530 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool HasNavigationObject_140F0B530(Navigation* navigation)
{
    Actor* actor = navigation->actor;
    if (!(actor->capabilities & 0x1800))
        return false;
    if (!actor->enabled)
        return false;
    return FindNavigationObject_140B54880(actor) != nullptr;
}
} // namespace src_u7

// --- Merged from an3_init_navigation_cache.cpp ---
namespace src_u8 {
// Server AI init navigation cache.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* data;
};
struct NavigationCache
{
    Storage* storage;
    byte entries[0x640];
};
extern "C" Storage* InitNavigationStorage_140C95FA0(void*);
extern "C" void InitNavigationStorageData_1401B4DE0(void*);
extern "C" void* ClearNavigationData_14119FFD0(void*, int, size_t);
}

// @decomp va=0x140f0d4a0 symbol=InitNavigationCache_140F0D4A0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE NavigationCache* InitNavigationCache_140F0D4A0(NavigationCache* cache)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    void* memory = g_pMemAlloc_14D40B538->methods->Alloc(g_pMemAlloc_14D40B538, sizeof(Storage));
    Storage* storage = memory ? InitNavigationStorage_140C95FA0(memory) : nullptr;
    cache->storage = storage;
    InitNavigationStorageData_1401B4DE0(storage->data);
    ClearNavigationData_14119FFD0(cache->entries, 0, sizeof(cache->entries));
    return cache;
}
} // namespace src_u8

// --- Merged from an3_local_navigator_large.cpp ---
namespace src_u9 {
// Server AI CAI_LocalNavigator helper: destroy local navigator.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Vector
{
    void* elements;
    size_t capacity;
    intptr_t grow;
    int count;

    FORCEINLINE void PurgeStorage()
    {
        if (grow < 0)
            return;
        if (elements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, elements);
            elements = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Purge()
    {
        count = 0;
        PurgeStorage();
    }

    FORCEINLINE void Shutdown()
    {
        Purge();
        PurgeStorage();
    }
};
struct Cache
{
    byte reserved[64];
    Vector active;
    Vector pending;
};
struct LocalNavigator
{
    const void* methods;
    void* owner;
    const void* secondary;
    byte pad[0xf0];
    Cache* cache;
    byte reserved[8];
};
extern "C" byte g_navMethods_141593148[];
extern "C" byte g_secondary_141595A78[];
extern "C" byte g_baseMethods_141510548[];
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void FreeSized_1401B3280(void*, size_t);
}

// @decomp va=0x140effba0 symbol=DestroyLocalNavigator_140EFFBA0 status=cleaned name=CAI_LocalNavigator::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE LocalNavigator* DestroyLocalNavigator_140EFFBA0(LocalNavigator* nav, unsigned flags)
{
    nav->methods = g_navMethods_141593148;
    nav->secondary = g_secondary_141595A78;
    Cache* cache = nav->cache;
    if (cache)
    {
        cache->pending.Shutdown();
        cache->active.Shutdown();
        Delete_14117FCF0(cache, sizeof(Cache));
    }
    nav->methods = g_baseMethods_141510548;
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, nav);
        }
        else
            FreeSized_1401B3280(nav, sizeof(LocalNavigator));
    }
    return nav;
}
} // namespace src_u9

// --- Merged from an3_navigation_handle_output.cpp ---
namespace src_u10 {
// Server AI fire navigation handle output.

namespace
{
struct Variant
{
    union
    {
        bool boolean;
        int integer;
        const char* string;
        float vector[3];
        struct { float x, y, z; } position;
    };
    int handle;
    int type;

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }

};

struct Entity
{
    u8 pad[8];
    int handle;
};
}

static DECOMP_NOINLINE void Variant_SetValue_140D0F4C0(Variant* out, const void* data, int field)
{
    switch (field)
    {
    case 5:
        out->boolean = *static_cast<const bool*>(data);
        break;
    case 7:
        out->integer = *static_cast<const char*>(data);
        break;
    case 6:
        out->integer = *static_cast<const short*>(data);
        break;
    case 0:
    case 4:
    case 8:
        out->integer = *static_cast<const int*>(data);
        break;
    case 1:
        out->string = *static_cast<const char* const*>(data);
        break;
    case 2:
    case 14:
        out->vector[0] = static_cast<const float*>(data)[0];
        out->vector[1] = static_cast<const float*>(data)[1];
        out->vector[2] = static_cast<const float*>(data)[2];
        break;
    case 12:
        out->handle = *static_cast<const int*>(data);
        break;
    case 11:
    {
        Entity* entity = *static_cast<Entity* const*>(data);
        out->handle = entity ? entity->handle : -1;
        break;
    }
    case 3:
    case 9:
    case 10:
    case 13:
        out->type = 0;
        out->integer = 0;
        break;
    default:
        __assume(0);
    }
}

namespace
{
struct Output
{
    void* methods;
    Variant value;
};
extern "C" void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}

// @decomp va=0x140f35ad0 symbol=FireNavigationHandleOutput_140F35AD0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void FireNavigationHandleOutput_140F35AD0(Output* output, const unsigned* handle, Entity* activator, Entity* caller)
{
    output->value.type = 13;
    Variant_SetValue_140D0F4C0(&output->value, handle, 12);
    Fire_140D0D140(output, output->value, activator, caller, 0.0f);
}
} // namespace src_u10

// --- Merged from an3_navigation_target.cpp ---
namespace src_u11 {
// Server AI get navigation target.

namespace
{
struct EntityEntry
{
    void* entity;
    unsigned serial;
    byte reserved[36];
};
extern "C" EntityEntry g_EntityList_14241F1A8[];
struct Path
{
    byte pad[0x68];
    unsigned target;
    byte tail[0xf8 - 0x6c];
    int goal;
};
struct Navigator;
struct Actor
{
    byte pad[0x5b94];
    unsigned target;
    byte tail[0x5c28 - 0x5b98];
    Navigator* navigator;
};
struct Navigator
{
    void* methods;
    Actor* actor;
    byte pad[0x40 - 0x10];
    Path* path;
};
}

// @decomp va=0x140f0de90 symbol=GetNavigationTarget_140F0DE90 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* GetNavigationTarget_140F0DE90(const Navigator* navigator)
{
    const Path* path = navigator->path;
    unsigned target;
    if (path->goal == 2)
    {
        Actor* actor = navigator->actor;
        if (actor->navigator->path->goal != 2)
            return nullptr;
        target = actor->target;
    }
    else
        target = path->target;

    if (target != ~0u)
    {
        const EntityEntry& entry = g_EntityList_14241F1A8[static_cast<unsigned short>(target)];
        if (entry.serial == (target >> 16))
            return entry.entity;
    }
    return nullptr;
}
} // namespace src_u11

// --- Merged from an3_node_debug_selection.cpp ---
namespace src_u12 {
// Server AI set node debug selection.

namespace
{
struct Command
{
    int unused;
    int count;
    byte pad[0x418 - 8];
    const char* first;
    const char* second;
};
extern "C" int g_firstNode_14172B810;
extern "C" int g_secondNode_14172B1C8;
}

// @decomp va=0x140f1d580 symbol=SetNodeDebugSelection_140F1D580 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetNodeDebugSelection_140F1D580(const Command* __restrict command)
{
    const char* empty = "";
    g_firstNode_14172B810 = atoi(command->count <= 1 ? empty : command->first);
    g_secondNode_14172B1C8 = atoi(command->count > 2 ? command->second : empty);
}
} // namespace src_u12

// --- Merged from an3_node_hull_allowed.cpp ---
namespace src_u13 {
// Server AI is node hull allowed.

namespace
{
struct Node
{
    byte pad[0x30];
    int hullFlags[5];
};
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;
};
struct Actor
{
    byte pad[0x15f4];
    int hull;
};
struct Navigator
{
    void* methods;
    Actor* actor;
    byte pad[0x38 - 0x10];
    Network* network;
};
extern "C" Node g_defaultNode_1427C0300;
}

// @decomp va=0x140f16e40 symbol=IsNodeHullAllowed_140F16E40 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsNodeHullAllowed_140F16E40(const Navigator* navigator, int index)
{
    Network* network = navigator->network;
    if (!network)
        return reinterpret_cast<uintptr_t>(network) != 0;

    Node* node;
    if (index >= 0 && index < network->count)
        node = network->nodes[index];
    else if (network->count == 0)
        node = &g_defaultNode_1427C0300;
    else
        node = network->nodes[0];

    int hull = navigator->actor->hull;
    if (hull >= 5)
        return true;
    return node->hullFlags[hull] != 2;
}
} // namespace src_u13

// --- Merged from an3_purge_navigation_vector.cpp ---
namespace src_u14 {
// Server AI purge navigation vector.

namespace
{
struct NavigationVector
{
    BufferCleanup::Buffer memory;
    int count;
};
}

// @decomp va=0x140f3ea70 symbol=PurgeNavigationVector_140F3EA70 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void PurgeNavigationVector_140F3EA70(NavigationVector* self)
{
    self->count = 0;
    BufferCleanup::Purge(self->memory);
}
} // namespace src_u14

// --- Merged from an3_record_iterator.cpp ---
namespace src_u15 {
// Server AI is record after iterator.

namespace
{
struct Record
{
    byte data[40];
};
struct Block
{
    Block* next;
    ptrdiff_t count;
    Record records[1];
};
struct Iterator
{
    Block* block;
    ptrdiff_t index;
};
}

// @decomp va=0x140f3f4e0 symbol=IsRecordAfterIterator_140F3F4E0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsRecordAfterIterator_140F3F4E0(void*, const Record* record, const Iterator& iterator)
{
    Block* block = iterator.block;
    if (!block || iterator.index < 0 || iterator.index >= block->count)
        return false;

    const Record* first = block->records;
    if (record >= first && record < first + block->count)
        return reinterpret_cast<intptr_t>(record) > reinterpret_cast<intptr_t>(block->records + iterator.index);

    for (block = block->next; block; block = block->next)
    {
        const Record* blockFirst = block->records;
        if (record >= blockFirst && record < blockFirst + block->count)
            return true;
    }
    return false;
}
} // namespace src_u15

// --- Merged from an3_remove_navigation_pointer.cpp ---
namespace src_u16 {
// Server AI remove navigation pointer.

namespace
{
struct PointerVector
{
    void** elements;
    size_t capacity;
    size_t growSize;
    int count;

    FORCEINLINE int Find(void* const& key) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (elements[i] == key)
                return i;
        }
        return -1;
    }

    FORCEINLINE void Remove(int i)
    {
        ptrdiff_t move = count - i - 1;
        if (move > 0)
            memmove(&elements[i], &elements[i + 1], move * sizeof(void*));
        --count;
    }
};
}

// @decomp va=0x140f363b0 symbol=RemoveNavigationPointer_140F363B0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool RemoveNavigationPointer_140F363B0(PointerVector* vector, void* const& key)
{
    int index = vector->Find(key);
    if (index == -1)
        return false;
    vector->Remove(index);
    return true;
}
} // namespace src_u16

// --- Merged from an3_remove_short_list_item.cpp ---
namespace src_u17 {
// Server AI remove short list item.

namespace
{
struct ShortList
{
    unsigned short items[36];
    ptrdiff_t count;

    FORCEINLINE ptrdiff_t Find(const unsigned short& key) const
    {
        for (ptrdiff_t i = 0; i < count; ++i)
        {
            if (items[i] == key)
                return i;
        }
        return -1;
    }

    FORCEINLINE void FastRemove(ptrdiff_t i)
    {
        if (count > 0)
        {
            if (i != count - 1)
                items[i] = items[count - 1];
            --count;
        }
    }
};
}

// @decomp va=0x140f36200 symbol=RemoveShortListItem_140F36200 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool RemoveShortListItem_140F36200(ShortList* list, const unsigned short& key)
{
    ptrdiff_t index = list->Find(key);
    if (index == -1)
        return false;
    list->FastRemove(index);
    return true;
}
} // namespace src_u17

// --- Merged from an3_reset_navigation_links.cpp ---
namespace src_u18 {
// Server AI reset navigation links.

namespace
{
struct Link
{
    void* item;
    Link* next;
    void* previous;
};
struct LinkList
{
    float time;
    int type;
    int index;
    void* cache;
    Link* first;
};
extern "C" void FreeLink_14117FCF0(Link*, size_t);
}

// @decomp va=0x140f2a220 symbol=ResetNavigationLinks_140F2A220 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResetNavigationLinks_140F2A220(LinkList* list, Link* head, float time, int type, int index)
{
    while (list->first)
    {
        Link* link = list->first;
        list->first = link->next;
        FreeLink_14117FCF0(link, sizeof(Link));
    }
    list->time = time;
    list->first = head;
    list->index = index;
    list->cache = nullptr;
    list->type = type;
}
} // namespace src_u18

// --- Merged from an3_reset_node_hull_flags.cpp ---
namespace src_u19 {
// Server AI reset node hull flags.

namespace
{
struct Node
{
    byte pad[0x30];
    int hullFlags[5];
};
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;
};
}

// @decomp va=0x140f222c0 symbol=ResetNodeHullFlags_140F222C0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResetNodeHullFlags_140F222C0(void*, Network* network)
{
    ptrdiff_t count = network->count;
    Node** nodes = network->nodes;
    if (count < 1)
        return;

    ptrdiff_t i = 0;
    do
    {
        Node* node = nodes[i];
        node->hullFlags[0] = 3;
        node->hullFlags[1] = 3;
        node->hullFlags[2] = 3;
        node->hullFlags[3] = 3;
        node->hullFlags[4] = 3;
        ++i;
    } while (i < count);
    __nop();
}
} // namespace src_u19

// --- Merged from an3_resize_navigation_storage.cpp ---
namespace src_u20 {
// Server AI resize navigation storage.

namespace
{
struct Vector
{
    float x;
    float y;
    float z;
};
struct Allocator
{
    Vector* (*Allocate)(Allocator*, size_t, unsigned);
    void (*Free)(Allocator*, void*);
};
struct Storage
{
    Vector* elements;
    unsigned reserved;
    unsigned capacity;
    byte pad[8];
    Allocator* allocator;
};
}

// @decomp va=0x140f36f70 symbol=ResizeNavigationStorage_140F36F70 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResizeNavigationStorage_140F36F70(Storage* storage, unsigned capacity, unsigned count)
{
    Allocator* allocator = storage->allocator;
    Vector* elements = allocator->Allocate(allocator, sizeof(Vector) * capacity, alignof(Vector));
    for (unsigned i = 0; i < count; ++i)
        elements[i] = storage->elements[i];

    Vector* previous = storage->elements;
    allocator = storage->allocator;
    if (previous)
        allocator->Free(allocator, previous);
    storage->capacity = capacity;
    storage->elements = elements;
}
} // namespace src_u20

// --- Merged from an3_save_enemies_large.cpp ---
namespace src_u21 {
// Server AI CAI_EnemiesListSaveRestoreOps helper: save enemies.

namespace
{
struct EnemyInfo
{
    byte data[0x6c];
};
struct Links
{
    byte left, right, parent, tag;
};
struct Entry
{
    Links links;
    byte key[12];
    EnemyInfo* info;
};
struct EnemyList
{
    void* compare;
    Entry* elements;
    size_t capacity, grow;
    byte root, count;
};
struct Field
{
    EnemyList* list;
};
extern "C" const Links* GetLinks_140F3F8A0(EnemyList*, byte);
extern "C" void RemoveAll_140F35B90(EnemyList*);
extern "C" void Delete_14117FCF0(void*, size_t);

static FORCEINLINE byte First(EnemyList* list)
{
    byte i = list->root;
    while (GetLinks_140F3F8A0(list, i)->left != 0xff)
        i = GetLinks_140F3F8A0(list, i)->left;
    return i;
}

static FORCEINLINE byte Next(EnemyList* list, byte i)
{
    if (GetLinks_140F3F8A0(list, i)->right != 0xff)
    {
        i = GetLinks_140F3F8A0(list, i)->right;
        while (GetLinks_140F3F8A0(list, i)->left != 0xff)
            i = GetLinks_140F3F8A0(list, i)->left;
        return i;
    }
    byte parent = GetLinks_140F3F8A0(list, i)->parent;
    while (GetLinks_140F3F8A0(list, GetLinks_140F3F8A0(list, i)->parent)->right == i)
    {
        i = parent;
        if (i == 0xff)
            break;
        parent = GetLinks_140F3F8A0(list, i)->parent;
    }
    return parent;
}
}

namespace
{
struct Save
{
    struct Methods
    {
        void* reserved[4];
        void (*WriteFields)(Save*, EnemyInfo*, const void*);
        void* reserved2[7];
        void (*WriteInt)(Save*, const int*, int);
    }* methods;
};
extern "C" byte g_EnemyInfoMap_14172BD60[];
}

// @decomp va=0x140f01ca0 symbol=SaveEnemies_140F01CA0 status=cleaned name=CAI_EnemiesListSaveRestoreOps::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveEnemies_140F01CA0(void*, Field* field, Save* save)
{
    EnemyList* list = field->list;
    int count = list->count;
    save->methods->WriteInt(save, &count, 1);
    for (byte i = First(list); i != 0xff; i = Next(list, i))
        save->methods->WriteFields(save, list->elements[i].info, g_EnemyInfoMap_14172BD60);
}
} // namespace src_u21

// --- Merged from an3_set_path_activity.cpp ---
namespace src_u22 {
// Server AI CAI_Navigator helper: set path activity.

namespace
{
struct Path
{
    byte reserved[0x10];
    void* waypoint;
    byte pad[0x9c - 0x18];
    int activity;
};
struct Navigator
{
    byte reserved[0x40];
    Path* path;
};
struct Actor
{
    struct Methods
    {
        void* reserved[0xd30 / sizeof(void*)];
        void (*SetActivity)(Actor*, int);
    }* methods;
    byte pad[0x5c28 - 8];
    Navigator* navigator;
    byte tail[0x63fd - 0x5c30];
    bool useAlternateActivity;
};
extern "C" int TranslateActivity_140E96610(Actor*, int, void*);
}

// @decomp va=0x140f145e0 symbol=SetPathActivity_140F145E0 status=cleaned name=CAI_Navigator::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SetPathActivity_140F145E0(void** secondary)
{
    Actor* actor = static_cast<Actor*>(secondary[-1]);
    Path* path = actor->navigator->path;
    int activity;
    if (!path->waypoint || (activity = path->activity) <= 0)
    {
        activity = TranslateActivity_140E96610(actor, actor->useAlternateActivity ? 0x4a : 2, nullptr);
        actor = static_cast<Actor*>(secondary[-1]);
    }
    actor->methods->SetActivity(actor, activity);
    return true;
}
} // namespace src_u22

// --- Merged from an3_spawn_test_hull.cpp ---
namespace src_u23 {
// Server AI CAI_TestHull helper: spawn test hull.

namespace
{
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct TestHull
{
    struct Methods
    {
        void* reserved[0x7b8 / sizeof(void*)];
        void (*OnHealthChanged)(TestHull*, int*);
    }* methods;
    byte pad[0x328 - 8];
    Collision collision;
    byte tail[0x48c - 0x354];
    int health;
    byte reserved[0x15f4 - 0x490];
    int hull;
    byte pad2[0x6650 - 0x15f8];
    bool active;
};
struct Cvar
{
    byte pad[0x58];
    const char* value;
};
extern "C" unsigned g_testHullFlags_1427BD388;
extern "C" Cvar* g_testHullCvar_1427BD398;
extern "C" void PrecacheHull_140EB6500(TestHull*);
extern "C" void PrecacheHullModel_140CFDCC0(const char*);
extern "C" void SetHullModel_140B61AB0(TestHull*, const char*);
extern "C" void SetHullSize_140E97B00(TestHull*, int);
extern "C" void SetSolidType_140B72690(Collision*, int);
extern "C" void SetCollisionFlags_140B72A90(Collision*, unsigned);
extern "C" void SetMoveType_140CFA4A0(TestHull*, int, int);
extern "C" void SetHullEffects_140B59DB0(TestHull*, int);
}

// @decomp va=0x140efecd0 symbol=SpawnTestHull_140EFECD0 status=cleaned name=CAI_TestHull::vfunc_23 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SpawnTestHull_140EFECD0(TestHull* hull)
{
    PrecacheHull_140EB6500(hull);
    const char* model = "FCVAR_NEVER_AS_STRING";
    if (g_testHullFlags_1427BD388 & 0x1000)
        PrecacheHullModel_140CFDCC0(model);
    else
    {
        const char* value = g_testHullCvar_1427BD398->value;
        PrecacheHullModel_140CFDCC0(value ? value : "");
    }

    if (!(g_testHullFlags_1427BD388 & 0x1000))
    {
        const char* value = g_testHullCvar_1427BD398->value;
        model = value ? value : "";
    }
    SetHullModel_140B61AB0(hull, model);
    hull->hull = 0;
    SetHullSize_140E97B00(hull, 0);
    SetSolidType_140B72690(&hull->collision, 11);
    SetCollisionFlags_140B72A90(&hull->collision, hull->collision.flags | 4);
    SetMoveType_140CFA4A0(hull, 3, 0);
    if (hull->health != 50)
    {
        hull->methods->OnHealthChanged(hull, &hull->health);
        hull->health = 50;
    }
    hull->active = false;
    SetHullEffects_140B59DB0(hull, 32);
}
} // namespace src_u23
