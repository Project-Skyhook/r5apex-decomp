// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"
#include <string.h>

// --- Merged from hud_ui_ops_ltcg_13.cpp ---
namespace ag_u0 {
// HUD element deleting destructor using IMemAlloc/UtlMemory cleanup.


typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;

namespace AgW5eHudMem {

struct UtlMem_hm {
    void* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    ~UtlMem_hm() {
        Purge_9c4ae0_hm(this);
        Purge_9c4ae0_hm(this);
    }

    static void Purge_9c4ae0_hm(UtlMem_hm* self);
};

struct DmgEntry_hm {
    u8 pad00[0x8];
    u8 m_obj08[0xC];

    ~DmgEntry_hm() {
        Dtor_8ad630_hm(m_obj08);
    }

    static void Dtor_8ad630_hm(void* p);
}; // size 0x14

struct DmgVec_hm {
    DmgEntry_hm* m_pMemory; // +0x00
    s64 m_nAllocCount;      // +0x08
    s64 m_nGrowSize;        // +0x10
    s32 m_nSize;            // +0x18
    u32 pad1C;

    ~DmgVec_hm() {
        for (s32 i = m_nSize - 1; i >= 0; --i) {
            m_pMemory[i].~DmgEntry_hm();
        }
        m_nSize = 0;
        Purge_9c4ae0_hm_fn(this);
        Purge_9c4ae0_hm_fn(this);
    }

    static void Purge_9c4ae0_hm_fn(void* self);
};

struct DmgIndicator_hm {
    void* vtbl;
    u8 pad08[0x2C8];
    UtlMem_hm m_mem2D0;     // +0x2D0
    s32 m_nCount2E8;        // +0x2E8
    u32 pad2EC;
    DmgVec_hm m_vec2F0;     // +0x2F0
    u8 pad310[0x8];
}; // size 0x318

extern "C" {
    void CRT_free_hm(void* p, size_t sz);
    u8 g_vtbl_DmgInd_hm;
    void* g_pDmgInd_hm;
    void Dtor_8ad630_ext_hm(void* p);
    void Purge_9c4ae0_ext_hm(void* p);
    void BaseDtor_4c3050_hm(void* self);
}

inline void UtlMem_hm::Purge_9c4ae0_hm(UtlMem_hm* self) {
    Purge_9c4ae0_ext_hm(self);
}

inline void DmgEntry_hm::Dtor_8ad630_hm(void* p) {
    Dtor_8ad630_ext_hm(p);
}

inline void DmgVec_hm::Purge_9c4ae0_hm_fn(void* self) {
    Purge_9c4ae0_ext_hm(self);
}

} // namespace AgW5eHudMem

using namespace AgW5eHudMem;

// @decomp va=0x140975480 size=241 status=cleaned symbol=CHudDamageIndicator__vfunc_37_hm
extern "C" DECOMP_NOINLINE DmgIndicator_hm* CHudDamageIndicator__vfunc_37_hm(DmgIndicator_hm* self, u32 flags) {
    self->vtbl = &g_vtbl_DmgInd_hm;
    if (g_pDmgInd_hm == self) {
        g_pDmgInd_hm = nullptr;
    }
    self->m_vec2F0.~DmgVec_hm();
    self->m_nCount2E8 = 0;
    self->m_mem2D0.~UtlMem_hm();
    BaseDtor_4c3050_hm(self);
    if (flags & 1) {
        CRT_free_hm(self, 0x318);
    }
    return self;
}
} // namespace ag_u0

// --- Merged from hud_ui_ops_ltcg_14.cpp ---
namespace ag_u1 {
// HUD cockpit visibility flag, mouse capture panel press handler, and script value push.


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
} // namespace ag_u1

