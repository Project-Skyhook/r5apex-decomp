// @decomp-ltcg
// Client script HUD element functions and Squirrel bindings.

#include <intrin.h>
#include <stdint.h>
#include "tier0/platform.h"

namespace AgW5dHudIpra {

typedef uint8_t u8;
typedef uint16_t u16;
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
    void* m_pErr;          // +0x4428
    u8 pad_4430[0x08];
    s32 m_nErrFlag;        // +0x4438
};

struct SqVM {
    u8 pad_00[0x58];
    SqObject* m_pStack;    // +0x58
    SqState* m_pState;     // +0x60
};

struct SqStrObj {
    u8 pad_00[0x40];
    char m_szText[1];      // +0x40
};

struct HudPanelVtbl {
    void* (__fastcall* GetVPanel)(void*);         // +0x00
    u8 pad_08[0xB8];
    const char* (__fastcall* GetName)(void*);     // +0xC0
    u8 pad_C8[0x548];
    bool (__fastcall* IsButton)(void*);           // +0x610
    bool (__fastcall* IsDialogListButton)(void*); // +0x618
    bool (__fastcall* IsSliderControl)(void*);    // +0x620
    u8 pad_628[0x280];
};

struct HudPanel {
    HudPanelVtbl* vtbl;
    u8 pad_08[0x358];
    u8 m_bSliderFlag360;           // +0x360
    u8 pad_361[0x1DF];
    u8 m_bDialogFlag540;           // +0x540
};

struct HudCtx {
    u8 pad_00[0x38];
    s32 m_nMode;                   // +0x38
};

struct HudOwner {
    u8 pad_00[0xFA20];
    HudCtx* m_pCtx;                // +0xFA20
};

struct HudSub158 {
    u8 pad_00[0x08];
    u8 m_bFlag08;                  // +0x08
};

struct HudElementNode {
    u8 pad_00[0x28];
    HudPanel* m_pPanel;            // +0x28
    void* m_pHandle;               // +0x30
    HudOwner* m_pOwner;            // +0x38
    u8 pad_40[0xF4];
    u8 m_rgba[4];                  // +0x134
    u8 pad_138[0x20];
    HudSub158* m_pSub158;          // +0x158
};

struct DefaultSchemeVtbl {
    u8 pad_00[0x58];
    void* (__fastcall* GetScheme)(void*); // +0x58
};

struct VGuiInputVtbl {
    u8 pad_00[0x20];
    void (__fastcall* SetPos)(void*, void*, float, float); // +0x20
};

static s32 g_nDynCastWarned;

extern u8 g_TypeHudElem_hd;
extern u8 g_TypeHudOther_hd;
extern DefaultSchemeVtbl** g_pDefaultSchemeMgr_hd;
extern VGuiInputVtbl** g_pVGuiInput_hd;

extern "C" {
void ClientWarning_hd(const char* fmt, ...);
void* Hud_GetActiveScheme_hd();
void Hud_ApplyScheme_hd(void* scheme, HudPanel* panel, void* arg);
void Sq_PushBool_hd(SqVM* vm, s32 val);
void Sq_ThrowError_hd(void* err, SqVM* vm);
void HudElem_Call7e4f0_hd(SqObject* obj, const char* str, s32 val, void* other);
void HudElem_SetAutoText_hd(HudElementNode* elem, const char* a, const char* b, const char* c, s32 d, float e);
void HudElem_Call867d0_hd(HudElementNode* elem, const char* str, float f3, float f4, float f5, s32 i6, float f7);
}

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

static inline HudElementNode* DynCastHud(void* ctx, void* obj) {
    if (!obj)
        return nullptr;
    return static_cast<HudElementNode*>(Stub_Hud_DynamicCast(ctx, obj, &g_TypeHudElem_hd));
}

static inline s32 SqReturn(SqVM* vm, s32 ret) {
    if (vm->m_pState->m_nErrFlag == 0)
        return ret;
    Sq_ThrowError_hd(vm->m_pState->m_pErr, vm);
    return -1;
}

static inline s32 SqAsInt(const SqObject& o) {
    return (o.m_type == 0x5000002) ? static_cast<s32>(reinterpret_cast<uintptr_t>(o.m_pValue))
                                   : static_cast<s32>(*reinterpret_cast<const float*>(&o.m_pValue));
}

