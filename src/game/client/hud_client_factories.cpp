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

extern "C" u8* Construct_14094D9B0(u8*, void*, const char*);

extern "C" u8* Construct_14096B250(u8*);

extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

extern "C" u8* Construct_140974EA0(u8*);

extern "C" u8* Construct_140976E70(u8*);

extern "C" u8* Construct_140979DE0(u8*);

// @decomp va=0x14094d960 symbol=CreateClientInstance_14094D960 status=cleaned name=sub_14094d960 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14094D960()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x368));
    return storage ? Construct_14094D9B0(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x140969a80 symbol=CreateClientInstance_140969A80 status=cleaned name=sub_140969a80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140969A80()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x1540));
    FactoryMemset_14119FFD0(storage, 0, 0x1540);
    return storage ? Construct_14096B250(storage) : nullptr;
}

// @decomp va=0x140974e50 symbol=CreateClientInstance_140974E50 status=cleaned name=sub_140974e50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140974E50()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x318));
    return storage ? Construct_140974EA0(storage) : nullptr;
}

// @decomp va=0x140976e20 symbol=CreateClientInstance_140976E20 status=cleaned name=sub_140976e20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140976E20()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x3F8));
    return storage ? Construct_140976E70(storage) : nullptr;
}

// @decomp va=0x140979520 symbol=CreateClientInstance_140979520 status=cleaned name=sub_140979520 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140979520()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x338));
    FactoryMemset_14119FFD0(storage, 0, 0x338);
    return storage ? Construct_140979DE0(storage) : nullptr;
}
