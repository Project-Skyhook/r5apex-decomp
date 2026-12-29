// @decomp-ltcg
// HUD cockpit visibility flag, mouse capture panel press handler, and script value push.

#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;

namespace AgW5fHudLtcg {

struct SqState {
    u8 pad00[0x4428];
    void* m_pErr;
    u8 pad4430[0x08];
    s32 m_nErrFlag;
};

struct SqVM {
    u8 pad00[0x58];
    void* m_pStack;
    SqState* m_pState;
};

struct SqVal {
    u64 m_val;
    u32 m_flags;
    u16 m_type;
    u16 m_tag;
}; // 0x10

struct VirtualObj {
    void** vtbl;
};

extern "C" {
    u8 g_cockpitFlags_w5f[];
    void* g_pVGuiInput_w5f_h;
    VirtualObj* g_pVGuiPanel_w5f_h;
    VirtualObj* g_pEngine_w5f_h;
    u8 g_hudElemType_w5f;

    void Cockpit_Base101_617dc0_w5f(u8* self);
    void Cockpit_SetFlag_impl_5c8440_w5f(u16 idx, bool flag);
    SqVal* Hud_GetVal_97a600_w5f(SqVal* out);
    void Sq_PushVal_1059a60_w5f(SqVM* vm, SqVal* val);
    void Sq_Release_b34440_w5f(u8* state, void* obj);
    void MemFree_117fcf0_w5f(void* p, size_t sz);
    s32 Sq_PostErr_1055b50_w5f(void* err, SqVM* vm);
    void Base_ApplyScheme_4c98c0_w5f_h(u8* self, void* scheme);
    void Panel_SetBounds_4c3930_w5f_h(u8* self, s32 x, s32 y, s32 w, s32 h);
    void HudElem_Reset_98d980_w5f_h(u8* elem);
    u8* Sq_GetUserData_impl_1056980_w5f(void* obj, void* tag);
    void HudLog_8ddb70_w5f(const char* fmt, ...);
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static DECOMP_NOINLINE void Cockpit_SetFlag_5c8440_w5f(void* /*unused*/, u16 idx, bool flag) {
    Cockpit_SetFlag_impl_5c8440_w5f(idx, flag);
}

static DECOMP_NOINLINE u8* Sq_GetUserData_1056980_w5f(void* /*vm*/, void* obj, void* tag) {
    return Sq_GetUserData_impl_1056980_w5f(obj, tag);
}

extern "C" __declspec(dllexport) void _keep_ag_w5f_hud_ltcg(void* p, void* obj, void* tag) {
    Cockpit_SetFlag_5c8440_w5f(p, 0, false);
    Sq_GetUserData_1056980_w5f(nullptr, obj, tag);
}

static FORCEINLINE void PushAndReleaseVal(SqVM* vm, SqVal val) {
    Sq_PushVal_1059a60_w5f(vm, &val);
    if (val.m_tag == 0x23) {
        void* p = reinterpret_cast<void*>(val.m_val);
        if (p && (val.m_type & 2)) {
            if (*reinterpret_cast<u32*>(p) & 0x8000000U) {
                Sq_Release_b34440_w5f(reinterpret_cast<u8*>(vm->m_pState) + 0x4050, p);
            }
            if (val.m_type & 1) {
                MemFree_117fcf0_w5f(p, 8);
            }
        }
    }
}

} // namespace AgW5fHudLtcg

using namespace AgW5fHudLtcg;

// @decomp va=0x14096b900 size=75 status=cleaned symbol=C_Titan_Cockpit__vfunc_101_w5f
extern "C" DECOMP_NOINLINE void C_Titan_Cockpit__vfunc_101_w5f(u8* self) {
    Cockpit_Base101_617dc0_w5f(self);
    if (self[0x741]) {
        self[0x440] = 1;
        Cockpit_SetFlag_5c8440_w5f(self, *reinterpret_cast<u16*>(self + 0x742), true);
        u16 idx = *reinterpret_cast<u16*>(self + 0x742);
        *reinterpret_cast<u32*>(g_cockpitFlags_w5f + static_cast<size_t>(idx) * 16) |= 0x2000000U;
    }
}

// @decomp va=0x140979ad0 size=97 status=cleaned symbol=CMouseMovementCapturePanel__vfunc_110_w5f
extern "C" DECOMP_NOINLINE void CMouseMovementCapturePanel__vfunc_110_w5f(u8* self, s32 code) {
    if (code != 0x6C) {
        return;
    }
    self[0x284] = 1;
    void* inp = g_pVGuiInput_w5f_h;
    void** inv = *reinterpret_cast<void***>(inp);
    u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(self)[0])(self);
    reinterpret_cast<void (*)(void*, u64)>(inv[0x10 / 8])(inp, vp);
    reinterpret_cast<void (*)(void*, s32*, s32*)>(VT(g_pVGuiInput_w5f_h)[0x40 / 8])(
        g_pVGuiInput_w5f_h,
        reinterpret_cast<s32*>(self + 0x27C),
        reinterpret_cast<s32*>(self + 0x280));
}

// @decomp va=0x1409be6e0 size=172 status=cleaned symbol=HudScript_PushVal_9be6e0_w5f
extern "C" DECOMP_NOINLINE s32 HudScript_PushVal_9be6e0_w5f(SqVM* vm) {
    SqVal tmp;
    SqVal* v = Hud_GetVal_97a600_w5f(&tmp);
    PushAndReleaseVal(vm, *v);
    SqState* st = vm->m_pState;
    if (!st->m_nErrFlag) {
        return 1;
    }
    Sq_PostErr_1055b50_w5f(st->m_pErr, vm);
    return -1;
}