static inline float SqAsFloat(const SqObject& o) {
    return (o.m_type == 0x5000004) ? *reinterpret_cast<const float*>(&o.m_pValue)
                                   : static_cast<float>(static_cast<s32>(reinterpret_cast<uintptr_t>(o.m_pValue)));
}

static inline const char* SqAsCStr(const SqObject& o) {
    return reinterpret_cast<SqStrObj*>(o.m_pValue)->m_szText;
}

} // namespace AgW5dHudIpra

using namespace AgW5dHudIpra;

extern "C" __declspec(dllexport) void* Keep_Hud_DynamicCast_hd5d(void* ctx, void* obj, void* typeInfo) {
    return Stub_Hud_DynamicCast(ctx, obj, typeInfo);
}

// @decomp va=0x140986870 size=121 status=cleaned symbol=HudScript_ApplyScheme_hd
extern "C" DECOMP_NOINLINE void HudScript_ApplyScheme_hd(void* obj, void* arg) {
    HudElementNode* elem = DynCastHud(obj, obj);
    if (!elem) {
        ClientWarning_hd("First parameter is not a hud element");
        return;
    }
    HudPanel* panel = elem->m_pPanel;
    if (elem->m_pOwner->m_pCtx->m_nMode == 2) {
        Hud_ApplyScheme_hd(Hud_GetActiveScheme_hd(), panel, arg);
    } else {
        Hud_ApplyScheme_hd((*g_pDefaultSchemeMgr_hd)->GetScheme(g_pDefaultSchemeMgr_hd), panel, arg);
    }
}

// @decomp va=0x1409814a0 size=143 status=cleaned symbol=HudScript_SetPos_hd
extern "C" DECOMP_NOINLINE void HudScript_SetPos_hd(void* obj, float x, float y) {
    HudElementNode* elem = DynCastHud(obj, obj);
    if (!elem) {
        ClientWarning_hd("First parameter is not a hud element");
        return;
    }
    HudPanel* panel = elem->m_pPanel;
    VGuiInputVtbl** input = g_pVGuiInput_hd;
    VGuiInputVtbl* vtbl = *input;
    void* vp = panel->vtbl->GetVPanel(panel);
    vtbl->SetPos(input, vp, x, y);
}

// @decomp va=0x1409bd860 size=152 status=cleaned symbol=Sq_HudElem_IsSub158Active_hd
extern "C" DECOMP_NOINLINE s32 Sq_HudElem_IsSub158Active_hd(SqVM* vm) {
    SqObject arg1 = vm->m_pStack[1];
    if (arg1.m_type != 0x1000001) {
        HudElementNode* elem = static_cast<HudElementNode*>(Stub_Hud_DynamicCast(vm, &arg1, &g_TypeHudElem_hd));
        if (elem) {
            Sq_PushBool_hd(vm, (elem->m_pSub158 && elem->m_pSub158->m_bFlag08) ? 1 : 0);
            goto done;
        }
    }
    ClientWarning_hd("First parameter is not a hud element");
    Sq_PushBool_hd(vm, 0);
done:
    return SqReturn(vm, 1);
}

// @decomp va=0x1409bdae0 size=168 status=cleaned symbol=Sq_HudElem_Call7e4f0_hd
extern "C" DECOMP_NOINLINE s32 Sq_HudElem_Call7e4f0_hd(SqVM* vm) {
    SqObject* stk = vm->m_pStack;
    SqObject arg1 = stk[1];
    SqObject arg4 = stk[4];
    void* other = Stub_Hud_DynamicCast(vm, &arg4, &g_TypeHudOther_hd);
    s32 val = SqAsInt(vm->m_pStack[3]);
    SqObject* pArg1 = &arg1;
    if (arg1.m_type == 0x1000001) pArg1 = nullptr;
    HudElem_Call7e4f0_hd(pArg1, SqAsCStr(vm->m_pStack[2]), val, other);
    return SqReturn(vm, 0);
}

// @decomp va=0x140983a00 size=172 status=cleaned symbol=HudScript_SetSliderOrDialogFlag_hd
extern "C" DECOMP_NOINLINE void HudScript_SetSliderOrDialogFlag_hd(void* obj, s32 flag) {
    HudElementNode* elem = DynCastHud(obj, obj);
    if (!elem) {
        ClientWarning_hd("First parameter is not a hud element");
        return;
    }
    if (elem->m_pPanel->vtbl->IsSliderControl(elem->m_pPanel)) {
        elem->m_pPanel->m_bSliderFlag360 = static_cast<u8>(flag);
        return;
    }
    if (elem->m_pPanel->vtbl->IsDialogListButton(elem->m_pPanel)) {
        elem->m_pPanel->m_bDialogFlag540 = static_cast<u8>(flag);
        return;
    }
    ClientWarning_hd("Element %s is not a SliderControl or DialogListButton.", elem->m_pPanel->vtbl->GetName(elem->m_pPanel));
}

