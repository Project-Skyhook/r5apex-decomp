#pragma once
#include "tier0/platform.h"

namespace ButtonSettings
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

template<size_t FlagsOffset, size_t CheckOffset>
struct Panel
{
    ButtonPanelVtbl* vtbl;
    u8 beforeFlags[FlagsOffset - sizeof(ButtonPanelVtbl*)];
    u16 flags;
    u8 beforeCommand[0x328 - FlagsOffset - sizeof(u16)];
    KeyValues* command;
    u8 beforeCheck[CheckOffset - 0x330];
    u8 checkSelection;
};

extern "C" void ReadBaseSettings_1404ACF90(void*, KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

template<class Button>
static FORCEINLINE void GetSettings(Button* self, KeyValues* kv)
{
    ReadBaseSettings_1404ACF90(self, kv);
    if (self->command)
    {
        const char* cmd = GetString_140474AE0(self->command, "command", "");
        KeyValues* outCmd = FindKey_1404744E0(kv, "command", true);
        if (outCmd)
            SetString_140474FD0(outCmd, cmd);
    }
    const bool defaultFlag = (self->flags & 64) != 0;
    s32 isDefault = defaultFlag;
    KeyValues* outDef = FindKey_1404744E0(kv, "default", true);
    if (outDef)
    {
        outDef->m_iValue18 = isDefault;
        outDef->m_iDataType28 = 2;
    }
    if (self->checkSelection)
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
}
