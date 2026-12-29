// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <type_traits>
#include <intrin.h>
#include <stdarg.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from ec1_bsp_pack.cpp ---
namespace src_u0 {
// Source Engine engine: CBSPPack::BSPPackReset, CBSPPack::BSPPackAdd, and CBSPPack::BSPPackSave helpers.

namespace
{
struct IBSPPack
{
    virtual void Reset() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Save(const char*) = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Add(const char*, const void*, int, bool) = 0;
};

extern "C" IBSPPack* g_BSPPack_142FB84B0;
extern "C" IBSPPack* CreateBSPPack_140391C20(void*, int);

FORCEINLINE IBSPPack* GetBSPPack(void* owner)
{
    if (!g_BSPPack_142FB84B0)
        g_BSPPack_142FB84B0 = CreateBSPPack_140391C20(owner, 0);
    return g_BSPPack_142FB84B0;
}
}

// @decomp va=0x1401e0730 symbol=BSPPackReset_1401E0730 status=cleaned name=CBSPPack::BSPPackReset subsys=engine_core
extern "C" DECOMP_NOINLINE void BSPPackReset_1401E0730(void* owner)
{
    GetBSPPack(owner)->Reset();
}

// @decomp va=0x1401e07b0 symbol=BSPPackAdd_1401E07B0 status=cleaned name=CBSPPack::BSPPackAdd subsys=engine_core
extern "C" DECOMP_NOINLINE void BSPPackAdd_1401E07B0(void* owner, const char* name, const void* data, int length, bool text)
{
    GetBSPPack(owner)->Add(name, data, length, text);
}

// @decomp va=0x1401e0810 symbol=BSPPackSave_1401E0810 status=cleaned name=CBSPPack::BSPPackSave subsys=engine_core
extern "C" DECOMP_NOINLINE void BSPPackSave_1401E0810(void* owner, const char* name)
{
    GetBSPPack(owner)->Save(name);
}
} // namespace src_u0

// --- Merged from ec1_cache_access.cpp ---
namespace src_u1 {
// Source Engine engine: CDataCacheSection::GetCacheItemData and CDataCacheSection::DispatchCacheSection helpers.

namespace
{
struct DataCacheOwner
{
    struct VTable
    {
        void* reserved[15];
        void (*callback)(DataCacheOwner*, int, void*);
    }* methods;
};

struct DataCacheSection
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void* GetCallbackContext() = 0;
    void* storage;
    byte reserved[0x58];
    DataCacheOwner* owner;
    byte padding[0x10];
    void* lock;
};

struct CacheItem
{
    void* data;
};

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" CacheItem* GetCacheItem_140471500(void*, u64);

struct LockGuard
{
    void* lock;
    explicit LockGuard(void* p) : lock(p) { EnterCriticalSection(lock); }
    ~LockGuard() { LeaveCriticalSection(lock); }
};
}

// @decomp va=0x1401f6850 symbol=GetCacheItemData_1401F6850 status=cleaned name=CDataCacheSection::GetCacheItemData subsys=engine_core
extern "C" DECOMP_NOINLINE void* GetCacheItemData_1401F6850(DataCacheSection* section, u64 handle)
{
    if (handle)
    {
        LockGuard guard(section->lock);
        if (const auto* item = GetCacheItem_140471500(section->storage, handle))
            return item->data;
    }
    return nullptr;
}

// @decomp va=0x1401f6b90 symbol=DispatchCacheSection_1401F6B90 status=cleaned name=CDataCacheSection::DispatchCacheSection subsys=engine_core
extern "C" DECOMP_NOINLINE void DispatchCacheSection_1401F6B90(DataCacheSection* section, int value)
{
    const auto* methods = section->owner->methods;
    void* context = section->GetCallbackContext();
    methods->callback(section->owner, value, context);
}
} // namespace src_u1

// --- Merged from ec1_cache_lookup.cpp ---
namespace src_u2 {
// Source Engine engine: Lookup implementation.

namespace
{
struct ItemPool
{
    virtual void Lock() = 0;
    virtual void Slot1() = 0;
    virtual void Unlock() = 0;
    byte reserved[0x10];
    struct Node
    {
        u16 lockCount;
        u16 generation;
        u32 padding;
        void* item;
        u16 previous;
        u16 next;
    }* nodes;
    byte padding[0x4c];
    int count;
};

FORCEINLINE bool IsOccupied(const ItemPool::Node& node, u16 index)
{
    return node.previous != index || node.next == index;
}
}

// @decomp va=0x1401f86a0 symbol=Lookup_1401F86A0 status=cleaned name=Lookup subsys=engine_core
extern "C" DECOMP_NOINLINE void* Lookup_1401F86A0(ItemPool* pool, u64 handle)
{
    pool->Lock();
    u16 generation = u16(u32(handle) >> 16);
    u16 index = u16(handle);
    --index;
    if (index < pool->count && IsOccupied(pool->nodes[index], index) && pool->nodes[index].generation == generation && index != u16(-1))
    {
        void* item = pool->nodes[index].item;
        pool->Unlock();
        if (item)
            return item;
    }
    else
    {
        pool->Unlock();
    }
    return nullptr;
}
} // namespace src_u2

