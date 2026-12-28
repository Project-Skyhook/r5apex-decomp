#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity & vgui destructors and table cleanup helpers
// ---------------------------------------------------------------------------

struct D1_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern D1_IMemAlloc* g_pD1MemAlloc;
extern "C" D1_IMemAlloc* D1_CreateGlobalMemAlloc(void);

static __forceinline void D1_FreeDirect(void* pMem)
{
    D1_IMemAlloc* a = g_pD1MemAlloc;
    if (!a)
    {
        a = D1_CreateGlobalMemAlloc();
        g_pD1MemAlloc = a;
    }
    a->Free(pMem);
}

extern "C" void D1_DeleteSized(void* p, size_t sz);

struct D1_EntInfo
{
    void* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8 pad_10[0x10];
};

struct D1_VecPtr
{
    void** m_pMemory;        // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10
    int m_Size;              // +0x18
};

struct D1_VecHandle
{
    u32* m_pMemory;          // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10
    int m_Size;              // +0x18
};

extern D1_EntInfo g_D1EntList[];
extern D1_VecPtr g_D1DecoyList;
extern D1_VecHandle g_D1WaypointList;

extern void* g_pD1Vtbl_Decoy0, *g_pD1Vtbl_Decoy10, *g_pD1Vtbl_Decoy18, *g_pD1Vtbl_Decoy20, *g_pD1Vtbl_Decoy28;
extern void* g_pD1Vtbl_Wp0, *g_pD1Vtbl_Wp10, *g_pD1Vtbl_Wp18, *g_pD1Vtbl_Wp20, *g_pD1Vtbl_Wp28;

extern "C" void D1_CleanupField8AD630(void* p);
extern "C" void D1_CleanupFieldFB3D80(void* p);
extern "C" void D1_DestroyDecoyBase(void* p);
extern "C" void D1_DestroyWaypointBase(void* p);


static __forceinline void* D1_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    D1_EntInfo* pInfo = &g_D1EntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}


struct D1_SQRefObj
{
    u32 m_uiType;       // +0x00
    u32 m_pad04;
    u32 m_uiRef;        // +0x08
};

struct D1_SQSharedState
{
    u8 pad_00[0x4050];
    u8 m_gcState;
};

struct D1_SQVM
{
    u8 pad_00[0x60];
    D1_SQSharedState* _sharedstate; // +0x60
};

struct D1_SQHandleHost
{
    u8 pad_00[0x08];
    D1_SQVM* m_pVM;     // +0x08
};

struct D1_Entry20
{
    u8 pad_00[0x18];
    D1_SQRefObj* m_pObj;// +0x18
};

struct D1_Entry18
{
    D1_SQRefObj* m_pObj;// +0x00
    u8 pad_08[0x10];
};

extern "C" void D1_SQRelease(D1_SQSharedState* ss, D1_SQRefObj* pObj);

extern D1_SQHandleHost* g_pD1SQHost;
extern D1_Entry18 g_D1GlobalEntries[9];

// @decomp va=0x1408ddef0 symbol=SQTable_ReleaseEntries8DDEF0 status=cleaned name=sub_1408ddef0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SQTable_ReleaseEntries8DDEF0(D1_SQHandleHost* host, D1_Entry20* entries, int count)
{
    if (!host)
        return;
    for (int i = 0; i < count; ++i)
    {
        D1_SQRefObj* pObj = entries[i].m_pObj;
        if (pObj)
        {
            if (pObj->m_uiType & 0x08000000u)
                D1_SQRelease((D1_SQSharedState*)&host->m_pVM->_sharedstate->m_gcState, pObj);
            D1_DeleteSized(pObj, 0x10);
        }
        entries[i].m_pObj = nullptr;
    }
}

// @decomp va=0x1408de080 symbol=SQTable_ReleaseGlobalEntries8DE080 status=cleaned name=sub_1408de080 subsys=client_entities
extern "C" DECOMP_NOINLINE void SQTable_ReleaseGlobalEntries8DE080(void)
{
    D1_SQHandleHost* host = g_pD1SQHost;
    if (!host)
        return;
    for (int i = 0; i < 9; ++i)
    {
        D1_SQRefObj* pObj = g_D1GlobalEntries[i].m_pObj;
        if (pObj)
        {
            if (pObj->m_uiType & 0x08000000u)
                D1_SQRelease((D1_SQSharedState*)&host->m_pVM->_sharedstate->m_gcState, pObj);
            D1_DeleteSized(pObj, 0x10);
        }
        g_D1GlobalEntries[i].m_pObj = nullptr;
    }
}

struct D1_VGuiAlloc
{
    void* vtbl;
};

