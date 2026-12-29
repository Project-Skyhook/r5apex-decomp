// Server AI behavior factory allocation helpers.
#include "tier1/utl_buffer_purge.h"

namespace AIBehaviorFactory
{
using namespace BufferCleanup;
extern void* Initialize_140F03430(void*, void*);
extern void* Initialize_140EFFA00(void*, void*);
extern void* Initialize_140F0D520(void*, void*);
extern void* Initialize_140E859C0(void*, void*);
extern void* Clear_14119FFD0(void*, int, size_t);

static FORCEINLINE void* Allocate(size_t size)
{
    auto allocator = g_pMemAlloc;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc();
        g_pMemAlloc = allocator;
    }
    using Alloc = void* (*)(IMemAlloc*, size_t);
    auto memory = (*reinterpret_cast<Alloc**>(allocator))[1](allocator, size);
    Clear_14119FFD0(memory, 0, size);
    return memory;
}
}
using namespace AIBehaviorFactory;

// @decomp va=0x140eb8df0 symbol=AI_Create_140EB8DF0 status=cleaned name=AI_Create subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* AI_Create_140EB8DF0(void* npc)
{
    void* storage = Allocate(0x100);
    if (storage)
        return Initialize_140F03430(storage, npc);
    return nullptr;
}

// @decomp va=0x140eb8ee0 symbol=AI_Create_140EB8EE0 status=cleaned name=AI_Create subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* AI_Create_140EB8EE0(void* npc)
{
    void* storage = Allocate(0x118);
    if (storage)
        return Initialize_140EFFA00(storage, npc);
    return nullptr;
}

// @decomp va=0x140eb8fd0 symbol=AI_Create_140EB8FD0 status=cleaned name=AI_Create subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* AI_Create_140EB8FD0(void* npc)
{
    void* storage = Allocate(0x160);
    if (storage)
        return Initialize_140F0D520(storage, npc);
    return nullptr;
}

// @decomp va=0x140eb9040 symbol=AI_Create_140EB9040 status=cleaned name=AI_Create subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* AI_Create_140EB9040(void* npc)
{
    void* storage = Allocate(0x180);
    if (storage)
        return Initialize_140E859C0(storage, npc);
    return nullptr;
}