// --- Merged from hud_ui_ops_ltcg_15.cpp ---
namespace ag_u2 {
// HUD progress bar sizing, color helpers, slider control, and keyboard binding events.


typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;

namespace AgW5gHudLtcg {

struct Color {
    u8 r, g, b, a;
};

struct VirtualObj {
    void** vtbl;
};

struct IKeyValuesSystem {
    void** vtbl;
    void* AllocKeyValuesMemory(s32 size) {
        return reinterpret_cast<void* (*)(IKeyValuesSystem*, s32)>(vtbl[0x08 / 8])(this, size);
    }
};

struct UtlStr {
    char* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    u64 m_nLen;
};

extern "C" {
    extern VirtualObj* g_pVGuiPanel_w5g_h;
    extern VirtualObj* g_pVGuiScheme_w5g_h;
    extern IKeyValuesSystem g_KeyValuesSystem_w5g_h;
    extern void* g_panelMap_w5g_h;

    s32 List_Add_950310_w5g(void* vec);
    void Str_Set_47fa30_w5g(UtlStr* s, const char* p, size_t len);
    void Slider_Base139_49ebc0_w5g(u8* self);
    void Slider_Post139_94e240_w5g(u8* self);
    void LogMsg_8ddb70_w5g(const char* fmt, ...);
    u8* Hud_GetRoot_4847a0_w5g(u8* self);
    void Hud_ApplyColor_487c80_w5g(u8* root, u8* panel, u16 sym, u16 invalid);
    void* KeyValues_CtorInt2_473140_w5g(
        void* mem, const char* name, const char* k1, s32 v1, const char* k2, s32 v2);
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static FORCEINLINE s32 Panel_GetChildCount(VirtualObj* self) {
    VirtualObj* mgr = g_pVGuiPanel_w5g_h;
    if (mgr) {
        void** mgrVt = VT(mgr);
        void* vp = reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self);
        return reinterpret_cast<s32 (*)(void*, void*)>(mgrVt[0x108 / 8])(mgr, vp);
    }
    return 0;
}

} // namespace AgW5gHudLtcg

using namespace AgW5gHudLtcg;

// @decomp va=0x1409489e0 size=158 status=cleaned symbol=List_AddString_9489e0_w5g
extern "C" DECOMP_NOINLINE s32 List_AddString_9489e0_w5g(u8* self, const char* str) {
    u8* vec = self + 0x548;
    s32 idx = List_Add_950310_w5g(vec);
    u8* elem = *reinterpret_cast<u8**>(vec) + static_cast<s64>(idx) * 0x48;
    Str_Set_47fa30_w5g(reinterpret_cast<UtlStr*>(elem), str, str ? strlen(str) + 1 : 0);
    elem = *reinterpret_cast<u8**>(vec) + static_cast<s64>(idx) * 0x48 + 0x20;
    Str_Set_47fa30_w5g(reinterpret_cast<UtlStr*>(elem), "", 1);
    return idx;
}

// @decomp va=0x14094f040 size=274 status=cleaned symbol=SliderControl__vfunc_139_w5g
extern "C" DECOMP_NOINLINE void SliderControl__vfunc_139_w5g(u8* self) {
    Slider_Base139_49ebc0_w5g(self);
    for (s32 i = 0; i < Panel_GetChildCount(reinterpret_cast<VirtualObj*>(self)); ++i) {
        VirtualObj* mgr = g_pVGuiPanel_w5g_h;
        void** mgrVt = VT(mgr);
        void* vp = reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self);
        void* childVp = reinterpret_cast<void* (*)(void*, void*, s32)>(mgrVt[0x110 / 8])(mgr, vp, i);
        VirtualObj* child = reinterpret_cast<VirtualObj* (*)(void*, void*, void*)>(
            mgrVt[0x270 / 8])(mgr, childVp, &g_panelMap_w5g_h);
        reinterpret_cast<void (*)(void*, bool)>(VT(child)[0x470 / 8])(child, false);
    }
    reinterpret_cast<void (*)(void*, bool)>(VT(self)[0x4B8 / 8])(self, true);
    reinterpret_cast<void (*)(void*, bool)>(VT(self)[0x4C8 / 8])(self, false);
    VirtualObj* c0 = *reinterpret_cast<VirtualObj**>(self + 0x2D8);
    if (c0) {
        reinterpret_cast<void (*)(void*, bool, s32)>(VT(c0)[0x240 / 8])(c0, true, 0);
    }
    VirtualObj* c1 = *reinterpret_cast<VirtualObj**>(self + 0x2E8);
    if (c1) {
        reinterpret_cast<void (*)(void*, bool, s32)>(VT(c1)[0x240 / 8])(c1, true, 0);
    }
    VirtualObj* c2 = *reinterpret_cast<VirtualObj**>(self + 0x2F0);
    if (c2) {
        reinterpret_cast<void (*)(void*, bool, s32)>(VT(c2)[0x240 / 8])(c2, true, 0);
    }
    Slider_Post139_94e240_w5g(self);
}

