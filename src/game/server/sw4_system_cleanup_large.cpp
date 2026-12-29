// Server destroy prop and destroy soundscape system.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Vector
{
    void* elements;
    size_t capacity;
    intptr_t grow;
    int count;

    FORCEINLINE void PurgeStorage()
    {
        if (grow < 0)
            return;
        if (elements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, elements);
            elements = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Purge()
    {
        count = 0;
        PurgeStorage();
    }

    FORCEINLINE void Shutdown()
    {
        Purge();
        PurgeStorage();
    }
};
extern "C" void DestroyOutput_140D0D0C0(void*);
extern "C" void DestroyBase_140CE49C0(void*);
extern "C" void Delete_1401B3280(void*, size_t);

extern "C" void DestroyPropBase_140CC5120(void*);
extern "C" void ClearProp_140D7AD70(void*);
extern "C" void* propMethods_141547BC8;
extern "C" void* propSecondary_141564728;
extern "C" int propCount_14D4ECEF0;
extern "C" void ClearNodes_140E5CF50(void*);
extern "C" void DestroySystem_140BBF470(void*);
extern "C" void* systemMethods_1414D92F8;
extern "C" void* soundMethods_1414DA7E0;
extern "C" void DestroyMember_140C95F10(void*);
extern "C" void ClearList_1401E2E60(Vector*);
}

// @decomp va=0x140df8620 symbol=DestroyProp_140DF8620 status=cleaned name=DestroyProp subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyProp_140DF8620(byte* self)
{
    --propCount_14D4ECEF0;
    *reinterpret_cast<void***>(self) = &propMethods_141547BC8;
    *reinterpret_cast<void***>(self + 0x11f0) = &propSecondary_141564728;
    auto data = self + 0x12f8;
    ClearProp_140D7AD70(data);
    reinterpret_cast<Vector*>(data + 8)->Shutdown();
    DestroyOutput_140D0D0C0(self + 0x1248);
    DestroyOutput_140D0D0C0(self + 0x1220);
    DestroyOutput_140D0D0C0(self + 0x11f8);
    DestroyPropBase_140CC5120(self);
}

// @decomp va=0x140e09e20 symbol=DestroySoundscapeSystem_140E09E20 status=cleaned name=DestroySoundscapeSystem subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroySoundscapeSystem_140E09E20(byte* self)
{
    auto lists = reinterpret_cast<Vector*>(self + 0x50);
    for (s64 i = lists->count - 1; i >= 0; --i)
    {
        auto list = static_cast<Vector*>(lists->elements) + i;
        ClearList_1401E2E60(list);
        list->PurgeStorage();
        list->PurgeStorage();
    }
    lists->Shutdown();
    reinterpret_cast<Vector*>(self + 0x28)->Shutdown();
    DestroyMember_140C95F10(self + 0x18);
    *reinterpret_cast<void***>(self) = &soundMethods_1414DA7E0;
    DestroySystem_140BBF470(self);
    *reinterpret_cast<void***>(self) = &systemMethods_1414D92F8;
    DestroySystem_140BBF470(self);
}
