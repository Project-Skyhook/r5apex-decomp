// BaseModUI panels, HUD surface ordering, options panel, and cockpit controls.

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HUD panel/IPanel forwarders and command buffer dispatch helper
// ---------------------------------------------------------------------------

namespace HudSurfaceHelpers
{

struct IPanelVGui
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0;
    virtual void SetZPos(u64 vpanel, int zpos) = 0;            // +0x088
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void MoveToFront(u64 vpanel) = 0;                  // +0x1c0
    virtual void vf1c8() = 0;
    virtual void SetTabPosition(u64 vpanel, int pos) = 0;      // +0x1d0
};

struct IVGuiPanel
{
    virtual u64 GetVPanel() = 0;
};

struct HudPanelWrap
{
    u8          pad_00[0x28];
    IVGuiPanel* m_pPanel; // +0x28
};

struct CmdFloat8
{
    void (*fn)(void* ctx, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8); // +0x00
    void* ctx;  // +0x08
    float a1;   // +0x10
    float a2;   // +0x14
    float a3;   // +0x18
    float a4;   // +0x1c
    float a5;   // +0x20
    float a6;   // +0x24
    float a7;   // +0x28
    float a8;   // +0x2c
};

struct CmdReader
{
    u8   pad_00[8];
    u8*  m_pBuf;    // +0x08
    u8   pad_10[4];
    u32  m_nOffset; // +0x14
};

} // namespace HudSurfaceHelpers

namespace HudSurfaceHelpers {

extern "C"
{
    extern IPanelVGui* g_pVGuiPanel_hs;
}

// @decomp va=0x140981bb0 symbol=HudElement_SetZPos status=cleaned name=HudElement_SetZPos subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetZPos(HudPanelWrap* self, int zpos)
{
    IPanelVGui* p = g_pVGuiPanel_hs;
    p->SetZPos(self->m_pPanel->GetVPanel(), zpos);
}

// @decomp va=0x140981d60 symbol=HudElement_SetTabPosition status=cleaned name=HudElement_SetTabPosition subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetTabPosition(HudPanelWrap* self, int pos)
{
    IPanelVGui* p = g_pVGuiPanel_hs;
    p->SetTabPosition(self->m_pPanel->GetVPanel(), pos);
}

// @decomp va=0x140981e20 symbol=HudElement_MoveToFront status=cleaned name=HudElement_MoveToFront subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_MoveToFront(HudPanelWrap* self)
{
    IPanelVGui* p = g_pVGuiPanel_hs;
    p->MoveToFront(self->m_pPanel->GetVPanel());
}

// Dispatches an 8-float command entry from the render command buffer and advances the read offset.
// @decomp va=0x1409507e0 symbol=HudCmdBuf_DispatchFloat8 status=cleaned name=HudCmdBuf_DispatchFloat8 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudCmdBuf_DispatchFloat8(CmdReader* r)
{
    CmdFloat8* c = reinterpret_cast<CmdFloat8*>(r->m_pBuf + r->m_nOffset);
    c->fn(c->ctx, c->a1, c->a2, c->a3, c->a4, c->a5, c->a6, c->a7, c->a8);
    r->m_nOffset += sizeof(CmdFloat8);
}
} // namespace HudSurfaceHelpers

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// C_Titan_Cockpit activation and CCopyableUtlVector deleting destructor
// ---------------------------------------------------------------------------

namespace HudControlHelpers
{

struct TitanCockpit
{
    u8  pad_000[0x440];
    u8  m_bActive;     // +0x440
    u8  pad_441[0x300];
    u8  m_bFlag741;    // +0x741
    u16 m_nEntIndex;   // +0x742
    u8  pad_744[0xc2c];
    u8  m_bReset1370;  // +0x1370
};

struct EntityFlagsEntry
{
    u32 pad0;
    u32 flags;
    u64 pad8;
};
static_assert(sizeof(EntityFlagsEntry) == 0x10, "EntityFlagsEntry must be 0x10");

struct CopyableUtlVector
{
    void* vtbl;
    u8    m_vec[0x18]; // +0x08
    int   m_nCount;    // +0x20
};

} // namespace HudControlHelpers

