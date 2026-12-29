// @decomp-ltcg
// Wave 5F VGUI LTCG batch 2: exact byte-for-byte matches (<= 399 B).

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;

namespace AgW5fVguiLtcg2 {

struct Color {
    u8 r, g, b, a;
};

struct VirtualObj {
    void** vtbl;
};

struct TreeNode {
    u16 left;
    u16 right;
};

struct Tree16 {
    bool (*cmp)(const void*, const void*);
    u8* base;
    u8 pad10[0x10];
    u16 root;
    u8 pad22[0x0E];
    u8 flag30;
    u8 pad31;
    u16 len32;
    u32 pad34;
    const char* key38;
};

struct CFontObj {
    u8 pad00[0x10];
    u16 m_Name;
    u16 m_iTall;
    u16 m_iWeight;
    u16 m_iFlags;
    u16 pad18;
    u16 m_iBlur;
};

struct UtlVecPtrVL2 {
    void** m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s32 m_Size;
    FORCEINLINE s32 Find(void* e) const {
        for (s32 i = 0; i < m_Size; ++i) {
            if (m_pMemory[i] == e) {
                return i;
            }
        }
        return -1;
    }
    FORCEINLINE void Remove(s32 elem) {
        s64 num = static_cast<s64>(m_Size - elem - 1);
        if (num > 0) {
            memmove(&m_pMemory[elem], &m_pMemory[elem + 1], static_cast<size_t>(num) * sizeof(void*));
        }
        m_Size--;
    }
    FORCEINLINE void FindAndRemove(void* e) {
        s32 i = Find(e);
        if (i != -1) {
            Remove(i);
        }
    }
};

struct IKeyValuesSystemVL2 {
    void** vtbl;
    void* AllocKeyValuesMemory(s32 size) {
        return reinterpret_cast<void* (*)(IKeyValuesSystemVL2*, s32)>(vtbl[0x08 / 8])(this, size);
    }
    void FreeKeyValuesMemory(void* p) {
        reinterpret_cast<void (*)(IKeyValuesSystemVL2*, void*)>(vtbl[0x10 / 8])(this, p);
    }
    s32 GetSymbolForString(s32* pHash, const char* name, bool bCreate) {
        return reinterpret_cast<s32 (*)(IKeyValuesSystemVL2*, s32*, const char*, bool)>(vtbl[0x50 / 8])(
            this, pHash, name, bCreate);
    }
};

extern "C" {
    IKeyValuesSystemVL2 g_KeyValuesSystem_vl2;
    VirtualObj g_VGuiMsg_vl2;
    VirtualObj* g_pVGuiInput_vl2;
    VirtualObj* g_pVGuiPanel_vl2;
    VirtualObj* g_pVGuiSurface_vl2;
    void* g_pSymTable_vl2;
    void* g_vtable_BuildModeDialog_vl2;
    UtlVecPtrVL2 g_BuildModeDialogs_vl2;

    u16 Hash_472550_vl2(const char*);
    u16 Hash_472500_vl2(const char*);
    bool Sym_Cmp_47ff00_vl2(Tree16*, const s32*, const s32*);
    TreeNode* Sym_Node_481fc0_vl2(Tree16*, u16);
    void SymTable_Init_47fdc0_vl2();
    const char* SymTable_String_33d690_vl2(void* tbl, const u16* sym);
    s32 V_stricmp_466d30_vl2(const char* a, const char* b);
    void Panel_PostActionSignal_4c4fb0_vl2(void* self, void* kv);
    void Base_OnKeyCodePressed_4c76a0_vl2(void* self, s32 code);
    void KeyValues_DeleteThis_473210_vl2(void* kv);
    void Base_Dtor_4a4cd0_vl2(void* self);
    void FreeMem_117fcf0_vl2(void* p, size_t sz);
    void* KeyValues_CtorStr_472dc0_vl2(void* mem, const char* name, const char* key, const char* val);
    void Input_OnCursorMoved_51d3c0_vl2(void* self, s32 x, s32 y);
    bool Input_51d8a0_vl2(void* self, void* target);
    void Bitmap_Load_52a150_vl2(void* self);
}

static FORCEINLINE void KV_Free_vl2(void* kv) {
    if (kv) {
        KeyValues_DeleteThis_473210_vl2(kv);
        g_KeyValuesSystem_vl2.FreeKeyValuesMemory(kv);
    }
}

struct KeyValuesVL2 {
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

