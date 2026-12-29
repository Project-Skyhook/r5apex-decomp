#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct KeyValues;
struct KeySystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Allocate)(KeySystem*, size_t);
    }* methods;
};

struct VGui
{
    struct Methods
    {
        void* slots0[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*ResolveHandle)(VGui*, s64);
        void* slots1[3];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};

struct FocusNavGroup
{
    byte reserved[0x10];
    s64 currentDefault;
};

extern "C" VGui* g_VGui_14D40B3C0;
extern "C" KeySystem g_KeySystem_141F105C0;
extern "C" KeyValues* InitKeyValueInt_140472FB0(KeyValues*, const char*, const char*, int);

static FORCEINLINE void* Resolve(VGui* manager, s64 handle)
{
    if (handle == -1 || !manager)
        return nullptr;
    return manager->methods->ResolveHandle(manager, handle);
}

static FORCEINLINE void PostCurrentDefault(FocusNavGroup* group, int state)
{
    auto memory = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 0x50);
    auto message = memory ? InitKeyValueInt_140472FB0(memory, "SetAsCurrentDefaultButton", "state", state) : nullptr;
    auto handle = group->currentDefault;
    auto manager = g_VGui_14D40B3C0;
    auto target = Resolve(manager, handle);
    manager->methods->PostMessage(manager, target, message, nullptr, 0.0f);
}
}

// @decomp va=0x1404a1a00 symbol=FocusNavGroup_SetCurrentDefault_1404A1A00 status=cleaned name=vgui::FocusNavGroup::SetCurrentDefaultButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FocusNavGroup_SetCurrentDefault_1404A1A00(FocusNavGroup* group, void* button, bool notify)
{
    auto handle = group->currentDefault;
    auto manager = g_VGui_14D40B3C0;
    void* current;
    if (handle != -1 && manager)
    {
        current = manager->methods->ResolveHandle(manager, handle);
        manager = g_VGui_14D40B3C0;
    }
    else
        current = nullptr;
    if (button == current)
        return;

    if (notify)
    {
        handle = group->currentDefault;
        if (handle != -1 && manager)
        {
            if (manager->methods->ResolveHandle(manager, handle))
                PostCurrentDefault(group, 0);
            manager = g_VGui_14D40B3C0;
        }
    }

    if (button)
    {
        handle = manager->methods->MakeHandle(manager, reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(button)))));
        manager = g_VGui_14D40B3C0;
    }
    else
        handle = -1;
    reinterpret_cast<FocusNavGroup*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(group))))->currentDefault = handle;
    if (notify && Resolve(manager, handle))
        PostCurrentDefault(group, 1);
}