namespace HudControlHelpers {

extern "C"
{
    extern EntityFlagsEntry g_EntFlags_hc[];
    extern void* g_pCopyableVecVtbl_hc;

    void TitanCockpit_SetFlag_hc(TitanCockpit* self, u16 idx, bool val);
    void UtlVector_Purge_hc(void* vec);
    void FreeObj_hc(void* p, size_t sz);
}

// Marks cockpit active, clears reset flag, updates entity flag bit 0x2000000.
// @decomp va=0x14096b8b0 symbol=TitanCockpit_Activate status=cleaned name=C_Titan_Cockpit::Activate subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void TitanCockpit_Activate(TitanCockpit* self)
{
    self->m_bReset1370 = 0;
    self->m_bActive = 1;
    if (self->m_bFlag741)
        TitanCockpit_SetFlag_hc(self, self->m_nEntIndex, true);
    g_EntFlags_hc[self->m_nEntIndex].flags |= 0x2000000;
}

// Scalar deleting destructor for CCopyableUtlVector (resets count, purges backing storage).
// @decomp va=0x1409b07a0 symbol=CopyableUtlVector_ScalarDtor status=cleaned name=CCopyableUtlVector::ScalarDeletingDtor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE CopyableUtlVector* CopyableUtlVector_ScalarDtor(CopyableUtlVector* self, u32 flags)
{
    self->vtbl = &g_pCopyableVecVtbl_hc;
    volatile int* pCnt = &self->m_nCount;
    *pCnt = 0;
    UtlVector_Purge_hc(self->m_vec);
    UtlVector_Purge_hc(self->m_vec);
    if (flags & 1)
        FreeObj_hc(self, 0x28);
    return self;
}
} // namespace HudControlHelpers

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// BaseModUI SliderControl cursor-moved forwarding helper
// ---------------------------------------------------------------------------

namespace HudSliderSmall
{

struct SliderParent
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0;
    virtual void OnChildChanged(void* child) = 0;                                    // +0x5e8
};

struct SliderControl
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0;
    virtual SliderParent* GetParent() = 0;                                           // +0x170
};

} // namespace HudSliderSmall

namespace HudSliderSmall {

extern "C"
{
    void Panel_OnCursorMoved_hs(SliderControl* self, void* msg);
}

// Notifies parent of child change if parented; otherwise delegates to base Panel cursor-moved handler.
// @decomp va=0x14094f9d0 symbol=BaseModSliderControl_OnCursorMoved status=cleaned name=BaseModUI::SliderControl::OnCursorMoved subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void BaseModSliderControl_OnCursorMoved(SliderControl* self, void* msg)
{
    if (self->GetParent())
        self->GetParent()->OnChildChanged(self);
    else
        Panel_OnCursorMoved_hs(self, msg);
}
} // namespace HudSliderSmall

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Source Engine HUD panel geometry, positioning, and key-value helpers
// ---------------------------------------------------------------------------

struct HudMsgBase
{
    void* m_pVtbl;
    u8 pad_08[0x20];
};

struct HudRectOut
{
    u64 m_uLow;
    u32 m_nPad;
    u32 m_nHigh;
};

struct HudMat3x4
{
    float m[3][4];
};

class IHudPanelRef
{
public:
    virtual void* GetVPanel() = 0; // +0x00
};

class IHudVGuiMgr
{
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void SetPos(void* vpanel, int x, int y) = 0;             // +0x10
    virtual void GetPos(void* vpanel, int* x, int* y) = 0;           // +0x18
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void GetSize(void* vpanel, int* w, int* h) = 0;          // +0x60
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void GetClipRectA(void* vpanel, int* a, int* b) = 0;     // +0x98
    virtual void GetClipRectB(void* vpanel, int* a, int* b) = 0;     // +0xa0
};

