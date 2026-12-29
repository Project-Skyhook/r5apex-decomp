// Server AI network manager factory constructor.
#include "tier0/platform.h"
#include <intrin.h>

namespace AINetworkFactory
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};
struct Network;
struct Manager;
struct Builder
{
    int state;
    void* data;
    int count;
    int* indices;
    Manager* owner;
    Network* network;
};
struct Lock
{
    byte section[0x28];
    int owner;
    u16 depth;
    byte flags;
    void* context;
    int line;
    void* trace;
};
struct Manager
{
    struct Methods
    {
        void* first;
        void (*destroy)(Manager*, int);
        void* reserved[23];
        bool (*init)(Manager*, const char*);
    }* methods;
    byte base[0xb10 - 8];
    Builder* builder;
    Network* network;
    byte active;
    int version;
    s64 handles;
    byte dirty;
    Lock lock;
};
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void BaseInit_140E0D910(Manager*);
extern Network* NetworkInit_140F1AEA0(void*);
extern Manager::Methods methods_141595AE0;
extern bool active_14D4ECF2A;
extern "C" __declspec(dllimport) int InitializeCriticalSectionAndSpinCount(void*, unsigned long);

static FORCEINLINE void* Allocate(size_t size, Allocator* allocator = allocator_14D40B538)
{
    if (!allocator)
        allocator_14D40B538 = allocator = Create_140462930();
    return allocator->Allocate(size);
}

static FORCEINLINE Allocator* InitLock(Lock* lock)
{
    InitializeCriticalSectionAndSpinCount(lock, 4000);
    auto allocator = allocator_14D40B538;
    lock->depth = 0;
    lock->owner = 0;
    lock->flags = 0;
    lock->context = nullptr;
    lock->line = 0;
    lock->trace = nullptr;
    return allocator;
}
}
using namespace AINetworkFactory;

// @decomp va=0x140f37aa0 symbol=AI_CreateNetworkManager_140F37AA0 status=cleaned name=AI_CreateNetworkManager subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Manager* AI_CreateNetworkManager_140F37AA0(void*, const char* name)
{
    auto storage = static_cast<Manager*>(Allocate(sizeof(Manager)));
    Clear_14119FFD0(storage, 0, sizeof(Manager));
    // Preserve the returned entity pointer while the constructor advances to the embedded lock.
    auto self = reinterpret_cast<Manager*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        BaseInit_140E0D910(storage);
        storage->methods = &methods_141595AE0;
        auto allocator = InitLock(&storage->lock);
        auto network = Allocate(0x1460, allocator);
        self->network = network ? NetworkInit_140F1AEA0(network) : nullptr;
        auto builder = static_cast<Builder*>(Allocate(sizeof(Builder)));
        if (builder)
        {
            _ReadWriteBarrier();
            auto& indices = builder->indices;
            builder->data = nullptr;
            builder->count = 0;
            allocator = allocator_14D40B538;
            indices = nullptr;
            indices = static_cast<int*>(Allocate(8000 * sizeof(int), allocator));
            for (int i = 0; i < 8000; ++i)
                indices[i] = -1;
            builder->state = 0;
            builder->network = self->network;
            builder->owner = self;
        }
        else
            builder = nullptr;
        self->builder = builder;
        self->active = 0;
        active_14D4ECF2A = false;
        self->version = 57;
        self->handles = -1;
        self->dirty = 0;
    }
    else
        self = nullptr;
    // Initial allocation is assumed to succeed by the factory.
    if (!self->methods->init(self, name))
    {
        self->methods->destroy(self, 1);
        return nullptr;
    }
    return self;
}
