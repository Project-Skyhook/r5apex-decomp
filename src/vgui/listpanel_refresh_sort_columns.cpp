#include "tier1/keyvalues_lookup.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct VirtualObj { void** methods; };
struct KeyValues {
    u32 m_iKeyName;
    u32 pad04;
    void* m_sValue;
    void* m_wsValue;
    union {
        s32 m_iValue;
        void* m_pPeer;
    };
    u64 pad20;
    u8 m_iDataType;
    u8 m_bHasEscapeSequences;
    int16_t m_iKeyNameCaseSensitive2;
    u32 pad2C;
    void* m_pSub;
    void* m_pNext;
    void* m_pChain;
    u64 pad48;

    FORCEINLINE KeyValues(const char* name);
    FORCEINLINE static void* operator new(size_t sz);
}; // 0x50

struct IKeyValuesSystem {
    void** vtbl;
    void* AllocKeyValuesMemory(s32 size) {
        return reinterpret_cast<void* (*)(IKeyValuesSystem*, s32)>(vtbl[0x08 / 8])(this, size);
    }
    s32 GetSymbolForStringCaseSensitive(s32& caseInsensitive, const char* name, bool create) {
        return reinterpret_cast<s32 (*)(IKeyValuesSystem*, s32*, const char*, bool)>(
            vtbl[0x50 / 8])(this, &caseInsensitive, name, create);
    }
};

extern "C" IKeyValuesSystem g_KeyValuesSystem_141F105C0;

FORCEINLINE KeyValues::KeyValues(const char* name) {
    m_iKeyName &= 0xFF000000u;
    reinterpret_cast<u8*>(&m_iKeyName)[3] = 0;
    *reinterpret_cast<u32*>(&m_iDataType) = 0;
    m_pNext = nullptr;
    m_pSub = nullptr;
    m_pChain = nullptr;
    m_sValue = nullptr;
    m_wsValue = nullptr;
    m_pPeer = nullptr;
    s32 hash = -1;
    s32 sym = g_KeyValuesSystem_141F105C0.GetSymbolForStringCaseSensitive(hash, name, true);
    auto key = *static_cast<volatile s32*>(&hash);

    m_iKeyName = (m_iKeyName & 0xFF000000u) | static_cast<u32>(key & 0x00FFFFFF);
    reinterpret_cast<u8*>(&m_iKeyName)[3] = static_cast<u8>(sym);
    m_iKeyNameCaseSensitive2 = static_cast<int16_t>(sym >> 8);
}

FORCEINLINE void* KeyValues::operator new(size_t sz) {
    return g_KeyValuesSystem_141F105C0.AllocKeyValuesMemory(static_cast<s32>(sz));
}
}

// @decomp va=0x1404b0310 size=306 status=cleaned subsys=vgui_and_input symbol=ListPanel_RefreshSortColumns
extern "C" DECOMP_NOINLINE void ListPanel_RefreshSortColumns(u8* self) {
    for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x2E8); ++i) {
        u8 colIdx = (*reinterpret_cast<u8**>(self + 0x2D0))[i];
        VirtualObj* col = *reinterpret_cast<VirtualObj**>(
            *reinterpret_cast<u8**>(self + 0x288) + static_cast<u64>(colIdx) * 0x78);
        KeyValues* kv = new KeyValues("SetSortColumn");
        if (kv) {
            KeyValues* k = KeyValueTree::FindKey<KeyValues>(kv, "column", true);
            if (k) {
                k->m_iValue = i;
                k->m_iDataType = 2;
            }
        }
        reinterpret_cast<void (*)(void*, KeyValues*)>(col->methods[0x9D8 / 8])(col, kv);
    }
}
