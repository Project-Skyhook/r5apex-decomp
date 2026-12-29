// @decomp-ltcg
// VGUI controls, menu color propagation, list panel item flags, and message dispatch.

#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;

namespace AgW5gVguiLtcg {

struct Color {
    u8 r, g, b, a;
};

struct VirtualObj {
    void** vtbl;
};

struct IKeyValuesSystem {
    void** vtbl;
    void FreeKeyValuesMemory(void* p) {
        reinterpret_cast<void (*)(IKeyValuesSystem*, void*)>(vtbl[0x10 / 8])(this, p);
    }
};

struct ListSlot {
    u8* data;
    s32 prev;
    s32 next;
}; // 0x10

struct KeyValues {
    u8 pad00[0x18];
    s32 m_iValue;
    u8 pad1C[0x0C];
    u8 m_iDataType;
};

struct MsgEntry {
    u8 pad00[0x08];
    void* fn;
    s32 msg;
    s32 sub;
}; // 0x18

struct MsgMap {
    u8 pad00[0x28];
    MsgMap* base;
    u8 pad30[0x20];
    MsgEntry* entries;
    u8 pad58[0x10];
    s32 count;
};

extern "C" {
    extern void* g_convarUnset_w5g;
    extern void* g_pSymTable_w5g;
    extern VirtualObj* g_pVGuiPanel_w5g;
    extern IKeyValuesSystem g_KeyValuesSystem_w5g;

    u8* Find_4bf040_impl_w5g(s32 id);
    void SymTable_Init_47fdc0_w5g();
    const char* SymTable_String_33d690_w5g(void* tbl, const u16* sym);
    KeyValues* KeyValues_FindKey_4744e0_w5g(void* kv, const char* name, bool bCreate);
    void KeyValues_Dtor_473210_w5g(void* kv);
    void RichText_Grow_1e9c50_w5g(void* vec);
    void* Panel_FindHandler_4c5f10_w5g(u8* self, void* fn);
}

static DECOMP_NOINLINE u8* Find_4bf040_w5g(void* /*self*/, s32 id) {
    return Find_4bf040_impl_w5g(id);
}

extern "C" __declspec(dllexport) void _keep_ag_w5g_vgui_ltcg() {
    Find_4bf040_w5g(nullptr, 0);
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static FORCEINLINE bool IsValidIdx_w5g(u8* self, s32 idx, u32 maxOff, u32 highOff, u32 memOff) {
    if (static_cast<u32>(idx) >= *reinterpret_cast<u32*>(self + maxOff) ||
        idx > *reinterpret_cast<s32*>(self + highOff)) {
        return false;
    }
    ListSlot* mem = *reinterpret_cast<ListSlot**>(self + memOff);
    return mem[idx].prev != idx || mem[idx].next == idx;
}

} // namespace AgW5gVguiLtcg

using namespace AgW5gVguiLtcg;

// @decomp va=0x14049e0b0 size=72 status=cleaned symbol=CvarToggleCheckButton__vfunc_325_w5g
extern "C" DECOMP_NOINLINE void CvarToggleCheckButton__vfunc_325_w5g(u8* self) {
    if (*reinterpret_cast<void**>(self + 0x498) != &g_convarUnset_w5g) {
        bool selected = reinterpret_cast<bool (*)(void*)>(VT(self)[0x8F8 / 8])(self);
        self[0x4A8] = selected;
        VirtualObj* cv = *reinterpret_cast<VirtualObj**>(self + 0x498);
        reinterpret_cast<void (*)(void*, s32)>(VT(cv)[0x08 / 8])(cv, selected ? 1 : 0);
    }
}

// @decomp va=0x1404b5420 size=96 status=cleaned symbol=ListPanel__vfunc_279_w5g
extern "C" DECOMP_NOINLINE void ListPanel__vfunc_279_w5g(u8* self, s32 idx, bool disabled) {
    if (!IsValidIdx_w5g(self, idx, 0x300, 0x324, 0x2F8)) {
        return;
    }
    ListSlot* mem = *reinterpret_cast<ListSlot**>(self + 0x2F8);
    void* kv = *reinterpret_cast<void**>(mem[idx].data);
    KeyValues* key = KeyValues_FindKey_4744e0_w5g(kv, "disabled", true);
    if (key) {
        key->m_iValue = disabled ? 1 : 0;
        key->m_iDataType = 2;
    }
}

// @decomp va=0x1404c4fb0 size=162 status=cleaned symbol=Panel_PostActionSignal_4c4fb0_w5g
extern "C" DECOMP_NOINLINE void Panel_PostActionSignal_4c4fb0_w5g(u8* self, void* kv) {
    if (reinterpret_cast<void* (*)(void*)>(VT(self)[0x178 / 8])(self)) {
        VirtualObj* mgr = g_pVGuiPanel_w5g;
        void** mgrVt = VT(mgr);
        void* vp = reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self);
        void* target = reinterpret_cast<void* (*)(void*)>(VT(self)[0x178 / 8])(self);
        reinterpret_cast<void (*)(void*, void*, void*, void*)>(mgrVt[0x1F0 / 8])(
            mgr, target, kv, vp);
    }
    if (kv) {
        KeyValues_Dtor_473210_w5g(kv);
        g_KeyValuesSystem_w5g.FreeKeyValuesMemory(kv);
    }
}