// --- Merged from ec1_cache_section_find.cpp ---
namespace src_u3 {
// Source Engine engine: FindCacheSectionIndex implementation.

namespace CacheSections
{
struct Section
{
    struct Methods
    {
        void* reserved[2];
        const char* (*GetName)(Section*);
    }* methods;
};
struct Manager
{
    byte reserved[0xe0];
    Section** sections;
    byte storage[16];
    int count;
};
static FORCEINLINE int Compare(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}
using namespace CacheSections;

// @decomp va=0x1401f83c0 symbol=FindCacheSectionIndex_1401F83C0 status=cleaned name=FindCacheSectionIndex subsys=engine_core
extern "C" DECOMP_NOINLINE int FindCacheSectionIndex_1401F83C0(const Manager* manager, const char* name)
{
    for (int index = 0; index < manager->count; ++index)
    {
        Section* section = manager->sections[index];
        if (!Compare(section->methods->GetName(section), name))
            return index;
    }
    return -1;
}
} // namespace src_u3

// --- Merged from ec1_cache_touch_clone.cpp ---
namespace src_u4 {
// Source Engine engine: CDataCacheSection::TouchCacheItem and LockCount helpers.

namespace DataManager
{
struct Resource
{
    u16 locks, serial;
    void* store;
    u16 prev, next;
};

struct Lists
{
    Resource* entries;
    byte reserved[0x4c];
    int count;
    byte tail[8];

    FORCEINLINE bool Valid(u16 i) const
    {
        return i < count && (entries[i].prev != i || entries[i].next == i);
    }
};

struct Manager
{
    virtual void Lock() = 0;
    virtual bool TryLock() = 0;
    virtual void Unlock() = 0;
    virtual ~Manager() = default;
    virtual void DestroyResourceStorage(void*) = 0;
    virtual size_t GetRealSize(void*) = 0;
    size_t target, used;
    Lists lists;
    u16 lru, locked, freeList;

