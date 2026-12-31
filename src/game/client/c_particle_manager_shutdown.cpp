#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "client_particle_manager.h"

using namespace ClientParticles;

namespace
{
extern "C" void UtlList_RemoveAll_6b3190(BindingList*);
extern "C" void TreeFreeValues_1407A1A10(Tree*);
extern "C" void operator_delete_sized(void*, size_t);
extern "C" void* g_RenderSystem_14D4E6D68;
extern "C" void UnloadParticleDefinitions_140B1A8C0();
extern "C" bool g_TimerStarted_1696CC5B9;
extern "C" __declspec(dllimport) unsigned timeBeginPeriod(unsigned);
extern "C" __declspec(dllimport) void Sleep(unsigned);
extern "C" volatile long g_Initializing_16721507C;
extern "C" IMemAlloc* volatile g_ReadyAllocator_16A27E000;
extern "C" byte g_Heap_167F4D240[];
extern "C" IMemAlloc* ConstructAllocator(void*);

struct AllocatorMethods
{
    void* reserved[5];
    void (*FreeImpl)(IMemAlloc*, void*);
};

static FORCEINLINE IMemAlloc* EnsureAllocator()
{
    IMemAlloc* allocator;
    if (_InterlockedCompareExchange(&g_Initializing_16721507C, 1, 0))
    {
        while (!(allocator = g_ReadyAllocator_16A27E000))
        {
            if (!g_TimerStarted_1696CC5B9)
            {
                g_TimerStarted_1696CC5B9 = true;
                IndexOps::ThroughCarry(timeBeginPeriod(1));
            }
            Sleep(0);
        }
    }
    else
        g_ReadyAllocator_16A27E000 = allocator = ConstructAllocator(g_Heap_167F4D240);
    return allocator;
}

static FORCEINLINE void Purge(BindingList* list)
{
    UtlList_RemoveAll_6b3190(list);
    list->storage.Purge();
    list->elements = list->storage.data;
    list->freeHead = 0xffff;
    list->count = 0;
    list->last = 0xffff;
}

static FORCEINLINE void ClearBlocks(Block*& block)
{
    Block* current = block;
    while (current)
    {
        Block* next = current->next;
        current->methods->Destroy(current, 1);
        block = current = next;
    }
}
}

// @decomp va=0x14072ee70 symbol=ParticleManager_Shutdown_14072EE70 status=matched name=sub_14072ee70 subsys=client_entities
extern "C" DECOMP_NOINLINE void ParticleManager_Shutdown_14072EE70(Manager* __restrict self)
{
    for (int i = self->bindings.head; i != 0xffff;)
    {
        int next = self->bindings.storage.data[unsigned(i)].next;
        Particle* particle = self->bindings.storage.data[unsigned(i)].binding->particle;
        particle->methods->NotifyDestroy(particle);
        i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(next));
    }
    Purge(&self->bindings);
    ClearBlocks(self->blocks);
    ClearBlocks(self->freeBlocks);

    for (int i = First(&self->tree); i != 0xffff; i = Next(&self->tree, i))
    {
        Material* mat = self->tree.nodes[u16(i)].entry->material;
        if (mat)
            mat->methods->Release(mat);
    }
    TreeFreeValues_1407A1A10(&self->tree);
    const int stride = 1;
    for (intptr_t i = static_cast<int>(self->count) - stride; i >= 0; i -= stride)
    {
        Material* mat = *self->materials[i];
        if (mat)
            mat->methods->Release(mat);
    }
    _ReadBarrier();
    for (int i = 0; i < self->count; ++i)
    {
        if (self->materials[i])
            operator_delete_sized(self->materials[i], sizeof(Material*));
    }
    self->count = 0;
    if (self->grow >= 0)
    {
        if (self->materials)
        {
            IMemAlloc* allocator = g_pMemAlloc_14D40B538;
            if (!allocator)
                g_pMemAlloc_14D40B538 = allocator = EnsureAllocator();
            const auto* methods = *reinterpret_cast<AllocatorMethods**>(allocator);
            methods->FreeImpl(PointerOps::ThroughSimd(allocator), self->materials);
            self->materials = nullptr;
        }
        self->capacity = 0;
    }
    if (g_RenderSystem_14D4E6D68)
        UnloadParticleDefinitions_140B1A8C0();
    if (self->system)
        self->system->methods->Release(self->system);
    self->system = nullptr;
}