class IHudSchemeMgr
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual int QueryValue(int a, int b) = 0;                        // +0x80
};

class IHudKV
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual int GetInt(const char* name, bool bDef) = 0;             // +0x18
};

class IHudFontSys
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfA0() = 0; virtual void vfA8() = 0; virtual void vfB0() = 0; virtual void vfB8() = 0;
    virtual void vfC0() = 0; virtual void vfC8() = 0; virtual void vfD0() = 0; virtual void vfD8() = 0;
    virtual void vfE0() = 0; virtual void vfE8() = 0; virtual void vfF0() = 0; virtual void vfF8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1A0() = 0; virtual void vf1A8() = 0; virtual void vf1B0() = 0; virtual void vf1B8() = 0;
    virtual void vf1C0() = 0; virtual void vf1C8() = 0; virtual void vf1D0() = 0; virtual void vf1D8() = 0;
    virtual void vf1E0() = 0; virtual void vf1E8() = 0; virtual void vf1F0() = 0; virtual void vf1F8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2A0() = 0; virtual void vf2A8() = 0; virtual void vf2B0() = 0; virtual void vf2B8() = 0;
    virtual int LookupId(int id) = 0;                                // +0x2c0
};

struct HudVGuiMsgTarget
{
    u8 pad_000[0x2e8];
    u16 m_nMsgMoveX; // +0x2e8
    u16 m_nMsgMoveY; // +0x2ea
};

struct HudSubCtx
{
    u8 pad_000[0xfa20];
    void* m_pRectMgr; // +0xfa20
};

extern "C"
{
    extern IHudVGuiMgr* g_pHudVGui;
    extern IHudSchemeMgr* g_pHudScheme;
    extern IHudFontSys* g_pHudFontSys;
    extern void* g_HudMsgVtbl;

    HudVGuiMsgTarget* HudGetMsgTarget();
    void HudDispatchMsg(HudVGuiMsgTarget* pTarget, IHudPanelRef* pPanel, u16 nMsg, u16 nFlags);
    void HudCleanupMsgField(void* pField);
    void HudInitRectMgr(void* pMgr, HudRectOut* pOut, bool bFlag);
    void HudSetRectSize(void* pMgr, HudRectOut* pOut, int w, int h);
    void HudMoveWithFloat(void* pThis, int x, int y, float f, int mode);
    void HudTransformScale(int* pA, int* pB, int c, int d, int e, int f);
    void HudAngleMatrix(const float* angles, HudMat3x4* out);
}

struct HudElemArray4
{
    struct Elem
    {
        void* vtbl;
        u8 field[0x18];
        int count;
        u32 pad;

        ~Elem()
        {
            vtbl = g_HudMsgVtbl;
            count = 0;
            HudCleanupMsgField(field);
            HudCleanupMsgField(field);
        }
    };
    Elem items[4];
};

struct HudPanelWrap
{
    u8 pad_00[0x28];
    IHudPanelRef* m_pPanel; // +0x28
    u8 pad_30[0x08];
    HudSubCtx* m_pCtx;      // +0x38
};

extern "C" {
class CHudSchemeOwner
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfA0() = 0; virtual void vfA8() = 0; virtual void vfB0() = 0; virtual void vfB8() = 0;
    virtual void vfC0() = 0; virtual void vfC8() = 0;
    virtual int GetSchemeId() = 0; // +0xd0

    u8 pad_008[0x294];
    int m_nValB; // +0x29c
    u8 pad_2a0[0x04];
    int m_nValA; // +0x2a4
    u8 pad_2a8[0x30];
    int m_nArgB; // +0x2d8
    int m_nArgA; // +0x2dc
};

class CHudKVPanel
{
public:
    virtual void vf00() = 0;
    virtual void SetFontId(int id) = 0; // placeholder
};