    FORCEINLINE u16 FromHandle(size_t handle) const
    {
        u16 serial = u16(unsigned(handle) >> 16);
        u16 i = u16(handle) - 1;
        if (lists.Valid(i) && lists.entries[i].serial == serial)
            return i;
        return 0xffff;
    }
};

struct Guard
{
    Manager* manager;
    explicit Guard(Manager* m) : manager(m) { m->Lock(); }
    ~Guard() { manager->Unlock(); }
};

extern "C" void Unlink_140480F00(Lists*, u16, u16);
extern "C" void LinkBefore_140481700(Lists*, u16, u16, u16);
}
using namespace DataManager;

static FORCEINLINE void TouchByIndex(Manager* m, u16 i)
{
    if (i != 0xffff && !m->lists.entries[i].locks)
    {
        Unlink_140480F00(&m->lists, m->lru, i);
        LinkBefore_140481700(&m->lists, m->lru, 0xffff, i);
    }
}

namespace
{
struct CacheSection
{
    void* methods;
    Manager* pool;
};
}

// @decomp va=0x1401f68e0 symbol=TouchCacheItem_1401F68E0 status=cleaned name=CDataCacheSection::TouchCacheItem subsys=engine_core
extern "C" DECOMP_NOINLINE bool TouchCacheItem_1401F68E0(CacheSection* section, size_t handle)
{
    Manager* manager = section->pool;
    Guard guard(manager);
    const u16 index = manager->FromHandle(handle);
    TouchByIndex(manager, index);
    return true;
}

// @decomp va=0x1401f5ec0 symbol=LockCount_1401F5EC0 status=cleaned name=LockCount subsys=engine_core
extern "C" DECOMP_NOINLINE int LockCount_1401F5EC0(Manager* manager, size_t handle)
{
    Guard guard(manager);
    int count = 0;
    const u16 index = manager->FromHandle(handle);
    if (index != 0xffff)
        count = manager->lists.entries[index].locks;
    return count;
}
} // namespace src_u4

// --- Merged from ec1_clear_buffers.cpp ---
namespace src_u5 {
// Source Engine engine: ClearBuffers implementation.

namespace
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
struct Buffer
{
    u64 capacity;
    u32 count;
    void* memory;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x1401fb480 symbol=ClearBuffers_1401FB480 status=cleaned name=ClearBuffers subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearBuffers_1401FB480(Buffer* buffers)
{
    size_t remaining = 3;
    auto* current = buffers + remaining;
    do
    {
        Allocator* allocator = g_Allocator_14D40B538;
        --current;
        void* data = current->memory;
        --remaining;
        if (!allocator)
        {
            allocator = CreateAllocator_140462930();
            g_Allocator_14D40B538 = allocator;
        }
        allocator->Free(data);
        current->memory = nullptr;
        current->capacity = 0;
        current->count = 0;
    } while (remaining);
}
} // namespace src_u5

// --- Merged from ec1_convar_link_large.cpp ---
namespace src_u6 {
// Source Engine engine: CCvarQuery::AreConVarsLinkable implementation.

namespace
{
struct ConCommandBase
{
    virtual void Release() = 0;
    virtual bool IsCommand() const = 0;
    virtual bool IsFlagSet(int) const = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual const char* GetName() const = 0;
};
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
}

// @decomp va=0x140211a30 symbol=AreConVarsLinkable_140211A30 status=cleaned name=CCvarQuery::AreConVarsLinkable subsys=engine_core
extern "C" DECOMP_NOINLINE bool AreConVarsLinkable_140211A30(void*, const ConCommandBase* child, const ConCommandBase* parent)
{
    char error[512];
    bool childReplicated = child->IsFlagSet(0x2000);
    bool parentReplicated = parent->IsFlagSet(0x2000);
    if (childReplicated && parentReplicated)
    {
        if (child->IsFlagSet(32) || parent->IsFlagSet(32))
        {
            Format_14047CBE0(error, sizeof(error), "FCVAR_REPLICATED can't also be FCVAR_PROTECTED (%s)\n", child->GetName());
            return false;
        }
        if (child->IsCommand() || parent->IsCommand())
        {
            Format_14047CBE0(error, sizeof(error), "FCVAR_REPLICATED not valid on ConCommands (%s)\n", child->GetName());
            return false;
        }
        if (child->IsFlagSet(8) && !parent->IsFlagSet(4))
        {
            Format_14047CBE0(error, sizeof(error), "For FCVAR_REPLICATED, ConVar must be defined in client and game .dlls (%s)\n", child->GetName());
            return false;
        }
        return true;
    }
    if (childReplicated || parentReplicated)
    {
        Format_14047CBE0(error, sizeof(error), "Both ConVars must be marked FCVAR_REPLICATED for linkage to work (%s)\n", child->GetName());
        return false;
    }
    else if (parent->IsFlagSet(4))
    {
        Format_14047CBE0(error, sizeof(error), "Parent cvar in server.dll not allowed (%s)\n", child->GetName());
        return false;
    }
    return true;
}
} // namespace src_u6

// --- Merged from ec1_copy_strings_large.cpp ---
namespace src_u7 {
// Source Engine engine: CopyString and CopyStringContents helpers.

namespace
{
struct String
{
    union
    {
        char local[16];
        char* heap;
    };
    size_t length;
    size_t capacity;
};
extern "C" char* AllocString_1401E1650(size_t);

// Preserve the standalone copy routine's separate field stores and epilogue.
template<bool DistinctStores = false>
static FORCEINLINE void Copy(String* dest, const String* source)
{
    using StringStores = std::conditional_t<DistinctStores, volatile String, String>;
    auto* stores = static_cast<StringStores*>(dest);
    const size_t length = source->length;
    const char* data = source->capacity < 16 ? source->local : source->heap;
    if (length < 16)
    {
        memcpy(dest->local, data, 16);
        stores->length = length;
        stores->capacity = 15;
        return;
    }
    size_t capacity = length | 15;
    if (capacity > INTPTR_MAX)
        capacity = INTPTR_MAX;
    char* heap = AllocString_1401E1650(capacity + 1);
    dest->heap = heap;
    memcpy(heap, data, length + 1);
    stores->length = length;
    stores->capacity = capacity;
    if (DistinctStores)
        _ReadWriteBarrier();
}
}

// @decomp va=0x1401e1200 symbol=CopyString_1401E1200 status=cleaned name=CopyString subsys=engine_core
extern "C" DECOMP_NOINLINE String* CopyString_1401E1200(String* dest, const String* source)
{
    dest->length = 0;
    dest->capacity = 0;
    Copy(dest, source);
    return dest;
}

// @decomp va=0x1401e1570 symbol=CopyStringContents_1401E1570 status=cleaned name=CopyStringContents subsys=engine_core
extern "C" DECOMP_NOINLINE void CopyStringContents_1401E1570(String* dest, const String* source)
{
    Copy<true>(dest, source);
}
} // namespace src_u7

// --- Merged from ec1_find_cached_model_large.cpp ---
namespace src_u8 {
// Source Engine engine: CMDLCache__FindCachedMDL implementation.

namespace
{
struct ModelRef
{
    byte pad[0x870];
    void* cache;
    ModelRef* prev;
    ModelRef* next;
    u16 handle;
};
struct Entry
{
    byte pad[0x14];
    u16 handle;
    byte reserved[0x42];
    ModelRef* first;
    byte pad60[0x20];
    byte lock[0x18];
};
extern "C" void Lock_1401E2FB0(void*);
extern "C" void Unlock_1401E30A0(void*);
struct Guard
{
    void* lock;
    explicit Guard(void* p) : lock(p) { Lock_1401E2FB0(lock); }
    ~Guard() { Unlock_1401E30A0(lock); }
};
}

// @decomp va=0x1401e7670 symbol=FindCachedMDL_1401E7670 status=cleaned name=CMDLCache__FindCachedMDL subsys=engine_core
extern "C" DECOMP_NOINLINE void FindCachedMDL_1401E7670(void* cache, Entry* entry, ModelRef* ref)
{
    if (!ref)
        return;
    Guard guard(entry->lock);
    ref->next = entry->first;
    if (entry->first)
        entry->first->prev = ref;
    entry->first = ref;
    ref->cache = cache;
    ref->handle = entry->handle;
}
} // namespace src_u8

// --- Merged from ec1_format_temporary.cpp ---
namespace src_u9 {
// Source Engine engine: FormatTemporaryString and CEngineClient::FormatTemporaryClientString helpers.

extern "C" u64* PrintfOptions_1401B5A00();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);

static FORCEINLINE int FormatTemporary(const char* message, va_list arguments)
{
    char buffer[4096];
    const u64 options = *PrintfOptions_1401B5A00() | 1;
    return Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, arguments);
}

// @decomp va=0x1402159a0 symbol=FormatTemporaryString_1402159A0 status=cleaned name=FormatTemporaryString subsys=engine_core
extern "C" DECOMP_NOINLINE int FormatTemporaryString_1402159A0(const char* format, ...)
{
    const char* message = format;
    va_list args;
    va_start(args, format);
    char buffer[4096];
    auto savedArgs = args;
    const u64 options = *PrintfOptions_1401B5A00() | 1;
    int count = Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, savedArgs);
    va_end(args);
    return count;
}

// @decomp va=0x1402044d0 symbol=FormatTemporaryClientString_1402044D0 status=cleaned name=CEngineClient::FormatTemporaryClientString subsys=engine_core
extern "C" DECOMP_NOINLINE int FormatTemporaryClientString_1402044D0(void*, uintptr_t, const char* format, ...)
{
    const char* message = format;
    va_list args;
    va_start(args, format);
    char buffer[4096];
    const auto savedArgs = args;
    const u64 options = *PrintfOptions_1401B5A00() | 1;
    int count = Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, savedArgs);
    va_end(args);
    return count;
}
} // namespace src_u9

