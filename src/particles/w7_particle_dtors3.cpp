// Particle-side deleting destructors and motion controller cleanup.

#include "tier0/platform.h"

struct IMemAlloc_PD3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_PD3* g_pMemAlloc;
extern "C" IMemAlloc_PD3* CreateGlobalMemAlloc();
extern "C" void operator_delete_14117fcf0(void* p, size_t sz);
extern "C" void GameSystem_Unregister_140bbf470(void* self);
extern "C" void* g_vt_IGameSystemPerFrame_1414d92d0;
extern "C" void* g_vt_GameSystemDerived_1414da7e0;
extern "C" void* g_vt_MotionCtrl_14159c5f0;
extern "C" void* g_vt_MotionCtrlBase_1414be250;
extern "C" void* g_vt_SQArray_1414d5b78;
extern "C" void* g_vt_SQRefCounted_1414d5ba8;
extern "C" u64 g_SQAllocByTag_14d4f38e0[];
extern "C" u64 g_SQAllocTotal_14d4f38d8;

static FORCEINLINE IMemAlloc_PD3* GetMemAlloc_PD3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

// Scalar deleting destructor for CGameTimescale (size 0x38); unregisters derived and base game-system vtables.
// @decomp va=0x140bbed30 symbol=CGameTimescale_ScalarDtor status=cleaned name=CGameTimescale::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* CGameTimescale_ScalarDtor(void** self, u32 flags)
{
    *self = &g_vt_GameSystemDerived_1414da7e0;
    GameSystem_Unregister_140bbf470(self);
    *self = &g_vt_IGameSystemPerFrame_1414d92d0;
    GameSystem_Unregister_140bbf470(self);
    if (flags & 1)
        operator_delete_14117fcf0(self, 0x38);
    return self;
}

// Scalar deleting destructor for CAutoGameSystemPerFrame (size 0x18); unregisters derived and base vtables.
// @decomp va=0x140bbf110 symbol=CAutoGameSystemPerFrame_ScalarDtor status=cleaned name=CAutoGameSystemPerFrame::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* CAutoGameSystemPerFrame_ScalarDtor(void** self, u32 flags)
{
    *self = &g_vt_GameSystemDerived_1414da7e0;
    GameSystem_Unregister_140bbf470(self);
    *self = &g_vt_IGameSystemPerFrame_1414d92d0;
    GameSystem_Unregister_140bbf470(self);
    if (flags & 1)
        operator_delete_14117fcf0(self, 0x18);
    return self;
}

// Scalar deleting destructor for IGameSystemPerFrame (size 0x08); unregisters derived and base vtables.
// @decomp va=0x140bbf160 symbol=IGameSystemPerFrame_ScalarDtor status=cleaned name=IGameSystemPerFrame::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* IGameSystemPerFrame_ScalarDtor(void** self, u32 flags)
{
    *self = &g_vt_GameSystemDerived_1414da7e0;
    GameSystem_Unregister_140bbf470(self);
    *self = &g_vt_IGameSystemPerFrame_1414d92d0;
    GameSystem_Unregister_140bbf470(self);
    if (flags & 1)
        operator_delete_14117fcf0(self, 0x08);
    return self;
}

struct PhysObj_PD3
{
    u8 pad00[0x70];
    void** m_pCtrlList;   // +0x70
    u8 pad78[0x10];
    s32 m_nCtrlCount;     // +0x88
};

struct MotionCtrl_PD3
{
    void* m_pVtable;      // +0x00
    u64 pad08;
    PhysObj_PD3** m_pMem; // +0x10
    s64 m_nAlloc;         // +0x18
    s64 m_nGrow;          // +0x20
    s32 m_nCount;         // +0x28
    u32 pad2c;

    FORCEINLINE void PurgeMem()
    {
        if (m_nGrow >= 0)
        {
            if (m_pMem)
            {
                GetMemAlloc_PD3()->Free(m_pMem);
                m_pMem = nullptr;
            }
            m_nAlloc = 0;
        }
    }
};

struct SQRef_PD3
{
    void** vtbl;
    s32 refCount;
};

struct SQVal_PD3
{
    u32 tag;
    u32 pad;
    SQRef_PD3* obj;
};

struct SQWeak_PD3
{
    u8 pad00[0x28];
    u32 tag;
    u32 pad;
    u64 val;
};

struct SQChain_PD3
{
    u8 pad00[0x28];
    SQChain_PD3* prev; // +0x28
    SQChain_PD3* next; // +0x30
};

struct SQShared_PD3
{
    u8 pad00[0x4288];
    SQChain_PD3* head; // +0x4288
};

struct SQArray_PD3
{
    void* vtbl;          // +0x00
    s32 refCount;        // +0x08
    u32 pad0c;
    SQWeak_PD3* weak;    // +0x10
    u8 pad18[0x10];
    SQChain_PD3* prev;   // +0x28
    SQChain_PD3* next;   // +0x30
    SQShared_PD3* shared;// +0x38
    s32 tag;             // +0x40
    u32 pad44;
    SQVal_PD3* values;   // +0x48
    u32 size;            // +0x50
    u32 alloc;           // +0x54
};