// @decomp va=0x140977690 size=148 status=cleaned symbol=CHudProgressBar__vfunc_239_w5g
extern "C" DECOMP_NOINLINE void CHudProgressBar__vfunc_239_w5g(u8* self, s32 w, s32 h) {
    *reinterpret_cast<s32*>(self + 0x2DC) = w;
    *reinterpret_cast<s32*>(self + 0x2D8) = h;
    VirtualObj* sch = g_pVGuiScheme_w5g_h;
    void** schVt = VT(sch);
    s32 scheme = reinterpret_cast<s32 (*)(void*)>(VT(self)[0xD0 / 8])(self);
    *reinterpret_cast<s32*>(self + 0x2A4) =
        reinterpret_cast<s32 (*)(void*, s32, s32)>(schVt[0x80 / 8])(sch, scheme, w);
    VirtualObj* sch2 = g_pVGuiScheme_w5g_h;
    void** schVt2 = VT(sch2);
    s32 scheme2 = reinterpret_cast<s32 (*)(void*)>(VT(self)[0xD0 / 8])(self);
    *reinterpret_cast<s32*>(self + 0x29C) =
        reinterpret_cast<s32 (*)(void*, s32, s32)>(schVt2[0x80 / 8])(
            sch2, scheme2, *reinterpret_cast<s32*>(self + 0x2D8));
}

// @decomp va=0x14097fe10 size=151 status=cleaned symbol=ProgressBar_SetWidth_97fe10_w5g
extern "C" DECOMP_NOINLINE void ProgressBar_SetWidth_97fe10_w5g(u8* self, s32 val) {
    VirtualObj* panel = *reinterpret_cast<VirtualObj**>(self + 0x28);
    if (!reinterpret_cast<bool (*)(void*)>(VT(panel)[0x630 / 8])(panel)) {
        VirtualObj* p = *reinterpret_cast<VirtualObj**>(self + 0x28);
        const char* name = reinterpret_cast<const char* (*)(void*)>(VT(p)[0xC0 / 8])(p);
        LogMsg_8ddb70_w5g("Hud element is not a progress bar. (%s)", name);
        return;
    }
    VirtualObj* p = *reinterpret_cast<VirtualObj**>(self + 0x28);
    *reinterpret_cast<s32*>(reinterpret_cast<u8*>(p) + 0x2D0) = val;
    VirtualObj* sch = g_pVGuiScheme_w5g_h;
    void** schVt = VT(sch);
    s32 scheme = reinterpret_cast<s32 (*)(void*)>(VT(p)[0xD0 / 8])(p);
    *reinterpret_cast<s32*>(reinterpret_cast<u8*>(p) + 0x28C) =
        reinterpret_cast<s32 (*)(void*, s32, s32)>(schVt[0x80 / 8])(sch, scheme, val);
}

// @decomp va=0x14097fef0 size=151 status=cleaned symbol=ProgressBar_SetHeight_97fef0_w5g
extern "C" DECOMP_NOINLINE void ProgressBar_SetHeight_97fef0_w5g(u8* self, s32 val) {
    VirtualObj* panel = *reinterpret_cast<VirtualObj**>(self + 0x28);
    if (!reinterpret_cast<bool (*)(void*)>(VT(panel)[0x630 / 8])(panel)) {
        VirtualObj* p = *reinterpret_cast<VirtualObj**>(self + 0x28);
        const char* name = reinterpret_cast<const char* (*)(void*)>(VT(p)[0xC0 / 8])(p);
        LogMsg_8ddb70_w5g("Hud element is not a progress bar. (%s)", name);
        return;
    }
    VirtualObj* p = *reinterpret_cast<VirtualObj**>(self + 0x28);
    *reinterpret_cast<s32*>(reinterpret_cast<u8*>(p) + 0x2D4) = val;
    VirtualObj* sch = g_pVGuiScheme_w5g_h;
    void** schVt = VT(sch);
    s32 scheme = reinterpret_cast<s32 (*)(void*)>(VT(p)[0xD0 / 8])(p);
    *reinterpret_cast<s32*>(reinterpret_cast<u8*>(p) + 0x294) =
        reinterpret_cast<s32 (*)(void*, s32, s32)>(schVt[0x80 / 8])(sch, scheme, val);
}