// @decomp va=0x14097a0b0 size=352 status=cleaned symbol=CHudScriptElements__vfunc_94_w5f
extern "C" DECOMP_NOINLINE void CHudScriptElements__vfunc_94_w5f(u8* self, void* scheme) {
    Base_ApplyScheme_4c98c0_w5f_h(self, scheme);
    s32 x, y, w, h;
    VirtualObj* ip = g_pVGuiPanel_w5f_h;
    void** iv = ip->vtbl;
    u64 vp = reinterpret_cast<u64 (*)(u8*)>(VT(self)[0])(self);
    reinterpret_cast<void (*)(VirtualObj*, u64, s32*, s32*)>(iv[0x18 / 8])(ip, vp, &x, &y);
    reinterpret_cast<void (*)(VirtualObj*, s32*, s32*)>(g_pEngine_w5f_h->vtbl[0x1A8 / 8])(g_pEngine_w5f_h, &w, &h);
    Panel_SetBounds_4c3930_w5f_h(self, 0, y, w, h - y);
    u8* list = *reinterpret_cast<u8**>(self + 0x2E0);
    if (list) {
        for (s32 i = 0; i < *reinterpret_cast<s32*>(list + 0xFA18); ++i) {
            u8* e = *reinterpret_cast<u8**>(list + 0x18 + static_cast<size_t>(i) * 8);
            VirtualObj* p = *reinterpret_cast<VirtualObj**>(e + 0x158);
            if (p) {
                reinterpret_cast<void (*)(VirtualObj*, s32)>(p->vtbl[0])(p, 1);
                *reinterpret_cast<VirtualObj**>(e + 0x158) = nullptr;
            }
            u8* owner = *reinterpret_cast<u8**>(e + 0x28);
            if (owner) {
                s32 slot = *reinterpret_cast<s32*>(*reinterpret_cast<u8**>(e + 0x38) + 0xFA28);
                *reinterpret_cast<void**>(owner + 0x150 + static_cast<size_t>(slot) * 8) = nullptr;
            }
            *reinterpret_cast<void**>(e + 0x28) = nullptr;
        }
    }
    reinterpret_cast<void (*)(u8*, const char*, void*, s32, void*)>(VT(self)[0x778 / 8])(self, "resource/UI/HudScripted_mp.res", nullptr, 0, nullptr);
    u8* list2 = *reinterpret_cast<u8**>(self + 0x2E0);
    if (list2) HudElem_Reset_98d980_w5f_h(list2);
}

// @decomp va=0x140987e10 size=339 status=cleaned symbol=HudGridButtonList_SelectButton_987e10_w5f
extern "C" DECOMP_NOINLINE void HudGridButtonList_SelectButton_987e10_w5f(void* gridObj, void* btnObj) {
    u8* gridElem;
    if (gridObj && (gridElem = Sq_GetUserData_1056980_w5f(nullptr, gridObj, &g_hudElemType_w5f)) != nullptr) {
        VirtualObj* gridPanel = *reinterpret_cast<VirtualObj**>(gridElem + 0x28);
        if (!reinterpret_cast<bool (*)(VirtualObj*)>(gridPanel->vtbl[0x660 / 8])(gridPanel)) {
            VirtualObj* gp = *reinterpret_cast<VirtualObj**>(gridElem + 0x28);
            const char* name = reinterpret_cast<const char* (*)(VirtualObj*)>(gp->vtbl[0xC0 / 8])(gp);
            HudLog_8ddb70_w5f("No GridButtonListPanel element with name '%s'.", name);
            return;
        }
        u8* btnElem;
        if (btnObj && (btnElem = Sq_GetUserData_1056980_w5f(nullptr, btnObj, &g_hudElemType_w5f)) != nullptr) {
            VirtualObj* btnPanel = *reinterpret_cast<VirtualObj**>(btnElem + 0x28);
            if (!reinterpret_cast<bool (*)(VirtualObj*)>(btnPanel->vtbl[0x610 / 8])(btnPanel)) {
                VirtualObj* bp = *reinterpret_cast<VirtualObj**>(btnElem + 0x28);
                const char* name = reinterpret_cast<const char* (*)(VirtualObj*)>(bp->vtbl[0xC0 / 8])(bp);
                HudLog_8ddb70_w5f("No Button element with name '%s'.\n", name);
                return;
            }
            struct UtlVec {
                void** m_pData;
                u8 pad08[0x10];
                s32 m_nCount;
            };
            struct GridPanel {
                void** vtbl;
                u8 pad08[0x2D0];
                UtlVec m_buttons;
            };
            GridPanel* gp = *reinterpret_cast<GridPanel**>(gridElem + 0x28);
            void* bp = *reinterpret_cast<void**>(btnElem + 0x28);
            s32 i = 0;
            for (; i < gp->m_buttons.m_nCount; ++i) {
                if (gp->m_buttons.m_pData[i] == bp) break;
            }
            if (i == gp->m_buttons.m_nCount) {
                HudLog_8ddb70_w5f("Button not found to scroll to\n");
                return;
            }
            reinterpret_cast<void (*)(GridPanel*, s32)>(gp->vtbl[0x848 / 8])(gp, i);
        } else {
            HudLog_8ddb70_w5f("Second parameter is not a hud element\n");
        }
    } else {
        HudLog_8ddb70_w5f("First parameter is not a hud element");
    }
}
