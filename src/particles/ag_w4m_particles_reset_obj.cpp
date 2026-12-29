// @decomp-flags /fp:precise
// Particle free-and-reset helper.
#include "tier0/platform.h"

namespace AgW4mResetObj
{
struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void v4() = 0;
    virtual void Free(void*) = 0;
};

#pragma pack(push, 4)
struct ResetObj
{
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 pad07[5];
    u64 f0c;
    u32 pad14;
    void* ptr18;
    s32 f20;
    u8 pad24[0x18];
    u64 f3c;
    u64 f44;
    u64 f4c;
};
#pragma pack(pop)
static_assert(offsetof(ResetObj, f0c) == 0x0c, "f0c offset");
static_assert(offsetof(ResetObj, ptr18) == 0x18, "ptr18 offset");
static_assert(offsetof(ResetObj, f20) == 0x20, "f20 offset");
static_assert(offsetof(ResetObj, f3c) == 0x3c, "f3c offset");
static_assert(offsetof(ResetObj, f44) == 0x44, "f44 offset");
static_assert(offsetof(ResetObj, f4c) == 0x4c, "f4c offset");

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();
} // namespace AgW4mResetObj

using namespace AgW4mResetObj;

// @decomp va=0x140f69c50 symbol=ResetObj_Clear_140F69C50 status=cleaned name=sub_140f69c50 subsys=particles
extern "C" DECOMP_NOINLINE void ResetObj_Clear_140F69C50(ResetObj* self)
{
    void* ptr = self->ptr18;
    if (ptr)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538->Free(ptr);
        self->ptr18 = nullptr;
    }
    self->f04 = 1;
    self->f05 = 1;
    self->f06 = 0;
    self->f0c = 0;
    self->ptr18 = nullptr;
    self->f3c = 0;
    self->f44 = 0;
    self->f4c = 0;
    self->f00 = 0;
    self->f20 = -1;
}
