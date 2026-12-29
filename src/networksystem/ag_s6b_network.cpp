// Source Engine: Network subsystem helpers (default request send, bracketed item
// notification, threshold callback flush, ref-counted assignment, and handle recreation).
#include "tier0/platform.h"
#include <cstring>

// =============================================================================
// 0x1403262c0: Zero-init struct and dispatch (49 B)
// =============================================================================
struct NetReq_3262c0
{
    u8 pad0[0x50];
    u32 version;   // +0x50
    u8 pad54[0x28];
};
static_assert(sizeof(NetReq_3262c0) == 0x7c, "NetReq_3262c0");

extern "C" void NetReq_Send_325e40(NetReq_3262c0* req); // 0x140325e40

// Sends a zero-initialized versioned request packet.
// @decomp va=0x1403262c0 symbol=NetReq_SendDefault status=cleaned name=sub_1403262c0 subsys=network
extern "C" DECOMP_NOINLINE void NetReq_SendDefault()
{
    NetReq_3262c0 req;
    std::memset(&req, 0, sizeof(req));
    req.version = 0x3020005u;
    NetReq_Send_325e40(&req);
}

// =============================================================================
// 0x1402bb070: Notify item by index between begin/end brackets (78 B)
// =============================================================================
struct IBracketMgr_2bb070
{
    struct Vtbl
    {
        void* pad[0x1a8 / 8];
        void (*Begin)(IBracketMgr_2bb070*); // +0x1a8
        void (*End)(IBracketMgr_2bb070*);   // +0x1b0
    }* vtbl;
};

struct IItemTarget_2bb070
{
    struct Vtbl
    {
        void* pad[0xb0 / 8];
        void (*Notify)(IItemTarget_2bb070*); // +0xb0
    }* vtbl;
};

struct IItemRegistry_2bb070
{
    struct Vtbl
    {
        void* pad0;
        IItemTarget_2bb070* (*GetByIndex)(IItemRegistry_2bb070*, s32 idx); // +0x08
    }* vtbl;
};

extern IBracketMgr_2bb070* g_pBracketMgr_2bb070;   // 0x14b37c3c0
extern IItemRegistry_2bb070* g_pItemReg_2bb070;    // 0x14b37bca8

// Calls Notify on the indexed item surrounded by manager Begin/End calls.
// @decomp va=0x1402bb070 symbol=Net_NotifyItemBracketed status=cleaned name=sub_1402bb070 subsys=network
extern "C" DECOMP_NOINLINE void Net_NotifyItemBracketed(s32 idx)
{
    g_pBracketMgr_2bb070->vtbl->Begin(g_pBracketMgr_2bb070);
    IItemTarget_2bb070* item = g_pItemReg_2bb070->vtbl->GetByIndex(g_pItemReg_2bb070, idx);
    if (item)
        item->vtbl->Notify(item);
    g_pBracketMgr_2bb070->vtbl->End(g_pBracketMgr_2bb070);
}

// =============================================================================
// 0x1402e44a0: Conditional callback invoker (93 B)
// =============================================================================
struct CallbackBox_2e44a0
{
    u8 pad0[0x258];
    void (*fn0)(CallbackBox_2e44a0*); // +0x258
    void (*fn1)(CallbackBox_2e44a0*); // +0x260
    void (*fn2)(CallbackBox_2e44a0*); // +0x268
    void (*fn3)(CallbackBox_2e44a0*); // +0x270
    u8 pad278[0x74];
    u32 cnt0; // +0x2ec
    u32 cnt1; // +0x2f0
    u32 cnt2; // +0x2f4
    u32 cnt3; // +0x2f8
};

// Invokes each slot callback whose counter meets or exceeds its threshold.
// @decomp va=0x1402e44a0 symbol=CallbackBox_Flush status=cleaned name=sub_1402e44a0 subsys=network
extern "C" DECOMP_NOINLINE void CallbackBox_Flush(CallbackBox_2e44a0* self)
{
    if (self->cnt0 >= 0x17)
        self->fn0(self);
    if (self->cnt1 >= 0x17)
        self->fn1(self);
    if (self->cnt2 >= 0x29)
        self->fn2(self);
    if (self->cnt3 >= 0x19)
        self->fn3(self);
}

// =============================================================================
// 0x14032c440: Ref-counted interface pointer assignment (101 B)
// =============================================================================
struct IRefObj_32c440
{
    struct Vtbl
    {
        void* pad0[0x60 / 8];
        void (*AddRef)(IRefObj_32c440*);   // +0x60
        void (*Release)(IRefObj_32c440*);  // +0x68
        void* pad1[(0x160 - 0x70) / 8];
        bool (*IsSpecial)(IRefObj_32c440*); // +0x160
    }* vtbl;
};

struct RefHolder_32c440
{
    IRefObj_32c440* ptr; // +0x00
    u8 isSpecial;        // +0x08
};

extern void* g_pSystem_32c440; // 0x14d40b378

// Replaces the held interface pointer, updating reference counts and cached special flag.
// @decomp va=0x14032c440 symbol=RefHolder_Assign status=cleaned name=sub_14032c440 subsys=network
extern "C" DECOMP_NOINLINE void RefHolder_Assign(RefHolder_32c440* self, IRefObj_32c440* next)
{
    if (self->ptr == next)
        return;

    if (self->ptr && g_pSystem_32c440)
    {
        if (!self->isSpecial)
            self->ptr->vtbl->Release(self->ptr);
        self->ptr = nullptr;
    }

    self->ptr = next;
    if (next)
    {
        next->vtbl->AddRef(next);
        self->isSpecial = self->ptr->vtbl->IsSpecial(self->ptr);
    }
}

// =============================================================================
// 0x14032c590: Recreate engine-managed interface handle (162 B)
// =============================================================================
struct IManagedObj_32c590
{
    struct Vtbl
    {
        void* pad0[0x78 / 8];
        void (*Close)(IManagedObj_32c590*, s32 flags); // +0x78
        void* pad1[(0xf0 - 0x80) / 8];
        void (*Destroy)(IManagedObj_32c590*);          // +0xf0
    }* vtbl;
};

struct IObjFactory_32c590
{
    struct Vtbl
    {
        void* pad[0x388 / 8];
        IManagedObj_32c590* (*Create)(
            IObjFactory_32c590*, const char* name, s32 a, s32 b, s32 c, s32 d, s32 e); // +0x388
    }* vtbl;
};

extern IObjFactory_32c590* g_pObjFactory_32c590; // 0x14d40b378

// Closes and destroys any existing managed object before creating a replacement instance.
// @decomp va=0x14032c590 symbol=ManagedObj_Recreate status=cleaned name=sub_14032c590 subsys=network
extern "C" DECOMP_NOINLINE void ManagedObj_Recreate(
    IManagedObj_32c590** slot, const char* name, s32 a, s32 b, s32 c, s32 d, s32 e)
{
    IManagedObj_32c590* cur = *slot;
    IObjFactory_32c590* factory = g_pObjFactory_32c590;
    if (cur && factory)
    {
        cur->vtbl->Close(cur, -1);
        (*slot)->vtbl->Destroy(*slot);
        factory = g_pObjFactory_32c590;
        *slot = nullptr;
    }
    *slot = factory->vtbl->Create(factory, name, a, b, c, d, e);
}
