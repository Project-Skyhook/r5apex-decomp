// @decomp-ltcg
// HUD and cockpit material proxy elements: CClientScriptHudElement,
// CHudProgressBar, and CCockpitScreenMaterialProxy.

#include <stdint.h>
#include "tier0/platform.h"

namespace AgW4bHudElements {

struct SQObject {
    u32 _type;
    u32 _pad;
    u64 _val;
};

struct HudOwner {
    u8 pad_00[0xFA20];
    void* m_pScriptVM; // +0xFA20
};

struct ListItemSlot {
    u8 pad_00[0x20];
    const char* m_pText; // +0x20
    u8 pad_28[0x10];
    void* m_pSub;        // +0x38
    u8 pad_40[0x08];
}; // size 0x48

struct HudElemPanel {
    void** vtable;
    u8 pad_08[0xD8];
    u32 m_fgColor;         // +0xE0
    u8 pad_E4[0x6C];
    void* m_pListeners[2]; // +0x150
    u8 pad_160[0x128];
    void* m_pTextCtx;      // +0x288
    u8 pad_290[0x66];
    u8 m_flag2F6;          // +0x2F6
    u8 m_flag2F7;          // +0x2F7
    u8 m_pad2F8;
    u8 m_flag2F9;          // +0x2F9
    u8 m_flag2FA;          // +0x2FA
    u8 m_flag2FB;          // +0x2FB
    u8 m_flag2FC;          // +0x2FC
    u8 pad_2FD[0x1AB];
    s32 m_nSelectedIdx;    // +0x4A8
    u8 pad_4AC[0x9C];
    ListItemSlot* m_pItems;// +0x548

    void InvalidateLayout() {
        typedef void (*Fn)(HudElemPanel*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x28))(this);
    }
    const char* GetName() {
        typedef const char* (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0xC0))(this);
    }
    void SetTextBounds(s32 a, s32 b) {
        typedef void (*Fn)(HudElemPanel*, s32, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x240))(this, a, b);
    }
    void UpdateTextState() {
        typedef void (*Fn)(HudElemPanel*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x458))(this);
    }
    bool IsLabel() {
        typedef bool (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x608))(this);
    }
    bool IsDialogListButton() {
        typedef bool (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x618))(this);
    }
    bool IsImagePanel() {
        typedef bool (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x628))(this);
    }
    bool IsListPanel() {
        typedef bool (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x640))(this);
    }
    void GetImageColor(u32* out) {
        typedef void (*Fn)(HudElemPanel*, u32*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x790))(this, out);
    }
    s32 GetListCount() {
        typedef s32 (*Fn)(HudElemPanel*);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x810))(this);
    }
    void SetTextRaw(void* text, s32 flags) {
        typedef void (*Fn)(HudElemPanel*, void*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x818))(this, text, flags);
    }
    void SetTextFormatted(s32 a, void* text, s32 b) {
        typedef void (*Fn)(HudElemPanel*, s32, void*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x828))(this, a, text, b);
    }
    void ClearText() {
        typedef void (*Fn)(HudElemPanel*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x850))(this);
    }
    void SetTextMode(s32 mode) {
        typedef void (*Fn)(HudElemPanel*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x870))(this, mode);
    }
};

struct ILocalize {
    void** vtable;
    void* FindSafe(const char* token, s32 flags) {
        typedef void* (*Fn)(ILocalize*, const char*, s32);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x38))(this, token, flags);
    }
};

struct ScriptVMWrap {
    u8 pad_00[0x08];
    struct Inner {
        u8 pad_00[0x60];
        u8* m_pSS;
    }* m_pInner;
};

struct CClientScriptHudElement {
    u8 pad_00[0x28];
    HudElemPanel* m_pPanel;     // +0x28
    u64 m_scriptHandle;         // +0x30
    HudOwner* m_pOwner;         // +0x38
    u8 pad_40[0xDF];
    u8 m_bInUpdate;             // +0x11F
    u8 pad_120[0x48];
    SQObject* m_handlers[7][4]; // +0x168
    u8 pad_248[0x20];
    void* m_pBindingHandler;    // +0x268
};

struct IMaterialVar {
    void** vtable;
    void SetType(s32 t) {
        typedef void (*Fn)(IMaterialVar*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x70))(this, t);
    }
    void SetTextureValue(void* tex, bool b) {
        typedef void (*Fn)(IMaterialVar*, void*, bool);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x80))(this, tex, b);
    }
};

