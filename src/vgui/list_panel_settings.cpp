#include "tier0/platform.h"

namespace
{
struct KeyValues {
    u32 m_iKeyName : 24;
    u32 m_iKeyNameCaseSensitive1 : 8;
    u8 pad0[4];
    char* m_sValue;              // +0x08
    wchar_t* m_wsValue;          // +0x10
    union {
        s32 m_iValue;
        float m_flValue;
        void* m_pValue;
        u8 m_Color[4];
    };                           // +0x18
    u8 pad1[8];                  // +0x20
    s8 m_iDataType;              // +0x28
    u8 m_bHasEscapeSequences;    // +0x29
    u16 m_iKeyNameCaseSensitive2; // +0x2A
    u8 pad2[4];                  // +0x2C
    KeyValues* m_pPeer;          // +0x30
    KeyValues* m_pSub;           // +0x38
    KeyValues* m_pChain;         // +0x40
    u8 pad3[8];                  // +0x48
}; // 0x50

struct PanelListPanelObj {
    u8 pad0[0x2D0];
    s32 m_SelCount;        // +0x2D0
    u8 pad2[0x2C];
    u8 m_bShowScrollBar;   // +0x300
    u8 m_bAllowMouseWheel; // +0x301
    u8 m_bSetChildWidth;   // +0x302
};

struct SectionedListPanelObj {
    u8 pad0[0x27C];
    s32 m_LinePadding;      // +0x27C
    u8 pad1[0xDC];
    s32 m_LineSpacing;      // +0x35C
    u8 pad2[0x20];
    u8 m_bSingleClickEdit;  // +0x380
    u8 pad3[0x03];
    float m_flFontHeight;   // +0x384
};

extern "C" {
    void Panel_ApplySettings_1404CA510(void* self, KeyValues* kv);
    KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
    float KV_GetFloat_140474A20(KeyValues* kv, const char* name, float def);
    s32 V_atoi_1411ADD80(const char* s);
    s32 V_wtoi_1411ADD54(const wchar_t* s);
    extern void* g_pVGuiScheme_14D40B3A8;
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static FORCEINLINE s32 KV_GetInt_Inline(KeyValues* kv, const char* name, s32 defVal) {
    KeyValues* dat = KV_FindKey_1404744E0(kv, name, false);
    if (dat) {
        switch (dat->m_iDataType) {
        case 1:
            return V_atoi_1411ADD80(dat->m_sValue);
        case 3:
            return static_cast<s32>(dat->m_flValue);
        case 5:
            return V_wtoi_1411ADD54(dat->m_wsValue);
        case 7:
            return 0;
        default:
            return dat->m_iValue;
        }
    }
    return defVal;
}
}

// @decomp va=0x1404d7460 size=347 status=cleaned symbol=PanelListPanel__ApplySettings
extern "C" DECOMP_NOINLINE void PanelListPanel__ApplySettings(PanelListPanelObj* self, KeyValues* kv) {
    Panel_ApplySettings_1404CA510(self, kv);
    self->m_bShowScrollBar = KV_GetInt_Inline(kv, "showScrollBar", 1) != 0;
    self->m_bAllowMouseWheel = KV_GetInt_Inline(kv, "allowMouseWheel", 1) != 0;
    self->m_bSetChildWidth = KV_GetInt_Inline(kv, "setChildPanelWidth", 1) != 0;
}

// @decomp va=0x1404e9310 size=375 status=cleaned symbol=SectionedListPanel__ApplySettings
extern "C" DECOMP_NOINLINE void SectionedListPanel__ApplySettings(SectionedListPanelObj* self, KeyValues* kv) {
    Panel_ApplySettings_1404CA510(self, kv);
    s32 ls = KV_GetInt_Inline(kv, "linespacing", 0);
    self->m_LineSpacing = !ls ? 20 : ls;
    if (reinterpret_cast<bool (*)(void*)>(VT(self)[0xD8 / 8])(self)) {
        auto manager = g_pVGuiScheme_14D40B3A8;
        auto table = VT(manager);
        auto panel = VT(self);
        s32 scheme = reinterpret_cast<s32 (*)(void*)>(panel[0xD0 / 8])(self);
        self->m_LineSpacing = reinterpret_cast<s32 (*)(void*, s32, s32)>(
            table[0x78 / 8])(manager, scheme, self->m_LineSpacing);
    }
    self->m_bSingleClickEdit = KV_GetInt_Inline(kv, "single_click_edit", 0) != 0;
    self->m_flFontHeight = KV_GetFloat_140474A20(kv, "fontHeight", 0.0f);
    self->m_LinePadding = static_cast<s32>(KV_GetFloat_140474A20(kv, "linePadding", 0.0f));
}
