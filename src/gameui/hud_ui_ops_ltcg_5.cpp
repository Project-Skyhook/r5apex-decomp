// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include <stdint.h>
#include "tier0/platform.h"

// --- Merged from hud_ui_ops_ltcg_8.cpp ---
namespace ag_u0 {
// Core HUD element, cockpit screen light, and remote script registration routines.


namespace AgW5cHudCore {

class IMemAlloc {
public:
    virtual void* AllocDebug(size_t size, const char* file, s32 line) = 0; // +0x00
    virtual void* Alloc(size_t size) = 0;                                  // +0x08
};

class HudRefObj {
public:
    virtual void Destroy(s32 flags) = 0; // +0x00
    u32 m_nRefCount;                     // +0x08
};

class ScreenLightOwner {
public:
    virtual void v000() = 0; virtual void v008() = 0; virtual void v010() = 0; virtual void v018() = 0;
    virtual void v020() = 0; virtual void v028() = 0; virtual void v030() = 0; virtual void v038() = 0;
    virtual void v040() = 0; virtual void v048() = 0; virtual void v050() = 0; virtual void v058() = 0;
    virtual void v060() = 0; virtual void v068() = 0; virtual void v070() = 0; virtual void v078() = 0;
    virtual void v080() = 0; virtual void v088() = 0; virtual void v090() = 0; virtual void v098() = 0;
    virtual void v0A0() = 0; virtual void v0A8() = 0; virtual void v0B0() = 0; virtual void v0B8() = 0;
    virtual void v0C0() = 0; virtual void v0C8() = 0; virtual void v0D0() = 0; virtual void v0D8() = 0;
    virtual void v0E0() = 0; virtual void v0E8() = 0; virtual void v0F0() = 0; virtual void v0F8() = 0;
    virtual void v100() = 0; virtual void v108() = 0; virtual void v110() = 0; virtual void v118() = 0;
    virtual void v120() = 0; virtual void v128() = 0; virtual void v130() = 0; virtual void v138() = 0;
    virtual void v140() = 0; virtual void v148() = 0; virtual void v150() = 0; virtual void v158() = 0;
    virtual void v160() = 0; virtual void v168() = 0; virtual void v170() = 0; virtual void v178() = 0;
    virtual void v180() = 0; virtual void v188() = 0; virtual void v190() = 0; virtual void v198() = 0;
    virtual void v1A0() = 0; virtual void v1A8() = 0; virtual void v1B0() = 0; virtual void v1B8() = 0;
    virtual void v1C0() = 0; virtual void v1C8() = 0; virtual void v1D0() = 0; virtual void v1D8() = 0;
    virtual void v1E0() = 0; virtual void v1E8() = 0; virtual void v1F0() = 0; virtual void v1F8() = 0;
    virtual void v200() = 0; virtual void v208() = 0; virtual void v210() = 0; virtual void v218() = 0;
    virtual void v220() = 0; virtual void v228() = 0; virtual void v230() = 0; virtual void v238() = 0;
    virtual void v240() = 0; virtual void v248() = 0; virtual void v250() = 0; virtual void v258() = 0;
    virtual void v260() = 0; virtual void v268() = 0; virtual void v270() = 0; virtual void v278() = 0;
    virtual void v280() = 0; virtual void v288() = 0; virtual void v290() = 0; virtual void v298() = 0;
    virtual void v2A0() = 0; virtual void v2A8() = 0; virtual void v2B0() = 0; virtual void v2B8() = 0;
    virtual void v2C0() = 0; virtual void v2C8() = 0; virtual void v2D0() = 0; virtual void v2D8() = 0;
    virtual void v2E0() = 0; virtual void v2E8() = 0; virtual void v2F0() = 0; virtual void v2F8() = 0;
    virtual void v300() = 0; virtual void v308() = 0; virtual void v310() = 0; virtual void v318() = 0;
    virtual void v320() = 0; virtual void v328() = 0; virtual void v330() = 0; virtual void v338() = 0;
    virtual void v340() = 0; virtual void v348() = 0; virtual void v350() = 0; virtual void v358() = 0;
    virtual void v360() = 0; virtual void v368() = 0; virtual void v370() = 0; virtual void v378() = 0;
    virtual void v380() = 0; virtual void v388() = 0; virtual void v390() = 0; virtual void v398() = 0;
    virtual void v3A0() = 0; virtual void v3A8() = 0; virtual void v3B0() = 0; virtual void v3B8() = 0;
    virtual void SetScreenLightPos(u16 handle, const float* pos) = 0; // +0x3C0
};

struct ScreenLightObj {
    u8 pad_00[0x0A];
    u16 m_lightHandles[4];      // +0x0A
    u8 pad_12[0x0E];
    ScreenLightOwner* m_pOwner; // +0x20
};

struct SimpleObj {
    void* vtable;
    u64 m_u08;
    u64 m_u10;
    u64 m_u18;
};

extern IMemAlloc* g_pMemAlloc;
extern void* g_SimpleObjVTable;
extern void* g_pSoundQueueCtx;
extern u64 g_nSoundQueueIdx;
extern u32 g_SoundQueueIds[8];

extern "C" {
IMemAlloc* CreateGlobalMemAlloc();
void ClientWarning(const char* fmt, ...);
void RemoteFunctionCall();
void RemoteUntypedFunctionCall();
void RemoteFunctionCallsChecksum();
__declspec(dllimport) s32 __stdcall MilesQueueGetIsRetired(void* ctx, u32 id);
__declspec(dllimport) u32 __stdcall MilesQueueSubmit(void* ctx);
__declspec(dllimport) void __stdcall Sleep(u32 ms);
}

static volatile u32 g_remoteSink;

static DECOMP_NOINLINE void Stub_Hud_RegisterRemote(void* reg, const char* name, void* fn) {
    g_remoteSink ^= static_cast<u32>(reinterpret_cast<uintptr_t>(fn));
    *reinterpret_cast<const char**>(reg) = name;
}

static inline IMemAlloc* EnsureMemAlloc() {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    return alloc;
}

} // namespace AgW5cHudCore

using namespace AgW5cHudCore;

extern "C" __declspec(dllexport) void Keep_Hud_RegisterRemote_ag5c(void* r, const char* n, void* f) {
    Stub_Hud_RegisterRemote(r, n, f);
}

// @decomp va=0x140968110 size=18 status=cleaned symbol=CockpitScreenRegenerator__vfunc_2
extern "C" DECOMP_NOINLINE void CockpitScreenRegenerator__vfunc_2(HudRefObj* self) {
    if (--self->m_nRefCount == 0)
        self->Destroy(1);
}

// @decomp va=0x14097a430 size=65 status=cleaned symbol=CHudScriptElements__RegisterRemoteCalls
extern "C" DECOMP_NOINLINE void CHudScriptElements__RegisterRemoteCalls(void* reg) {
    Stub_Hud_RegisterRemote(reg, "RemoteFunctionCall", reinterpret_cast<void*>(RemoteFunctionCall));
    Stub_Hud_RegisterRemote(reg, "RemoteUntypedFunctionCall", reinterpret_cast<void*>(RemoteUntypedFunctionCall));
    Stub_Hud_RegisterRemote(reg, "RemoteFunctionCallsChecksum", reinterpret_cast<void*>(RemoteFunctionCallsChecksum));
}

// @decomp va=0x1409695f0 size=74 status=cleaned symbol=SetScreenLightPosition
extern "C" DECOMP_NOINLINE void SetScreenLightPosition(ScreenLightObj* self, s32 lightIndex, float x, float y) {
    if (lightIndex < 0 || lightIndex > 3) {
        ClientWarning("SetScreenLightPosition called with invalid lightIndex %d\n", lightIndex);
        return;
    }
    float pos[2] = { x, y };
    self->m_pOwner->SetScreenLightPos(self->m_lightHandles[lightIndex], pos);
}

// @decomp va=0x140968d30 size=88 status=cleaned symbol=Hud_AllocSimpleObj
extern "C" DECOMP_NOINLINE SimpleObj* Hud_AllocSimpleObj() {
    SimpleObj* obj = static_cast<SimpleObj*>(EnsureMemAlloc()->Alloc(sizeof(SimpleObj)));
    return obj ? (obj->vtable = &g_SimpleObjVTable, obj->m_u08 = 0, obj->m_u10 = 0, obj->m_u18 = 0, obj) : nullptr;
}

// @decomp va=0x1409524d0 size=122 status=cleaned symbol=SoundQueue_Enqueue
extern "C" DECOMP_NOINLINE void SoundQueue_Enqueue() {
    u32* slot = &g_SoundQueueIds[g_nSoundQueueIdx & 7];
    if (g_nSoundQueueIdx >= 8) {
        while (!MilesQueueGetIsRetired(g_pSoundQueueCtx, *slot))
            Sleep(10);
    }
    u32 id = MilesQueueSubmit(g_pSoundQueueCtx);
    *slot = id;
    _ReadWriteBarrier();
    g_nSoundQueueIdx++;
}
} // namespace ag_u0

// --- Merged from hud_ui_ops_ltcg_9.cpp ---
namespace ag_u1 {
// Client script HUD element wrappers, scheme application, and Squirrel bindings.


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
} // namespace ag_u1
