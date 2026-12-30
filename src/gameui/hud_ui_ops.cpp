// Consolidated Source Engine decompilation unit.
#include <string.h>
#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"
#include "vscript/script_diagnostics.h"
#include "tier0/sized_delete.h"
#include <stdint.h>
#include "vscript/script_numeric.h"

// --- Merged from hud_ui_ops.cpp ---
namespace ag_u0 {
// HUD and BaseModUI panel methods: GenericConfirmation, GenericPanelList,
// KeyboardBindingsPanel destructor, CClientScriptHudElement keypress handler,
// cockpit sequence selection, and CHudProgressBar scheme settings.


// ---------------------------------------------------------------------------
// GenericPanelList, GenericConfirmation, and KeyboardBindingsPanel destructor
// ---------------------------------------------------------------------------

namespace AgS4HudPanels
{

struct KeyValues
{
    u32 m_iKeyName;
    u8  pad_04[0x24];
    s32 m_iDataType; // +0x28 (low byte)
    u8  pad_2C[0x24];
}; // size 0x50

struct IKeyValuesSystem
{
    void** vtable;
    void* AllocKeyValuesMemory(s32 size)
    {
        typedef void* (*Fn)(IKeyValuesSystem*, s32);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
    s32 GetSymbolForStringCaseSensitive(s32& caseInsensitive, const char* name, bool bCreate)
    {
        typedef s32 (*Fn)(IKeyValuesSystem*, s32&, const char*, bool);
        return (*(Fn*)((u8*)vtable + 0x50))(this, caseInsensitive, name, bCreate);
    }
};

struct IMemAlloc
{
    virtual void v0();
    virtual void* Alloc(size_t sz);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Free(void* ptr); // +0x28
};

struct IVGui
{
    void** vtable;
    void* HandleToPanel(u64 handle)
    {
        typedef void* (*Fn)(IVGui*, u64);
        return (*(Fn*)((u8*)vtable + 0x98))(this, handle);
    }
};

struct IPanel
{
    void** vtable;
    void* QueryInterface(void* vpanel, void* id)
    {
        typedef void* (*Fn)(IPanel*, void*, void*);
        return (*(Fn*)((u8*)vtable + 0x270))(this, vpanel, id);
    }
};

struct PanelBase
{
    void** vtable;
    void OnThink()
    {
        typedef void (*Fn)(PanelBase*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void SetVisible(bool bVisible)
    {
        typedef void (*Fn)(PanelBase*, bool);
        (*(Fn*)((u8*)vtable + 0x130))(this, bVisible);
    }
    bool IsVisible()
    {
        typedef bool (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x138))(this);
    }
    void PostActionSignal(KeyValues* msg)
    {
        typedef void (*Fn)(PanelBase*, KeyValues*);
        (*(Fn*)((u8*)vtable + 0x1C0))(this, msg);
    }
    void MoveToFront()
    {
        typedef void (*Fn)(PanelBase*);
        (*(Fn*)((u8*)vtable + 0x208))(this);
    }
    void InvalidateLayout(bool bNow, bool bReloadScheme)
    {
        typedef void (*Fn)(PanelBase*, bool, bool);
        (*(Fn*)((u8*)vtable + 0x240))(this, bNow, bReloadScheme);
    }
    void CloseOrReset()
    {
        typedef void (*Fn)(PanelBase*);
        (*(Fn*)((u8*)vtable + 0x5D8))(this);
    }
    void UpdateAlpha()
    {
        typedef void (*Fn)(PanelBase*);
        (*(Fn*)((u8*)vtable + 0x850))(this);
    }
    bool WantsOverlayVisible()
    {
        typedef bool (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x9C8))(this);
    }
};

struct BaseModPanelHolder
{
    u8  pad_00[0x328];
    u64 m_hOverlay; // +0x328
};

struct GenericConfirmation : PanelBase
{
    u8         pad_008[0x1FC];
    float      m_flAlpha;     // +0x204
    u8         pad_208[0x1B0];
    PanelBase* m_pModalOwner; // +0x3B8
    u8         pad_3C0[0x3CC];
    u8         m_bOpened;     // +0x78C
};

struct UtlMemBuf
{
    void* m_pMemory; // +0x00
    u64   m_nAlloc;  // +0x08
    s64   m_nGrow;   // +0x10
    u64   m_nCount;  // +0x18
}; // size 0x20

struct BindingPair
{
    UtlMemBuf m_VecA; // +0x00
    UtlMemBuf m_VecB; // +0x20
}; // size 0x40

struct KeyboardBindingsPanelFull
{
    void*       vtable;         // +0x000
    u8          pad_008[0x3F8];
    BindingPair m_Bindings[32]; // +0x400 (ends 0xC00)
    u8          pad_C00[0x08];
}; // size 0xC08

extern "C"
{
    extern IKeyValuesSystem    g_KeyValuesSystem;
    extern IMemAlloc*          g_pMemAlloc;
    extern IVGui*              g_pVGui;
    extern IPanel*             g_pVGuiPanel;
    extern BaseModPanelHolder* g_pBaseModPanel;
    extern PanelBase*          g_pActivePopup;
    extern u8                  g_VGuiPanelInterfaceId[];
    extern void*               g_KeyboardBindingsVtable;

    IMemAlloc* CreateGlobalMemAlloc();
    void       KeyValues_SetStringValue(KeyValues* kv, const char* value);
    void       Popup_Close(PanelBase* pPopup, s32 code);
    void       GenericConfirmation_PostOpen(GenericConfirmation* self);
    void       KeyboardBindingsPanel_DtorBase(KeyboardBindingsPanelFull* self);
}

static __forceinline IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static __forceinline void PurgeUtlBuf(UtlMemBuf* buf)
{
    buf->m_nCount = 0;
    if (buf->m_nGrow >= 0)
    {
        if (buf->m_pMemory)
        {
            GetMemAlloc()->Free(buf->m_pMemory);
            buf->m_pMemory = nullptr;
        }
        buf->m_nAlloc = 0;
    }
}

// @decomp va=0x140944160 symbol=GenericPanelList_OnSliderMoved status=cleaned name=BaseModUI::GenericPanelList::OnSliderMoved subsys=hud_and_rui
extern "C" void GenericPanelList_OnSliderMoved(PanelBase* self)
{
    self->InvalidateLayout(false, false);
    self->OnThink();
    KeyValues* kv = (KeyValues*)g_KeyValuesSystem.AllocKeyValuesMemory(sizeof(KeyValues));
    KeyValues* msg;
    if (kv)
    {
        kv->m_iKeyName = kv->m_iKeyName & 0xFF000000u;
        *(u8*)((u8*)kv + 3) = 0;
        *(u32*)((u8*)kv + 0x28) = 0;
        *(u64*)((u8*)kv + 0x38) = 0;
        *(u64*)((u8*)kv + 0x30) = 0;
        *(u64*)((u8*)kv + 0x40) = 0;
        *(u64*)((u8*)kv + 0x08) = 0;
        *(u64*)((u8*)kv + 0x10) = 0;
        *(u64*)((u8*)kv + 0x18) = 0;

        s32 caseInsensitive = -1;
        s32 sym = g_KeyValuesSystem.GetSymbolForStringCaseSensitive(caseInsensitive, "Command", true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xFF000000u) | (caseInsensitive & 0x00FFFFFFu);
        *(u8*)((u8*)kv + 3) = (u8)sym;
        *(u16*)((u8*)kv + 0x2A) = (u16)(sym >> 8);
        KeyValues* dat = KeyValueTree::FindKey<KeyValues>(kv, "Command", true);
        if (dat)
            KeyValues_SetStringValue(dat, "PanelListSliderMoved");
        msg = kv;
    }
    else
    {
        msg = nullptr;
    }
    self->PostActionSignal(msg);
}

// @decomp va=0x140940050 symbol=GenericConfirmation_OnOpen status=cleaned name=BaseModUI::GenericConfirmation::OnOpen subsys=hud_and_rui
extern "C" void GenericConfirmation_OnOpen(GenericConfirmation* self)
{
    if (g_pBaseModPanel)
    {
        u64 h = g_pBaseModPanel->m_hOverlay;
        if (h != 0xFFFFFFFFFFFFFFFFull)
        {
            void* vp = g_pVGui->HandleToPanel(h);
            if (vp)
            {
                PanelBase* overlay = (PanelBase*)g_pVGuiPanel->QueryInterface(vp, g_VGuiPanelInterfaceId);
                if (overlay)
                {
                    if (self->WantsOverlayVisible())
                    {
                        overlay->SetVisible(true);
                        overlay->MoveToFront();
                    }
                    else
                    {
                        overlay->SetVisible(false);
                    }
                }
            }
        }
    }

    self->m_flAlpha = 255.0f;
    self->UpdateAlpha();
    if (self->m_pModalOwner)
        self->m_pModalOwner->CloseOrReset();

    if (g_pActivePopup && g_pActivePopup->IsVisible())
    {
        PanelBase* old = g_pActivePopup;
        g_pActivePopup = nullptr;
        Popup_Close(old, 0);
    }

    GenericConfirmation_PostOpen(self);
    self->m_bOpened = 1;
}

// @decomp va=0x14099f870 symbol=KeyboardBindingsPanel_ScalarDtor status=cleaned name=KeyboardBindingsPanel::ScalarDeletingDtor subsys=hud_and_rui
extern "C" KeyboardBindingsPanelFull* KeyboardBindingsPanel_ScalarDtor(KeyboardBindingsPanelFull* __restrict self, u32 flags)
{
    self->vtable = &g_KeyboardBindingsVtable;
    BindingPair* p = self->m_Bindings + 32;
    size_t count = 32;
    do
    {
        --p;
        --count;
        PurgeUtlBuf(&p->m_VecB);
        PurgeUtlBuf(&p->m_VecA);
    } while (count != 0);
    KeyboardBindingsPanel_DtorBase(self);
    if (flags & 1)
        operator_delete_sized(self, sizeof(KeyboardBindingsPanelFull));
    return self;
}

} // namespace AgS4HudPanels

// ---------------------------------------------------------------------------
// CClientScriptHudElement keypress handler and cockpit sequence selection
// ---------------------------------------------------------------------------

namespace AgS4HudBatch3
{

struct IMemAlloc
{
    virtual void v0();
    virtual void* Alloc(size_t sz); // +0x08
};

struct SQObject
{
    u32 m_nType; // +0x00
    u32 m_nPad;  // +0x04
    u64 m_pVal;  // +0x08
}; // size 0x10

struct SQRefEntry
{
    u8  pad_00[0x10];
    s32 m_nRefCount; // +0x10
};

struct KeyPressHandler
{
    SQObject m_Obj;  // +0x00
    s32      m_nRef; // +0x10
    s32      m_nPad; // +0x14
}; // size 0x18

struct PanelBase
{
    void** vtable;
    const char* GetName()
    {
        typedef const char* (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
};

struct SQSharedState
{
    u8  pad_00[0x60];
    u8* m_pOwnerTable; // +0x60
};

struct SQVM
{
    u8             pad_00[0x08];
    SQSharedState* m_pSharedState; // +0x08
};

struct HudContext
{
    u8    pad_00[0xFA20];
    SQVM* m_pVM; // +0xFA20
};

struct ClientScriptHudElement
{
    u8               pad_00[0x28];
    PanelBase*       m_pPanel;          // +0x28
    u8               pad_30[0x08];
    HudContext*      m_pContext;        // +0x38
    u8               pad_40[0x208];
    KeyPressHandler* m_KeyHandlers[4];  // +0x248
};

struct ModelHolder
{
    void** vtable;
    void* GetModel()
    {
        typedef void* (*Fn)(ModelHolder*);
        return (*(Fn*)((u8*)vtable + 0x58))(this);
    }
};

struct StudioHdrRaw
{
    u8  pad_00[0x0C];
    s32 m_nNameOffset; // +0x0C
};

struct StudioHdr
{
    u8            pad_00[0x08];
    StudioHdrRaw* m_pRawHdr; // +0x08
};

struct CockpitModel
{
    u8          pad_00[0x10];
    ModelHolder m_ModelHolder;      // +0x10
    u8          pad_18[0xAC];
    float       m_flCycle;          // +0xC4
    u8          pad_C8[0xE50];
    s32         m_nAnimStartTime;   // +0xF18
    float       m_flAnimStartCycle; // +0xF1C
    float       m_flAnimDuration;   // +0xF20
    u8          pad_F24[0x1BC];
    StudioHdr*  m_pStudioHdr;       // +0x10E0
};

struct GlobalVars
{
    u8  pad_00[0x10];
    s32 m_nCurTimeBits; // +0x10
};

extern "C"
{
    extern IMemAlloc*  g_pMemAlloc;
    extern GlobalVars* g_pClientGlobals_14171F448;

    IMemAlloc*  CreateGlobalMemAlloc();
    SQRefEntry* SQRefTable_Add(void* table, SQObject* obj, void* outA, void* outB, bool bCreate);
    s32         LookupSequence(CockpitModel* self, const char* name);
    void        LockStudioHdr(CockpitModel* self);
    void        ResetSequence(CockpitModel* self, s32 seq);
    void        NetworkStateChanged(CockpitModel* self, s32 field);
}

// @decomp va=0x140986f40 symbol=ScriptHud_AddKeyPressHandler status=cleaned name=CClientScriptHudElement::AddKeyPressHandler subsys=hud_and_rui
extern "C" void ScriptHud_AddKeyPressHandler(ClientScriptHudElement* self, SQObject* obj)
{
    SQVM* vm = self->m_pContext->m_pVM;
    u32 i = 0;
    for (; i < 4; ++i)
    {
        if (!self->m_KeyHandlers[i])
            break;
    }
    if (i >= 4)
    {
        DevWarning_8ddb70("Too many keypress handlers on \"%s\"", self->m_pPanel->GetName());
        return;
    }

    if (obj->m_nType & 0x08000000u)
    {
        u64 tmpA, tmpB;
        SQRefEntry* entry = SQRefTable_Add(vm->m_pSharedState->m_pOwnerTable + 0x4050, obj, &tmpA, &tmpB, true);
        ++entry->m_nRefCount;
    }
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    KeyPressHandler* h = (KeyPressHandler*)g_pMemAlloc->Alloc(sizeof(KeyPressHandler));
    h->m_nRef = 0;
    h->m_Obj = *obj;
    self->m_KeyHandlers[i] = h;
}

#pragma float_control(precise, on, push)
// @decomp va=0x14096b7c0 symbol=CockpitModel_SetSequence status=cleaned name=CTitanCockpitModel::SetSequence subsys=hud_and_rui
extern "C" void CockpitModel_SetSequence(CockpitModel* self, const char* name)
{
    s64 seq = LookupSequence(self, name);
    if (seq == -1)
    {
        if (!self->m_pStudioHdr && self->m_ModelHolder.GetModel())
            LockStudioHdr(self);
        StudioHdrRaw* raw = self->m_pStudioHdr->m_pRawHdr;
        const char* modelName = raw->m_nNameOffset ? (const char*)raw + raw->m_nNameOffset : nullptr;
        DevWarning_8ddb70("cockpit Sequence '%s' not found in model '%s' (LookupSequence returned %d)!", name, modelName, seq);
        return;
    }

    ResetSequence(self, (s32)seq);
    self->m_flAnimDuration = 1.0f;
    if (self->m_flCycle != 0.0f)
    {
        self->m_flCycle = 0.0f;
        NetworkStateChanged(self, 8);
    }
    self->m_nAnimStartTime = g_pClientGlobals_14171F448->m_nCurTimeBits;
    self->m_flAnimStartCycle = self->m_flCycle;
}
#pragma float_control(pop)

} // namespace AgS4HudBatch3

// ---------------------------------------------------------------------------
// CHudProgressBar scheme settings
// ---------------------------------------------------------------------------

namespace AgS4HudBatch4
{

struct Color
{
    u32 m_Raw;
};

struct IScheme
{
    void** vtable;
    void* GetBorder(const char* name)
    {
        typedef void* (*Fn)(IScheme*, const char*);
        return (*(Fn*)((u8*)vtable + 0x10))(this, name);
    }
};

struct ISurface
{
    void** vtable;
    void DrawSetTextureFile(s32 id, const char* filename, s32 hardwareFilter, bool forceReload)
    {
        typedef void (*Fn)(ISurface*, s32, const char*, s32, bool);
        (*(Fn*)((u8*)vtable + 0x140))(this, id, filename, hardwareFilter, forceReload);
    }
    s32 CreateNewTextureID(bool procedural)
    {
        typedef s32 (*Fn)(ISurface*, bool);
        return (*(Fn*)((u8*)vtable + 0x1A0))(this, procedural);
    }
};

struct IHudCoordMgr
{
    void** vtable;
};

struct PanelBase
{
    void** vtable;
    s32 GetSlot()
    {
        typedef s32 (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0xD0))(this);
    }
};

struct CHudProgressBar : PanelBase
{
    u8    pad_008[0x2C0];
    s32   m_nRegHandle;   // +0x2C8
    u8    pad_2CC[0xEC];
    s32   m_iTexIDs[4];   // +0x3B8
    char* m_pszImages[4]; // +0x3C8
};

extern "C"
{
    extern ISurface*     g_pVGuiSurface_14D40B3B0;
    extern IHudCoordMgr* g_pHudCoordMgr;

    void Panel_ApplySchemeSettings_Base(PanelBase* self, IScheme* pScheme);
}

// @decomp va=0x140978c70 symbol=CHudProgressBar_ApplySchemeSettings status=cleaned name=vgui::CHudProgressBar::ApplySchemeSettings subsys=hud_and_rui
extern "C" void CHudProgressBar_ApplySchemeSettings(CHudProgressBar* self, IScheme* pScheme)
{
    Panel_ApplySchemeSettings_Base(self, pScheme);
    for (s32 i = 0; i < 4; ++i)
    {
        if (self->m_pszImages[i] && strlen(self->m_pszImages[i]) != 0)
        {
            if (self->m_iTexIDs[i] == -1)
                self->m_iTexIDs[i] = g_pVGuiSurface_14D40B3B0->CreateNewTextureID(false);
            g_pVGuiSurface_14D40B3B0->DrawSetTextureFile(self->m_iTexIDs[i], self->m_pszImages[i], 1, false);
        }
    }
    if (self->m_iTexIDs[0] == -1)
    {
        Color tmp;
        typedef Color* (*GetColFn)(PanelBase*, Color*, const char*, IScheme*);
        typedef void (*SetColFn)(PanelBase*, Color);
        void** vt = self->vtable;
        (*(SetColFn*)((u8*)vt + 0x218))(self, *(*(GetColFn*)((u8*)vt + 0x2E8))(self, &tmp, "ProgressBar.FgColor", pScheme));
        vt = self->vtable;
        (*(SetColFn*)((u8*)vt + 0x210))(self, *(*(GetColFn*)((u8*)vt + 0x2E8))(self, &tmp, "ProgressBar.BgColor", pScheme));
    }
    typedef void (*SetBorderFn)(PanelBase*, void*);
    void** vt = self->vtable;
    (*(SetBorderFn*)((u8*)vt + 0x250))(self, pScheme->GetBorder("ButtonDepressedBorder"));
    typedef s32 (*RegFn)(IHudCoordMgr*, s32, s32);
    IHudCoordMgr* mgr = g_pHudCoordMgr;
    void** mvt = mgr->vtable;
    self->m_nRegHandle = (*(RegFn*)((u8*)mvt + 0x80))(mgr, self->GetSlot(), self->m_nRegHandle);
}

} // namespace AgS4HudBatch4
} // namespace ag_u0

// --- Merged from hud_ui_ops_2.cpp ---
namespace ag_u1 {
// HUD container array element destructor cleanup.


typedef uint8_t u8;
typedef uint32_t u32;
typedef int64_t s64;

namespace AgW5dHudBatch {

extern "C" void Dtor_8ad630_hb(void* p);

struct Elem4_hb {
    u32 v;
    ~Elem4_hb() { Dtor_8ad630_hb(this); }
};

struct Elem68_hb {
    u8 pad00[0x30];
    Elem4_hb m_items[14];
}; // size 0x68

struct Array68_hb {
    Elem68_hb* m_pData;    // +0x00
    u8 pad08[0x698];
    s64 m_nCount;          // +0x6A0
};

} // namespace AgW5dHudBatch

using namespace AgW5dHudBatch;

// @decomp va=0x1409b0d10 size=149 status=cleaned symbol=Array68_Clear_hb
extern "C" DECOMP_NOINLINE void Array68_Clear_hb(Array68_hb* self) {
    for (s64 i = self->m_nCount - 1; i >= 0; --i) {
        self->m_pData[i].~Elem68_hb();
    }
    self->m_nCount = 0;
}
} // namespace ag_u1

// --- Merged from hud_ui_ops_3.cpp ---
namespace ag_u2 {
// HUD auto-text elements: timers and constructor.


typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;

namespace AgW5eHudAuto {

struct Label;
struct LabelMethods {
    void* slots0[5];
    void (*Repaint)(Label*);                         // +0x28
    void* slots1[66];
    void (*Layout)(Label*, bool, bool);              // +0x240
    void* slots2[183];
    void (*SetHotkey)(Label*, u16);                  // +0x800
    void* slots3[15];
    u16 (*FindWide)(Label*, const wchar_t*);         // +0x880
    u16 (*FindNarrow)(Label*, const char*);          // +0x888
};

struct Localize {
    struct Table {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*); // +0x58
    }* methods;
};

struct Image;
struct Label {
    LabelMethods* methods;
    byte pad08[0x280];
    Image* text;                                     // +0x288
    byte pad290[0x69];
    bool wrap;                                       // +0x2F9
    bool currentWrap;                                // +0x2FA
    bool center;                                     // +0x2FB
    bool currentCenter;                              // +0x2FC
};

struct Globals {
    u8 pad00[0x10];
    float curtime;                                   // +0x10
};

struct HudTimer {
    u8 pad00[0x20];
    Label* label;
    float time;
    s32 minutes;
    s32 seconds;
};

struct UtlString {
    char* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    s64 m_nLen;

