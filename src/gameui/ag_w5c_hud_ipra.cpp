// @decomp-ltcg
// Client script HUD element wrappers, scheme application, and Squirrel bindings.

#include <intrin.h>
#include <stdint.h>
#include "tier0/platform.h"

namespace AgW5cHudIpra {

typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t s32;

struct SqObject {
    u32 m_type;
    u32 pad_04;
    u8* m_pValue;
}; // size 0x10

struct SqState {
    u8 pad_00[0x4428];
    void* m_pErr;
    u8 pad_4430[0x08];
    s32 m_nErrFlag;
};

struct SqVM {
    u8 pad_00[0x58];
    SqObject* m_pStack;
    SqState* m_pState;
};

struct HudPanelVtbl {
    u8 pad_00[0xC0];
    const char* (__fastcall* GetName)(void*);     // +0xC0
    u8 pad_C8[0x588];
    bool (__fastcall* IsRichText)(void*);         // +0x650
    u8 pad_658[0x170];
    bool (__fastcall* SetDrawTextRui)(void*, const char*); // +0x7C8
};

struct HudStrBuf {
    char* m_pBuf;     // +0x00
    s64 m_nCap;       // +0x08
    s64 m_pad10;      // +0x10
    s64 m_nLen;       // +0x18
};

struct HudPanel {
    HudPanelVtbl* vtbl;
    u8 pad_08[0x250];
    HudStrBuf m_str258;            // +0x258
};

struct HudElementNode {
    u8 pad_00[0x28];
    HudPanel* m_pPanel;            // +0x28
    void* m_pHandle;               // +0x30
    struct HudOwner* m_pOwner;     // +0x38
    HudElementNode* m_pParent;     // +0x40
    HudElementNode* m_pLastChild;  // +0x48
    HudElementNode* m_pNextSib;    // +0x50
    HudElementNode* m_pPrevSib;    // +0x58
};

struct HudCtx {
    u8 pad_00[0x38];
    s32 m_nMode;                   // +0x38
};

struct HudOwner {
    HudPanel* m_pPanel;            // +0x00
    u8 pad_08[0xFA18];
    HudCtx* m_pCtx;                // +0xFA20
};

struct HudDefaultSchemeVtbl {
    u8 pad_00[0x58];
    void* (__fastcall* GetScheme)(void*); // +0x58
};

static s32 g_nDynCastWarned;

extern u8 g_TypeHudElement;
extern u8 g_TypeHudOther;
extern void* g_pHudRootObj;
extern HudDefaultSchemeVtbl** g_pDefaultSchemeMgr;

extern "C" {
void ClientWarning(const char* fmt, ...);
void HudAnim_Start(HudElementNode* node, void* arg1, void* arg2, float arg3, float duration, s32 mode);
HudElementNode* CClientScriptHud__CreateHudElementWithinPanelByName(HudOwner* owner, HudPanel* parent, const char* name);
void* Hud_GetActiveScheme();
void Hud_ApplyScheme(void* scheme, HudPanel* panel, void* arg1);
void HudElem_SetOther(HudElementNode* elem, void* other);
void HudStrBuf_Grow(HudStrBuf* buf, s64 delta);
void Sq_ThrowError(void* err, SqVM* vm);
extern char g_szEmpty_hi[];
}

// Non-annotated IPRA stub: matches 0x141056980 register footprint (clobbers r9, preserves r10/r11).
static DECOMP_NOINLINE void* Stub_Hud_DynamicCast(void* ctx, void* obj, void* typeInfo) {
    (void)ctx;
    if (!obj) {
        if (g_nDynCastWarned < 1)
            ++g_nDynCastWarned;
        return nullptr;
    }
    SqObject* sq = static_cast<SqObject*>(obj);
    if (!(sq->m_type & 0x408000))
        return nullptr;
    u8* inst = sq->m_pValue;
    void* userPtr = *reinterpret_cast<void**>(inst + 0x50);
    if (!userPtr)
        return nullptr;
    if (!typeInfo)
        return userPtr;
    u8* cls = *reinterpret_cast<u8**>(inst + 0x48);
    u8* cur = *reinterpret_cast<u8**>(cls + 0xA8);
    if (cur == typeInfo)
        return userPtr;
    if ((reinterpret_cast<u64>(cur) & 0xFFFFFFFF00000000ULL) == 0xFFF7FFF700000000ULL)
        return nullptr;
    cur = *reinterpret_cast<u8**>(cur + 0x18);
    while (cur) {
        if (cur == typeInfo)
            return userPtr;
        cur = *reinterpret_cast<u8**>(cur + 0x18);
    }
    return nullptr;
}

static inline HudElementNode* DynamicCastHud(void* ctx, void* obj) {
    if (!obj)
        return nullptr;
    return static_cast<HudElementNode*>(Stub_Hud_DynamicCast(ctx, obj, &g_TypeHudElement));
}

static inline HudPanel* GetOwnerRootPanel(HudOwner* owner) {
    if (owner->m_pPanel)
        return owner->m_pPanel;
    u8* root = static_cast<u8*>(g_pHudRootObj);
    return root ? reinterpret_cast<HudPanel*>(root + 0x50) : nullptr;
}

static inline s32 SqReturn(SqVM* vm, s32 ret) {
    if (vm->m_pState->m_nErrFlag == 0)
        return ret;
    Sq_ThrowError(vm->m_pState->m_pErr, vm);
    return -1;
}

} // namespace AgW5cHudIpra

