// @decomp-ltcg
// HUD progress bar sizing, color helpers, slider control, and keyboard binding events.

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "tier0/platform.h"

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