struct HudKVTarget
{
    void** vtbl;
    u8 pad_008[0x490];
    int m_nA; // +0x498
    int m_nB; // +0x49c
    int m_nC; // +0x4a0
};

// @decomp va=0x140946950 symbol=HudKVTarget_ApplySettings status=cleaned name=HudKVTarget_ApplySettings subsys=hud_and_rui
void HudKVTarget_ApplySettings(HudKVTarget* pThis, IHudKV* pKV, const char* keyA, const char* keyB)
{
    int a = pKV->GetInt(keyA, true);
    auto* pSys = g_pHudFontSys;
    pThis->m_nA = a;
    pThis->m_nC = pSys->LookupId(a);
    reinterpret_cast<void (*)(HudKVTarget*, int)>(pThis->vtbl[0x7f0 / 8])(pThis, pThis->m_nA);
    pThis->m_nB = pKV->GetInt(keyB, true);
}

struct HudMatOwner
{
    u8 pad_0000[0x1388];
    HudMat3x4 m_Mat; // +0x1388
};

} // extern "C"

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Source Engine HUD and RUI pure leaf helpers (zero internal calls)
// ---------------------------------------------------------------------------

struct HudWavHeader
{
    u32 riff;        // +0x00 'RIFF'
    u32 fileSize;    // +0x04
    u32 wave;        // +0x08 'WAVE'
    u32 fmt;         // +0x0c 'fmt '
    u32 fmtSize;     // +0x10 16
    u16 audioFormat; // +0x14 1
    u16 numChannels; // +0x16 2
    u32 sampleRate;  // +0x18
    u32 byteRate;    // +0x1c
    u16 blockAlign;  // +0x20 4
    u16 bitsPerSamp; // +0x22 16
    u32 data;        // +0x24 'data'
    u32 dataSize;    // +0x28
};

struct HudRateCVar
{
    u8  pad_00[0x6c];
    u32 m_nValue; // +0x6c
};

struct HudParamArr
{
    u8    pad_0000[0x14a4];
    float m_flA[5];  // +0x14a4
    u8    m_bA[5];   // +0x14b8
    u8    pad_14bd[3];
    float m_flB[5];  // +0x14c0
    u8    m_bB[5];   // +0x14d4
};

extern "C"
{
    extern HudRateCVar* g_pHudSampleRate;
    extern const char g_szHudBoundsErrA[];
    extern const char g_szHudBoundsErrB[];
    void HudLeaf_Warn(const char* fmt, ...);
}

extern "C" {

// @decomp va=0x140952c90 symbol=HudWav_InitHeader status=cleaned name=HudWav_InitHeader subsys=hud_and_rui
void HudWav_InitHeader(HudWavHeader* pHdr, u32 unused, u32 dataSize)
{
    pHdr->riff = 0x46464952u;
    pHdr->fmtSize = 16;
    pHdr->wave = 0x45564157u;
    pHdr->fmt = 0x20746d66u;
    pHdr->audioFormat = 1;
    pHdr->numChannels = 2;
    u32 rate = g_pHudSampleRate->m_nValue;
    pHdr->blockAlign = 4;
    pHdr->bitsPerSamp = 16;
    if (rate == 0)
        rate = 44100;
    pHdr->data = 0x61746164u;
    pHdr->sampleRate = rate;
    pHdr->byteRate = (rate * 32) / 8;
    pHdr->dataSize = dataSize;
}

} // extern "C"

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// BaseModUI SliderControl scheme settings and hybrid button state helpers
// ---------------------------------------------------------------------------

