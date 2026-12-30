#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RootVM
{
    byte reserved[0x38];
    u32 idx38;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* vtbl;
};

struct CallbackContext
{
    byte reserved[8];
    void* callbacks[];
};

extern "C" RootVM* g_pServerVM_14d4ea680;
extern "C" RootVM* g_pClientVM_14d4d9700;
extern "C" u32 g_MainThreadId_1641e443c;
extern "C" s32 g_VMThreadSlot_14d4ee8b8[];
extern "C" RootVM* g_ThreadVMs_14D4EE8B8[];
extern "C" CallbackContext* g_CallbackContexts_14D4152A0[];
extern "C" __declspec(dllimport) u32 __stdcall GetCurrentThreadId();

extern "C" Allocator* g_pMemAlloc_14d40b538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void MemSet_14119FFD0(void*, s32, size_t);
extern "C" u8 GetCap_1407832D0(s32);
extern "C" void AddCB_1407840A0(void*, void*, void*, u8, u8, const char*, s32);

static FORCEINLINE RootVM* GetCurrentRoot()
{
    u32 tid = GetCurrentThreadId();
    u32 isClient = (tid != g_MainThreadId_1641e443c) ? 1u : 0u;
    s32 slot = g_VMThreadSlot_14d4ee8b8[isClient];
    if (slot)
    {
        RootVM** base = g_ThreadVMs_14D4EE8B8;
        RootVM* vm = base[(static_cast<u64>(isClient) << 9) + slot];
        if (vm)
            return vm;
    }
    RootVM* fallback = g_pServerVM_14d4ea680;
    if (!isClient)
        fallback = g_pClientVM_14d4d9700;
    return fallback;
}

}

// @decomp va=0x1407841d0 symbol=AddButtonCallback_1407841D0 status=cleaned name=AddButtonCallback subsys=client_entities
extern "C" DECOMP_NOINLINE void AddButtonCallback_1407841D0(void* self, s32 buttonId, void* arg, s32 subIdx, bool flag)
{
    unsigned subIdxValueBits;
    _addcarry_u32(0, static_cast<unsigned>(subIdx), 0, &subIdxValueBits);
    subIdx = static_cast<s32>(subIdxValueBits);

    RootVM* root = GetCurrentRoot();
    CallbackContext* entry = g_CallbackContexts_14D4152A0[root->idx38];
    u8 cap = GetCap_1407832D0(buttonId);
    void** slot = &entry->callbacks[static_cast<s64>(buttonId) * 2 + subIdx];
    if (!*slot)
    {
        if (!g_pMemAlloc_14d40b538)
            g_pMemAlloc_14d40b538 = CreateAllocator_140462930();
        void* mem = g_pMemAlloc_14d40b538->vtbl->Alloc(g_pMemAlloc_14d40b538, 0xc0);
        *slot = mem;
        MemSet_14119FFD0(mem, 0, 0xc0);
    }
    AddCB_1407840A0(self, *slot, arg, flag, cap, "Too many button callbacks for button ID %d\n", buttonId);
}
