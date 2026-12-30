#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Trigger
{
    struct Methods
    {
        void* reserved[0x8e0 / 8];
        void (*Notify)(Trigger*, u64*);
    }* methods;
};
template<class T>
static FORCEINLINE T* AsPointer(T* pointer)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(pointer))));
}
extern "C" Trigger::Methods g_methods_1414DA970;
extern "C" Trigger::Methods g_methods_1415415F8;
extern "C" void ConstructTrigger_140E269A0(Trigger*);
}

// @decomp va=0x140e31a20 size=146 symbol=ConstructTrigger_140E31A20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE Trigger* ConstructTrigger_140E31A20(Trigger* self)
{
    ConstructTrigger_140E269A0(self);
    u8* base = reinterpret_cast<u8*>(self);
    *reinterpret_cast<u32 volatile*>(base + 0xce8) = 0;
    *reinterpret_cast<s32 volatile*>(base + 0xcf8) = -1;
    *reinterpret_cast<u32 volatile*>(base + 0xcfc) = 0;
    *reinterpret_cast<Trigger::Methods* volatile*>(base + 0xce0) = &g_methods_1414DA970;
    Trigger::Methods* methods = AsPointer(&g_methods_1415415F8);
    self->methods = methods;
    *reinterpret_cast<u64 volatile*>(base + 0xd10) = 0;
    *reinterpret_cast<s32 volatile*>(base + 0xd18) = 0;
    u64* handle = reinterpret_cast<u64*>(base + 0xcb0);
    if (*handle != ~0ULL)
    {
        methods->Notify(AsPointer(self), handle);
        *handle = ~0ULL;
    }
    *reinterpret_cast<s32*>(base + 0xd1c) = 0;
    return self;
}