    FORCEINLINE KeyValuesVL2(const char* name) {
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
        s32 sym = g_KeyValuesSystem_vl2.GetSymbolForString(&hash, name, true);
        m_iKeyName = (m_iKeyName & 0xFF000000u) | static_cast<u32>(hash & 0x00FFFFFF);
        reinterpret_cast<u8*>(&m_iKeyName)[3] = static_cast<u8>(sym);
        m_iKeyNameCaseSensitive2 = static_cast<int16_t>(sym >> 8);
    }

    FORCEINLINE static void* operator new(size_t sz) {
        return g_KeyValuesSystem_vl2.AllocKeyValuesMemory(static_cast<s32>(sz));
    }
};

struct RadioBtnVL2 {
    u8 pad00[0x320];
    u16 padBits : 6;
    u16 m_bDefault : 1;
    u16 padBits2 : 9;
    u8 pad322[0x06];
    void* m_pCmdKv;
    u8 pad330[0x46];
    u8 m_bHasSel;
    u8 pad377[0x111];
    s32 m_nSubTab;

    FORCEINLINE bool IsDefault() const { return m_bDefault; }
};

extern "C" {
    void FrameSysBtn_4bbbc0_vl2(void* btn);
    void Shared_GetSettings_4acf90_vl2(void* self, void* kv);
    const char* KV_GetString_474ae0_vl2(void* kv, const char* name, const char* def);
    KeyValuesVL2* KV_FindKey_4744e0_vl2(KeyValuesVL2* kv, const char* name, bool create);
    void KV_SetStringVal_474fd0_vl2(KeyValuesVL2* kv, const char* val);
}

static FORCEINLINE void KV_SetInt_vl2(KeyValuesVL2* kv, const char* name, s32 v) {
    KeyValuesVL2* k = KV_FindKey_4744e0_vl2(kv, name, true);
    if (k) {
        k->m_iValue = v;
        k->m_iDataType = 2;
    }
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

static FORCEINLINE u16 Tree16_Find_vl2(Tree16* self, const s32& key) {
    u16 invalid = 0xFFFF;
    u16 cur = self->root;
    while (cur != invalid) {
        const s32* elem = reinterpret_cast<const s32*>(self->base + static_cast<size_t>(cur) * 0x0C + 8);
        if (Sym_Cmp_47ff00_vl2(self, &key, elem)) {
            cur = Sym_Node_481fc0_vl2(self, cur)->left;
        } else if (Sym_Cmp_47ff00_vl2(self, elem, &key)) {
            cur = Sym_Node_481fc0_vl2(self, cur)->right;
        } else {
            break;
        }
    }
    return cur;
}

static FORCEINLINE s32 NormalizeFontFlags_vl2(s32 flags, s32 weight) {
    s32 out = 0;
    if (flags & 0x0001) out |= 0x02;
    if (flags & 0x0002) out |= 0x04;
    if (weight >= 500)  out |= 0x08;
    if (flags & 0x0010) out |= 0x10;
    if (flags & 0x0200) out |= 0x20;
    if (flags & 0x2000) out |= 0x40;
    if (flags & 0x0080) out |= 0x80;
    return out;
}

} // namespace AgW5fVguiLtcg2

using namespace AgW5fVguiLtcg2;

// @decomp va=0x140480190 size=238 status=cleaned symbol=sub_140480190_w5f
extern "C" DECOMP_NOINLINE u16* sub_140480190_w5f(Tree16* self, u16* out, const char* str) {
    if (!str) {
        *out = 0xFFFF;
        return out;
    }
    self->key38 = str;
    if (self->flag30) {
        self->len32 = Hash_472550_vl2(str);
    } else {
        self->len32 = Hash_472500_vl2(str);
    }
    s32 dummy = -1;
    *out = Tree16_Find_vl2(self, dummy);
    self->key38 = nullptr;
    self->len32 = 0;
    return out;
}

// @decomp va=0x1404841c0 size=303 status=cleaned symbol=AnimatingImagePanel__vfunc_134_w5f
extern "C" DECOMP_NOINLINE void AnimatingImagePanel__vfunc_134_w5f(u8* self) {
    s32 frame = *reinterpret_cast<s32*>(self + 0x27C);
    if (frame < 0 || frame >= *reinterpret_cast<s32*>(self + 0x2A0)) {
        return;
    }
    void* img = (*reinterpret_cast<void***>(self + 0x288))[frame];
    if (!img) {
        return;
    }
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32)>(g_pVGuiSurface_vl2->vtbl[0x70 / 8])(
        g_pVGuiSurface_vl2, 255, 255, 255, 255);
    reinterpret_cast<void (*)(void*, s32, s32)>(VT(img)[0x08 / 8])(img, 0, 0);
    if (self[0x2B2]) {
        s32 ow, oh;
        reinterpret_cast<void (*)(void*, s32&, s32&)>(VT(img)[0x18 / 8])(img, ow, oh);
        VirtualObj* ip = g_pVGuiPanel_vl2;
        void** ipv = ip->vtbl;
        u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(self)[0])(self);
        s32 pw, ph;
        reinterpret_cast<void (*)(void*, u64, s32&, s32&)>(ipv[0x60 / 8])(ip, vp, pw, ph);
        reinterpret_cast<void (*)(void*, s32, s32)>(VT(img)[0x20 / 8])(img, pw, ph);
        Color white = { 255, 255, 255, 255 };
        reinterpret_cast<void (*)(void*, Color)>(VT(img)[0x28 / 8])(img, white);
        reinterpret_cast<void (*)(void*)>(VT(img)[0])(img);
        reinterpret_cast<void (*)(void*, s32, s32)>(VT(img)[0x20 / 8])(img, ow, oh);
    } else {
        reinterpret_cast<void (*)(void*)>(VT(img)[0])(img);
    }
}

