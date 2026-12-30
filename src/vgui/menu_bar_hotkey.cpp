#include "tier0/platform.h"

namespace
{
struct MenuBar
{
    void** methods;
    byte pad[0x278];
    void** buttons;
    s64 capacity, growSize;
    int count;
};

struct IKeyValuesSystem {
    void** vtbl;
    void* AllocKeyValuesMemory(s32 size) {
        return reinterpret_cast<void* (*)(IKeyValuesSystem*, s32)>(vtbl[0x08 / 8])(this, size);
    }
    s32 GetSymbolForString(s32* pHash, const char* name, bool bCreate) {
        return reinterpret_cast<s32 (*)(IKeyValuesSystem*, s32*, const char*, bool)>(vtbl[0x50 / 8])(
            this, pHash, name, bCreate);
    }
};

extern "C" {
    extern IKeyValuesSystem g_KeyValuesSystem_141F105C0;
}
struct KeyValues {
    u32 m_iKeyName : 24;
    u32 m_iKeyNameCaseSensitive : 8;
    u32 pad04;
    void* m_sValue;
    void* m_wsValue;
    void* m_pPeer;
    u64 pad20;
    struct TypeInfo { u8 m_iDataType; u8 m_bHasEscapeSequences; s16 m_iKeyNameCaseSensitive2; } info;
    u32 pad2C;
    void* m_pSub;
    void* m_pNext;
    void* m_pChain;
    u64 pad48;

    FORCEINLINE KeyValues(const char* name) {
        m_iKeyName = 0;
        m_iKeyNameCaseSensitive = 0;
        info.m_iDataType = 0;
        info.m_bHasEscapeSequences = 0;
        info.m_iKeyNameCaseSensitive2 = 0;
        m_pNext = nullptr;
        m_pSub = nullptr;
        m_pChain = nullptr;
        m_sValue = nullptr;
        m_wsValue = nullptr;
        m_pPeer = nullptr;
        s32 hash = -1;
        s32 sym = g_KeyValuesSystem_141F105C0.GetSymbolForString(&hash, name, true);
        m_iKeyName = static_cast<u32>(hash);
        m_iKeyNameCaseSensitive = static_cast<u8>(sym);
        info.m_iKeyNameCaseSensitive2 = static_cast<s16>(sym >> 8);
    }

    FORCEINLINE static void* operator new(size_t sz) {
        return g_KeyValuesSystem_141F105C0.AllocKeyValuesMemory(static_cast<s32>(sz));
    }
};
static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}
}

// @decomp va=0x1404baf30 size=347 status=cleaned subsys=vgui_and_input name=MenuBar::OnKeyTyped symbol=MenuBar_OnKeyTyped_1404BAF30
extern "C" DECOMP_NOINLINE void MenuBar_OnKeyTyped_1404BAF30(MenuBar* self, wchar_t ch) {
    if (!ch) {
        return;
    }
    for (s32 i = 0; i < self->count; ++i) {
        void* btn = self->buttons[i];
        if (reinterpret_cast<bool (*)(void*)>(VT(btn)[0x138 / 8])(btn)) {
            void* target = reinterpret_cast<void* (*)(void*, wchar_t)>(VT(btn)[0x2C0 / 8])(btn, ch);
            if (target) {
                KeyValues* kv = new KeyValues("Hotkey");
                reinterpret_cast<void (*)(void*, void*, KeyValues*, float)>(self->methods[0x158 / 8])(
                    self, target, kv, 0.0f);
                return;
            }
        }
    }
}