// --- Merged from ec1_insert_cache_tree.cpp ---
namespace src_u10 {
// Source Engine engine: InsertCacheTreeEntry implementation.

namespace
{
using Entry = void*;

struct Node
{
    int left, right, parent, tag;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};
extern "C" Node* TreeLinks_1401F8A50(Tree*, int);

extern "C" int NewNode_1401F88A0(Tree*);
extern "C" void Rebalance_1401F8AE0(Tree*, int);
}

// @decomp va=0x1401f87a0 symbol=InsertCacheTreeEntry_1401F87A0 status=cleaned name=InsertCacheTreeEntry subsys=engine_core
extern "C" DECOMP_NOINLINE int InsertCacheTreeEntry_1401F87A0(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = TreeLinks_1401F8A50(tree, index)->left;
            left = true;
        }
        else
        {
            index = TreeLinks_1401F8A50(tree, index)->right;
            left = false;
        }
    }
    index = NewNode_1401F88A0(tree);
    Node& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = -1;
    node.tag = 0;
    if (parent != -1)
    {
        Node& branch = tree->nodes[parent];
        if (left)
            branch.left = index;
        else
            branch.right = index;
    }
    else
        tree->root = index;
    Rebalance_1401F8AE0(tree, index);
    ++tree->count;
    tree->nodes[index].entry = *entry;
    return index;
}
} // namespace src_u10

// --- Merged from ec1_model_cache_detach.cpp ---
namespace src_u11 {
// Source Engine engine: CMDLCache::DetachModelCache implementation.

namespace
{
struct ModelCache
{
    byte reserved[0x68];
    u8 flags;
};

struct CacheObserver
{
    struct Methods
    {
        void* reserved[78];
        void (*removeFirst)(CacheObserver*, void (*)());
        void* reserved4F;
        void (*removeSecond)(CacheObserver*, void (*)());
    }* methods;
};

extern "C" CacheObserver* g_CacheObserver_14D40B320;
extern "C" void ModelCallback_1401E3CD0();
extern "C" void ModelCallback_1401E3CE0();
}

// @decomp va=0x1401e5800 symbol=DetachModelCache_1401E5800 status=cleaned name=CMDLCache::DetachModelCache subsys=engine_core
extern "C" DECOMP_NOINLINE void DetachModelCache_1401E5800(ModelCache* cache)
{
    if (cache->flags & 2)
    {
        if (g_CacheObserver_14D40B320)
        {
            g_CacheObserver_14D40B320->methods->removeFirst(g_CacheObserver_14D40B320, ModelCallback_1401E3CD0);
            g_CacheObserver_14D40B320->methods->removeSecond(g_CacheObserver_14D40B320, ModelCallback_1401E3CE0);
        }
        cache->flags &= ~2;
    }
}
} // namespace src_u11

// --- Merged from ec1_model_hardware.cpp ---
namespace src_u12 {
// Source Engine engine: CMDLCache__GetHardwareData, CMDLCache__GetPhysicsGeometry, CMDLCache::GetModelReferenceData, and 2 more helpers.

namespace
{
struct PhysicsGeometry
{
    byte reserved[0x10];
    void* data;
};

struct ModelHandleData
{
    u16 handle;
    byte reserved[0x1e];
    PhysicsGeometry* geometry;
};

struct ModelHardware
{
    struct ModelReference
    {
        void* data;
        const ModelHandleData* handles;
    }* reference;
    byte reserved[10];
    byte flags;
    byte padding[13];
    struct Hardware
    {
        byte reserved[0x40];
        u64 streamHandle;
        u32 streamCount;
    }* hardware;
    byte streamRequest[1];
};

struct CacheEntry
{
    byte reserved[0x10];
    ModelHardware* model;
};

extern "C" CacheEntry* g_ModelCacheEntries_14172E0A0;
extern "C" void* g_ModelCacheLock_14172E0C8;
extern "C" void* g_ModelDataLock_15FA44BC0;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" void CheckData_1401EB950(const u16*, size_t);
struct StreamBackend
{
    struct Methods
    {
        void* reserved[11];
        void (*release)(StreamBackend*, void*);
    }* methods;
};

extern "C" StreamBackend* g_StreamBackend_14D40B330;
extern "C" bool g_ModelCacheReady_165C4D15B;
extern "C" void* PrepareModel_1401E7900(void*, u16, void*);

struct ModelStamp
{
    byte state;
    byte reserved[15];
};
extern "C" ModelStamp g_ModelStamps_1660AD180[];
}

// @decomp va=0x1401e72d0 symbol=GetModelHardwareData_1401E72D0 status=cleaned name=CMDLCache__GetHardwareData subsys=engine_core
extern "C" DECOMP_NOINLINE void* GetModelHardwareData_1401E72D0(void*, u16 handle)
{
    EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
    const ModelHardware* model = g_ModelCacheEntries_14172E0A0[handle].model;
    LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
    if (const auto* reference = model->reference)
    {
        const auto* handles = reference->handles;
        AcquireSRWLockExclusive(&g_ModelDataLock_15FA44BC0);
        CheckData_1401EB950(reinterpret_cast<const u16*>(handles), 1);
        ReleaseSRWLockExclusive(&g_ModelDataLock_15FA44BC0);
    }
    if (model->flags & 1)
        return reinterpret_cast<byte*>(model->hardware) + 0x10;
    return nullptr;
}

// @decomp va=0x1401e6590 symbol=GetModelPhysicsGeometry_1401E6590 status=cleaned name=CMDLCache__GetPhysicsGeometry subsys=engine_core
extern "C" DECOMP_NOINLINE void* GetModelPhysicsGeometry_1401E6590(void*, u16 handle)
{
    if (handle != u16(-1))
    {
        EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
        const ModelHardware* model = g_ModelCacheEntries_14172E0A0[handle].model;
        LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
        if (const auto* geometry = model->reference->handles->geometry)
            return geometry->data;
    }
    return nullptr;
}

// @decomp va=0x1401e7c90 symbol=GetModelReferenceData_1401E7C90 status=cleaned name=CMDLCache::GetModelReferenceData subsys=engine_core
extern "C" DECOMP_NOINLINE void* GetModelReferenceData_1401E7C90(void* cache, u16 handle)
{
    void* data = PrepareModel_1401E7900(cache, handle, nullptr);
    if (!data)
        return data;
    EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
    const ModelHardware* model = g_ModelCacheEntries_14172E0A0[handle].model;
    LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
    return model->reference->data;
}

// @decomp va=0x1401e5d50 symbol=ReleaseModelStream_1401E5D50 status=cleaned name=CMDLCache::ReleaseModelStream subsys=engine_core
extern "C" DECOMP_NOINLINE void ReleaseModelStream_1401E5D50(void*, u16 handle)
{
    if (g_ModelCacheReady_165C4D15B)
    {
        EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
        ModelHardware* model = g_ModelCacheEntries_14172E0A0[handle].model;
        LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
        g_StreamBackend_14D40B330->methods->release(g_StreamBackend_14D40B330, model->streamRequest);
        if (auto* hardware = model->hardware)
        {
            hardware->streamHandle = 0;
            hardware->streamCount = 0;
        }
    }
}

// @decomp va=0x1401e7200 symbol=CheckModelState_1401E7200 status=cleaned name=CMDLCache::CheckModelState subsys=engine_core
extern "C" DECOMP_NOINLINE bool CheckModelState_1401E7200(void*, u16 handle)
{
    EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
    const ModelHardware* model = g_ModelCacheEntries_14172E0A0[handle].model;
    LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
    if (const auto* reference = model->reference)
    {
        const u16 dataHandle = reference->handles->handle;
        AcquireSRWLockExclusive(&g_ModelDataLock_15FA44BC0);
        const bool ready = g_ModelStamps_1660AD180[dataHandle].state == 6;
        ReleaseSRWLockExclusive(&g_ModelDataLock_15FA44BC0);
        return ready;
    }
    return true;
}
} // namespace src_u12

