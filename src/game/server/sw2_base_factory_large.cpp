// Server entity factory instantiation helper.
#include "tier0/platform.h"

namespace ServerFactory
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

extern Allocator* g_pMemAlloc; // 0x14d40b538
extern "C" Allocator* CreateGlobalMemAlloc(); // 0x140462930
extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* storage = g_pMemAlloc->Allocate(size);
    FactoryMemset_14119FFD0(storage, 0, size);
    return storage;
}

}

using namespace ServerFactory;
extern "C" Entity* ConstructEntity_140CE3770(void*, bool);

// @decomp va=0x140d0fd50 symbol=CreateServerEntity_140D0FD50 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D0FD50(void*, const char* name)
{
    void* storage = Allocate(0xb10);
    Entity* entity = storage ? ConstructEntity_140CE3770(storage, false) : nullptr;
    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}
