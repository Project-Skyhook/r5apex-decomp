// Material system: tears down a material object and optionally frees its storage.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Material
{
    void* vtable;
    byte pad08[0x68];
    u32 flags;
    byte pad74[0x6c];
    void* owned;
    void** state;
    void* allocation;
    size_t capacity;
    ptrdiff_t growth;
    int count;
    int reserved;
    void* entries;
    byte pad118[0x20];
    void* config;
};
static_assert(sizeof(Material) == 0x140, "Material size");

struct CommandBuffer
{
    void* reserved;
    byte* data;
    u32 writeOffset;
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct KeySystem
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void*);
};

extern "C" {
extern byte g_MaterialVtable_1413585D8[];
extern byte g_Queue_1635A6540[];
extern byte g_KeyValues_141F105C0[];
extern Allocator* g_Allocator_14D40B538;
extern void* g_StateList_14187AB80;
extern int g_StateCount_14187AB6C;
extern void* g_MaterialList_14187AB50;
extern int g_MaterialCount_14187AB3C;
void IssueQueuedCall_1401E9C20(CommandBuffer*);
void ReleaseMaterial_1403B2098(void*, Material*);
CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
void Commit_1403DF1B0(u32);
void Flush_1403DF090();
void ResetMaterial_1403ADD50(Material*);
void DestroyKeyValues_140473210(void*);
void FreeStorage_14117FCF0(void*, size_t);
void FreeMaterial_1401B3280(void*, size_t);
Allocator* CreateGlobalMemAlloc();
}

struct ReleaseCommand
{
    void (*callback)(void*, Material*);
    void* queue;
    Material* material;
};

static FORCEINLINE void Purge(Material* mat)
{
    if (mat->growth >= 0)
    {
        void* allocation = mat->allocation;
        if (allocation)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                allocation = mat->allocation;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, allocation);
            mat->allocation = nullptr;
        }
        mat->capacity = 0;
    }
}
}

// @decomp va=0x1403ab7d0 symbol=DestroyMaterial_1403AB7D0 status=cleaned name=DestroyMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Material* DestroyMaterial_1403AB7D0(Material* mat, unsigned flags)
{
    mat->vtable = g_MaterialVtable_1413585D8;
    u32 size;
    _addcarry_u32(0, sizeof(ReleaseCommand), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660(IssueQueuedCall_1401E9C20, size, size - 17);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    auto command = reinterpret_cast<ReleaseCommand*>(address);
    command->callback = ReleaseMaterial_1403B2098;
    command->queue = g_Queue_1635A6540;
    command->material = mat;
    Commit_1403DF1B0(sizeof(ReleaseCommand));
    Flush_1403DF090();
    ResetMaterial_1403ADD50(mat);
    if (void* config = mat->config)
    {
        DestroyKeyValues_140473210(config);
        reinterpret_cast<KeySystem*>(g_KeyValues_141F105C0)->Free(config);
        mat->config = nullptr;
    }
    if (void** state = mat->state)
    {
        u64 bits;
        _addcarry_u64(0, mat->flags, 0, &bits);
        if (bits & size_t(0x80000000))
        {
            FreeStorage_14117FCF0(mat->owned, 1);
            mat->owned = nullptr;
        }
        --g_StateCount_14187AB6C;
        *state = g_StateList_14187AB80;
        g_StateList_14187AB80 = state;
    }
    mat->entries = nullptr;
    Flush_1403DF090();
    mat->count = 0;
    Purge(mat);
    Purge(mat);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            --g_MaterialCount_14187AB3C;
            mat->vtable = g_MaterialList_14187AB50;
            g_MaterialList_14187AB50 = mat;
        }
        else
            FreeMaterial_1401B3280(mat, sizeof(Material));
    }
    return mat;
}
