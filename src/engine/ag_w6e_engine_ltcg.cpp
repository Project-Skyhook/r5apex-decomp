// @decomp-ltcg
// Engine Core: Lazy global table initialization helper.
#include "tier0/platform.h"

struct IMemAlloc_elt_w6e {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" {
    extern IMemAlloc_elt_w6e* g_pMemAlloc;              // 0x14d40b538
    IMemAlloc_elt_w6e* __cdecl CreateGlobalMemAlloc();  // 0x140462930
    extern u8 g_Table47fInited_w6e;                     // 0x1696cc5c9
    extern void* g_pTable47f_w6e;                       // 0x14d40e7d0
    void Table47f_SideEffect_w6e(void* p, u16 a, bool b);
}

static DECOMP_NOINLINE void Table47f_Init_w6e(void* obj, s32 /*unused*/, u16 a, bool b)
{
    Table47f_SideEffect_w6e(obj, a, b);
}

extern "C" __declspec(dllexport) void Keep_Table47f_Init_w6e(void* obj, u16 a, bool b)
{
    Table47f_Init_w6e(obj, 0, a, b);
}

// @decomp va=0x14047fdc0 symbol=GlobalTable47f_InitOnce_w6e status=cleaned name=sub_14047fdc0 subsys=engine_core
extern "C" DECOMP_NOINLINE void __cdecl GlobalTable47f_InitOnce_w6e()
{
    if (!g_Table47fInited_w6e)
    {
        IMemAlloc_elt_w6e* pAlloc = g_pMemAlloc;
        if (!pAlloc)
        {
            pAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc = pAlloc;
        }
        u8* obj = (u8*)pAlloc->Alloc(0x68);
        if (obj)
        {
            Table47f_Init_w6e(obj, 0, 0x20, 0);
            *(u64*)(obj + 0x60) = 0;
        }
        else
        {
            obj = nullptr;
        }
        g_pTable47f_w6e = obj;
        g_Table47fInited_w6e = 1;
    }
}