namespace BaseModUI_Scheme
{

struct Color32
{
    u8 _color[4];
    Color32() {}
    Color32& operator=(const Color32& o)
    {
        *reinterpret_cast<u32*>(_color) = *reinterpret_cast<const u32*>(o._color);
        return *this;
    }
};

struct IBorder;

struct IScheme
{
    virtual void vf000() = 0;
    virtual const char* GetResourceString(const char* name) = 0;         // +0x08
    virtual IBorder* GetBorder(const char* name) = 0;                    // +0x10
    virtual u32 GetFont(const char* name, bool prop) = 0;                // +0x18
    virtual void vf020() = 0;
    virtual Color32 GetColor(const char* name, Color32 defColor) = 0;    // +0x28
};

struct ISchemeManager
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0;
    virtual int GetProportionalScaledValue(int normalizedValue) = 0;     // +0x58
};

struct IVGuiPanel
{
    void** vtbl;
    void SetCursorPriority(void* vp, int prio)
    {
        reinterpret_cast<void(*)(void*, void*, int)>(vtbl[0x1c8 / 8])(this, vp, prio);
    }
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;                                       // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0; virtual void vf020() = 0;
    virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual bool IsEnabled() = 0;                                        // +0x1f8
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void SetBgColor(Color32 c) = 0;                              // +0x210
    virtual void SetFgColor(Color32 c) = 0;                              // +0x218
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void SetBorder(IBorder* b) = 0;                              // +0x250
    void SetChildState(int idx, bool b)
    {
        reinterpret_cast<void(*)(void*, int, bool)>((*reinterpret_cast<void***>(this))[0x9a8 / 8])(this, idx, b);
    }
};

struct BaseModSliderControl : PanelBase
{
    u8         pad_008[0x2e0];
    PanelBase* m_pProgressBar;   // +0x2e8
    PanelBase* m_pMarkPanel;     // +0x2f0
    Color32    m_markColor;      // +0x2f8
    Color32    m_markFocusColor; // +0x2fc
    Color32    m_fgColor;        // +0x300
    Color32    m_fgFocusColor;   // +0x304
    Color32    m_bgColor;        // +0x308
    Color32    m_bgFocusColor;   // +0x30c
    u8         pad_310[0x054];
    int        m_nInsetX;        // +0x364
};

struct BaseModHybridButton : PanelBase
{
    u8 pad_008[0x480];
    u8 m_bPressed; // +0x488
};

} // namespace BaseModUI_Scheme

namespace BaseModUI_Scheme {

extern "C"
{
    extern ISchemeManager* g_pSchemeManager_bm;
    extern IVGuiPanel* g_pVGuiPanel_bm;

    void Panel_ApplySchemeSettings_bm(PanelBase* self, IScheme* pScheme);
    int ParseInt_bm(const char* s);
}

// Updates child visual states (enabled/disabled/pressed) on BaseModHybridButton.
// @decomp va=0x140949070 symbol=BaseModHybridButton_UpdateState status=cleaned name=BaseModHybridButton::UpdateState subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void BaseModHybridButton_UpdateState(BaseModHybridButton* self)
{
    self->m_bPressed = 0;
    if (self->IsEnabled())
    {
        self->SetChildState(1, true);
        self->SetChildState(3, false);
        self->SetChildState(2, false);
    }
    else
    {
        self->SetChildState(1, false);
        self->SetChildState(3, false);
        self->SetChildState(2, true);
    }
}
} // namespace BaseModUI_Scheme

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// VideoOptionsPanel and BaseModUI SliderControl helpers
// ---------------------------------------------------------------------------

namespace HudPanels
{

struct VGuiPanel
{
    void** vtbl;
    void SetVisible(bool bVisible)
    {
        reinterpret_cast<void(*)(void*, bool)>(vtbl[0x130 / 8])(this, bVisible);
    }
    VGuiPanel* GetParent()
    {
        return reinterpret_cast<VGuiPanel*(*)(void*)>(vtbl[0x170 / 8])(this);
    }
    void SetEnabled(bool bEnabled)
    {
        reinterpret_cast<void(*)(void*, bool)>(vtbl[0x1f0 / 8])(this, bEnabled);
    }
    void ForwardKey(void* kv, void* arg)
    {
        reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[0xa0 / 8])(this, kv, arg);
    }
};