static __forceinline void D1_FreePanel(void* p)
{
    extern D1_VGuiAlloc g_D1VGuiPanelPool;
    typedef void (__fastcall* FreeFn)(void*, void*);
    (*(FreeFn*)((u8*)g_D1VGuiPanelPool.vtbl + 0x10))(&g_D1VGuiPanelPool, p);
}

extern "C" void D1_ShutdownSubPanel473210(void* p);

extern void* g_pD1Vtbl_URLBtn;
extern void* g_pD1Vtbl_VControls;
extern void* g_pD1Vtbl_PlayerList;
extern void* g_pD1Vtbl_FlyoutMenu;
extern void* g_pD1Vtbl_FooterPanel;

extern "C" void D1_DestroyButtonBase(void* p);
extern "C" void D1_DestroySectionedListBase(void* p);
extern "C" void D1_DestroyPlayerListBase(void* p);
extern "C" void D1_DestroyFlyoutBase(void* p);
extern "C" void D1_DestroyFooterItem(void* p);
extern "C" void D1_DestroyFooterBase(void* p);

struct D1_IUnknownPanel
{
    void* vtbl;
};

struct D1_ISurface
{
    void* vtbl;
};

extern D1_ISurface* g_pD1MatSystemSurface;
extern void* g_pD1ActiveFlyout;

// @decomp va=0x1409256b0 symbol=vgui_URLButton_vfunc37 status=cleaned name=vgui::URLButton::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* vgui_URLButton_vfunc37(u8* self, u32 flags)
{
    void* pSub = *(void**)(self + 0x328);
    *(void**)self = &g_pD1Vtbl_URLBtn;
    if (pSub)
    {
        D1_ShutdownSubPanel473210(pSub);
        D1_FreePanel(pSub);
    }
    D1_DestroyButtonBase(self);
    if (flags & 1)
        D1_DeleteSized(self, 0x340);
    return self;
}

// @decomp va=0x140926490 symbol=VControlsListPanel_vfunc37 status=cleaned name=VControlsListPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* VControlsListPanel_vfunc37(u8* self, u32 flags)
{
    *(void**)self = &g_pD1Vtbl_VControls;
    D1_IUnknownPanel* pChild = *(D1_IUnknownPanel**)(self + 0x3b8);
    typedef void (__fastcall* Fn)(void*);
    (*(Fn*)((u8*)pChild->vtbl + 0x2b0))(pChild);
    D1_DestroySectionedListBase(self);
    if (flags & 1)
        D1_DeleteSized(self, 0x3c8);
    return self;
}

// @decomp va=0x140932c20 symbol=CPlayerList_vfunc37 status=cleaned name=CPlayerList::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CPlayerList_vfunc37(u8* self, u32 flags)
{
    *(void**)self = &g_pD1Vtbl_PlayerList;
    typedef void (__fastcall* RemoveFn)(void*, void*, u32);
    D1_ISurface* pSurf = g_pD1MatSystemSurface;
    (*(RemoveFn*)((u8*)pSurf->vtbl + 0x120))(pSurf, *(void**)(self + 0x68), *(u16*)(self + 0x3e8));

    void* pSub = *(void**)(self + 0x3e0);
    if (pSub)
    {
        D1_ShutdownSubPanel473210(pSub);
        D1_FreePanel(pSub);
        *(void**)(self + 0x3e0) = nullptr;
    }
    D1_DestroyPlayerListBase(self);
    if (flags & 1)
        D1_DeleteSized(self, 0x3f0);
    return self;
}

// @decomp va=0x14093b7b0 symbol=BaseModUI_FlyoutMenu_vfunc37 status=cleaned name=BaseModUI::FlyoutMenu::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* BaseModUI_FlyoutMenu_vfunc37(u8* self, u32 flags)
{
    *(void**)self = &g_pD1Vtbl_FlyoutMenu;
    if (g_pD1ActiveFlyout == self)
        g_pD1ActiveFlyout = nullptr;
    D1_DestroyFlyoutBase(self);
    if (flags & 1)
        D1_DeleteSized(self, 0x510);
    return self;
}

// @decomp va=0x14093e3b0 symbol=BaseModUI_FooterPanel_vfunc37 status=cleaned name=BaseModUI::CBaseModFooterPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* BaseModUI_FooterPanel_vfunc37(u8* self, u32 flags)
{
    *(void**)self = &g_pD1Vtbl_FooterPanel;
    u8* pItems = self + 0x9a0;
    for (int i = 0; i < 3; ++i)
    {
        pItems -= 0xd8;
        D1_DestroyFooterItem(pItems);
    }
    D1_DestroyFooterBase(self);
    if (flags & 1)
        D1_DeleteSized(self, 0xa10);
    return self;
}
