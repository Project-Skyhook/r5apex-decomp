// Engine: Opens or updates the developer console / MOTD panel with a KeyValues message.

#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

struct KeyValues
{
    u32 m_iKeyName : 24;
    u32 m_iKeyNameCaseSensitive1 : 8;
    u32 pad4;
    const char* m_sValue;
    const wchar_t* m_wsValue;
    union
    {
        int m_iValue;
        float m_flValue;
        u64 m_u64Value;
    };
    u8 pad20[0x8];
    s8 m_iDataType;
    u8 m_bHasEscapeSequences;
    u16 m_iKeyNameCaseSensitive2;
    u8 pad2C[0x24];
};
static_assert(sizeof(KeyValues) == 0x50, "KeyValues size");

struct KVSystemVtbl
{
    void* slot0;
    void* (*AllocKeyValuesMemory)(void* self, int size);
    void (*FreeKeyValuesMemory)(void* self, void* mem);
    void* slots[7];
    int (*GetSymbolForStringCaseSensitive)(void* self, int* outCaseInsensitive, const char* name, bool bCreate);
};

struct IKeyValuesSystem
{
    KVSystemVtbl* vtable;
};

struct VGuiPanelVtbl
{
    void* slots0[72];
    void (*SetVisible)(void* self, int a, int b);
    void* slots1[166];
    int (*AddItem)(void* self, KeyValues* kv, int id);
    int (*GetActiveItem)(void* self);
    void* slots2[30];
    void (*ActivateItem)(void* self, int id, bool flag);
};

struct VGuiPanel
{
    VGuiPanelVtbl* vtable;
};

struct ConsoleDlgVtbl
{
    void* slots0[38];
    void (*SetVisible)(void* self, bool flag);
    bool (*IsVisible)(void* self);
    void* slots1[25];
    void (*Initialize)(void* self);
};

struct ConsoleDlg
{
    ConsoleDlgVtbl* vtable;
    u8 pad8[0x3B0];
    VGuiPanel* listPanel;
};

struct ConVarInt
{
    u8 pad0[0x6C];
    int value;
};

struct LocalizeVtbl
{
    void* slots[18];
    bool (*IsInGame)(void* self);
};

struct ILocalize
{
    LocalizeVtbl* vtable;
};

struct EngineSubVtbl
{
    void* slots[9];
    void* (*GetText)(void* self);
};

struct IEngineSub
{
    EngineSubVtbl* vtable;
};

extern "C" u8 g_Global_1402886F0[];
extern "C" char g_Global_141324120[];
extern "C" u8 g_Global_141716E13;
extern "C" ConVarInt* g_Global_141740EF8;
extern "C" ILocalize g_Global_141741310;
extern "C" ConVarInt* g_Global_141741EE8;
extern "C" ConVarInt* g_Global_141742CA8;
extern "C" ConVarInt* g_Global_141743728;
extern "C" IKeyValuesSystem g_Global_141F105C0;
extern "C" ConsoleDlg* g_Global_14B3833A0;
extern "C" IEngineSub* g_Global_14D40B3B0;

extern "C" void sub_140287FD0(ConsoleDlg* dlg);
extern "C" void sub_1402881B0(void* a, KeyValues* kv, int maxLines);
extern "C" void sub_1402888F0(KeyValues* kv);
extern "C" void sub_140288FA0(VGuiPanel* panel, int item, KeyValues* kv, bool* outChanged, void* pfn);
extern "C" void sub_140473210(KeyValues* kv);
extern "C" KeyValues* sub_1404744E0(KeyValues* kv, const char* keyName, bool bCreate);
extern "C" void sub_140474FD0(KeyValues* kv, const char* val);

