// CWin32Surface font character metrics lookup (non-LTCG).

#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef int16_t s16;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;

namespace AgW5fVguiWin32Surf {

struct VirtualObj {
    void** vtbl;
};

struct FontRange {
    s32 low;
    s32 high;
    VirtualObj* pFont;
}; // 0x10

struct FontInfo {
    FontRange* m_pRanges;
    uint8_t pad08[0x10];
    s32 m_nRanges;       // +0x18
    uint32_t pad1C;
    s32 m_nDefault;      // +0x20
    uint8_t pad24[0x0C];
}; // 0x30

extern "C" FontInfo* g_pFonts_w5f;

struct IKeyValuesSystemWS {
    void** vtbl;
    void* AllocKeyValuesMemory(s32 sz) {
        return reinterpret_cast<void* (*)(void*, s32)>(vtbl[0x08 / 8])(this, sz);
    }
    s32 GetSymbolForString(s32* p, const char* s, bool b) {
        return reinterpret_cast<s32 (*)(void*, s32*, const char*, bool)>(vtbl[0x50 / 8])(this, p, s, b);
    }
};

extern "C" {
    IKeyValuesSystemWS g_KeyValuesSystem_ws;
    void* g_pFileSystem_ws;
    void V_strncpy_11bd6d0_ws(char* dst, const char* src, size_t maxLen);
    bool KV_LoadFromFile_473670_ws(void* kv, void* fs, const char* fileName, const char* pathName, void* extra);
}

struct KeyValuesWS {
    u32 m_iKeyName;
    u32 pad04;
    void* m_sValue;
    void* m_wsValue;
    void* m_pPeer;
    u64 pad20;
    u8 m_iDataType;
    u8 m_bHasEscapeSequences;
    s16 m_iKeyNameCaseSensitive2;
    u32 pad2C;
    void* m_pSub;
    void* m_pNext;
    void* m_pChain;
    u64 pad48;

    FORCEINLINE KeyValuesWS(const char* name) {
        m_iKeyName &= 0xFF000000u;
        reinterpret_cast<u8*>(&m_iKeyName)[3] = 0;
        *reinterpret_cast<u32*>(&m_iDataType) = 0;
        m_pNext = nullptr;
        m_pSub = nullptr;
        m_pChain = nullptr;
        m_sValue = nullptr;
        m_wsValue = nullptr;
        m_pPeer = nullptr;
        s32 h = -1;
        s32 sym = g_KeyValuesSystem_ws.GetSymbolForString(&h, name, true);
        m_iKeyName = (m_iKeyName & 0xFF000000u) | static_cast<u32>(h & 0x00FFFFFF);
        reinterpret_cast<u8*>(&m_iKeyName)[3] = static_cast<u8>(sym);
        m_iKeyNameCaseSensitive2 = static_cast<s16>(sym >> 8);
    }

    FORCEINLINE static void* operator new(size_t sz) {
        return g_KeyValuesSystem_ws.AllocKeyValuesMemory(static_cast<s32>(sz));
    }
};

} // namespace AgW5fVguiWin32Surf

using namespace AgW5fVguiWin32Surf;

// @decomp va=0x1405186f0 size=156 status=cleaned symbol=CWin32Surface__vfunc_91_w5f
extern "C" DECOMP_NOINLINE void CWin32Surface__vfunc_91_w5f(void*, s32 font, s32 ch, s32* a, s32* b, s32* c) {
    FontInfo* info = &g_pFonts_w5f[font];
    for (s32 i = 0; i < info->m_nRanges; ++i) {
        if (ch >= info->m_pRanges[i].low && ch <= info->m_pRanges[i].high) {
            VirtualObj* sub = info->m_pRanges[i].pFont;
            if (sub) {
                reinterpret_cast<void (*)(VirtualObj*, s32, s32*, s32*, s32*)>(sub->vtbl[0x28 / 8])(sub, ch, a, b, c);
                return;
            }
            break;
        }
    }
    *c = 0;
    *a = 0;
    *b = g_pFonts_w5f[font].m_nDefault;
}

// @decomp va=0x1405127a0 size=296 status=cleaned symbol=CSystem__SetUserConfigFile_w5f
extern "C" DECOMP_NOINLINE void CSystem__SetUserConfigFile_w5f(u8* self, const char* fileName, const char* pathName) {
    if (!*reinterpret_cast<void**>(self + 0x38)) {
        *reinterpret_cast<void**>(self + 0x38) = new KeyValuesWS("UserConfigData");
    }
    V_strncpy_11bd6d0_ws(reinterpret_cast<char*>(self + 0x40), fileName, 259);
    V_strncpy_11bd6d0_ws(reinterpret_cast<char*>(self + 0x144), pathName, 259);
    (*reinterpret_cast<KeyValuesWS**>(self + 0x38))->m_bHasEscapeSequences = 1;
    KV_LoadFromFile_473670_ws(
        *reinterpret_cast<void**>(self + 0x38),
        g_pFileSystem_ws ? reinterpret_cast<u8*>(g_pFileSystem_ws) + 8 : nullptr,
        reinterpret_cast<const char*>(self + 0x40),
        reinterpret_cast<const char*>(self + 0x144),
        nullptr);
}
