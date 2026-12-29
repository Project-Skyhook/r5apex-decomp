// HUD and BaseModUI panel methods: GenericConfirmation, GenericPanelList,
// KeyboardBindingsPanel destructor, CClientScriptHudElement keypress handler,
// cockpit sequence selection, and CHudProgressBar scheme settings.

#include <string.h>
#include "tier0/platform.h"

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
    void       FreeObj(void* ptr, size_t size);
    KeyValues* KeyValues_FindKey(KeyValues* kv, const char* name, bool bCreate);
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
        KeyValues* dat = KeyValues_FindKey(kv, "Command", true);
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
        FreeObj(self, sizeof(KeyboardBindingsPanelFull));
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
    extern GlobalVars* g_pGlobals;

    IMemAlloc*  CreateGlobalMemAlloc();
    void        ClientWarning(const char* fmt, ...);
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
        ClientWarning("Too many keypress handlers on \"%s\"", self->m_pPanel->GetName());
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
        ClientWarning("cockpit Sequence '%s' not found in model '%s' (LookupSequence returned %d)!", name, modelName, seq);
        return;
    }

    ResetSequence(self, (s32)seq);
    self->m_flAnimDuration = 1.0f;
    if (self->m_flCycle != 0.0f)
    {
        self->m_flCycle = 0.0f;
        NetworkStateChanged(self, 8);
    }
    self->m_nAnimStartTime = g_pGlobals->m_nCurTimeBits;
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
    extern ISurface*     g_pVGuiSurface;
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
                self->m_iTexIDs[i] = g_pVGuiSurface->CreateNewTextureID(false);
            g_pVGuiSurface->DrawSetTextureFile(self->m_iTexIDs[i], self->m_pszImages[i], 1, false);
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
