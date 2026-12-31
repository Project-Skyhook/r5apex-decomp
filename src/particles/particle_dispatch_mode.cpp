#include "tier0/platform.h"

namespace
{
extern "C" void* g_vtable_1414F5BE0;

struct MgrVTable
{
    u8 pad_00[0x18];
    void (*Dispatch)(void* mgr, void* desc, u32 a3, void* cb, void* ctx);
};

struct MgrObj
{
    MgrVTable* vtbl;
};

struct ConVarInt
{
    u8 pad_00[0x6c];
    s32 m_nValue;
};

extern "C" MgrObj* g_pMgr_14D4EC380;
extern "C" ConVarInt* g_pConVar_142394A18;
extern "C" void Desc_Init_140229510(void* desc, void* a1, void* a2, void* a3, void* a4, void* a5);
extern "C" void PostDispatch_140B37D60(void* ctx, void* a2);

struct LocalDesc
{
    u8 pad_00[0x50];
    void* m_p50;        // +0x50
    u8 pad_58[0x08];
    u32 m_n60;          // +0x60
    u32 m_n64;          // +0x64
    u8 pad_68[0x08];
};

struct LocalCb
{
    void* vtbl;         // +0x00
    s32 m_n08;          // +0x08
    u32 pad_0c;
    u64 m_q10;          // +0x10
    u64 m_q18;          // +0x18
    u32 m_n20;          // +0x20
    u32 pad_24;
};

}

// @decomp va=0x140b37e10 symbol=DispatchWrapper_140B37E10 status=cleaned name=DispatchWrapper_B37E10 subsys=particles
extern "C" DECOMP_NOINLINE void DispatchWrapper_140B37E10(
    void* a1, void* a2, void* a3, void* a4, void* a5,
    u32 a6, u32 a7, u64 a8, u32 a9, void* a10, u64 a11)
{
    LocalDesc desc;
    const s32 zero = 0;
    desc.m_p50 = nullptr;
    Desc_Init_140229510(&desc, a1, a2, a3, a4, a5);
    const u32 mode = static_cast<const volatile u32&>(a6);
    LocalCb cb;
    cb.vtbl = &g_vtable_1414F5BE0;
    cb.m_q10 = a8;
    desc.m_n60 = mode;
    MgrObj* mgr = g_pMgr_14D4EC380;
    cb.m_n20 = a9;
    desc.m_n64 = zero;
    cb.m_n08 = zero;
    cb.m_q18 = a11;
    mgr->vtbl->Dispatch(mgr, &desc, a7, &cb, a10);
    if (g_pConVar_142394A18->m_nValue != 0)
        PostDispatch_140B37D60(a10, a2);
}