// --- Merged from ec1_model_shutdown.cpp ---
namespace src_u13 {
// Source Engine engine: CMDLCache::ShutdownModelCache implementation.

namespace
{
struct Links
{
    u16 left, right, parent, color;
};
struct Node
{
    Links links;
    void* value;
};
struct Tree
{
    void* compare;
    Node* nodes;
    size_t capacity, growSize;
    u16 root;
};
struct Cache
{
    void* methods;
    Tree tree;
    byte reserved[0x38];
    u8 flags;
};
struct CvarRegistry
{
    struct Methods
    {
        void* reserved[11];
        void (*unregister)(CvarRegistry*, int);
    }* methods;
};

constexpr u16 Invalid = 0xffff;
extern "C" Links* Links_1401EA0E0(Tree*, u16);
extern "C" void FreeModelEntry_1401E5C20(Cache*, u16);
extern "C" void TreeFreeValues_1401E99F0(Tree*);
extern "C" void PurgeTree_1401E9BB0(Tree*);
extern "C" void* g_ModelCacheLock_14172E0C8;
extern "C" int (*g_IsQueued_14C1DF2F8)();
extern "C" void (*g_Flush_14C1DF330)();
extern "C" CvarRegistry* g_Cvar_14D40B348;
extern "C" bool g_Registered_14D40BB0A;
extern "C" int g_DllId_14171C19C;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

static FORCEINLINE u16 Left(Tree& tree, u16 i) { return Links_1401EA0E0(&tree, i)->left; }
static FORCEINLINE u16 Right(Tree& tree, u16 i) { return Links_1401EA0E0(&tree, i)->right; }
static FORCEINLINE u16 Parent(Tree& tree, u16 i) { return Links_1401EA0E0(&tree, i)->parent; }

static FORCEINLINE u16 First(Tree& tree, u16 i)
{
    while (Left(tree, i) != Invalid)
        i = Left(tree, i);
    return i;
}

static FORCEINLINE u16 Next(Tree& tree, u16 i)
{
    if (Right(tree, i) != Invalid)
        return First(tree, Right(tree, i));
    u16 parent = Parent(tree, i);
    while (Right(tree, Parent(tree, i)) == i)
    {
        i = parent;
        if (i == Invalid)
            break;
        parent = Parent(tree, i);
    }
    return parent;
}
}

// @decomp va=0x1401e5910 symbol=ShutdownModelCache_1401E5910 status=cleaned name=CMDLCache::ShutdownModelCache subsys=engine_core
extern "C" DECOMP_NOINLINE void ShutdownModelCache_1401E5910(Cache* cache)
{
    if (!(cache->flags & 4))
        return;
    if (g_IsQueued_14C1DF2F8())
        g_Flush_14C1DF330();
    EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
    for (u16 i = First(cache->tree, cache->tree.root); i != Invalid; i = Next(cache->tree, i))
        FreeModelEntry_1401E5C20(cache, i);
    TreeFreeValues_1401E99F0(&cache->tree);
    PurgeTree_1401E9BB0(&cache->tree);
    LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
    if (g_Cvar_14D40B348 && g_Registered_14D40BB0A)
    {
        g_Cvar_14D40B348->methods->unregister(g_Cvar_14D40B348, g_DllId_14171C19C);
        g_DllId_14171C19C = -1;
        g_Registered_14D40BB0A = false;
    }
    cache->flags &= ~4;
}
} // namespace src_u13

// --- Merged from ec1_model_vector.cpp ---
namespace src_u14 {
// Source Engine engine: InitIntVectorStorage and FastRemoveModelPointer helpers.

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

template<class T> struct VectorStorage
{
    T* data;
    ptrdiff_t capacity;
    ptrdiff_t grow;
    int count;
};

FORCEINLINE int FindPointer(const VectorStorage<void*>& self, void* const& value)
{
    for (int i = 0; i < self.count; ++i)
    {
        if (self.data[i] == value)
            return i;
    }
    return -1;
}

}

// @decomp va=0x1401e9980 symbol=InitIntVectorStorage_1401E9980 status=cleaned name=InitIntVectorStorage subsys=engine_core
extern "C" DECOMP_NOINLINE VectorStorage<int>* InitIntVectorStorage_1401E9980(VectorStorage<int>* __restrict self, int grow, ptrdiff_t capacity)
{
    self->grow = grow;
    self->data = nullptr;
    self->capacity = capacity;
    if (capacity)
    {
        const size_t bytes = capacity * sizeof(int);
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        self->data = static_cast<int*>(g_Allocator_14D40B538->Alloc(bytes));
    }
    return self;
}


