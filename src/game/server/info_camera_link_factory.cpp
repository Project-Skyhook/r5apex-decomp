// @decomp-ltcg
// @decomp-flags /volatile:iso
// CEntityFactory<CInfoCameraLink>::Create allocating and linking a CInfoCameraLink entity.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};

struct Entity
{
    struct Methods
    {
        void* first;
        void (*Destroy)(Entity*, int);
        void* reserved[23];
        bool (*Init)(Entity*, const char*);
    }* methods;
};

struct RendRec64
{
    u8 data[64];
};

struct RendBlk64
{
    RendBlk64* next;
    ptrdiff_t count;
    RendRec64 recs[1];
};

struct RendIter64
{
    RendBlk64* block;
    ptrdiff_t index;
};

struct RendNode
{
    Entity* entity;
    RendNode* next; // +0x08
    RendNode* prev; // +0x10
};

struct RendList
{
    u8 pad00[0x18];
    RendNode* head; // +0x18
    RendNode* tail; // +0x20
    u8 pad28[0x08];
    s64 count;      // +0x30
    u8 pad38[0x08];
    RendIter64 it;  // +0x40
};

extern "C" RendList g_RendList_165c559c0;

static DECOMP_NOINLINE bool IsAfter64_1402a0980(void*, const RendRec64* r, const RendIter64& it)
{
    RendBlk64* b = it.block;
    if (!b || it.index < 0 || it.index >= b->count)
        return false;
    const RendRec64* first = b->recs;
    if (r >= first && r < first + b->count)
        return reinterpret_cast<intptr_t>(r) > reinterpret_cast<intptr_t>(b->recs + it.index);
    for (b = b->next; b; b = b->next)
    {
        const RendRec64* bf = b->recs;
        if (r >= bf && r < bf + b->count)
            return true;
    }
    return false;
}

extern "C" DECOMP_NOINLINE void CameraListUnlink_140D87D00(void*, RendNode* node)
{
    if (!node || IsAfter64_1402a0980(&g_RendList_165c559c0, reinterpret_cast<RendRec64*>(node), g_RendList_165c559c0.it))
        return;
    if (node->next == node)
        return;
    if (node->next)
        node->next->prev = node->prev;
    else
        g_RendList_165c559c0.head = node->prev;
    if (node->prev)
        node->prev->next = node->next;
    else
        g_RendList_165c559c0.tail = node->next;
    node->prev = node;
    node->next = node;
    --g_RendList_165c559c0.count;
}

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" Entity* ConstructEntity_140CE3770(void*, bool);
extern "C" RendNode* AllocRecord_140D87580();
extern "C" Entity::Methods g_CameraLinkMethods_141533EC8;

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    void* storage = g_Allocator_14D40B538->Allocate(size);
    Clear_14119FFD0(storage, 0, size);
    return storage;
}

static FORCEINLINE Entity* AsEntity(void* storage)
{
    return reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
}
}

// @decomp va=0x140d84320 symbol=InfoCameraLinkFactory_Create_140D84320 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* InfoCameraLinkFactory_Create_140D84320(void*, const char* name)
{
    void* storage = Allocate(0xB20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, true);
        *reinterpret_cast<u8 volatile*>(reinterpret_cast<u8*>(entity) + 0x63C) = 0;
        entity->methods = &g_CameraLinkMethods_141533EC8;
        *reinterpret_cast<s64 volatile*>(reinterpret_cast<u8*>(entity) + 0xB10) = -1;
        if (RendNode* node = AllocRecord_140D87580())
        {
            CameraListUnlink_140D87D00(nullptr, node);
            node->prev = nullptr;
            RendNode* tail = g_RendList_165c559c0.tail;
            node->next = tail;
            g_RendList_165c559c0.tail = node;
            if (!tail)
                g_RendList_165c559c0.head = node;
            else
                tail->prev = node;
            ++g_RendList_165c559c0.count;
            node->entity = entity;
        }
    }
    else
        entity = nullptr;

    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}