// @decomp va=0x1405351e0 size=349 status=cleaned symbol=CFont__IsEqualTo_w5f
extern "C" DECOMP_NOINLINE bool CFont__IsEqualTo_w5f(
    CFontObj* self, const char* name, s32 tall, s32 weight, s32 blur, s32 scanlines, s32 flags) {
    (void)scanlines;
    s32 reqFlags = NormalizeFontFlags_vl2(flags, weight);
    s32 myFlags = NormalizeFontFlags_vl2(self->m_iFlags, self->m_iWeight);
    u16 sym = self->m_Name;
    SymTable_Init_47fdc0_vl2();
    const char* myName = SymTable_String_33d690_vl2(g_pSymTable_vl2, &sym);
    return (V_stricmp_466d30_vl2(name, myName) == 0 &&
            self->m_iTall == tall &&
            self->m_iBlur == blur &&
            myFlags == reqFlags);
}

// @decomp va=0x1404ae580 size=330 status=cleaned symbol=ColumnButton__vfunc_110_w5f
extern "C" DECOMP_NOINLINE void ColumnButton__vfunc_110_w5f(u8* self, s32 code) {
    if (!reinterpret_cast<bool (*)(void*)>(VT(self)[0x1F8 / 8])(self)) {
        return;
    }
    if (code == 0x6D) {
        Panel_PostActionSignal_4c4fb0_vl2(self, new KeyValuesVL2("OpenColumnChoiceMenu"));
        return;
    }
    if (!reinterpret_cast<bool (*)(void*, s32)>(VT(self)[0x950 / 8])(self, code)) {
        return;
    }
    if (!reinterpret_cast<bool (*)(void*)>(VT(self)[0x930 / 8])(self)) {
        return;
    }
    reinterpret_cast<void (*)(void*, bool)>(VT(self)[0x8F0 / 8])(self, true);
    reinterpret_cast<void (*)(void*)>(VT(self)[0x28 / 8])(self);
    VirtualObj* inp = g_pVGuiInput_vl2;
    void** inv = inp->vtbl;
    u64 vp = reinterpret_cast<u64 (*)(void*)>(VT(self)[0])(self);
    reinterpret_cast<void (*)(void*, u64)>(inv[0x10 / 8])(inp, vp);
}

// @decomp va=0x14049ea60 size=339 status=cleaned symbol=shared_vfunc_49ea60_w5f
extern "C" DECOMP_NOINLINE void shared_vfunc_49ea60_w5f(u8* self, s32 code) {
    if (code == 0x40) {
        void* helper = reinterpret_cast<void* (*)(void*)>(VT(self)[0x818 / 8])(self);
        void* target = reinterpret_cast<void* (*)(void*)>(VT(helper)[0x20 / 8])(helper);
        if (target &&
            reinterpret_cast<bool (*)(void*, void*)>(g_pVGuiPanel_vl2->vtbl[0xF8 / 8])(g_pVGuiPanel_vl2, target) &&
            reinterpret_cast<bool (*)(void*, void*)>(g_pVGuiPanel_vl2->vtbl[0x278 / 8])(g_pVGuiPanel_vl2, target) &&
            !(self[0x108] & 8)) {
            KeyValuesVL2* kv = new KeyValuesVL2("Hotkey");
            reinterpret_cast<void (*)(void*, void*, KeyValuesVL2*, float)>(VT(self)[0x160 / 8])(
                self, target, kv, 0.0f);
            return;
        }
        Base_OnKeyCodePressed_4c76a0_vl2(self, 0x40);
        return;
    }
    Base_OnKeyCodePressed_4c76a0_vl2(self, code);
}