struct VideoOptionsPanel : VGuiPanel
{
    u8  pad_008[0x2cc];
    int m_nCmdSym; // +0x2d4
    u8  pad_2d8[0x4d8];
};

struct SliderControl : VGuiPanel
{
    u8         pad_008[0x2d0];
    VGuiPanel* m_pSlider;   // +0x2d8
    VGuiPanel* m_pLabel;    // +0x2e0
    VGuiPanel* m_pLeftBtn;  // +0x2e8
    VGuiPanel* m_pRightBtn; // +0x2f0
};

struct IEventDispatcher
{
    void** vtbl;
    void UnregisterA(void* fn)
    {
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x148 / 8])(this, fn);
    }
    void UnregisterB(void* fn)
    {
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x400 / 8])(this, fn);
    }
};

} // namespace HudPanels

namespace HudPanels {

extern "C"
{
    extern IEventDispatcher* g_pEventDisp_hp;
    extern void* g_pVideoOptionsSingleton_hp;
    extern u8 g_VideoOptionsVtbl_hp[];

    void DeleteObj_hp(void* ptr, size_t sz);
    void Panel_OnCommand_hp(VGuiPanel* self, const u32* kv, void* arg);
    void VideoOptions_CallbackA_hp();
    void VideoOptions_CallbackB_hp();
    void Panel_BaseDtor_hp(VGuiPanel* self);
    void Panel_SetEnabled_hp(VGuiPanel* self, bool bEnabled);
}

// Dispatches command to base panel and forwards matching command symbol to parent.
// @decomp va=0x140979920 symbol=VideoOptionsPanel_OnCommand status=cleaned name=VideoOptionsPanel::OnCommand subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void VideoOptionsPanel_OnCommand(VideoOptionsPanel* self, const u32* kv, void* arg)
{
    Panel_OnCommand_hp(self, kv, arg);
    u32 sym = kv ? (*kv & 0xffffffu) : 0xffffffffu;
    if (sym == static_cast<u32>(self->m_nCmdSym))
    {
        self->GetParent()->ForwardKey(const_cast<u32*>(kv), arg);
    }
}

// Scalar deleting destructor: unregisters callbacks, clears singleton, frees 0x7b0 bytes.
// @decomp va=0x1409abda0 symbol=VideoOptionsPanel_ScalarDtor status=cleaned name=VideoOptionsPanel::ScalarDeletingDtor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* VideoOptionsPanel_ScalarDtor(VideoOptionsPanel* self, u32 flags)
{
    self->vtbl = reinterpret_cast<void**>(g_VideoOptionsVtbl_hp);
    g_pEventDisp_hp->UnregisterA(reinterpret_cast<void*>(VideoOptions_CallbackA_hp));
    g_pEventDisp_hp->UnregisterB(reinterpret_cast<void*>(VideoOptions_CallbackB_hp));
    g_pVideoOptionsSingleton_hp = nullptr;
    Panel_BaseDtor_hp(self);
    if (flags & 1)
        DeleteObj_hp(self, 0x7b0);
    return self;
}

// Enables/disables slider, base panel, label, and toggles left/right arrow button visibility.
// @decomp va=0x14094dd00 symbol=BaseModSliderControl_SetEnabled status=cleaned name=BaseModUI::SliderControl::SetEnabled subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void BaseModSliderControl_SetEnabled(SliderControl* self, bool bEnabled)
{
    if (self->m_pSlider)
        self->m_pSlider->SetEnabled(bEnabled);
    Panel_SetEnabled_hp(self, bEnabled);
    if (self->m_pLabel)
        self->m_pLabel->SetEnabled(bEnabled);
    if (self->m_pLeftBtn)
        self->m_pLeftBtn->SetVisible(bEnabled);
    if (self->m_pRightBtn)
        self->m_pRightBtn->SetVisible(bEnabled);
}
} // namespace HudPanels