struct IMaterial {
    void** vtable;
    IMaterialVar* FindVar(const char* name, bool bComplain) {
        typedef IMaterialVar* (*Fn)(IMaterial*, const char*, bool);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x378))(this, name, bComplain);
    }
};

struct IMemAlloc {
    void** vtable;
    void* Alloc(s32 size) {
        typedef void* (*Fn)(IMemAlloc*, s32);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x08))(this, size);
    }
};

struct IMatRef {
    void** vtable;
    void Release(void* p) {
        typedef void (*Fn)(IMatRef*, void*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x28))(this, p);
    }
};

struct IAudioSys {
    void** vtable;
    void ReleaseHandle(s32 h) {
        typedef void (*Fn)(IAudioSys*, s32);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x578))(this, h);
    }
};

struct CockpitTexObj {
    void* vtable;
    s32 refcount; // +0x08
    void OnInit() {
        typedef void (*Fn)(CockpitTexObj*);
        (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x28))(this);
    }
};

struct CockpitScreenMaterialProxy {
    u8 pad_00[0x08];
    void* m_pMaterial;        // +0x08
    IMaterialVar* m_pVar;     // +0x10
    CockpitTexObj* m_pTexObj; // +0x18
};

struct CHudProgressBar {
    void* vtable;
    u8 pad_08[0x3B0];
    s32 m_handles[4]; // +0x3B8
    void* m_ptrs[4];  // +0x3C8
    s32 m_flags[4];   // +0x3E8
};

struct IKeyValuesSystem {
    void** vtable;
    const char* GetStringForSymbol(s32 sym) {
        typedef const char* (*Fn)(IKeyValuesSystem*, s32);
        return (*reinterpret_cast<Fn*>(reinterpret_cast<u8*>(vtable) + 0x20))(this, sym);
    }
};

extern IMaterial* g_pMatProxyLookup;
extern IMemAlloc* g_pMemAlloc;
extern void* g_CockpitTexVtable;
extern void* g_CHudProgressBarVtable;
extern IAudioSys* g_pAudioSys;
extern u8 g_HudElemTypeDesc[];
extern u8 g_HudElemTypeTag[];
extern ILocalize* g_pLocalize;
extern IKeyValuesSystem g_KeyValuesSystem;

extern "C" {
IMemAlloc* CreateMemAlloc();
void Hud_ScriptError(const char* fmt, ...);
void SQ_ReleaseObject(void* ss, SQObject* obj);
void MemFreeSize(void* ptr, size_t size);
void Panel_BaseDtor(void* self);
CClientScriptHudElement* SQ_GetUserPointerByTag(void* vm, void* obj, void* tag);
void* Sq_BindHandler10595e0(void* vm, void* fn);
void TextCtx_Update1(void* ctx);
void TextCtx_Update2(void* ctx);
}

static __forceinline IMemAlloc* GetMemAlloc() {
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateMemAlloc();
    return g_pMemAlloc;
}

static __forceinline CClientScriptHudElement* UnwrapHudElem(void* obj) {
    return obj ? SQ_GetUserPointerByTag(obj, obj, &g_HudElemTypeDesc) : nullptr;
}