// @decomp va=0x1401e9920 symbol=FastRemoveModelPointer_1401E9920 status=cleaned name=FastRemoveModelPointer subsys=engine_core
extern "C" DECOMP_NOINLINE bool FastRemoveModelPointer_1401E9920(VectorStorage<void*>* self, void* const& value)
{
    const int index = FindPointer(*self, value);
    if (index == -1)
        return false;
    if (self->count > 0)
    {
        if (index != self->count - 1)
            self->data[index] = self->data[self->count - 1];
        --self->count;
    }
    return true;
}
} // namespace src_u14

// --- Merged from ec1_overlay_axes_large.cpp ---
namespace src_u15 {
// Source Engine engine: CIVDebugOverlay::AddCoordFrameOverlay implementation.

namespace
{
struct Vector
{
    float x, y, z;
};
struct RGB
{
    int r, g, b;
};
struct Matrix
{
    float row[3][4];
};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) __declspec(noalias) void LeaveCriticalSection(void*);
extern "C" byte g_OverlayLock_160676D40[];
extern "C" const RGB g_DefaultAxes_1427D7A20[3];
extern "C" void AddLine_140207B90(const Vector*, const Vector*, int, int, int, int, bool, float);
}

// @decomp va=0x1402090e0 symbol=AddCoordFrameOverlay_1402090E0 status=cleaned name=CIVDebugOverlay::AddCoordFrameOverlay subsys=engine_core
extern "C" DECOMP_NOINLINE void AddCoordFrameOverlay_1402090E0(void*, const Matrix* m, float scale, const RGB* colors)
{
    EnterCriticalSection(g_OverlayLock_160676D40);
    Vector origin = { m->row[0][3], m->row[1][3], m->row[2][3] };
    if (!colors)
        colors = g_DefaultAxes_1427D7A20;
    for (int i = 0; i < 3; ++i)
    {
        Vector end = {
            scale * m->row[0][i] + m->row[0][3],
            scale * m->row[1][i] + m->row[1][3],
            scale * m->row[2][i] + m->row[2][3]
        };
        AddLine_140207B90(&origin, &end, colors[i].r, colors[i].g, colors[i].b, 255, true, 0.01023f);
    }
    LeaveCriticalSection(g_OverlayLock_160676D40);
}
} // namespace src_u15

// --- Merged from ec1_pending_entries.cpp ---
namespace src_u16 {
// Source Engine engine: RecyclePendingEntries implementation.

namespace
{
struct PendingEntry
{
    u64 reserved;
    void* first;
    void* second;
    void* third;
    byte padding[16];
};

struct PendingEntries
{
    byte reserved[0x10];
    PendingEntry entries[32];
    int count;
};

extern "C" byte g_FreeEntryList_14D4F3D20[];
extern "C" byte g_FreeSecondaryList_14D4F3D10[];
extern "C" __declspec(dllimport) void* InterlockedPushEntrySList(void*, void*);
}

// @decomp va=0x1401d9ef0 symbol=RecyclePendingEntries_1401D9EF0 status=cleaned name=RecyclePendingEntries subsys=engine_core
extern "C" DECOMP_NOINLINE void RecyclePendingEntries_1401D9EF0(PendingEntries* queue)
{
    for (int i = 0; i < queue->count; ++i)
    {
        const auto& entry = queue->entries[i];
        InterlockedPushEntrySList(g_FreeEntryList_14D4F3D20, entry.first);
        InterlockedPushEntrySList(g_FreeSecondaryList_14D4F3D10, entry.second);
        InterlockedPushEntrySList(g_FreeEntryList_14D4F3D20, entry.third);
    }
    queue->count = 0;
}
} // namespace src_u16

// --- Merged from ec1_print_changed_convars.cpp ---
namespace src_u17 {
// Source Engine engine: PrintChangedConVars and PrintConVarsByFlag helpers.

namespace
{
struct ConVar
{
    struct Methods
    {
        void* pad;
        bool (*isCommand)(ConVar*);
        bool (*hasFlag)(ConVar*, int);
    }* methods;
    u8 reserved[0x30];
    int flags;
    int pad;
    struct ValueMethods
    {
        void* pad[5];
        const char* (*name)(ValueMethods**);
        void* reserved;
        int (*slot)(ValueMethods**);
    }* valueMethods;
    ConVar* parent;
    const char* defaultValue;
    const char* currentValue;

