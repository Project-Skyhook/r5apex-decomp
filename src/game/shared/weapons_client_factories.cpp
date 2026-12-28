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

extern "C" u8* Construct_1409C8D90(u8*);

extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

struct C_PredictedFirstPersonProxy_GM;

extern "C" C_PredictedFirstPersonProxy_GM* C_PredictedFirstPersonProxy_Ctor(C_PredictedFirstPersonProxy_GM*);

extern "C" u8* Construct_1409EE090(u8*);

extern "C" u8* Construct_1409F9750(u8*);

extern "C" u8* Construct_1409FB780(u8*);

extern "C" u8* Construct_140A048D0(u8*);

extern "C" u8* Construct_140A0E370(u8*);

extern "C" u8* Construct_140A0E5A0(u8*);

extern "C" u8* Construct_140A363E0(u8*);

// @decomp va=0x1409c8cd0 symbol=CreateClientInstance_1409C8CD0 status=cleaned name=sub_1409c8cd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1409C8CD0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x1380));
    FactoryMemset_14119FFD0(storage, 0, 0x1380);
    return storage ? Construct_1409C8D90(storage) : nullptr;
}

// @decomp va=0x1409c8d30 symbol=CreateClientInstance_1409C8D30 status=cleaned name=sub_1409c8d30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE C_PredictedFirstPersonProxy_GM* CreateClientInstance_1409C8D30()
{
    auto* storage = static_cast<C_PredictedFirstPersonProxy_GM*>(ClientFactory::Allocate(0x13C0));
    FactoryMemset_14119FFD0(storage, 0, 0x13C0);
    return storage ? C_PredictedFirstPersonProxy_Ctor(storage) : nullptr;
}

// @decomp va=0x1409ee030 symbol=CreateClientInstance_1409EE030 status=cleaned name=sub_1409ee030 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1409EE030()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xA40));
    FactoryMemset_14119FFD0(storage, 0, 0xA40);
    return storage ? Construct_1409EE090(storage) : nullptr;
}

// @decomp va=0x1409f96e0 symbol=CreateClientInstance_1409F96E0 status=cleaned name=sub_1409f96e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1409F96E0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x1900));
    FactoryMemset_14119FFD0(storage, 0, 0x1900);
    return storage ? Construct_1409F9750(storage) : nullptr;
}

// @decomp va=0x1409fa840 symbol=CreateClientInstance_1409FA840 status=cleaned name=sub_1409fa840 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1409FA840()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xA80));
    FactoryMemset_14119FFD0(storage, 0, 0xA80);
    return storage ? Construct_1409FB780(storage) : nullptr;
}

// @decomp va=0x140a01280 symbol=CreateClientInstance_140A01280 status=cleaned name=sub_140a01280 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140A01280()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x2900));
    FactoryMemset_14119FFD0(storage, 0, 0x2900);
    return storage ? Construct_140A048D0(storage) : nullptr;
}

// @decomp va=0x140a09180 symbol=CreateClientInstance_140A09180 status=cleaned name=sub_140a09180 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140A09180()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xA40));
    FactoryMemset_14119FFD0(storage, 0, 0xA40);
    return storage ? Construct_140A0E370(storage) : nullptr;
}

// @decomp va=0x140a091e0 symbol=CreateClientInstance_140A091E0 status=cleaned name=sub_140a091e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140A091E0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x1040));
    FactoryMemset_14119FFD0(storage, 0, 0x1040);
    return storage ? Construct_140A0E5A0(storage) : nullptr;
}

// @decomp va=0x140a265f0 symbol=CreateClientInstance_140A265F0 status=cleaned name=sub_140a265f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140A265F0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x6440));
    FactoryMemset_14119FFD0(storage, 0, 0x6440);
    return storage ? Construct_140A363E0(storage) : nullptr;
}