// @decomp va=0x1409bdd10 size=223 status=cleaned symbol=Sq_HudElem_SetAutoTextSimple_hd
extern "C" DECOMP_NOINLINE s32 Sq_HudElem_SetAutoTextSimple_hd(SqVM* vm) {
    SqObject* stk = vm->m_pStack;
    SqObject arg1 = stk[1];
    float f = SqAsFloat(stk[4]);
    s32 n = SqAsInt(stk[3]);
    const char* s = SqAsCStr(stk[2]);
    SqObject* pArg1 = (arg1.m_type == 0x1000001) ? nullptr : &arg1;
    HudElementNode* elem = DynCastHud(vm, pArg1);
    if (!elem) {
        ClientWarning_hd("First parameter is not a hud element");
    } else {
        HudElem_SetAutoText_hd(elem, s, "", "", n, f);
    }
    return SqReturn(vm, 0);
}

// @decomp va=0x1409bdc20 size=236 status=cleaned symbol=Sq_HudElem_SetAutoText_hd
extern "C" DECOMP_NOINLINE s32 Sq_HudElem_SetAutoText_hd(SqVM* vm) {
    SqObject* stk = vm->m_pStack;
    SqObject arg1 = stk[1];
    float f = SqAsFloat(stk[6]);
    s32 n = SqAsInt(stk[5]);
    const char* s3 = SqAsCStr(stk[4]);
    const char* s2 = SqAsCStr(stk[3]);
    const char* s1 = SqAsCStr(stk[2]);
    SqObject* pArg1 = (arg1.m_type == 0x1000001) ? nullptr : &arg1;
    HudElementNode* elem = DynCastHud(vm, pArg1);
    if (!elem) {
        ClientWarning_hd("First parameter is not a hud element");
    } else {
        HudElem_SetAutoText_hd(elem, s1, s2, s3, n, f);
    }
    return SqReturn(vm, 0);
}

// @decomp va=0x1409bb9e0 size=243 status=cleaned symbol=Sq_HudElem_SetColor_hd
extern "C" DECOMP_NOINLINE s32 Sq_HudElem_SetColor_hd(SqVM* vm) {
    SqObject* stk = vm->m_pStack;
    SqObject arg1 = stk[1];
    s32 a = SqAsInt(stk[5]);
    s32 b = SqAsInt(stk[4]);
    s32 g = SqAsInt(stk[3]);
    s32 r = SqAsInt(stk[2]);
    if (arg1.m_type != 0x1000001) {
        HudElementNode* elem = static_cast<HudElementNode*>(Stub_Hud_DynamicCast(vm, &arg1, &g_TypeHudElem_hd));
        if (elem) {
            elem->m_rgba[0] = static_cast<u8>(r);
            elem->m_rgba[1] = static_cast<u8>(g);
            elem->m_rgba[2] = static_cast<u8>(b);
            elem->m_rgba[3] = static_cast<u8>(a);
            goto done;
        }
    }
    ClientWarning_hd("First parameter is not a hud element");
done:
    return SqReturn(vm, 0);
}

// @decomp va=0x1409b8df0 size=287 status=cleaned symbol=Sq_HudElem_Call867d0_hd
extern "C" DECOMP_NOINLINE s32 Sq_HudElem_Call867d0_hd(SqVM* vm) {
    SqObject* stk = vm->m_pStack;
    SqObject arg1 = stk[1];
    float f7 = SqAsFloat(stk[7]);
    s32 i6 = SqAsInt(stk[6]);
    float f5 = SqAsFloat(stk[5]);
    float f4 = SqAsFloat(stk[4]);
    float f3 = SqAsFloat(stk[3]);
    const char* s2 = SqAsCStr(stk[2]);
    SqObject* pArg1 = (arg1.m_type == 0x1000001) ? nullptr : &arg1;
    HudElementNode* elem = DynCastHud(vm, pArg1);
    if (!elem) {
        ClientWarning_hd("First parameter is not a hud element");
    } else {
        HudElem_Call867d0_hd(elem, s2, f3, f4, f5, i6, f7);
    }
    return SqReturn(vm, 0);
}
