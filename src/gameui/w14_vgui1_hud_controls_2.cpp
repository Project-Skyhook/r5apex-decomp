#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HUD UI controls: ScriptElement, LoadingProgress, Cockpit, ProgressBar, GenericPanelList
// ---------------------------------------------------------------------------

namespace W14HudCtrl2
{

struct Color32
{
    u8 r, g, b, a;
    Color32() {}
    Color32(u8 r_, u8 g_, u8 b_, u8 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct IKeyValuesSystem
{
    virtual void vf000() = 0;
    virtual void* AllocKeyValuesMemory(int size) = 0; // +0x08
};

struct IPanelVGui
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void GetSize(u64 vpanel, int& w, int& h) = 0;                                   // +0x60
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0;
    virtual void PostMessage(u64 target, void* msg, u64 from) = 0;                          // +0x1f0
};

struct ISurfaceDraw
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0;
    virtual void DrawSetColor(Color32 col) = 0;                                             // +0x68
    virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0;                        // +0x80
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void DrawSetTexture(int id) = 0;                                                // +0x158
    virtual void vf160() = 0;
    virtual void DrawTexturedRect(int x0, int y0, int x1, int y1) = 0;                      // +0x168
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void ResetTexture(bool state) = 0;                                              // +0x250
};

struct IScheme
{
    virtual void vf000() = 0; virtual void vf008() = 0;
    virtual void* GetBorder(const char* name) = 0;                                          // +0x10
    virtual u32 GetFont(const char* name, bool prop) = 0;                                   // +0x18
};

struct PanelBase
{
    virtual u64 GetVPanel() = 0;                                                            // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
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
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void SetBgColor(Color32 col) = 0;                                               // +0x210
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void SetBorder(void* border) = 0;                                               // +0x250
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0;
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0;
    virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual Color32 GetSchemeColor(const char* name, IScheme* pScheme) = 0;                 // +0x2e8
};

struct LoadBaseObj : PanelBase
{
    virtual void vf2f0() = 0; virtual void vf2f8() = 0;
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
    virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void SetVisibleFlag(bool state) = 0;                                            // +0x470
    virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0;
    virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0;
    virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0;
    virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0;
    virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0;
    virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0;
    virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0;
    virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0;
    virtual void vf5f8() = 0; virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0;
    virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0;
    virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0;
    virtual void vf658() = 0; virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0;
    virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0;
    virtual void vf698() = 0; virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0;
    virtual void vf6b8() = 0; virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0;
    virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0;
    virtual void vf6f8() = 0; virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0;
    virtual void vf718() = 0; virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0;
    virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0;
    virtual void vf758() = 0; virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void vf778() = 0; virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0;
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0;
    virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0;
    virtual void SetFont(u32 font) = 0;                                                     // +0x7f0
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void OnComplete() = 0;                                                          // +0x838
};

struct ScriptVMObj
{
    u8    pad_0000[0xfa20];
    void* m_pVM; // +0xfa20
};

struct ScriptHudElemObj
{
    u8           pad_000[0x030];
    void*        m_pHandle; // +0x030
    ScriptVMObj* m_pOwner;  // +0x038
    u8           pad_040[0x228];
    void*        m_pFunc;   // +0x268
};

struct ScriptArg
{
    u64 val;
    u32 pad;
    u32 type;
};

struct TitanCockpitObj
{
    u8  pad_000[0x440];
    u8  m_b440;    // +0x440
    u8  pad_441[0x300];
    u8  m_b741;    // +0x741
    u16 m_idx742;  // +0x742
    u8  pad_744[0xc2c];
    u8  m_b1370;   // +0x1370
};

struct EntityFlagsEntry
{
    u32 pad0;
    u32 flags;
    u64 pad8;
};
static_assert(sizeof(EntityFlagsEntry) == 0x10, "EntityFlagsEntry must be 0x10");

struct CopyableVecObj
{
    void* vtbl;
    u8    m_vec[0x18]; // +0x08
    int   m_nCount;    // +0x20
};

struct HudProgressBarObj : PanelBase
{
    u8      pad_008[0x0dc];
    Color32 m_bgColor; // +0x0e4
    u8      pad_0e8[0x2d0];
    int     m_tex0;    // +0x3b8
    int     m_tex1;    // +0x3bc
};

struct KeyBindPanelObj : PanelBase
{
    u8         pad_008[0x3e8];
    PanelBase* m_pTarget; // +0x3f0
};

struct GenericPanelListObj : PanelBase
{
    u8           pad_008[0x300];
    char         m_szBgColorKey[0x98]; // +0x308
    LoadBaseObj* m_pBtnUp;             // +0x3a0
    LoadBaseObj* m_pBtnDown;           // +0x3a8
};

struct GlobalVars
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

} // namespace W14HudCtrl2

using namespace W14HudCtrl2;

extern "C"
{
    extern IPanelVGui* g_pVGuiPanel_w14hc2;
    extern ISurfaceDraw* g_pSurface_w14hc2;
    extern u8 g_KVSystem_w14hc2[];
    extern u8 g_bLoadingFlag_w14hc2;
    extern u8* g_pLoadState_w14hc2;
    extern LoadBaseObj* g_pOtherLoadObj_w14hc2;
    extern EntityFlagsEntry g_EntFlags_w14hc2[];
    extern void* g_pCopyableVecVtbl_w14hc2;
    extern GlobalVars* gpGlobals_w14hc2;
    extern float* g_pPushInterval_w14hc2;

    void w14hc2_CallScriptFunc(void* vm, void* func, ScriptArg* args, int nArgs, void* a5, void* a6);
    void w14hc2_LoadProg_Finish(LoadBaseObj* self);
    void w14hc2_Cockpit_SetFlag(TitanCockpitObj* self, u16 idx, bool val);
    void w14hc2_Cockpit_Base101(void* self);
    void w14hc2_RegRemote(void* self, const char* name, void* fn);
    void w14hc2_RemoteFn0();
    void w14hc2_RemoteFn1();
    void w14hc2_RemoteFn2();
    void w14hc2_PointPush_Base6(void* self, int state);
    void w14hc2_Vec_Purge(void* vec);
    void w14hc2_Free(void* p, size_t sz);
    void* w14hc2_KV_Create2(void* mem, const char* name, const char* k1, int v1, const char* k2, int v2);
    void w14hc2_Panel_ApplySchemeSettings(PanelBase* self, IScheme* pScheme);
}

// @decomp va=0x14096b8b0 symbol=W14HC2_TitanCockpit_vf25 status=matched name=C_Titan_Cockpit::vfunc_25 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W14HC2_TitanCockpit_vf25(TitanCockpitObj* self)
{
    self->m_b1370 = 0;
    self->m_b440 = 1;
    if (self->m_b741)
        w14hc2_Cockpit_SetFlag(self, self->m_idx742, true);
    g_EntFlags_w14hc2[self->m_idx742].flags |= 0x2000000;
}

// @decomp va=0x1409b07a0 symbol=W14HC2_CopyableUtlVector_Dtor status=matched name=CCopyableUtlVector::vfunc_0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE CopyableVecObj* W14HC2_CopyableUtlVector_Dtor(CopyableVecObj* self, u32 flags)
{
    self->vtbl = &g_pCopyableVecVtbl_w14hc2;
    volatile int* pCnt = &self->m_nCount;
    *pCnt = 0;
    w14hc2_Vec_Purge(self->m_vec);
    w14hc2_Vec_Purge(self->m_vec);
    if (flags & 1)
        w14hc2_Free(self, 0x28);
    return self;
}

