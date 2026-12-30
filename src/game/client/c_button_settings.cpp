#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    u8          m_pad00[0x08];
    const char* m_pszValue8;    // +0x08
    const char* m_pszValue10;   // +0x10
    s32         m_iValue18;     // +0x18
    u8          m_pad1C[0x0C];
    char        m_iDataType28;  // +0x28
};

struct ButtonPanelVtbl
{
    void* m_pad00[0x8F8 / 8];
    bool  (*IsSelected)(void* self); // +0x8F8
};

struct ButtonPanel
{
    ButtonPanelVtbl* vtbl;
    u8            m_pad08[0x316];
    u16           m_wFlags31E;    // +0x31E
    u8            m_pad320[0x08];
    KeyValues*    m_pCommandKV;   // +0x328
    u8            m_pad330[0x0C];
    u8            m_bCheckSel33C; // +0x33C
};

extern "C" void ReadBaseSettings_1404ACF90(ButtonPanel*, KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
}

// @decomp va=0x140925f90 symbol=Button_GetSettings_140925F90 status=cleaned name=Button_GetSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void Button_GetSettings_140925F90(ButtonPanel* self, KeyValues* kv)
{
    ReadBaseSettings_1404ACF90(self, kv);
    if (self->m_pCommandKV)
    {
        const char* cmd = GetString_140474AE0(self->m_pCommandKV, "command", "");
        KeyValues* outCmd = FindKey_1404744E0(kv, "command", true);
        if (outCmd)
            SetString_140474FD0(outCmd, cmd);
    }
    const bool defaultFlag = (self->m_wFlags31E & 64) != 0;
    s32 isDefault = defaultFlag;
    KeyValues* outDef = FindKey_1404744E0(kv, "default", true);
    if (outDef)
    {
        outDef->m_iValue18 = isDefault;
        outDef->m_iDataType28 = 2;
    }
    if (self->m_bCheckSel33C)
    {
        s32 sel = self->vtbl->IsSelected(self);
        KeyValues* outSel = FindKey_1404744E0(kv, "selected", true);
        if (outSel)
        {
            outSel->m_iValue18 = sel;
            outSel->m_iDataType28 = 2;
        }
    }
}
