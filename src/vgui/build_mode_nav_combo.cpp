// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <string.h>

namespace
{
struct KeyValues;
struct IKeyValuesSystem
{
    void** vtable;
    void* AllocKeyValuesMemory(s32 size)
    {
        typedef void* (*Fn)(IKeyValuesSystem*, s32);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
};

struct ILocalize
{
    void** vtable;
    void ConvertUnicodeToANSI70(const wchar_t* src, char* dst, s32 size)
    {
        typedef void (*Fn)(ILocalize*, const wchar_t*, char*, s32);
        (*(Fn*)((u8*)vtable + 0x70))(this, src, dst, size);
    }
    s32 FindIndex78(const char* token)
    {
        typedef s32 (*Fn)(ILocalize*, const char*);
        return (*(Fn*)((u8*)vtable + 0x78))(this, token);
    }
    const wchar_t* GetValueByIndexA8(s32 idx)
    {
        typedef const wchar_t* (*Fn)(ILocalize*, s32);
        return (*(Fn*)((u8*)vtable + 0xA8))(this, idx);
    }
};

struct VGuiPanel
{
    void** vtable;
    void Invalidate28()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void GetText(u16* buf, s32 bufLen)
    {
        typedef void (*Fn)(VGuiPanel*, u16*, s32);
        (*(Fn*)((u8*)vtable + 0x778))(this, buf, bufLen);
    }
    s32 GetSelectedIndex()
    {
        typedef s32 (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x8C8))(this);
    }
    void OnNavTextChanged(const u16* text)
    {
        typedef void (*Fn)(VGuiPanel*, const u16*);
        (*(Fn*)((u8*)vtable + 0xA08))(this, text);
    }
    void PostMessage1C0(KeyValues* kv)
    {
        typedef void (*Fn)(VGuiPanel*, KeyValues*);
        (*(Fn*)((u8*)vtable + 0x1C0))(this, kv);
    }
    void SetTextW780(const wchar_t* ws)
    {
        typedef void (*Fn)(VGuiPanel*, const wchar_t*);
        (*(Fn*)((u8*)vtable + 0x780))(this, ws);
    }
    void GetTextW788(wchar_t* ws, s32 len)
    {
        typedef void (*Fn)(VGuiPanel*, wchar_t*, s32);
        (*(Fn*)((u8*)vtable + 0x788))(this, ws, len);
    }
    void OnTextChangedAE0()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0xAE0))(this);
    }
};

struct ListMapNode
{
    VGuiPanel* m_pElem; // +0x00
    s32        m_nPrev; // +0x08
    s32        m_nNext; // +0x0C
}; // size 0x10

struct NavListPanel : public VGuiPanel
{
    u8           pad_008[0x290];
    ListMapNode* m_pNodes;    // +0x298
    u32          m_nCapacity; // +0x2A0
    u8           pad_2A4[0x20];
    s32          m_nMaxUsed;  // +0x2C4
};

struct BuildModeNavCombo : public VGuiPanel
{
    u8            pad_008[0x768];
    NavListPanel* m_pList;  // +0x770
    u8            pad_778[0x08];
    u8            m_bDirty; // +0x780
};

extern "C" IKeyValuesSystem g_KVAlloc_141f105c0;
extern "C" ILocalize* g_pLocalize_14d40b388;
extern "C" void* KV_CtorWStr_140472e70(void*, const char*, const char*, const wchar_t*);
}

// @decomp va=0x14049c0e0 symbol=CBuildModeNavCombo_vfunc_321 status=cleaned name=CBuildModeNavCombo::vfunc_321 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CBuildModeNavCombo_vfunc_321(VGuiPanel* self, const wchar_t* text)
{
    unsigned __int64 textValueBits;
    _addcarry_u64(0, reinterpret_cast<unsigned __int64>(text), 0, &textValueBits);
    text = reinterpret_cast<const wchar_t*>(textValueBits);

    if (text[0] == '#')
    {
        char token[255];
        g_pLocalize_14d40b388->ConvertUnicodeToANSI70(text, token, 255);
        unsigned idxBits;
        _addcarry_u32(0, g_pLocalize_14d40b388->FindIndex78(token + 1), 0, &idxBits);
        s32 idx = static_cast<s32>(idxBits);
        text = (idx != -1) ? g_pLocalize_14d40b388->GetValueByIndexA8(idx) : text;
    }
    wchar_t cur[255];
    self->GetTextW788(cur, 254);
    if (wcscmp(cur, text) != 0)
    {
        self->SetTextW780(text);
        void* raw = g_KVAlloc_141f105c0.AllocKeyValuesMemory(0x50);
        KeyValues* kv = raw ? (KeyValues*)KV_CtorWStr_140472e70(raw, "TextChanged", "text", text) : nullptr;
        self->PostMessage1C0(kv);
        self->Invalidate28();
    }
    self->OnTextChangedAE0();
}

// @decomp va=0x14049c5c0 symbol=BuildModeNavCombo_SelectionChanged_14049C5C0 status=cleaned name=CBuildModeNavCombo::SelectionChanged subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildModeNavCombo_SelectionChanged_14049C5C0(BuildModeNavCombo* self)
{
    self->m_bDirty = 1;
    s32 idx = self->m_pList->GetSelectedIndex();
    if (idx >= 0)
    {
        u16 buf[0x100];
        NavListPanel* list = self->m_pList;
        if (static_cast<u32>(idx) < list->m_nCapacity && idx <= list->m_nMaxUsed)
        {
            ListMapNode* node = &PointerOps::ThroughCarry(list->m_pNodes)[idx];
            if (!(node->m_nPrev == idx && node->m_nNext != idx) && node->m_pElem)
            {
                node->m_pElem->GetText(buf, sizeof(buf));
            }
            else
            {
                buf[0] = 0;
            }
        }
        else
        {
            buf[0] = 0;
        }
        self->OnNavTextChanged(buf);
    }
    self->Invalidate28();
}