// @decomp va=0x140982840 size=124 status=cleaned symbol=Hud_SetColor_982840_w5g
extern "C" DECOMP_NOINLINE void Hud_SetColor_982840_w5g(u8* self, Color col) {
    u8* panel = *reinterpret_cast<u8**>(self + 0x28);
    u8* root = Hud_GetRoot_4847a0_w5g(self);
    Hud_ApplyColor_487c80_w5g(root, panel, *reinterpret_cast<u16*>(root + 0x2E4), 0xFFFF);
    VirtualObj* p = *reinterpret_cast<VirtualObj**>(self + 0x28);
    if (reinterpret_cast<bool (*)(void*)>(VT(p)[0x628 / 8])(p)) {
        VirtualObj* p2 = *reinterpret_cast<VirtualObj**>(self + 0x28);
        reinterpret_cast<void (*)(void*, Color)>(VT(p2)[0x798 / 8])(p2, col);
    } else {
        VirtualObj* p2 = *reinterpret_cast<VirtualObj**>(self + 0x28);
        reinterpret_cast<void (*)(void*, Color)>(VT(p2)[0x218 / 8])(p2, col);
    }
}

// @decomp va=0x140982a60 size=114 status=cleaned symbol=Hud_SetPanelAlpha_982a60_w5g
extern "C" DECOMP_NOINLINE void Hud_SetPanelAlpha_982a60_w5g(u8* self, s32 alpha) {
    VirtualObj* panel = *reinterpret_cast<VirtualObj**>(self + 0x28);
    Color col;
    if (reinterpret_cast<bool (*)(void*)>(VT(panel)[0x628 / 8])(panel)) {
        reinterpret_cast<void (*)(void*, Color*)>(
            VT(*reinterpret_cast<VirtualObj**>(self + 0x28))[0x790 / 8])(
            *reinterpret_cast<VirtualObj**>(self + 0x28), &col);
    } else {
        col = *reinterpret_cast<Color*>(*reinterpret_cast<u8**>(self + 0x28) + 0xE0);
    }
    Color out;
    out.r = col.r;
    out.g = col.g;
    out.b = col.b;
    out.a = static_cast<u8>(alpha);
    Hud_SetColor_982840_w5g(self, out);
}

// @decomp va=0x14099fa50 size=194 status=cleaned symbol=KeyboardBindingsPanel__vfunc_114_w5g
extern "C" DECOMP_NOINLINE void KeyboardBindingsPanel__vfunc_114_w5g(
    u8* self, s32 axis, s32 value) {
    void* mem = g_KeyValuesSystem_w5g_h.AllocKeyValuesMemory(0x50);
    void* kv = mem
        ? KeyValues_CtorInt2_473140_w5g(mem, "JoystickMoved", "axis", axis, "value", value)
        : nullptr;
    VirtualObj* mgr = g_pVGuiPanel_w5g_h;
    void** mgrVt = VT(mgr);
    VirtualObj* target = *reinterpret_cast<VirtualObj**>(self + 0x3F0);
    void* vpSelf = reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self);
    void* vpTarget = reinterpret_cast<void* (*)(void*)>(VT(target)[0])(target);
    reinterpret_cast<void (*)(void*, void*, void*, void*)>(mgrVt[0x1F0 / 8])(
        mgr, vpTarget, kv, vpSelf);
}

// @decomp va=0x14099fb20 size=196 status=cleaned symbol=KeyboardBindingsPanel__vfunc_115_w5g
extern "C" DECOMP_NOINLINE void KeyboardBindingsPanel__vfunc_115_w5g(
    u8* self, bool connected, s32 controllerId) {
    void* mem = g_KeyValuesSystem_w5g_h.AllocKeyValuesMemory(0x50);
    void* kv = mem
        ? KeyValues_CtorInt2_473140_w5g(
            mem, "ControllerConnectionChanged", "connected", connected ? 1 : 0, "controllerId", controllerId)
        : nullptr;
    VirtualObj* mgr = g_pVGuiPanel_w5g_h;
    void** mgrVt = VT(mgr);
    VirtualObj* target = *reinterpret_cast<VirtualObj**>(self + 0x3F0);
    void* vpSelf = reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self);
    void* vpTarget = reinterpret_cast<void* (*)(void*)>(VT(target)[0])(target);
    reinterpret_cast<void (*)(void*, void*, void*, void*)>(mgrVt[0x1F0 / 8])(
        mgr, vpTarget, kv, vpSelf);
}
} // namespace ag_u2