    FORCEINLINE void Init() {
        m_pMem = nullptr;
        m_nAlloc = 0;
        m_nGrow = 0;
        m_nLen = 0;
    }
};

struct Vec3_ha {
    float x, y, z;
};

struct AutoTextVecCtor {
    void* vtbl;
    u8 m_bFlag8;
    u8 pad09[7];
    u64 q10;
    u64 q18;
    void* m_pLabel;
    UtlString m_str;
    Vec3_ha m_vec;
    u8 m_bFlag54;
};

struct AutoTextCtor {
    void* vtbl;
    u8 m_bFlag8;
    u8 pad09[7];
    u64 q10;
    u64 q18;
    Label* m_pLabel;
    s32 m_nParam;
    u32 pad2C;
    UtlString m_s1;
    UtlString m_s2;
    UtlString m_s3;
    float m_flVal90;
    s32 m_nCache94;
    s32 m_nCache98;
    s32 m_nCache9C;
    s32 m_nCacheA0;
};

extern "C" {
    Localize* g_localize_ha;
    Globals* g_globals_ha;
    float MathCeil_12009e0_ha(float);
    s32 Format_47cbe0_ha(char*, size_t, const char*, ...);
    void SetText_4fee10_ha(Image*, const char*, const char**, s32);
    void UtlString_Set_47fa30_ha(UtlString*, const char*, s64);
    u8 g_vtbl_AutoText_971e80_ha;
    u8 g_vtbl_AutoText_972f70_ha;
}

static FORCEINLINE void UpdateTwo(Label* label, const char* token, const char** args) {
    const char* values[] = { args[0], args[1] };
    SetText_4fee10_ha(label->text, token, values, 2);
    auto methods = label->methods;
    methods->SetHotkey(label, label->methods->FindWide(label, g_localize_ha->methods->Find(g_localize_ha, token)));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}

} // namespace AgW5eHudAuto

using namespace AgW5eHudAuto;

// @decomp va=0x14096fcd0 size=298 status=cleaned symbol=HudAutoText_Uptime__Update_ha
extern "C" DECOMP_NOINLINE void HudAutoText_Uptime__Update_ha(HudTimer* timer) {
    s32 total = static_cast<s32>(MathCeil_12009e0_ha(g_globals_ha->curtime - timer->time));
    if (total < 0) {
        total = 0;
    }
    s32 minutes = total / 60;
    s32 seconds = total % 60;
    if (minutes != timer->minutes || seconds != timer->seconds) {
        char m[3], s[3];
        Format_47cbe0_ha(m, sizeof(m), "%d", minutes);
        Format_47cbe0_ha(s, sizeof(s), "%02d", seconds);
        const char* args[2] = { m, s };
        UpdateTwo(timer->label, "#HudAutoText_Uptime", args);
    }
}

// @decomp va=0x14096fe00 size=298 status=cleaned symbol=HudAutoText_CountdownTime__Update_ha
extern "C" DECOMP_NOINLINE void HudAutoText_CountdownTime__Update_ha(HudTimer* timer) {
    s32 total = static_cast<s32>(MathCeil_12009e0_ha(timer->time - g_globals_ha->curtime));
    if (total < 0) {
        total = 0;
    }
    s32 minutes = total / 60;
    s32 seconds = total % 60;
    if (minutes != timer->minutes || seconds != timer->seconds) {
        char m[3], s[3];
        Format_47cbe0_ha(m, sizeof(m), "%d", minutes);
        Format_47cbe0_ha(s, sizeof(s), "%02d", seconds);
        const char* args[2] = { m, s };
        UpdateTwo(timer->label, "#HudAutoText_CountdownTime", args);
    }
}

// @decomp va=0x140971e80 size=293 status=cleaned symbol=HudAutoText_Ctor_971e80_ha
extern "C" DECOMP_NOINLINE AutoTextCtor* HudAutoText_Ctor_971e80_ha(
    AutoTextCtor* self, Label* label, s32 param, const char* s1, const char* s2, const char* s3, float f90
) {
    self->m_bFlag8 = 1;
    self->q10 = 0;
    self->q18 = 0;
    self->vtbl = &g_vtbl_AutoText_971e80_ha;
    self->m_pLabel = label;
    self->m_nParam = param;
    self->m_s1.Init();
    UtlString_Set_47fa30_ha(&self->m_s1, s1, s1 ? (static_cast<s64>(strlen(s1)) + 1) : 0);
    self->m_s2.Init();
    UtlString_Set_47fa30_ha(&self->m_s2, s2, s2 ? (static_cast<s64>(strlen(s2)) + 1) : 0);
    self->m_s3.Init();
    UtlString_Set_47fa30_ha(&self->m_s3, s3, s3 ? (static_cast<s64>(strlen(s3)) + 1) : 0);
    self->m_flVal90 = f90;
    self->m_nCache94 = 0x7FFFFFFF;
    self->m_nCache98 = 0x7FFFFFFF;
    self->m_nCache9C = 0x7FFFFFFF;
    self->m_nCacheA0 = 0x7FFFFFFF;
    return self;
}

// @decomp va=0x140972f70 size=138 status=cleaned symbol=AutoTextCtor_972f70_ha
extern "C" DECOMP_NOINLINE AutoTextVecCtor* AutoTextCtor_972f70_ha(
    AutoTextVecCtor* self, void* label, const char* str, const Vec3_ha* vec, u8 flag
) {
    self->m_bFlag8 = 1;
    self->q10 = 0;
    self->q18 = 0;
    self->vtbl = &g_vtbl_AutoText_972f70_ha;
    self->m_pLabel = label;
    self->m_str.Init();
    UtlString_Set_47fa30_ha(&self->m_str, str, str ? (static_cast<s64>(strlen(str)) + 1) : 0);
    self->m_vec = *vec;
    self->m_bFlag54 = flag;
    return self;
}
} // namespace ag_u2

// --- Merged from hud_ui_ops_4.cpp ---
namespace ag_u3 {
// HUD placement helper, progress bar fraction, and auto-text script binding helpers (hud_and_rui).

using namespace ScriptNumeric;

namespace AgW5kHudExact
{
struct CPlacementHelper
{
    u8   pad00[0x520];
    bool flag520;
};

struct EntityList
{
    CPlacementHelper** entries;
    u8                 pad08[0x10];
    s32                count;
};

struct HudCfg
{
    u8  pad00[0x6c];
    s32 forceUpdate;
};

extern "C"
{
    extern u8         g_WarningStr_1413BB620;
    extern EntityList g_PlacementList;
    extern HudCfg*    g_pHudCfg;

    void DevWarning_8ddb70(const char* fmt, ...);
    void ClientSoundMiles_EntityDestroyed(CPlacementHelper* self);
    void HudUpdateProgress_14094B0B0(u8* self);
    void ScriptSetAutoTextVector_14097E200(const Value* obj, const char* a, s32 idx, const float* vec);
}

static FORCEINLINE s32 Finish(VM* vm, s32 count)
{
    auto* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
} // namespace AgW5kHudExact

using namespace AgW5kHudExact;

// @decomp va=0x140951100 size=50 symbol=CPlacementHelper_IsNotFlag520_140951100 status=cleaned name=C_InfoPlacementHelper__vfunc_209 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool CPlacementHelper_IsNotFlag520_140951100(CPlacementHelper* self)
{
    u8 v;
    if (!self)
    {
        DevWarning_8ddb70(reinterpret_cast<const char*>(&g_WarningStr_1413BB620));
        v = 0;
    }
    else
    {
        v = self->flag520;
    }
    return v == 0;
}

// @decomp va=0x140951790 size=107 symbol=CPlacementHelper_Destroy_140951790 status=cleaned name=C_InfoPlacementHelper__vfunc_122 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CPlacementHelper_Destroy_140951790(CPlacementHelper* self)
{
    ClientSoundMiles_EntityDestroyed(self);
    s32 idx = -1;
    for (s32 i = 0; i < g_PlacementList.count; ++i)
    {
        if (g_PlacementList.entries[i] == self)
        {
            idx = i;
            break;
        }
    }
    if (idx != -1 && g_PlacementList.count > 0)
    {
        s32 last = g_PlacementList.count - 1;
        if (idx != last)
            g_PlacementList.entries[idx] = g_PlacementList.entries[last];
        --g_PlacementList.count;
    }
}

// @decomp va=0x14094b340 size=96 symbol=HudProgress_SetFraction_14094B340 status=cleaned name=sub_14094b340 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudProgress_SetFraction_14094B340(u8* self, float frac)
{
    if (frac > *reinterpret_cast<float*>(self + 0x770) || g_pHudCfg->forceUpdate)
    {
        *reinterpret_cast<float*>(self + 0x770) = frac;
        s32 count = *reinterpret_cast<s32*>(self + 0x798);
        if (count != 0)
        {
            s32 idx = static_cast<s32>(static_cast<float>(count) * frac);
            s32 maxIdx = count - 1;
            *reinterpret_cast<s32*>(self + 0x7ac) = idx;
            if (idx < 0)
                idx = 0;
            else if (idx > maxIdx)
                idx = maxIdx;
            *reinterpret_cast<s32*>(self + 0x7ac) = idx;
        }
    }
    HudUpdateProgress_14094B0B0(self);
}

// @decomp va=0x1409bdb90 size=139 symbol=HudScript_SetAutoTextVector_1409BDB90 status=cleaned name=sub_1409bdb90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE s32 HudScript_SetAutoTextVector_1409BDB90(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value first = args[1];
    const Value& index = args[3];
    s32 val = index.type == 0x05000002u ? index.integer : static_cast<s32>(index.number);
    const float* vec = reinterpret_cast<const float*>(reinterpret_cast<const u8*>(&args[4]) + 4);
    const Value* p = &first;
    if (first.type == 0x01000001u)
        p = nullptr;
    ScriptSetAutoTextVector_14097E200(p, args[2].stringObject + 0x40, val, vec);
    return Finish(vm, 0);
}
} // namespace ag_u3