    const char* value() const
    {
        if (flags & 0x1000)
            return "FCVAR_NEVER_AS_STRING";
        const char* str = parent->currentValue;
        return str ? str : "";
    }
};
struct Iterator
{
    struct Methods
    {
        void (*first)(Iterator*);
        void (*next)(Iterator*);
        bool (*valid)(Iterator*);
        ConVar* (*get)(Iterator*);
        void (*destroy)(Iterator*, int);
    }* methods;
};
struct ScopedIterator
{
    Iterator* it;
    ScopedIterator(Iterator* p) : it(p) {}
    ~ScopedIterator() { it->methods->destroy(it, 1); }
    Iterator* operator->() const { return it; }
    operator Iterator*() const { return it; }
};
struct CvarSystem
{
    struct Methods
    {
        void* pad[41];
        Iterator* (*createIterator)(CvarSystem*);
    }* methods;
};
}

extern "C" CvarSystem* g_cvars_14D40B348;
extern "C" int Compare_140466D30(const char*, const char*);


extern "C" void PrintConVarDescription_140470890(ConVar*);

// @decomp va=0x140213d10 symbol=PrintChangedConVars_140213D10 status=cleaned name=PrintChangedConVars subsys=engine_core
extern "C" DECOMP_NOINLINE void PrintChangedConVars_140213D10()
{
    constexpr int developmentOnly = 2;
    constexpr int hidden = 16;
    ScopedIterator it = g_cvars_14D40B348->methods->createIterator(g_cvars_14D40B348);
    for (it->methods->first(it); it->methods->valid(it); it->methods->next(it))
    {
        ConVar* var = it->methods->get(it);
        if (var->methods->isCommand(var) || var->methods->hasFlag(var, developmentOnly) || var->methods->hasFlag(var, hidden))
            continue;
        if (Compare_140466D30(var->parent->defaultValue, var->value()))
            PrintConVarDescription_140470890(var);
    }
}


namespace
{
struct CommandArgs
{
    int reserved;
    int argc;
    byte storage[0x408];
    const char* argv[2];
};

struct FlagName
{
    int mask;
    const char* name;
    const char* abbreviation;
};
extern "C" FlagName g_FlagNames_141716E60[16];
}

// @decomp va=0x140213ba0 symbol=PrintConVarsByFlag_140213BA0 status=cleaned name=PrintConVarsByFlag subsys=engine_core
extern "C" DECOMP_NOINLINE void PrintConVarsByFlag_140213BA0(const CommandArgs* args)
{
    if (args->argc < 2)
        return;
    const char* name = args->argv[1];
    ScopedIterator it = g_cvars_14D40B348->methods->createIterator(g_cvars_14D40B348);
    for (it->methods->first(it); it->methods->valid(it); it->methods->next(it))
    {
        ConVar* var = it->methods->get(it);
        if (var->methods->hasFlag(var, 2) || var->methods->hasFlag(var, 16))
            continue;
        // Walk the name field of each flag record.
        const auto* flag = reinterpret_cast<const byte*>(&g_FlagNames_141716E60) + offsetof(FlagName, name);
        s64 remaining = 16;
        do
        {
            const int mask = *reinterpret_cast<const int*>(flag - offsetof(FlagName, name));
            if (var->methods->hasFlag(var, mask) && Compare_140466D30(*reinterpret_cast<const char* const*>(flag), name) == 0)
                PrintConVarDescription_140470890(var);
            flag += sizeof(FlagName);
        } while (--remaining);
    }
}
} // namespace src_u17

// --- Merged from ec1_purge_buffer.cpp ---
namespace src_u18 {
// Source Engine engine: PurgeBuffer implementation.

// @decomp va=0x1401c1f20 symbol=PurgeBuffer_1401C1F20 status=cleaned name=PurgeBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeBuffer_1401C1F20(BufferCleanup::Buffer* buffer)
{
    BufferCleanup::Purge(*buffer);
}
} // namespace src_u18

// --- Merged from ec1_script_compare.cpp ---
namespace src_u19 {
// Source Engine engine: CScriptLib::CompareScriptFileTimes implementation.

namespace
{
struct ScriptFileSystem
{
    void* base;
    struct Files
    {
        struct Methods
        {
            void* reserved[13];
            unsigned (*timestamp)(Files*, const char*, const char*);
        }* methods;
    } files;
};

extern "C" ScriptFileSystem* g_ScriptFileSystem_14D40B390;
}

// @decomp va=0x1401e18b0 symbol=CompareScriptFileTimes_1401E18B0 status=cleaned name=CScriptLib::CompareScriptFileTimes subsys=engine_core
extern "C" DECOMP_NOINLINE int CompareScriptFileTimes_1401E18B0(void*, const char* first, const char* second)
{
    auto* files = &g_ScriptFileSystem_14D40B390->files;
    unsigned left = files->methods->timestamp(files, first, nullptr);
    files = &g_ScriptFileSystem_14D40B390->files;
    unsigned right = files->methods->timestamp(files, second, nullptr);
    if (left == unsigned(-1))
        left = 0;
    if (right == unsigned(-1))
        right = 0;
    if (left < right)
        return -1;
    return left > right;
}
} // namespace src_u19

// --- Merged from ec1_search_names.cpp ---
namespace src_u20 {
// Source Engine engine: FindNameIndex implementation.

namespace
{
struct NamedRecord
{
    void* data;
    const char* name;
};
struct NameIndex
{
    int aliasCount, recordCount;
    const NamedRecord* const* records;
    const char* const* aliases;
};
static FORCEINLINE int CompareName(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }
    }
}
// Keep the comparator out of line for the record index.
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return CompareName(left, right);
}
}

// @decomp va=0x1401ee220 symbol=FindNameIndex_1401EE220 status=cleaned name=FindNameIndex subsys=engine_core
extern "C" DECOMP_NOINLINE int FindNameIndex_1401EE220(const NameIndex* index, const char* name)
{
    int first = 0;
    int last = index->aliasCount;
    if (last > 0)
    {
        const char* const* aliases = index->aliases;
        do
        {
            const int middle = (first + last) / 2;
            const int order = CompareName(name, aliases[middle]);
            if (order < 0)
                last = middle;
            else if (order <= 0)
                return index->recordCount + middle;
            else
                first = middle + 1;
        } while (first < last);
    }

    first = 0;
    last = index->recordCount;
    if (last > 0)
    {
        const NamedRecord* const* records = index->records;
        do
        {
            const int middle = (first + last) / 2;
            const int order = Compare_140466D30(name, records[middle]->name);
            if (order < 0)
                last = middle;
            else if (order <= 0)
                return middle;
            else
                first = middle + 1;
        } while (first < last);
    }
    return -1;
}
} // namespace src_u20

