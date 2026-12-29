// Exact IMemAlloc client entity helpers (wave 6H, batch 7).
#include "tier0/platform.h"

namespace
{
struct IMemAlloc_e7
{
    void* (*pad00)(void*);
    void* (*Alloc)(void*, size_t);
    void* (*Realloc)(void*, void*, size_t);
    void (*Free)(void*, void*);
    void* (*pad20)(void*);
    void (*FreeObj)(void*, void*);
};

extern "C" {
    extern IMemAlloc_e7* g_pMemAlloc;
    IMemAlloc_e7* sub_140462930();

    extern void* g_vtbl0_6d6[];
    extern void* g_vtbl1_6d6[];
    extern void* g_vtbl2_6d6[];
    extern void* g_vtbl3_6d6[];
    extern void* g_vtbl4_6d6[];
    extern u8* g_pHead_6d6;
    void sub_140616890(void* self);
    void sub_1401b3280(void* p, size_t sz);
}

template <class T> static __forceinline T& F_e7(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<u8*>(p) + off); }

static __forceinline IMemAlloc_e7* GetMemAlloc_e7()
{
    IMemAlloc_e7* p = g_pMemAlloc;
    if (!p)
    {
        p = sub_140462930();
        g_pMemAlloc = p;
    }
    return p;
}
} // namespace

// @decomp va=0x1406d6fc0 size=222 status=cleaned symbol=C_TriggerPlayerMovement_vfunc_1
extern "C" DECOMP_NOINLINE void* C_TriggerPlayerMovement_vfunc_1(u8* self, u32 flags)
{
    F_e7<void*>(self, 0x00) = g_vtbl0_6d6;
    F_e7<void*>(self, 0x10) = g_vtbl1_6d6;
    F_e7<void*>(self, 0x18) = g_vtbl2_6d6;
    F_e7<void*>(self, 0x20) = g_vtbl3_6d6;
    F_e7<void*>(self, 0x28) = g_vtbl4_6d6;

    u8** prev = &g_pHead_6d6;
    for (u8* cur = *prev; cur; prev = &F_e7<u8*>(cur, 0xA80), cur = *prev)
    {
        if (cur == self)
        {
            *prev = F_e7<u8*>(cur, 0xA80);
            break;
        }
    }

    sub_140616890(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            IMemAlloc_e7* alloc = GetMemAlloc_e7();
            using Fn = void (*)(void*, void*);
            reinterpret_cast<Fn>((*reinterpret_cast<void***>(alloc))[0x28 / 8])(alloc, self);
        }
        else
        {
            sub_1401b3280(self, 0xAC0);
        }
    }
    return self;
}
