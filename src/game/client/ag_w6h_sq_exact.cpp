// Client entity Squirrel native helpers (wave 6H).
#include "tier0/platform.h"

namespace
{
struct SqObj
{
    u32 type;
    u32 pad04;
    u64 val;
};
static_assert(sizeof(SqObj) == 0x10, "SqObj size");

struct SqVM
{
    u8 pad00[0x58];
    SqObj* m_pStack;
    u8* m_pShared;
};

extern "C" {
    void* sub_1404847a0();
    void sub_140487680(void* mgr, void* ctx, const char* name);
    void sub_141055b50(void* err, void* vm);

    extern void* g_pDispatchCtx_7ac;
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}

static __forceinline s32 SqReturn(SqVM* vm, s32 count)
{
    u8* shared = vm->m_pShared;
    if (FieldRef<s32>(shared, 0x4438) == 0)
        return count;
    sub_141055b50(FieldRef<void*>(shared, 0x4428), vm);
    return -1;
}
} // namespace

// @decomp va=0x1407ac730 size=120 status=cleaned symbol=SqDispatchStr_7ac730
extern "C" DECOMP_NOINLINE s32 SqDispatchStr_7ac730(SqVM* vm)
{
    const char* name = reinterpret_cast<const char*>(vm->m_pStack[1].val + 0x40);
    void* ctx = g_pDispatchCtx_7ac;
    sub_140487680(sub_1404847a0(), ctx, name);
    return SqReturn(vm, 0);
}
