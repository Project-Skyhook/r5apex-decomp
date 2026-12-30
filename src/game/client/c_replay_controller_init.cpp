// @decomp-flags /std:c++17 /volatile:iso
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include <utility>

namespace
{
#pragma pack(push, 4)
struct ReplayController
{
    void* primary;
    void* pad08;
    void* interfaces[4];
    byte pad030[0xa94 - 0x30];
    volatile uint64_t invalidSlots[32];
};
#pragma pack(pop)
static_assert(offsetof(ReplayController, invalidSlots) == 0xa94);

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
struct Callback
{
    void (*notify)();
    void* context;
};
struct CallbackList
{
    Callback* items;
    char pad08[0x10];
    int count;
};
struct ClientSystem
{
    char pad00[0x80];
    CallbackList callbacks;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" int g_EntityAllocationDepth_14D4138EC;
extern "C" ReplayController* g_ReplayController_168160A78;
extern "C" ClientSystem* g_ClientSystem_1422D3FF8;
extern "C" void InitBase_1406161B0(ReplayController*);
extern "C" void UpdateReplayAudio_1406E54B0();
extern "C" void RegisterCallback_1403455A0(CallbackList*, const Callback*);
extern "C" char g_ReplayControllerVtable_1413EF608;
extern "C" char g_ReplayControllerVtable_1413FC078;
extern "C" char g_ReplayControllerVtable_1413F9E58;
extern "C" char g_ReplayControllerVtable_1413FA770;
extern "C" char g_ReplayControllerVtable_1413FF748;

static FORCEINLINE int FindCallback(const CallbackList& callbacks, void (*notify)(), int count)
{
    int index = 0;
    if (count > 0)
    {
        const ptrdiff_t bound = count;
        Callback* current = callbacks.items;
        ptrdiff_t offset = 0;
        do
        {
            if (current->notify == notify && current->context == nullptr)
            {
                return static_cast<int>(index);
            }
            ++index;
            ++offset;
            ++current;
        } while (offset < bound);
    }
    return -1;
}

template<size_t... I>
FORCEINLINE void ClearSlots(ReplayController* controller, std::index_sequence<I...>*)
{
    ((controller->invalidSlots[I] = uint64_t(-1)), ...);
}
}

// @decomp va=0x1406e5520 symbol=InitializeReplayController_1406E5520 status=cleaned name=InitializeReplayController subsys=client_entities
extern "C" void InitializeReplayController_1406E5520()
{
    ++g_EntityAllocationDepth_14D4138EC;
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    auto* object = static_cast<ReplayController*>(allocator->methods->Alloc(allocator, 0xbc0));
    memset(object, 0, 0xbc0);
    if (object)
    {
        InitBase_1406161B0(object);
        object->primary = &g_ReplayControllerVtable_1413EF608;
        object->interfaces[0] = &g_ReplayControllerVtable_1413FC078;
        object->interfaces[1] = &g_ReplayControllerVtable_1413F9E58;
        object->interfaces[2] = &g_ReplayControllerVtable_1413FA770;
        object->interfaces[3] = &g_ReplayControllerVtable_1413FF748;
        ClearSlots(object, static_cast<std::make_index_sequence<32>*>(nullptr));
    }
    else
    {
        object = nullptr;
    }
    auto& callbacks = static_cast<ClientSystem* volatile&>(g_ClientSystem_1422D3FF8)->callbacks;
    auto* notify = UpdateReplayAudio_1406E54B0;
    --g_EntityAllocationDepth_14D4138EC;
    g_ReplayController_168160A78 = object;
    Callback callback;
    callback.notify = notify;
    const int count = callbacks.count;
    callback.context = nullptr;
    if (FindCallback(callbacks, notify, count) != -1)
        return;
    RegisterCallback_1403455A0(&callbacks, &callback);
}
