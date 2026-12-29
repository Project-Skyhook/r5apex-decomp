// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Server LTCG helpers: name lookups, entity KeyValues color parsing, and vehicle teardown.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW2EStricmpLtcgPromoted {

struct NameItem {
    const char* m_pszName;
    u64 pad08;
};

struct NameArray {
    u8 pad00[0x20];
    u32 m_nCount;
    u32 pad24;
    NameItem* m_pItems;
};

struct CGlobalVarsBase {
    u8 pad00[0x78];
    u8* pEdicts;
};

extern "C" {
extern CGlobalVarsBase* gpGlobals_14D4EC368;

bool __fastcall sub_14033d9c0(void* obj);
s32 __fastcall sub_14033dd60(void* obj);
s32* __fastcall sub_14033dd80(void* obj, s32 idx);
void __fastcall __ext_ParseColor_14047d7f0(s32 outRGBA[4], const char* str);
bool __fastcall BaseKeyValue_140B5B2E0(void* self, const char* key, const char* val);
bool __fastcall shared_vfunc_deffc0(void* self, const char* key, const char* val);
void __fastcall shared_vfunc_cc5200(void* self);
void __fastcall __ext_sub_140e5bd80(void** ppEnt);
}

static DECOMP_NOINLINE s32 StrCmpI_Stub(const char* s1, const char* s2) {
    while (true) {
        u32 c1 = static_cast<u8>(*s1);
        u32 c2 = static_cast<u8>(*s2);
        if (c1 != c2) {
            if (c2 == 0)
                return static_cast<s32>(c1 - c2);
            u32 l1 = (c1 - 0x41u <= 0x19u) ? (c1 + 0x20u) : c1;
            u32 l2 = (c2 - 0x41u <= 0x19u) ? (c2 + 0x20u) : c2;
            if (l1 != l2)
                return static_cast<s32>(l1 - l2);
        } else if (c1 == 0) {
            return 0;
        }
        ++s1;
        ++s2;
    }
}

static DECOMP_NOINLINE void ParseColor_14047d7f0(s32 outRGBA[4], s32 unused2, const char* str) {
    (void)unused2;
    __ext_ParseColor_14047d7f0(outRGBA, str);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_ParseColor_w2e(s32 outRGBA[4], s32 u2, const char* s) {
    ParseColor_14047d7f0(outRGBA, u2, s);
}

static DECOMP_NOINLINE void sub_140e5bd80(void* unused, void** ppEnt) {
    (void)unused;
    __ext_sub_140e5bd80(ppEnt);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void __keep_e5bd80_w2e(void* u, void** p) {
    sub_140e5bd80(u, p);
}

static __forceinline void MarkDirty(u8* ent) {
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1) {
        _InterlockedOr16(
            reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->pEdicts + static_cast<s64>(idx) * 2 + 0x40),
            0x200);
    }
}

// @decomp va=0x140e3eaf0 size=35 status=cleaned symbol=CPlayerVehicle_vfunc_40
extern "C" DECOMP_NOINLINE void CPlayerVehicle_vfunc_40(void* self) {
    shared_vfunc_cc5200(self);
    void* p = self;
    sub_140e5bd80(self, &p);
}

// @decomp va=0x140d07310 size=123 status=cleaned symbol=sub_140d07310
extern "C" DECOMP_NOINLINE NameItem* sub_140d07310(NameArray* self, const char* name) {
    for (u32 i = 0; i < self->m_nCount; ++i) {
        NameItem* item = &self->m_pItems[i];
        const char* a = item->m_pszName ? item->m_pszName : "";
        if (StrCmpI_Stub(a, name) == 0)
            return item;
    }
    return nullptr;
}

// @decomp va=0x140cc6dd0 size=146 status=cleaned symbol=sub_140cc6dd0
extern "C" DECOMP_NOINLINE s32 sub_140cc6dd0(void* unused, void* obj, const char* name) {
    (void)unused;
    if (!obj)
        return 0;
    if (!sub_14033d9c0(obj))
        return 0;
    for (s32 i = 0; i < sub_14033dd60(obj); ++i) {
        s32* entry = sub_14033dd80(obj, i);
        const char* s = reinterpret_cast<const char*>(entry) + *entry;
        if (StrCmpI_Stub(s, name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x140c320a0 size=263 status=cleaned symbol=CSpriteOriented_vfunc_27
extern "C" DECOMP_NOINLINE bool CSpriteOriented_vfunc_27(u8* self, const char* key, const char* val) {
    if (StrCmpI_Stub(key, "rendercolorFriendly") == 0) {
        s32 rgba[4];
        ParseColor_14047d7f0(rgba, 0, val);
        u8 r = static_cast<u8>(rgba[0]);
        if (self[0xb24] != r) {
            MarkDirty(self);
            self[0xb24] = static_cast<u8>(rgba[0]);
        }
        u8 g = static_cast<u8>(rgba[1]);
        if (self[0xb25] != g) {
            MarkDirty(self);
            self[0xb25] = static_cast<u8>(rgba[1]);
        }
        u8 b = static_cast<u8>(rgba[2]);
        if (self[0xb26] != b) {
            MarkDirty(self);
            self[0xb26] = static_cast<u8>(rgba[2]);
        }
        return true;
    }
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140dfb5c0 size=311 status=cleaned symbol=CScriptProp_vfunc_27
extern "C" DECOMP_NOINLINE bool CScriptProp_vfunc_27(u8* self, const char* key, const char* val) {
    if (StrCmpI_Stub(key, "rendercolorfriendly") == 0) {
        s32 rgba[4];
        ParseColor_14047d7f0(rgba, 0, val);
        u8 r = static_cast<u8>(rgba[0]);
        if (self[0x1391] != r) {
            MarkDirty(self);
            self[0x1391] = static_cast<u8>(rgba[0]);
        }
        u8 g = static_cast<u8>(rgba[1]);
        if (self[0x1392] != g) {
            MarkDirty(self);
            self[0x1392] = static_cast<u8>(rgba[1]);
        }
        u8 b = static_cast<u8>(rgba[2]);
        if (self[0x1393] != b) {
            MarkDirty(self);
            self[0x1393] = static_cast<u8>(rgba[2]);
        }
        if (self[0x1390] != 1) {
            MarkDirty(self);
            self[0x1390] = 1;
        }
        return true;
    }
    return shared_vfunc_deffc0(self, key, val);
}

} // namespace AgW2EStricmpLtcgPromoted
