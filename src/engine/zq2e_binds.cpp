// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct InputSystem
{
    struct Methods
    {
        void* beforeTick[12];
        int (*GetTick)(InputSystem*);
        void* beforeKeyName[12];
        const char* (*GetKeyName)(InputSystem*, int);
    }* methods;
};

struct InputClient
{
    struct Methods
    {
        void* beforeBindingChanged[82];
        void (*BindingChanged)(InputClient*, int, const char*, const char*);
    }* methods;
};

struct Allocator
{
    struct Methods
    {
        void* beforeAlloc;
        void* (*Alloc)(Allocator*, size_t);
        void* beforeFree[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct KeyState
{
    char* bindings[2];
    int owner;
    int pressed;
    char reserved[12];
    bool changed;
};

struct InputEvent
{
    int type;
    int tick;
    int key;
    int data2;
    int data3;
};

extern "C" char* g_keys_160676EE0[];
extern "C" InputSystem* g_input_14D40B380;
extern "C" InputClient* g_client_14B37C3C0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" bool g_BindingsChanged_1606865D4;
extern "C" const char g_EmptyBinding_141324120[];
extern "C" void Input_Event_140242970(InputEvent*, int);
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" char* CopyBinding_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE Allocator* GetAllocator()
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc();
        g_Allocator_14D40B538 = allocator;
    }
    return allocator;
}

static FORCEINLINE void ClearBinding(int key, ptrdiff_t slot)
{
    if (key == -1)
        return;
    char*& binding = g_keys_160676EE0[static_cast<ptrdiff_t>(key) * 5 + slot];
    KeyState& state = reinterpret_cast<KeyState*>(g_keys_160676EE0)[key];
    if (state.pressed)
    {
        InputSystem* input = g_input_14D40B380;
        InputEvent event = {1, input->methods->GetTick(input), key, 0, 0};
        Input_Event_140242970(&event, 1);
        state.changed = true;
    }
    if (char* previous = binding)
    {
        char lead = previous[0];
        _ReadWriteBarrier();
        if (lead == g_EmptyBinding_141324120[0])
            return;
        Allocator* allocator = GetAllocator();
        allocator->methods->Free(allocator, previous);
        binding = nullptr;
    }

    Allocator* allocator = GetAllocator();
    auto* replacement = static_cast<char*>(allocator->methods->Alloc(allocator, 1));
    CopyBinding_1411BD6D0(replacement, g_EmptyBinding_141324120, 1);
    InputClient* client = g_client_14B37C3C0;
    replacement[0] = '\0';
    binding = replacement;
    g_BindingsChanged_1606865D4 = true;
    if (client)
    {
        InputSystem* input = g_input_14D40B380;
        const auto* methods = client->methods;
        auto* inputMethods = reinterpret_cast<InputSystem::Methods*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(input->methods))));
        auto* name = inputMethods->GetKeyName(input, key);
        methods->BindingChanged(g_client_14B37C3C0, key, name, replacement);
    }
}
}

// @decomp va=0x140241f30 symbol=ClearControllerBindings_140241F30 status=cleaned name=ClearControllerBindings subsys=engine_core
extern "C" void ClearControllerBindings_140241F30()
{
    for (int key = 0x73; key < 0xf2; ++key)
        for (ptrdiff_t slot = 0; slot < 2; ++slot)
            ClearBinding(key, slot);
}