// --- Merged from ec1_select_tables_large.cpp ---
namespace src_u21 {
// Source Engine engine: SelectTables implementation.

namespace
{
struct Tables
{
    byte reserved[64];
    bool alternate[2];
    byte padding[38];
    const void* code[2];
    unsigned mode[2];
    const void* lookup[2];
};
extern "C" const byte __ImageBase;
extern "C" const byte g_Code19_1412FE690[], g_Code17_1412FD910[], g_Code9_1412FD1A8[];
extern "C" const byte g_Lookup19_1412FDC10[], g_Lookup17_1412FCA80[], g_Lookup9_1412FCE30[];
}

// @decomp va=0x1401c1440 symbol=SelectTables_1401C1440 status=cleaned name=SelectTables subsys=engine_core
extern "C" DECOMP_NOINLINE unsigned SelectTables_1401C1440(Tables* t, unsigned index, unsigned mode, unsigned bits)
{
    if (mode < 18)
    {
        t->mode[index] = mode;
        t->code[index] = nullptr;
        auto standard = reinterpret_cast<const void* const*>(&__ImageBase + 0x12fdde0);
        auto alternate = reinterpret_cast<const void* const*>(&__ImageBase + 0x12fdeb0);
        t->lookup[index] = t->alternate[index] ? alternate[mode] : standard[mode];
        return bits;
    }
    switch (bits)
    {
    case 0:
        t->code[index] = g_Code9_1412FD1A8;
        t->mode[index] = 9;
        t->lookup[index] = g_Lookup9_1412FCE30;
        return 0;
    case 1:
        t->code[index] = g_Code17_1412FD910;
        t->mode[index] = 17;
        t->lookup[index] = g_Lookup17_1412FCA80;
        return 0;
    }
    t->code[index] = g_Code19_1412FE690;
    t->mode[index] = 19;
    t->lookup[index] = g_Lookup19_1412FDC10;
    return bits - 2;
}
} // namespace src_u21

// --- Merged from ec1_studio_resources.cpp ---
namespace src_u22 {
// Source Engine engine: CStudioVCollide::deleting_destructor, CStudioPhysicsGeoms::deleting_destructor, and CStudioHWDataRef::DestroyStudioHardwareRef helpers.

namespace
{
struct PhysicsServices
{
    struct Methods
    {
        void* reserved[14];
        void (*release)(PhysicsServices*, void*);
    }* methods;
};
extern "C" PhysicsServices* g_PhysicsServices_14D40B338;
extern "C" PhysicsServices* g_HardwareServices_14D40B330;
extern "C" void ReleaseGeometries_140A8CBF0(void*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void* g_CollideMethods_141324AD8[];
extern "C" void* g_PhysicsGeometryMethods_141324D30[];
extern "C" void* g_StudioHardwareMethods_141324A60[];
extern "C" void* g_StudioResourceMethods_141324D00[];

struct StudioCollide
{
    void** volatile methods;
    void* reserved;
    byte collision[0x20];
};
struct StudioGeometry
{
    void** volatile methods;
    void* reserved;
    void* geometries;
};
struct StudioHardwareRef
{
    void** volatile methods;
    void* reserved;
    byte storage[0x48];
};
}

// @decomp va=0x1401e3730 symbol=DestroyStudioCollision_1401E3730 status=cleaned name=CStudioVCollide::deleting_destructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* DestroyStudioCollision_1401E3730(StudioCollide* object, unsigned flags)
{
    object->methods = g_CollideMethods_141324AD8;
    g_PhysicsServices_14D40B338->methods->release(g_PhysicsServices_14D40B338, object->collision);
    object->methods = g_StudioResourceMethods_141324D00;
    if (flags & 1)
        SizedDelete_14117FCF0(object, sizeof(*object));
    return object;
}

// @decomp va=0x1401e3790 symbol=DestroyStudioGeometries_1401E3790 status=cleaned name=CStudioPhysicsGeoms::deleting_destructor subsys=engine_core
extern "C" DECOMP_NOINLINE void* DestroyStudioGeometries_1401E3790(StudioGeometry* object, unsigned flags)
{
    object->methods = g_PhysicsGeometryMethods_141324D30;
    ReleaseGeometries_140A8CBF0(object->geometries);
    object->methods = g_StudioResourceMethods_141324D00;
    if (flags & 1)
        SizedDelete_14117FCF0(object, sizeof(*object));
    return object;
}

// @decomp va=0x1401e3930 symbol=DestroyStudioHardwareRef_1401E3930 status=cleaned name=CStudioHWDataRef::DestroyStudioHardwareRef subsys=engine_core
extern "C" DECOMP_NOINLINE void* DestroyStudioHardwareRef_1401E3930(StudioHardwareRef* object, unsigned flags)
{
    object->methods = g_StudioHardwareMethods_141324A60;
    g_HardwareServices_14D40B330->methods->release(g_HardwareServices_14D40B330, object->storage);
    object->methods = g_StudioResourceMethods_141324D00;
    if (flags & 1)
        SizedDelete_14117FCF0(object, sizeof(*object));
    return object;
}
} // namespace src_u22

// --- Merged from ec1_trace_list_clone.cpp ---
namespace src_u23 {
// Source Engine engine: CTraceListData::deleting_destructor implementation.

namespace
{
struct TraceBuffer
{
    BufferCleanup::Buffer storage;
    size_t position;
    byte scratch[0x400];
    size_t count;
    byte reserved[0x30];

    FORCEINLINE void Destroy()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct TraceList
{
    void** methods;
    TraceBuffer buffer;
};

static_assert(sizeof(TraceList) == 0x460, "Trace list allocation size");

extern "C" void* g_TraceMethods_141329D60[];
extern "C" void* g_BaseMethods_141329A98[];
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x1401f99a0 symbol=DeleteTraceList_1401F99A0 status=cleaned name=CTraceListData::deleting_destructor subsys=engine_core
extern "C" DECOMP_NOINLINE TraceList* DeleteTraceList_1401F99A0(TraceList* list, unsigned flags)
{
    list->methods = g_TraceMethods_141329D60;
    list->buffer.Destroy();
    list->methods = g_BaseMethods_141329A98;
    if (flags & 1)
        SizedDelete_14117FCF0(list, sizeof(TraceList));
    return list;
}
} // namespace src_u23
