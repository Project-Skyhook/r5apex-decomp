// Source Engine engine: CBSPPack::BSPPackReset, CBSPPack::BSPPackAdd, and CBSPPack::BSPPackSave helpers.
#include "tier0/platform.h"

namespace
{
struct IBSPPack
{
    virtual void Reset() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Save(const char*) = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Add(const char*, const void*, int, bool) = 0;
};

extern "C" IBSPPack* g_BSPPack_142FB84B0;
extern "C" IBSPPack* CreateBSPPack_140391C20(void*, int);

FORCEINLINE IBSPPack* GetBSPPack(void* owner)
{
    if (!g_BSPPack_142FB84B0)
        g_BSPPack_142FB84B0 = CreateBSPPack_140391C20(owner, 0);
    return g_BSPPack_142FB84B0;
}
}

// @decomp va=0x1401e0730 symbol=BSPPackReset_1401E0730 status=cleaned name=CBSPPack::BSPPackReset subsys=engine_core
extern "C" DECOMP_NOINLINE void BSPPackReset_1401E0730(void* owner)
{
    GetBSPPack(owner)->Reset();
}

// @decomp va=0x1401e07b0 symbol=BSPPackAdd_1401E07B0 status=cleaned name=CBSPPack::BSPPackAdd subsys=engine_core
extern "C" DECOMP_NOINLINE void BSPPackAdd_1401E07B0(void* owner, const char* name, const void* data, int length, bool text)
{
    GetBSPPack(owner)->Add(name, data, length, text);
}

// @decomp va=0x1401e0810 symbol=BSPPackSave_1401E0810 status=cleaned name=CBSPPack::BSPPackSave subsys=engine_core
extern "C" DECOMP_NOINLINE void BSPPackSave_1401E0810(void* owner, const char* name)
{
    GetBSPPack(owner)->Save(name);
}

