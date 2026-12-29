// Engine Core: Realloc-and-zero and lazy critical-section initialization.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

struct IMemAlloc_eng_w6e {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
    virtual size_t GetSize(void* p) = 0;
};

extern "C" {
    extern IMemAlloc_eng_w6e* g_pMemAlloc;                               // 0x14d40b538
    IMemAlloc_eng_w6e* __cdecl CreateGlobalMemAlloc();                   // 0x140462930
    void* __fastcall Heap_Realloc_w6e(void* ptr, size_t newSize);        // 0x140461330
    __declspec(dllimport) s32 __stdcall InitializeCriticalSectionAndSpinCount(void* cs, u32 spin); // 0x1412969b8
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs); // 0x1412969c0
}

// @decomp va=0x140461420 symbol=Engine_ReallocZero_w6e status=cleaned name=sub_140461420 subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall Engine_ReallocZero_w6e(void* ptr, size_t newSize)
{
    size_t oldSize;
    if (!ptr)
    {
        oldSize = 0;
    }
    else
    {
        IMemAlloc_eng_w6e* pAlloc = g_pMemAlloc;
        if (!pAlloc)
        {
            pAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc = pAlloc;
        }
        oldSize = pAlloc->GetSize(ptr);
    }
    void* out = Heap_Realloc_w6e(ptr, newSize);
    if (out && oldSize < newSize)
        memset((u8*)out + oldSize, 0, newSize - oldSize);
    return out;
}

// @decomp va=0x1404652a0 symbol=Engine_LazyInitAndLockCS_w6e status=cleaned name=sub_1404652a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void** __fastcall Engine_LazyInitAndLockCS_w6e(void** out, void** slot)
{
    if (!*slot)
    {
        IMemAlloc_eng_w6e* pAlloc = g_pMemAlloc;
        if (!pAlloc)
        {
            pAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc = pAlloc;
        }
        void* cs = pAlloc->Alloc(0x28);
        if (cs)
            InitializeCriticalSectionAndSpinCount(cs, 0xfa0);
        else
            cs = nullptr;
        _InterlockedCompareExchangePointer((void* volatile*)slot, cs, nullptr);
    }
    void* p = *slot;
    *out = p;
    EnterCriticalSection(p);
    return out;
}