// @decomp va=0x140490fb0 size=327 status=cleaned symbol=BuildModeDialog__vfunc_37_w5f
extern "C" DECOMP_NOINLINE void* BuildModeDialog__vfunc_37_w5f(u8* self, u32 flags) {
    *reinterpret_cast<void**>(self) = &g_vtable_BuildModeDialog_vl2;
    g_BuildModeDialogs_vl2.FindAndRemove(self);
    u8* sub = *reinterpret_cast<u8**>(self + 0x3F0);
    void* kv = *reinterpret_cast<void**>(sub + 0x20);
    if (kv) {
        KV_Free_vl2(kv);
        sub = *reinterpret_cast<u8**>(self + 0x3F0);
    }
    void* p28 = *reinterpret_cast<void**>(sub + 0x28);
    reinterpret_cast<void (*)(void*)>(VT(p28)[0x798 / 8])(p28);
    KV_Free_vl2(*reinterpret_cast<void**>(self + 0x438));
    KV_Free_vl2(*reinterpret_cast<void**>(self + 0x440));
    Base_Dtor_4a4cd0_vl2(self);
    if (flags & 1) {
        FreeMem_117fcf0_vl2(self, 0x578);
    }
    return self;
}

// @decomp va=0x14051faf0 size=345 status=cleaned symbol=CInputWin32__vfunc_87_w5f
extern "C" DECOMP_NOINLINE bool CInputWin32__vfunc_87_w5f(u8* self, const char* cmd) {
    void* mem = g_KeyValuesSystem_vl2.AllocKeyValuesMemory(0x50);
    void* kv = mem ? KeyValues_CtorStr_472dc0_vl2(mem, "CommandEvent", "command", cmd) : nullptr;
    s32 idx = *reinterpret_cast<s32*>(self + 0x940);
    u8* ctx = (idx == -1) ? (self + 0x368) : (*reinterpret_cast<u8**>(self + 0x948) + static_cast<s64>(idx) * 0x5E0);
    Input_OnCursorMoved_51d3c0_vl2(self, *reinterpret_cast<s32*>(ctx + 0x538), *reinterpret_cast<s32*>(ctx + 0x53C));
    void* target = *reinterpret_cast<void**>(ctx + 0x510);
    reinterpret_cast<void (*)(void*, void*, void*, u64, float)>(g_VGuiMsg_vl2.vtbl[0xB8 / 8])(
        &g_VGuiMsg_vl2, target, kv, 0, 0.0f);
    void* focus = *reinterpret_cast<void**>(ctx + 0x510);
    if (focus) {
        s32 idx2 = *reinterpret_cast<s32*>(self + 0x940);
        u8* ctx2 = (idx2 == -1) ? (self + 0x368) : (*reinterpret_cast<u8**>(self + 0x948) + static_cast<s64>(idx2) * 0x5E0);
        void* cap = *reinterpret_cast<void**>(ctx2 + 0x530);
        if (cap && !reinterpret_cast<bool (*)(void*, void*)>(VT(focus)[0x180 / 8])(focus, cap)) {
            goto done;
        }
        if (!Input_51d8a0_vl2(self, focus)) {
            goto done;
        }
    }
    reinterpret_cast<void (*)(void*, void*)>(g_pVGuiPanel_vl2->vtbl[0x2A0 / 8])(
        g_pVGuiPanel_vl2, *reinterpret_cast<void**>(ctx + 0x510));
done:
    reinterpret_cast<void (*)(void*)>(g_VGuiMsg_vl2.vtbl[0xC0 / 8])(&g_VGuiMsg_vl2);
    return true;
}

