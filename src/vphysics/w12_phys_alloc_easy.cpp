// Physics small object allocation helper

#include "tier0/platform.h"

namespace PhysEasyW12
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0;
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;
    };

    extern "C" IMemAlloc* g_pMemAlloc;
    extern "C" IMemAlloc* CreateGlobalMemAlloc();

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return g_pMemAlloc;
    }

    extern "C" const char g_vtbl_5b4440[];

    struct BaseObj
    {
        const char* vtbl;
        u64 f08;
    };

    struct Obj28 : BaseObj
    {
        s32 f10;
        u8 pad[0x0C];
        s32 f20;
    };
}

using namespace PhysEasyW12;

// @decomp va=0x1405b4440 symbol=W12_CreateObj28 subsys=physics status=cleaned name=sub_1405b4440
extern "C" DECOMP_NOINLINE Obj28* W12_CreateObj28()
{
    Obj28* p = static_cast<Obj28*>(MemAlloc()->Alloc(0x28));
    if (p)
    {
        p->f08 = 0;
        p->vtbl = g_vtbl_5b4440;
        p->f10 = -1;
        p->f20 = 0;
    }
    else
    {
        p = nullptr;
    }
    return p;
}
