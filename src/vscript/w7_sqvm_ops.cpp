// @decomp-flags /fp:precise
// Squirrel VM release helper

#include "tier0/platform.h"

struct IMemAllocW7
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Free(void* p); // +0x28
};

extern IMemAllocW7* g_pMemAlloc;
extern IMemAllocW7* CreateGlobalMemAlloc();
extern u64 g_nSQTotalMem;
extern u64 g_nSQContextMem[];

struct SQRefCountedBase
{
    virtual void Destruct(s32 flags); // +0x00
    s32 _refCount;                    // +0x08
    u32 _pad0C;
    u64 _f10;
    s32 _nContext;                    // +0x18
};

// @decomp va=0x14108dce0 symbol=SQVM_Release_w7 status=matched name=SQVM::Release subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQVM_Release_w7(SQRefCountedBase* self)
{
    self->Destruct(0);
    s64 ctx = self->_nContext;
    g_nSQTotalMem -= 0x160;
    g_nSQContextMem[ctx] -= 0x160;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    g_pMemAlloc->Free(self);
}
