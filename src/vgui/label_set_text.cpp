#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct KeyValues
{
    u32        m_iKeyName;    // +0x00
    u8         pad_04[0x14];
    union
    {
        s32    m_iValue;
        void*  m_pValue;
        char*  m_sValue;
    };                        // +0x18
    u8         pad_20[0x08];
    u8         m_iDataType;   // +0x28
    u8         pad_29[0x07];
    KeyValues* m_pPeer;       // +0x30
    KeyValues* m_pSub;        // +0x38
    u8         pad_40[0x10];
}; // size 0x50

struct ILocalize
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual const wchar_t* Find(const char* token); // +0x58 (slot 11)
};

struct PanelBase
{
    void** vtable;
    void OnThink()
    {
        typedef void (*Fn)(PanelBase*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void InvalidateLayout(bool bNow, bool bReloadScheme)
    {
        typedef void (*Fn)(PanelBase*, bool, bool);
        (*(Fn*)((u8*)vtable + 0x240))(this, bNow, bReloadScheme);
    }
};

struct LabelPanel : PanelBase
{
    u8    pad_008[0x280];
    void* m_pDialogVars; // +0x288
    u8    pad_290[0x69];
    u8    m_bFlag2F9;    // +0x2F9
    u8    m_bFlag2FA;    // +0x2FA
    u8    m_bFlag2FB;    // +0x2FB
    u8    m_bFlag2FC;    // +0x2FC
};

extern "C"
{
    extern ILocalize*       g_pLocalize_14D40B388;
    KeyValues*  KeyValues_FindKey_1404744E0(KeyValues* self, const char* keyName, bool bCreate);
    const char* KeyValues_GetString_140474AE0(KeyValues* self, const char* keyName, const char* defaultVal);
    const wchar_t* KeyValues_GetWString_140474C80(KeyValues* self, const char* keyName, const wchar_t* defaultVal);
    void        Label_SetTextW_1404AB7F0(LabelPanel* self, const wchar_t* text, bool bKeepVars);
    void Hud_SetDialogVar_1404FEE10(void*, const char*, const char**, s32);
}
}

// @decomp va=0x1404ac540 symbol=Label_OnSetText status=cleaned name=vgui::Label::OnSetText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_OnSetText(LabelPanel* __restrict self, KeyValues* __restrict params)
{
    KeyValues* key = KeyValues_FindKey_1404744E0(params, "text", false);
    if (!key)
        return;

    if (key->m_iDataType == 1)
    {
        const char* str = KeyValues_GetString_140474AE0(key, nullptr, "");
        Hud_SetDialogVar_1404FEE10(self->m_pDialogVars, str, nullptr, 0);
        void** vtInput = self->vtable;
        u64 vtBits;
        _addcarry_u64(0, reinterpret_cast<u64>(vtInput), 0, &vtBits);
        decltype(vtInput) vt = reinterpret_cast<decltype(vtInput)>(vtBits);
        u16 len;
        if (str[0] == '#')
        {
            const wchar_t* loc = g_pLocalize_14D40B388->Find(str);
            typedef u16 (*SetWFn)(PanelBase*, const wchar_t*);
            len = (*(SetWFn*)((u8*)vt + 0x880))(self, loc);
        }
        else
        {
            typedef u16 (*SetCFn)(PanelBase*, const char*);
            len = (*(SetCFn*)((u8*)vt + 0x888))(self, str);
        }
        typedef void (*SetLenFn)(PanelBase*, u16);
        (*(SetLenFn*)((u8*)vt + 0x800))(self, len);
        self->m_bFlag2FA = self->m_bFlag2F9;
        self->m_bFlag2FC = self->m_bFlag2FB;
        self->InvalidateLayout(false, false);
        self->OnThink();
    }
    else if (key->m_iDataType == 5)
    {
        const wchar_t* wstrInput = KeyValues_GetWString_140474C80(key, nullptr, L"");
        u64 wstrBits;
        wstrBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(wstrInput)));
        const wchar_t* wstr = reinterpret_cast<const wchar_t*>(wstrBits);
        Label_SetTextW_1404AB7F0(self, wstr, false);
    }
}
