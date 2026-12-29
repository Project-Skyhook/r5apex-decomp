// VGUI panel and list control methods.

#include <stdint.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;

namespace AgW5eVguiCore {

struct SecItem_vc {
    struct Vtbl {
        void* pad0[67];
        void (*SetColor)(SecItem_vc*, u32);
        void* pad1[4];
        void (*InvalidateLayout)(SecItem_vc*, bool, bool);
        void* pad2[208];
        void (*SetCustomColor)(SecItem_vc*, bool);
    }* vtbl;
};

struct SecSlot_vc {
    SecItem_vc* item;
    s32 prev;
    s32 next;
};

struct SectionedList_vc {
    u8 pad00[0x2B8];
    SecSlot_vc* m_pItems;
    u32 m_nCap;
    u8 pad2C4[0x20];
    s32 m_nLastAlloc;
};

struct DrawingContext_vc {
    void* reserved;
    void* device;
};

struct ContextSource_vc {
    struct Vtbl {
        void* reserved[2];
        DrawingContext_vc* (*GetContext)(ContextSource_vc*);
    }* vtbl;
};

struct Win32Surface_vc {
    u8 panel[0x58];
    ContextSource_vc* contextSource;
};

struct TreeIdItem_vc {
    u8 pad00[0x27C];
    s32 id;
};

struct UtlVecInt_vc {
    s32* m_pMemory;
    s64 m_nAlloc;
    s64 m_nGrow;
    s32 m_nSize;
    u32 pad1C;

    FORCEINLINE void AddToTail(const s32& val);
};

struct TreeSel_vc {
    u8 pad00[0x2F0];
    TreeIdItem_vc** kids;
    u8 pad2F8[0x10];
    s32 count;
};

extern "C" {
    __declspec(dllimport) unsigned long GetNearestColor(void*, unsigned long);
    void UtlVecInt_Ensure_317430_vc(UtlVecInt_vc* vec, s64 count);
    void UtlVecInt_Grow_1e9c50_vc(UtlVecInt_vc* vec, s64 count);
}

inline void UtlVecInt_vc::AddToTail(const s32& val) {
    s32 idx = m_nSize;
    s64 need = static_cast<s64>(idx + 1) - m_nAlloc;
    if (need > 0) {
        UtlVecInt_Grow_1e9c50_vc(this, need);
    }
    ++m_nSize;
    m_pMemory[idx] = val;
}

} // namespace AgW5eVguiCore

using namespace AgW5eVguiCore;

// @decomp va=0x1404ea1c0 size=129 status=cleaned symbol=SectionedListPanel__vfunc_253_vc
extern "C" DECOMP_NOINLINE void SectionedListPanel__vfunc_253_vc(SectionedList_vc* self, s32 index, u32 color) {
    if (static_cast<u32>(index) < self->m_nCap && index <= self->m_nLastAlloc) {
        SecSlot_vc* items = self->m_pItems;
        if (items[index].prev == index && items[index].next != index) {
            return;
        }
        SecItem_vc* item = self->m_pItems[index].item;
        item->vtbl->SetColor(item, color);
        self->m_pItems[index].item->vtbl->SetCustomColor(self->m_pItems[index].item, true);
        self->m_pItems[index].item->vtbl->InvalidateLayout(self->m_pItems[index].item, false, false);
    }
}

// @decomp va=0x140515520 size=55 status=cleaned symbol=CWin32Surface__vfunc_14_vc
extern "C" DECOMP_NOINLINE unsigned long CWin32Surface__vfunc_14_vc(Win32Surface_vc* surface, u8 r, u8 g, u8 b) {
    unsigned long color = static_cast<unsigned long>(
        (static_cast<u8>(r) | (static_cast<unsigned short>(static_cast<u8>(g)) << 8)) |
        (static_cast<unsigned long>(static_cast<u8>(b)) << 16)
    );
    ContextSource_vc* src = surface->contextSource;
    return GetNearestColor(src->vtbl->GetContext(src)->device, color);
}

// @decomp va=0x1405087e0 size=157 status=cleaned symbol=CVGuiTree__vfunc_261_vc
extern "C" DECOMP_NOINLINE void CVGuiTree__vfunc_261_vc(TreeSel_vc* self, UtlVecInt_vc* out) {
    out->m_nSize = 0;
    s64 count = self->count;
    UtlVecInt_Ensure_317430_vc(out, count);
    for (s64 i = 0; i < count; ++i) {
        out->AddToTail(self->kids[i]->id);
    }
}