using namespace AgW5cHudIpra;

extern "C" __declspec(dllexport) void* Keep_Hud_DynamicCast_hi5c(void* ctx, void* obj, void* typeInfo) {
    return Stub_Hud_DynamicCast(ctx, obj, typeInfo);
}

// @decomp va=0x140983c50 size=90 status=cleaned symbol=HudScript_TargetAnimMode1
extern "C" DECOMP_NOINLINE void HudScript_TargetAnimMode1(void* obj, void* arg1, void* arg2, float arg3, float duration) {
    HudElementNode* elem = DynamicCastHud(obj, obj);
    if (!elem) {
        ClientWarning("First parameter is not a hud element");
        return;
    }
    HudAnim_Start(elem, arg1, arg2, arg3, duration, 1);
}

// @decomp va=0x140983ce0 size=90 status=cleaned symbol=HudScript_TargetAnimMode2
extern "C" DECOMP_NOINLINE void HudScript_TargetAnimMode2(void* obj, void* arg1, void* arg2, float arg3, float duration) {
    HudElementNode* elem = DynamicCastHud(obj, obj);
    if (!elem) {
        ClientWarning("First parameter is not a hud element");
        return;
    }
    HudAnim_Start(elem, arg1, arg2, arg3, duration, 2);
}

// @decomp va=0x14097abb0 size=123 status=cleaned symbol=HudOwner_ApplyScheme
extern "C" DECOMP_NOINLINE void HudOwner_ApplyScheme(HudOwner* self, void* arg1) {
    void* scheme;
    HudPanel* panel;
    if (self->m_pCtx->m_nMode == 2) {
        panel = GetOwnerRootPanel(self);
        scheme = Hud_GetActiveScheme();
    } else {
        panel = GetOwnerRootPanel(self);
        scheme = (*g_pDefaultSchemeMgr)->GetScheme(g_pDefaultSchemeMgr);
    }
    Hud_ApplyScheme(scheme, panel, arg1);
}

// @decomp va=0x14098ddc0 size=124 status=cleaned symbol=HudScript_CreateChildElement
extern "C" DECOMP_NOINLINE void* HudScript_CreateChildElement(void* obj, const char* name) {
    HudElementNode* parent = DynamicCastHud(obj, obj);
    if (!parent) {
        ClientWarning("First parameter is not a hud element");
        return nullptr;
    }
    HudElementNode* child = CClientScriptHud__CreateHudElementWithinPanelByName(parent->m_pOwner, parent->m_pPanel, name);
    if (!child)
        return nullptr;
    if (!child->m_pParent) {
        child->m_pParent = parent;
        if (parent->m_pLastChild)
            parent->m_pLastChild->m_pNextSib = child;
        child->m_pPrevSib = parent->m_pLastChild;
        parent->m_pLastChild = child;
    }
    return child->m_pHandle;
}

// @decomp va=0x140981190 size=156 status=cleaned symbol=HudScript_SetDrawTextRui
extern "C" DECOMP_NOINLINE void HudScript_SetDrawTextRui(void* obj, const char* text) {
    HudElementNode* elem = DynamicCastHud(obj, obj);
    if (!elem) {
        ClientWarning("First parameter is not a hud element");
        return;
    }
    if (!elem->m_pPanel->vtbl->IsRichText(elem->m_pPanel))
        ClientWarning("DrawTextRui can only be set on RichText elements.");
    HudPanel* panel = elem->m_pPanel;
    if (!panel->vtbl->SetDrawTextRui(panel, text))
        ClientWarning("Could not set DrawTextRui for RichText Element: %s - the rui's name (%s) must be shorter than 32 characters.", panel->vtbl->GetName(panel), text);
}

// @decomp va=0x1409bab00 size=157 status=cleaned symbol=Sq_HudElem_SetOther
extern "C" DECOMP_NOINLINE s32 Sq_HudElem_SetOther(SqVM* vm) {
    SqObject arg1 = vm->m_pStack[1];
    SqObject arg2 = vm->m_pStack[2];
    void* other = Stub_Hud_DynamicCast(vm, &arg2, &g_TypeHudOther);
    if (arg1.m_type != 0x1000001) {
        HudElementNode* elem = static_cast<HudElementNode*>(Stub_Hud_DynamicCast(vm, &arg1, &g_TypeHudElement));
        if (elem) {
            HudElem_SetOther(elem, other);
            return SqReturn(vm, 0);
        }
    }
    ClientWarning("First parameter is not a hud element");
    return SqReturn(vm, 0);
}

// @decomp va=0x14097e020 size=138 status=cleaned symbol=HudScript_GetPanelStr258
extern "C" DECOMP_NOINLINE const char* HudScript_GetPanelStr258(void* obj) {
    HudElementNode* elem = DynamicCastHud(obj, obj);
    if (!elem) {
        ClientWarning("First parameter is not a hud element");
        return g_szEmpty_hi;
    }
    HudStrBuf* s = &elem->m_pPanel->m_str258;
    if (s->m_nLen == 0) {
        s->m_nLen = 1;
        _ReadWriteBarrier();
        if (s->m_nCap < 1) {
            HudStrBuf_Grow(s, 1 - s->m_nCap);
            if (s->m_nCap < 1)
                s->m_nLen = s->m_nCap;
        }
        s->m_pBuf[0] = '\0';
    }
    return s->m_pBuf;
}