// --- Merged from hud_ui_ops_ltcg_16.cpp ---
namespace ag_u3 {
// HUD string-pair list entry insertion and RuiButton focus navigation.


typedef uint8_t u8;
typedef int32_t s32;
typedef int64_t s64;

namespace AgW5hHudLtcg {

struct VirtualObj {
    void** vtbl;
};

struct UtlStr {
    char* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    uint64_t m_nLen;
};

extern "C" {
    extern void* g_rttiSrc_w5h;
    extern void* g_rttiDstC_w5h;

    s32 List_Add_950310_w5h(void* vec);
    void Str_Set_47fa30_w5h(UtlStr* s, const char* p, size_t len);
    VirtualObj* Nav_GetUp_4d3930_w5h(VirtualObj* p);
    VirtualObj* Nav_GetDown_4d3a90_w5h(VirtualObj* p);
    void Base_LoseFocus_4d3460_w5h(u8* self);
    void* __RTDynamicCast(void* ptr, s32 vfDelta, void* srcType, void* dstType, s32 isRef);
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static FORCEINLINE VirtualObj* GetParent(void* p) {
    return reinterpret_cast<VirtualObj* (*)(void*)>(VT(p)[0x170 / 8])(p);
}

} // namespace AgW5hHudLtcg

using namespace AgW5hHudLtcg;

// @decomp va=0x140948a80 size=198 status=cleaned symbol=List_AddStringPair_948a80_w5h
extern "C" DECOMP_NOINLINE s32 List_AddStringPair_948a80_w5h(
    u8* self, const char* first, const char* second) {
    u8* vec = self + 0x548;
    s32 idx = List_Add_950310_w5h(vec);
    u8* elem = *reinterpret_cast<u8**>(vec) + static_cast<s64>(idx) * 0x48;
    Str_Set_47fa30_w5h(reinterpret_cast<UtlStr*>(elem), first, first ? strlen(first) + 1 : 0);
    elem = *reinterpret_cast<u8**>(vec) + static_cast<s64>(idx) * 0x48 + 0x20;
    Str_Set_47fa30_w5h(reinterpret_cast<UtlStr*>(elem), second, second ? strlen(second) + 1 : 0);
    return idx;
}

// @decomp va=0x140945370 size=325 status=cleaned symbol=RuiButton__vfunc_187_w5h
extern "C" DECOMP_NOINLINE void RuiButton__vfunc_187_w5h(u8* self) {
    if (!reinterpret_cast<bool (*)(void*)>(VT(self)[0x1F8 / 8])(self)) {
        s32 count = 0;
        VirtualObj* cur = reinterpret_cast<VirtualObj*>(self);
        if (*reinterpret_cast<s32*>(self + 0x18) != 0) {
            do {
                cur = Nav_GetDown_4d3a90_w5h(cur);
                if (!cur) {
                    return;
                }
                if (reinterpret_cast<bool (*)(void*)>(VT(cur)[0x1F8 / 8])(cur) &&
                    reinterpret_cast<bool (*)(void*)>(VT(cur)[0x138 / 8])(cur)) {
                    break;
                }
                ++count;
                if (cur == reinterpret_cast<VirtualObj*>(self)) {
                    return;
                }
            } while (count < 1000);
        } else {
            do {
                cur = Nav_GetUp_4d3930_w5h(cur);
                if (!cur) {
                    return;
                }
                if (reinterpret_cast<bool (*)(void*)>(VT(cur)[0x1F8 / 8])(cur) &&
                    reinterpret_cast<bool (*)(void*)>(VT(cur)[0x138 / 8])(cur)) {
                    break;
                }
                ++count;
                if (cur == reinterpret_cast<VirtualObj*>(self)) {
                    return;
                }
            } while (count < 1000);
        }
        if (cur != reinterpret_cast<VirtualObj*>(self)) {
            reinterpret_cast<void (*)(void*)>(VT(self)[0x5E0 / 8])(self);
            reinterpret_cast<void (*)(void*)>(VT(cur)[0x5D8 / 8])(cur);
        }
        return;
    }
    Base_LoseFocus_4d3460_w5h(self);
    u8* list = static_cast<u8*>(
        __RTDynamicCast(GetParent(self), 0, &g_rttiSrc_w5h, &g_rttiDstC_w5h, 0));
    if (list) {
        *reinterpret_cast<void**>(list + 0x2E8) = self;
        VirtualObj* cb = *reinterpret_cast<VirtualObj**>(list + 0x2F0);
        if (cb) {
            reinterpret_cast<void (*)(void*, void*)>(VT(cb)[0])(cb, self);
        }
    }
    self[0x485] = 1;
}
} // namespace ag_u3
