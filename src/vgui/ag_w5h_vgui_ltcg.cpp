// @decomp-ltcg
// VGUI Menu key-mode notification handler.

#include <stdint.h>
#include <stddef.h>
#include <new>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;

namespace AgW5hVguiLtcg {

struct VirtualObj {
    void** vtbl;
};

struct IKeyValuesSystem {
    void** vtbl;
    void* AllocKeyValuesMemory(s32 size) {
        return reinterpret_cast<void* (*)(IKeyValuesSystem*, s32)>(vtbl[0x08 / 8])(this, size);
    }
    s32 GetSymbolForStringCaseSensitive(s32* pCaseInsensitive, const char* name, bool bCreate) {
        return reinterpret_cast<s32 (*)(IKeyValuesSystem*, s32*, const char*, bool)>(
            vtbl[0x50 / 8])(this, pCaseInsensitive, name, bCreate);
    }
};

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

    FORCEINLINE KeyValues(const char* name) {
        m_iKeyName &= 0xFF000000u;
        reinterpret_cast<u8*>(&m_iKeyName)[3] = 0;
        *reinterpret_cast<u32*>(&m_iDataType) = 0;
        m_pNext = nullptr;
        m_pSub = nullptr;
        m_pChain = nullptr;
        m_sValue = nullptr;
        m_wsValue = nullptr;
        m_pPeer = nullptr;
        extern IKeyValuesSystem g_KeyValuesSystem_w5hv1;
        s32 hash = -1;
        s32 sym = g_KeyValuesSystem_w5hv1.GetSymbolForStringCaseSensitive(&hash, name, true);
        m_iKeyName = (m_iKeyName & 0xFF000000u) | static_cast<u32>(hash & 0x00FFFFFF);
        reinterpret_cast<u8*>(&m_iKeyName)[3] = static_cast<u8>(sym);
        m_iKeyNameCaseSensitive2 = static_cast<int16_t>(sym >> 8);
    }

    FORCEINLINE static void* operator new(size_t sz) {
        extern IKeyValuesSystem g_KeyValuesSystem_w5hv1;
        return g_KeyValuesSystem_w5hv1.AllocKeyValuesMemory(static_cast<s32>(sz));
    }
};

extern "C" {
    extern IKeyValuesSystem g_KeyValuesSystem_w5hv1;
    extern VirtualObj* g_pVGui_w5hv1;
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

} // namespace AgW5hVguiLtcg

using namespace AgW5hVguiLtcg;

// @decomp va=0x140510c10 size=288 status=cleaned symbol=Menu__vfunc_128_w5hv1
extern "C" DECOMP_NOINLINE void Menu__vfunc_128_w5hv1(u8* self) {
    *reinterpret_cast<s32*>(self + 0x35C) = 1;
    void* target = reinterpret_cast<void* (*)(void*)>(VT(self)[0x178 / 8])(self);
    if (!target) {
        return;
    }
    KeyValues* kv = new KeyValues("KeyModeSet");
    VirtualObj* mgr = g_pVGui_w5hv1;
    void** mgrVt = VT(mgr);
    void* vpSelf = reinterpret_cast<void* (*)(void*)>(VT(self)[0])(self);
    void* vpTarget = reinterpret_cast<void* (*)(void*)>(VT(self)[0x178 / 8])(self);
    reinterpret_cast<void (*)(void*, void*, KeyValues*, void*, float)>(mgrVt[0xB8 / 8])(
        mgr, vpTarget, kv, vpSelf, 0.0f);
}