// @decomp va=0x14052a000 size=326 status=cleaned symbol=Bitmap__vfunc_12_w5f
extern "C" DECOMP_NOINLINE void Bitmap__vfunc_12_w5f(u8* self, float dx, float dy) {
    if (!self[0x0D]) {
        return;
    }
    if (*reinterpret_cast<s32*>(self + 0x08) == -1) {
        *reinterpret_cast<s32*>(self + 0x08) = reinterpret_cast<s32 (*)(void*, bool)>(
            g_pVGuiSurface_vl2->vtbl[0x1A0 / 8])(g_pVGuiSurface_vl2, false);
    }
    if (!self[0x0C]) {
        Bitmap_Load_52a150_vl2(self);
    }
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32)>(g_pVGuiSurface_vl2->vtbl[0x70 / 8])(
        g_pVGuiSurface_vl2, self[0x20], self[0x21], self[0x22], self[0x23]);
    reinterpret_cast<void (*)(void*, s32)>(g_pVGuiSurface_vl2->vtbl[0x158 / 8])(
        g_pVGuiSurface_vl2, *reinterpret_cast<s32*>(self + 0x08));
    s32 w = *reinterpret_cast<s32*>(self + 0x28);
    if (!w) {
        reinterpret_cast<void (*)(void*, s32*, s32*)>(VT(self)[0x18 / 8])(
            self, reinterpret_cast<s32*>(self + 0x28), reinterpret_cast<s32*>(self + 0x2C));
        w = *reinterpret_cast<s32*>(self + 0x28);
    }
    float c = 1.0f;
    float s = 0.0f;
    switch (*reinterpret_cast<s32*>(self + 0x38)) {
    case 1:  c = 0.0f;  s = -1.0f; break;
    case 2:  c = 0.0f;  s = 1.0f;  break;
    case 3:  c = -1.0f; s = 0.0f;  break;
    }
    s32 x0 = *reinterpret_cast<s32*>(self + 0x18);
    s32 y0 = *reinterpret_cast<s32*>(self + 0x1C);
    s32 x1 = x0 + w;
    s32 y1 = y0 + *reinterpret_cast<s32*>(self + 0x2C);
    float rx = c * dx - s * dy;
    float ry = s * dx + c * dy;
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32, float, float)>(
        g_pVGuiSurface_vl2->vtbl[0x170 / 8])(g_pVGuiSurface_vl2, x0, y0, x1, y1, rx, ry);
}

// @decomp va=0x1404bae00 size=297 status=cleaned symbol=MenuBar__vfunc_129_w5f
extern "C" DECOMP_NOINLINE void MenuBar__vfunc_129_w5f(u8* self, s32 code) {
    switch (code) {
    case 0x59:
        for (s32 i = 1; i < *reinterpret_cast<s32*>(self + 0x298); ++i) {
            void* btn = (*reinterpret_cast<void***>(self + 0x280))[i];
            if (reinterpret_cast<bool (*)(void*)>(VT(btn)[0x8D8 / 8])(btn)) {
                FrameSysBtn_4bbbc0_vl2((*reinterpret_cast<void***>(self + 0x280))[i]);
                FrameSysBtn_4bbbc0_vl2((*reinterpret_cast<void***>(self + 0x280))[i - 1]);
                break;
            }
        }
        break;
    case 0x5B:
        for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x298) - 1; ++i) {
            void* btn = (*reinterpret_cast<void***>(self + 0x280))[i];
            if (reinterpret_cast<bool (*)(void*)>(VT(btn)[0x8D8 / 8])(btn)) {
                FrameSysBtn_4bbbc0_vl2((*reinterpret_cast<void***>(self + 0x280))[i]);
                FrameSysBtn_4bbbc0_vl2((*reinterpret_cast<void***>(self + 0x280))[i + 1]);
                break;
            }
        }
        break;
    }
}

// @decomp va=0x1404d9730 size=288 status=cleaned symbol=RadioButton__vfunc_96_w5f
extern "C" DECOMP_NOINLINE void RadioButton__vfunc_96_w5f(u8* self, KeyValuesVL2* out) {
    Shared_GetSettings_4acf90_vl2(self, out);
    void* cmdKv = *reinterpret_cast<void**>(self + 0x328);
    if (cmdKv) {
        const char* cmd = KV_GetString_474ae0_vl2(cmdKv, "command", "");
        KeyValuesVL2* k = KV_FindKey_4744e0_vl2(out, "command", true);
        if (k) {
            KV_SetStringVal_474fd0_vl2(k, cmd);
        }
    }
    KV_SetInt_vl2(out, "default", reinterpret_cast<RadioBtnVL2*>(self)->IsDefault());
    if (self[0x376]) {
        KV_SetInt_vl2(out, "selected", reinterpret_cast<bool (*)(void*)>(VT(self)[0x8F8 / 8])(self));
    }
    KV_SetInt_vl2(out, "SubTabPosition", *reinterpret_cast<s32*>(self + 0x488));
    KV_SetInt_vl2(out, "TabPosition", reinterpret_cast<s32 (*)(void*)>(VT(self)[0xA20 / 8])(self));
}
