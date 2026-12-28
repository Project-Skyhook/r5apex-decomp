// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace ClientFactory
{
struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t bytes) = 0;
};

extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
extern "C" IMemAlloc* CreateGlobalMemAlloc(); // 0x140462930

static FORCEINLINE void* Allocate(size_t bytes)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc->Alloc(bytes);
}
}

extern "C" u8* Construct_14059B380(u8*);

// @decomp va=0x14059bcd0 symbol=CreateClientInstance_14059BCD0 status=cleaned name=CEventSystem::vfunc_8 subsys=physics
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14059BCD0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xF0));
    return storage ? Construct_14059B380(storage) : nullptr;
}