// @decomp va=0x1404c6040 size=170 status=cleaned symbol=Panel_FindHandler_4c6040_w5g
extern "C" DECOMP_NOINLINE void* Panel_FindHandler_4c6040_w5g(u8* self, s32 msg, s32 sub) {
    MsgMap* map = reinterpret_cast<MsgMap* (*)(void*)>(VT(self)[0x120 / 8])(self);
    while (map) {
        s32 count = map->count;
        for (s32 i = 0; i < count; ++i) {
            MsgEntry* e = &map->entries[i];
            if (e->msg == msg && e->sub == sub) {
                void* res = Panel_FindHandler_4c5f10_w5g(self, e->fn);
                if (res) {
                    return res;
                }
            }
        }
        map = map->base;
    }
    return nullptr;
}

// @decomp va=0x1404c6160 size=73 status=cleaned symbol=shared_vfunc_4c6160_w5g
extern "C" DECOMP_NOINLINE const char* shared_vfunc_4c6160_w5g(u8* self) {
    s32 id = reinterpret_cast<s32 (*)(void*)>(VT(self)[0x3C0 / 8])(self);
    u8* entry = Find_4bf040_w5g(self, id);
    if (entry) {
        u16 sym = *reinterpret_cast<u16*>(entry + 4);
        SymTable_Init_47fdc0_w5g();
        return SymTable_String_33d690_w5g(g_pSymTable_w5g, &sym);
    }
    return "";
}

// @decomp va=0x1404c61b0 size=66 status=cleaned symbol=shared_vfunc_4c61b0_w5g
extern "C" DECOMP_NOINLINE const char* shared_vfunc_4c61b0_w5g(u8* self) {
    s32 id = reinterpret_cast<s32 (*)(void*)>(VT(self)[0x3C0 / 8])(self);
    u8* entry = Find_4bf040_w5g(self, id);
    if (entry) {
        u16 sym = *reinterpret_cast<u16*>(entry + 6);
        SymTable_Init_47fdc0_w5g();
        return SymTable_String_33d690_w5g(g_pSymTable_w5g, &sym);
    }
    return nullptr;
}

// @decomp va=0x1404df790 size=102 status=cleaned symbol=RichTextCommon__vfunc_299_w5g
extern "C" DECOMP_NOINLINE void RichTextCommon__vfunc_299_w5g(u8* self) {
    u8* vec = self + 0x2B0;
    *reinterpret_cast<s32*>(self + 0x2C8) = 0;
    s32 sz = *reinterpret_cast<s32*>(vec + 0x18);
    s64 need = static_cast<s64>(sz + 1) - *reinterpret_cast<s64*>(vec + 8);
    if (need > 0) {
        RichText_Grow_1e9c50_w5g(vec);
    }
    *reinterpret_cast<s32*>(vec + 0x18) += 1;
    s32* data = *reinterpret_cast<s32**>(vec);
    data[0] = 999999;
    *reinterpret_cast<s32*>(self + 0x2F4) = 0;
    self[0x2F0] = 1;
}

// @decomp va=0x140510370 size=113 status=cleaned symbol=Menu__vfunc_66_w5g
extern "C" DECOMP_NOINLINE void Menu__vfunc_66_w5g(u8* self, Color col) {
    *reinterpret_cast<Color*>(self + 0xE4) = col;
    s32 i = *reinterpret_cast<s32*>(self + 0x2B0);
    while (i != -1) {
        ListSlot* mem = *reinterpret_cast<ListSlot**>(self + 0x298);
        VirtualObj* sub = *reinterpret_cast<VirtualObj**>(mem[i].data + 0x470);
        if (sub) {
            reinterpret_cast<void (*)(void*, Color)>(VT(sub)[0x210 / 8])(sub, col);
        }
        i = (*reinterpret_cast<ListSlot**>(self + 0x298))[i].next;
    }
}

// @decomp va=0x1405103f0 size=113 status=cleaned symbol=Menu__vfunc_67_w5g
extern "C" DECOMP_NOINLINE void Menu__vfunc_67_w5g(u8* self, Color col) {
    *reinterpret_cast<Color*>(self + 0xE0) = col;
    s32 i = *reinterpret_cast<s32*>(self + 0x2B0);
    while (i != -1) {
        ListSlot* mem = *reinterpret_cast<ListSlot**>(self + 0x298);
        VirtualObj* sub = *reinterpret_cast<VirtualObj**>(mem[i].data + 0x470);
        if (sub) {
            reinterpret_cast<void (*)(void*, Color)>(VT(sub)[0x218 / 8])(sub, col);
        }
        i = (*reinterpret_cast<ListSlot**>(self + 0x298))[i].next;
    }
}