// @decomp va=0x1402889d0 symbol=Func_1402889D0 status=cleaned name=sub_1402889d0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Func_1402889D0()
{
    if (g_Global_141742CA8->value <= 0)
    {
        g_Global_14B3833A0->vtable->SetVisible(g_Global_14B3833A0, false);
        return;
    }

    if (!g_Global_14B3833A0->vtable->IsVisible(g_Global_14B3833A0))
    {
        g_Global_14B3833A0->vtable->Initialize(g_Global_14B3833A0);
        g_Global_14B3833A0->vtable->SetVisible(g_Global_14B3833A0, true);
    }

    KeyValues* kv = static_cast<KeyValues*>(g_Global_141F105C0.vtable->AllocKeyValuesMemory(&g_Global_141F105C0, sizeof(KeyValues)));
    if (kv)
    {
        kv->m_iKeyName = 0;
        kv->m_iKeyNameCaseSensitive1 = 0;
        kv->m_iDataType = 0;
        kv->m_bHasEscapeSequences = 0;
        kv->m_iKeyNameCaseSensitive2 = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x38) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x30) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x40) = 0;
        kv->m_sValue = nullptr;
        kv->m_wsValue = nullptr;
        kv->m_u64Value = 0;
        int ci = -1;
        int sym = g_Global_141F105C0.vtable->GetSymbolForStringCaseSensitive(&g_Global_141F105C0, &ci, g_Global_141324120, true);
        kv->m_iKeyName = 0;
        kv->m_iKeyName = ci;
        kv->m_iKeyNameCaseSensitive1 = static_cast<u8>(sym);
        kv->m_iKeyNameCaseSensitive2 = static_cast<u16>(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }

    KeyValues* textKv = sub_1404744E0(kv, "Text", true);
    if (textKv)
        sub_140474FD0(textKv, "<shouldn't see this>");

    if (g_Global_141741310.vtable->IsInGame(&g_Global_141741310))
    {
        void* text = g_Global_14D40B3B0->vtable->GetText(g_Global_14D40B3B0);
        if (g_Global_141741EE8->value)
        {
            sub_1402888F0(kv);
        }
        else if (g_Global_141740EF8->value)
        {
            sub_1402881B0(text, kv, 0);
            sub_1402888F0(kv);
        }
        else
        {
            sub_1402881B0(text, kv, 99999);
        }
    }

    VGuiPanel* panel = g_Global_14B3833A0->listPanel;
    if (g_Global_141716E13 || !g_Global_141743728->value)
    {
        VGuiPanelVtbl* vt = panel->vtable;
        g_Global_141716E13 = 0;
        int item = vt->GetActiveItem(panel);
        if (item == -1)
        {
            KeyValues* empty = static_cast<KeyValues*>(g_Global_141F105C0.vtable->AllocKeyValuesMemory(&g_Global_141F105C0, sizeof(KeyValues)));
            if (empty)
            {
                empty->m_iKeyName = 0;
                empty->m_iKeyNameCaseSensitive1 = 0;
                empty->m_iDataType = 0;
                empty->m_bHasEscapeSequences = 0;
                empty->m_iKeyNameCaseSensitive2 = 0;
                *reinterpret_cast<u64*>(reinterpret_cast<u8*>(empty) + 0x38) = 0;
                *reinterpret_cast<u64*>(reinterpret_cast<u8*>(empty) + 0x30) = 0;
                *reinterpret_cast<u64*>(reinterpret_cast<u8*>(empty) + 0x40) = 0;
                empty->m_sValue = nullptr;
                empty->m_wsValue = nullptr;
                empty->m_u64Value = 0;
                int ci = -1;
                int sym = g_Global_141F105C0.vtable->GetSymbolForStringCaseSensitive(&g_Global_141F105C0, &ci, g_Global_141324120, true);
                empty->m_iKeyName = 0;
                empty->m_iKeyName = ci;
                empty->m_iKeyNameCaseSensitive1 = static_cast<u8>(sym);
                empty->m_iKeyNameCaseSensitive2 = static_cast<u16>(sym >> 8);
            }
            else
            {
                empty = nullptr;
            }
            KeyValues* emptyText = sub_1404744E0(empty, "Text", true);
            if (emptyText)
                sub_140474FD0(emptyText, g_Global_141324120);
            item = panel->vtable->AddItem(panel, empty, -1);
            if (empty)
            {
                sub_140473210(empty);
                g_Global_141F105C0.vtable->FreeKeyValuesMemory(&g_Global_141F105C0, empty);
            }
        }

        bool bChanged = false;
        sub_140288FA0(panel, item, kv, &bChanged, g_Global_1402886F0);
        panel->vtable->ActivateItem(panel, panel->vtable->GetActiveItem(panel), true);
        if (g_Global_14B3833A0)
            sub_140287FD0(g_Global_14B3833A0);
        if (bChanged)
            panel->vtable->SetVisible(panel, 0, 0);
    }

    if (kv)
    {
        sub_140473210(kv);
        g_Global_141F105C0.vtable->FreeKeyValuesMemory(&g_Global_141F105C0, kv);
    }
}
