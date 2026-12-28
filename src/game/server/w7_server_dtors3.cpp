// Server-side deleting destructors and shared entity helpers.

#include "tier0/platform.h"

struct IMemAlloc_SD3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_SD3* g_pMemAlloc;
extern "C" IMemAlloc_SD3* CreateGlobalMemAlloc();
extern "C" void operator_delete_14117fcf0(void* p, size_t sz);
extern "C" void operator_delete_ent_1401b3280(void* p, size_t sz);
extern "C" void GameSystem_Unregister_140bbf470(void* self);
extern "C" void BaseEntity_Dtor_140ce49c0(void* self);
extern "C" void GibList_Clear_140c8db80(void* self);
extern "C" void* g_vt_IGameSystemPerFrame_1414d92d0;
extern "C" void* g_vt_GameSystemDerived_1414da7e0;
extern "C" void* g_vt_CP4File_1414f89a0;
extern "C" void* g_vt_SharedAppSys_14151e738;
extern "C" void* g_vt_GibMgr_1414f0d60;
extern "C" void* g_pGibMgr_14d4ec6b8;

static FORCEINLINE IMemAlloc_SD3* GetMemAlloc_SD3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

// @decomp va=0x140e51a60 symbol=CVScriptServerGameSystem_ScalarDtor status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CVScriptServerGameSystem_ScalarDtor(void** self, u32 flags)
{
    *self = &g_vt_GameSystemDerived_1414da7e0;
    GameSystem_Unregister_140bbf470(self);
    *self = &g_vt_IGameSystemPerFrame_1414d92d0;
    GameSystem_Unregister_140bbf470(self);
    if (flags & 1)
        operator_delete_14117fcf0(self, 0x20);
    return self;
}

struct CP4File_SD3
{
    void* vtbl;       // +0x00
    void* m_pMem;     // +0x08
    s64 m_nAlloc;     // +0x10
    s64 m_nGrow;      // +0x18
    s64 m_n20;        // +0x20
};

struct UtlMem_SD3
{
    void* m_pMem;     // +0x00
    s64 m_nAlloc;     // +0x08
    s64 m_nGrow;      // +0x10
    s32 m_nSize;      // +0x18

    FORCEINLINE void Purge()
    {
        if (m_nGrow >= 0)
        {
            if (m_pMem)
            {
                GetMemAlloc_SD3()->Free(m_pMem);
                m_pMem = nullptr;
            }
            m_nAlloc = 0;
        }
    }
};

struct SharedAppSys_SD3
{
    void* vtbl;       // +0x00
    UtlMem_SD3 m_Vec; // +0x08
};

struct GibMgr_SD3
{
    void* vtbl;          // +0x00
    u8 pad08[0xb08];
    UtlMem_SD3 m_Gibs;   // +0xb10
};
