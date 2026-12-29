// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
// HUD sound name table lookup routines.

#include <intrin.h>
#include <stdint.h>
#include "tier0/platform.h"

namespace AgW5cHudNames {

struct SoundNameSlot {
    char m_szName[0x10C];
};

struct HudStrBuf {
    char* m_pBuf;     // +0x00
    int64_t m_nCap;   // +0x08
    int64_t m_pad10;  // +0x10
    int64_t m_nLen;   // +0x18
};

struct DialogListItem {
    u8 pad_00[0x20];
    HudStrBuf m_name; // +0x20
    u8 m_bValid;      // +0x40
    u8 pad_41[0x07];
}; // size 0x48

struct DialogListener {
    void** vtbl;
    void Notify(s32 code) {
        using Fn = void (__fastcall*)(DialogListener*, s32);
        reinterpret_cast<Fn>(vtbl[1])(this, code);
    }
};

struct HybridButton {
    u8 pad_00[0x150];
    DialogListener* m_pListeners[2]; // +0x150
    u8 pad_160[0x348];
    s32 m_nSelectedIdx;              // +0x4A8
    u8 pad_4AC[0x9C];
    DialogListItem* m_pItems;        // +0x548
    u8 pad_550[0x10];
    s32 m_nItemCount;                // +0x560
};

extern "C" void StrBuf_Grow(HudStrBuf* buf, int64_t delta);

extern u16 g_nSoundNameCount;
extern SoundNameSlot g_SoundNames[];

static DECOMP_NOINLINE s32 Stub_V_stricmp(const char* a, const char* b) {
    while (*a && *b) {
        u8 ca = static_cast<u8>(*a);
        u8 cb = static_cast<u8>(*b);
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb) return static_cast<s32>(ca) - static_cast<s32>(cb);
        ++a;
        ++b;
    }
    return static_cast<s32>(static_cast<u8>(*a)) - static_cast<s32>(static_cast<u8>(*b));
}

} // namespace AgW5cHudNames

using namespace AgW5cHudNames;

extern "C" __declspec(dllexport) s32 Keep_V_stricmp_hn5c(const char* a, const char* b) {
    return Stub_V_stricmp(a, b);
}

// @decomp va=0x14095b760 size=140 status=cleaned symbol=SoundNameTable_Find
extern "C" DECOMP_NOINLINE bool SoundNameTable_Find(u16* outIdx, const char* name) {
    u16 count = g_nSoundNameCount;
    for (u16 i = 0; i != count; ++i) {
        if (Stub_V_stricmp(name, g_SoundNames[i].m_szName) == 0) {
            *outIdx = i;
            return true;
        }
    }
    *outIdx = 0;
    return false;
}

// @decomp va=0x140948bb0 size=248 status=cleaned symbol=HybridButton_SelectByName
extern "C" DECOMP_NOINLINE void HybridButton_SelectByName(HybridButton* self, const char* name) {
    for (s32 i = 0; i < self->m_nItemCount; ++i) {
        DialogListItem* item = &self->m_pItems[i];
        if (!item->m_bValid)
            continue;
        HudStrBuf* buf = &item->m_name;
        if (buf->m_nLen == 0) {
            buf->m_nLen = 1;
            _ReadWriteBarrier();
            int64_t cap = buf->m_nCap;
            if (cap < 1) {
                StrBuf_Grow(buf, 1 - cap);
                if (buf->m_nCap < 1)
                    buf->m_nLen = buf->m_nCap;
            }
            buf->m_pBuf[0] = '\0';
        }
        if (Stub_V_stricmp(buf->m_pBuf, name) == 0) {
            if (self->m_nSelectedIdx != i) {
                self->m_nSelectedIdx = i;
                for (s32 j = 0; j < 2; ++j) {
                    if (self->m_pListeners[j])
                        self->m_pListeners[j]->Notify(3);
                }
            }
            return;
        }
    }
}
