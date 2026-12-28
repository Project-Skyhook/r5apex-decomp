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

extern "C" u8* C_BaseAnimatingOverlay_Ctor_A12(u8*);

extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

extern "C" u8* Construct_1407E25B0(u8*);

extern "C" u8* Construct_1407E8970(u8*);

extern "C" u8* Construct_1407EB130(u8*);

extern "C" u8* C_ParticleBeam_Ctor_A6(u8*);

extern "C" u8* C_PropDoor_Ctor_A6(u8*);

// @decomp va=0x1407dd930 symbol=CreateClientInstance_1407DD930 status=cleaned name=sub_1407dd930 subsys=animation
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1407DD930()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x28C0));
    FactoryMemset_14119FFD0(storage, 0, 0x28C0);
    return storage ? C_BaseAnimatingOverlay_Ctor_A12(storage) : nullptr;
}

// @decomp va=0x1407e3870 symbol=CreateClientInstance_1407E3870 status=cleaned name=sub_1407e3870 subsys=animation
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1407E3870()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x4C40));
    FactoryMemset_14119FFD0(storage, 0, 0x4C40);
    return storage ? Construct_1407E25B0(storage) : nullptr;
}

// @decomp va=0x1407e8d80 symbol=CreateClientInstance_1407E8D80 status=cleaned name=sub_1407e8d80 subsys=animation
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1407E8D80()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xA00));
    FactoryMemset_14119FFD0(storage, 0, 0xA00);
    return storage ? Construct_1407E8970(storage) : nullptr;
}

// @decomp va=0x1407e8eb0 symbol=CreateClientInstance_1407E8EB0 status=cleaned name=sub_1407e8eb0 subsys=animation
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1407E8EB0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xAC0));
    FactoryMemset_14119FFD0(storage, 0, 0xAC0);
    return storage ? Construct_1407EB130(storage) : nullptr;
}

// @decomp va=0x1407ec9f0 symbol=CreateClientInstance_1407EC9F0 status=cleaned name=sub_1407ec9f0 subsys=animation
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1407EC9F0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0xA40));
    FactoryMemset_14119FFD0(storage, 0, 0xA40);
    return storage ? C_ParticleBeam_Ctor_A6(storage) : nullptr;
}

// @decomp va=0x1407f40a0 symbol=CreateClientInstance_1407F40A0 status=cleaned name=sub_1407f40a0 subsys=animation
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1407F40A0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x1400));
    FactoryMemset_14119FFD0(storage, 0, 0x1400);
    return storage ? C_PropDoor_Ctor_A6(storage) : nullptr;
}
