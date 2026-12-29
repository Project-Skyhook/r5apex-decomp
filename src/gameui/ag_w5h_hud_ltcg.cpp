// @decomp-ltcg
// HUD string-pair list entry insertion and RuiButton focus navigation.

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "tier0/platform.h"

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