extern "C" {

// @decomp va=0x140986e20 symbol=AgW4b_HudElem_RemoveEventHandler status=cleaned name=CClientScriptHudElement::RemoveEventHandler subsys=hud_and_rui
void AgW4b_HudElem_RemoveEventHandler(CClientScriptHudElement* self, s32 eventType, const SQObject* handler) {
    ScriptVMWrap* vm = static_cast<ScriptVMWrap*>(self->m_pOwner->m_pScriptVM);
    for (u32 i = 0; i < 4; ++i) {
        SQObject* cur = self->m_handlers[eventType][i];
        if (cur && handler && cur->_val == handler->_val && cur->_type == handler->_type && cur->_pad == handler->_pad) {
            if ((cur->_type & 0x08000000u) != 0) {
                SQ_ReleaseObject(vm->m_pInner->m_pSS + 0x4050, cur);
            }
            MemFreeSize(cur, 0x10);
            self->m_handlers[eventType][i] = nullptr;
            return;
        }
    }
    Hud_ScriptError("This event handler not found on \"%s\"", self->m_pPanel->GetName());
}

// @decomp va=0x140968200 symbol=AgW4b_CockpitScreenMaterialProxy_Init status=cleaned name=CCockpitScreenMaterialProxy::Init subsys=hud_and_rui
bool AgW4b_CockpitScreenMaterialProxy_Init(CockpitScreenMaterialProxy* self, void* material) {
    IMaterialVar* var = g_pMatProxyLookup->FindVar("cockpitscreen", true);
    self->m_pVar = var;
    if (!var)
        return false;
    var->SetType(-1);
    CockpitTexObj* obj = static_cast<CockpitTexObj*>(GetMemAlloc()->Alloc(0x50));
    if (obj) {
        obj->vtable = &g_CockpitTexVtable;
        obj->refcount = 1;
    } else {
        obj = nullptr;
    }
    self->m_pTexObj = obj;
    obj->OnInit();
    self->m_pVar->SetTextureValue(self->m_pTexObj, true);
    self->m_pMaterial = material;
    return true;
}

// @decomp va=0x1409775b0 symbol=AgW4b_CHudProgressBar_ScalarDtor status=cleaned name=CHudProgressBar::ScalarDeletingDestructor subsys=hud_and_rui
CHudProgressBar* AgW4b_CHudProgressBar_ScalarDtor(CHudProgressBar* self, u32 flags) {
    self->vtable = &g_CHudProgressBarVtable;
    for (s32 i = 0; i < 4; ++i) {
        if (self->m_handles[i] != -1) {
            g_pAudioSys->ReleaseHandle(self->m_handles[i]);
        }
        void* ptr = self->m_ptrs[i];
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateMemAlloc();
        reinterpret_cast<IMatRef*>(g_pMemAlloc)->Release(ptr);
        self->m_flags[i] = 0;
    }
    Panel_BaseDtor(self);
    if (flags & 1) {
        MemFreeSize(self, 0x3F8);
    }
    return self;
}

// @decomp va=0x140984c30 symbol=AgW4b_Script_HudElem_ListGetCount status=cleaned name=Script_HudElem_ListGetCount subsys=hud_and_rui
s32 AgW4b_Script_HudElem_ListGetCount(void* obj) {
    if (obj) {
        CClientScriptHudElement* elem = SQ_GetUserPointerByTag(obj, obj, g_HudElemTypeTag);
        if (elem) {
            if (!elem->m_pPanel->IsListPanel()) {
                Hud_ScriptError("Hud element is not a listPanel. (%s)", elem->m_pPanel->GetName());
                return -1;
            }
            return elem->m_pPanel->GetListCount();
        }
    }
    Hud_ScriptError("First parameter is not a hud element");
    return -1;
}

// @decomp va=0x140982bb0 symbol=AgW4b_Script_HudElem_GetAlpha status=cleaned name=Script_HudElem_GetAlpha subsys=hud_and_rui
u32 AgW4b_Script_HudElem_GetAlpha(void* obj) {
    if (obj) {
        CClientScriptHudElement* elem = SQ_GetUserPointerByTag(obj, obj, g_HudElemTypeTag);
        if (elem) {
            if (elem->m_pPanel->IsImagePanel()) {
                u32 c;
                elem->m_pPanel->GetImageColor(&c);
                return c >> 24;
            }
            volatile u32* pCol = &elem->m_pPanel->m_fgColor;
            return (*pCol) >> 24;
        }
    }
    Hud_ScriptError("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x140986bb0 symbol=AgW4b_HudElem_SetBindingHandler status=cleaned name=CClientScriptHudElement::SetBindingHandler subsys=hud_and_rui
void AgW4b_HudElem_SetBindingHandler(CClientScriptHudElement* self, void* handler) {
    if (self->m_pBindingHandler)
        Hud_ScriptError("Tried to set binding handler on hud element that already has a binding handler");
    void* vm = self->m_pOwner->m_pScriptVM;
    self->m_pBindingHandler = Sq_BindHandler10595e0(vm, handler);
}

// @decomp va=0x140983480 symbol=AgW4b_Script_HudElem_SetSelectedIndex status=cleaned name=Script_HudElem_SetSelectedIndex subsys=hud_and_rui
void AgW4b_Script_HudElem_SetSelectedIndex(void* obj, s32 idx) {
    CClientScriptHudElement* elem = UnwrapHudElem(obj);
    if (!elem) {
        Hud_ScriptError("First parameter is not a hud element");
        return;
    }
    if (!elem->m_pPanel->IsDialogListButton()) {
        Hud_ScriptError("No DialogListButton element with name '%s'.", elem->m_pPanel->GetName());
        return;
    }
    HudElemPanel* p = elem->m_pPanel;
    if (p->m_nSelectedIdx == idx)
        return;
    p->m_nSelectedIdx = idx;
    for (s32 i = 0; i < 2; ++i) {
        void* l = p->m_pListeners[i];
        if (l)
            (*(void(**)(void*, s32))((u8*)(*(void***)l) + 0x08))(l, 3);
    }
}

// @decomp va=0x140984ad0 symbol=AgW4b_Script_HudElem_ListGetSelectedKey status=cleaned name=Script_HudElem_ListGetSelectedKey subsys=hud_and_rui
const char* AgW4b_Script_HudElem_ListGetSelectedKey(CClientScriptHudElement* self) {
    if (!self->m_pPanel->IsListPanel()) {
        Hud_ScriptError("Hud element is not a listPanel. (%s)", self->m_pPanel->GetName());
        return "";
    }
    HudElemPanel* p = self->m_pPanel;
    if (!self->m_bInUpdate) {
        self->m_bInUpdate = 1;
        (*(void(**)(HudElemPanel*))((u8*)p->vtable + 0x108))(p);
        self->m_bInUpdate = 0;
    }
    s32 id = (*(s32(**)(HudElemPanel*, s32))((u8*)p->vtable + 0x8E8))(p, 0);
    if (id < 0)
        return "";
    void** item = (*(void**(**)(HudElemPanel*, s32))((u8*)p->vtable + 0x840))(p, id);
    if (!item || !*item)
        return "";
    u8* kv = (u8*)*item;
    s32 sym = ((s32)(*(u16*)(kv + 0x2A)) << 8) | kv[3];
    return g_KeyValuesSystem.GetStringForSymbol(sym);
}

// @decomp va=0x140983550 symbol=AgW4b_Script_HudElem_GetSelectedOptionName status=cleaned name=Script_HudElem_GetSelectedOptionName subsys=hud_and_rui
const char* AgW4b_Script_HudElem_GetSelectedOptionName(void* obj) {
    CClientScriptHudElement* elem = UnwrapHudElem(obj);
    if (!elem) {
        Hud_ScriptError("First parameter is not a hud element");
        return "";
    }
    if (!elem->m_pPanel->IsDialogListButton()) {
        Hud_ScriptError("No DialogListButton element with name '%s'.", elem->m_pPanel->GetName());
        return "";
    }
    HudElemPanel* p = elem->m_pPanel;
    ListItemSlot* slot = &p->m_pItems[p->m_nSelectedIdx];
    if (!slot->m_pSub)
        return "";
    return slot->m_pText;
}

// @decomp va=0x140986990 symbol=AgW4b_HudElem_SetLabelImage status=cleaned name=CClientScriptHudElement::SetLabelImage subsys=hud_and_rui
void AgW4b_HudElem_SetLabelImage(CClientScriptHudElement* self, const char* text, bool raw) {
    if (!self->m_pPanel->IsLabel()) {
        Hud_ScriptError("SetLabelImage() - Not valid on non-label element '%s'.", self->m_pPanel->GetName());
        return;
    }
    HudElemPanel* p = self->m_pPanel;
    p->ClearText();
    if (raw) {
        void** v = p->vtable;
        void* s = g_pLocalize->FindSafe(text, 0);
        (*(void(**)(HudElemPanel*, void*, s32))((u8*)v + 0x818))(p, s, 0);
    } else {
        void* s = g_pLocalize->FindSafe(text, 0);
        p->SetTextMode(1);
        p->SetTextFormatted(0, s, 0);
    }
    p->m_flag2FA = p->m_flag2F9;
    p->m_flag2FC = p->m_flag2FB;
    p->SetTextBounds(0, 0);
    p->InvalidateLayout();
    p->UpdateTextState();
    if (p->m_flag2F6 || p->m_flag2F7)
        TextCtx_Update1(p->m_pTextCtx);
    TextCtx_Update2(p->m_pTextCtx);
}

} // extern "C"

} // namespace AgW4bHudElements
