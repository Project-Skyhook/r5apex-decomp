// @decomp-ltcg
// Source Engine VGUI: BuildModeDialog constructor.
#include <string.h>
#include <cstddef>
#include <cassert>
#include <intrin.h>
#include "tier1/utlvector.h"

namespace BuildMode
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    alignas(16) PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int nameSymbol, firstParamSymbol, secondParamSymbol;
};

static_assert(sizeof(PanelMessage) == 0x60, "Message map entry stride");
static_assert(offsetof(PanelMessage, method) == 0x10, "Message handler alignment");

extern "C" s32 AddMessage_1402227B0(void*, const PanelMessage*);

static FORCEINLINE void Install(PanelMessage& message, bool& installed, const char* panel, const char* event, void (*handler)(), int type = 0, const char* key = nullptr)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = type;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.nameSymbol = 0;
    message.firstParamSymbol = 0;
    message.secondParamSymbol = 0;
    AddMessage_1402227B0(map, &message);
}

struct Interface { void** methods; };
struct Dialog : Interface
{
    byte reserved[0x68 - 8];
    void* panel;
    byte pad[0x2c0 - 0x70];
    char* name;
    int index;
    byte rest[0x3c8 - 0x2cc];
    void* control;
    Interface* group;
    byte pad2[0x428 - 0x3d8];
    bool changed;
    byte gap[15];
    u64 a, b;
    byte pad3[0x550 - 0x448];
    int selected[2];
    void* control0;
    void* control1;
    void* control2;
    void* control3;
};

template<int slot, class Result = void, class... Args>
static FORCEINLINE Result Call(Interface* self, Args... args)
{
    return reinterpret_cast<Result (*)(Interface*, Args...)>(self->methods[slot / 8])(self, args...);
}

extern "C" void FrameInit_1404A3B70(Dialog*, void*, const char*, bool, bool);
extern "C" void* g_DialogMethods_14136F5F0[];
extern "C" const char* ClassName_140490160();
extern "C" Interface* g_Panels_14D40B358;
extern "C" Interface* g_Surface_14D40B3B0;
extern "C" Interface* g_Scheme_14D40B370;
extern "C" Interface* g_Command_141F0A4A8;
extern "C" CUtlVector<Dialog*> g_Dialogs_1641E4F70;
extern "C" void SetTitle_1404A5E40(Dialog*, const char*, bool);
extern "C" void Init_140491960(Dialog*);
extern "C" void Copy_1411BD6D0(char*, const char*, size_t);
static bool g_MessagesRegistered_1696CC6AD;
static bool g_AnimationsRegistered_1696CC6B0;
static bool g_VariablesRegistered_1696CC699;
extern "C" void SetActiveControl_1402A1790();
static bool g_SetActiveControl_1696CC69F;
extern "C" void UpdateControlData_1402CF9DC();
static bool g_UpdateControlData_1696CC698;
extern "C" void StoreUndo_140496C0C();
static bool g_StoreUndo_1696CC68C;
extern "C" void ShowNewControlMenu_140496C6C();
static bool g_ShowNewControlMenu_1696CC6AB;
extern "C" void ApplyDataToControls_140496C18();
static bool g_ApplyDataToControls_1696CC688;
extern "C" void TextChanged_140496C78();
static bool g_TextChanged_1696CC681;
extern "C" void DeletePanel_140496C24();
static bool g_DeletePanel_1696CC68A;
extern "C" void Undo_140496C84();
static bool g_Undo_1696CC69B;
extern "C" void Copy_140496C30();
static bool g_Copy_1696CC69A;
extern "C" void Paste_140496C90();
static bool g_Paste_1696CC6AC;
extern "C" void EnableSaveButton_140496C3C();
static bool g_EnableSaveButton_1696CC68B;
extern "C" void Close_140496BDC();
static bool g_Close_1696CC6A8;
extern "C" void PanelMoved_140496C48();
static bool g_PanelMoved_1696CC68D;
extern "C" void TextKillFocus_140496BE8();
static bool g_TextKillFocus_1696CC689;
extern "C" void ReloadLocalization_140496C54();
static bool g_ReloadLocalization_1696CC6B1;
extern "C" void CreateNewControl_140496BF4();
static bool g_CreateNewControl_1696CC6AA;
extern "C" void SetClipboardText_140496C60();
static bool g_SetClipboardText_1696CC69D;
extern "C" void OnChangeChild_140496C00();
static bool g_OnChangeChild_1696CC6AE;

template<int alignRemainder>
static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
    {
        unsigned __int64 result;
        if (alignRemainder == 2)
        {
            return (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        if (alignRemainder)
        {
            nAllocationCount = nGrowSize - (nNewSize - 1) % nGrowSize;
            _addcarry_u64(0, nAllocationCount, nNewSize - 1, &result);
        }
        else
        {
            nAllocationCount = nNewSize - 1;
            nAllocationCount -= nAllocationCount % nGrowSize;
            _addcarry_u64(0, nAllocationCount, nGrowSize, &result);
        }
        nAllocationCount = result;
    }
    else
    {
        if (!nAllocationCount)
            nAllocationCount = (31 + nBytesItem) / nBytesItem;
        while (nAllocationCount < nNewSize)
            nAllocationCount *= 2;
    }
    return nAllocationCount;
}

static FORCEINLINE void Reserve(CUtlMemory<Dialog*>& storage, s64 nAllocationRequested)
{
    if (storage.m_nGrowSize < 0)
        return;
    s64 nNew = CalcNewAllocCount<1>(storage.m_nAllocationCount, storage.m_nGrowSize, nAllocationRequested, (s64)sizeof(Dialog*));
    if (nNew < nAllocationRequested)
    {
        if (nNew == 0 && nAllocationRequested < 0)
            nNew = -1;
        else
            while (nNew < nAllocationRequested)
                nNew = (nNew + nAllocationRequested) / 2;
    }
    storage.m_nAllocationCount = nNew;
    if (storage.m_pMemory)
    {
        storage.m_pMemory = (Dialog**)MemAlloc_Get()->ReallocImpl(storage.m_pMemory, (u64)storage.m_nAllocationCount * sizeof(Dialog*));
    }
    else
    {
        u64 nBytes = (u64)storage.m_nAllocationCount * sizeof(Dialog*);
        storage.m_pMemory = (Dialog**)MemAlloc_Get()->AllocImpl(nBytes);
    }
}

// @decomp va=0x1404902e0 symbol=BuildModeDialog_1404902E0 status=cleaned name=BuildModeDialog::BuildModeDialog subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Dialog* BuildModeDialog_1404902E0(Dialog* self, Interface* group)
{
    FrameInit_1404A3B70(self, Call<0x50, void*>(group), "BuildModeDialog", true, true);
    self->methods = g_DialogMethods_14136F5F0;
    if (!g_MessagesRegistered_1696CC6AD)
    {
        g_MessagesRegistered_1696CC6AD = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "BuildModeDialog");
        entry->className = ClassName_140490160;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Frame");
    }

    if (!g_AnimationsRegistered_1696CC6B0)
    {
        g_AnimationsRegistered_1696CC6B0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "BuildModeDialog");
        entry->className = ClassName_140490160;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Frame");
    }

    if (!g_VariablesRegistered_1696CC699)
    {
        g_VariablesRegistered_1696CC699 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "BuildModeDialog");
        entry->className = ClassName_140490160;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Frame");
    }

    alignas(16) PanelMessage message;
    Install(message, g_SetActiveControl_1696CC69F, "BuildModeDialog", "SetActiveControl", SetActiveControl_1402A1790, 5, "panelPtr");
    Install(message, g_UpdateControlData_1696CC698, "BuildModeDialog", "UpdateControlData", UpdateControlData_1402CF9DC, 5, "panel");
    Install(message, g_StoreUndo_1696CC68C, "BuildModeDialog", "StoreUndo", StoreUndo_140496C0C);
    Install(message, g_ShowNewControlMenu_1696CC6AB, "BuildModeDialog", "ShowNewControlMenu", ShowNewControlMenu_140496C6C);
    Install(message, g_ApplyDataToControls_1696CC688, "BuildModeDialog", "ApplyDataToControls", ApplyDataToControls_140496C18);
    Install(message, g_TextChanged_1696CC681, "BuildModeDialog", "TextChanged", TextChanged_140496C78, 5, "panel");
    Install(message, g_DeletePanel_1696CC68A, "BuildModeDialog", "DeletePanel", DeletePanel_140496C24);
    Install(message, g_Undo_1696CC69B, "BuildModeDialog", "Undo", Undo_140496C84);
    Install(message, g_Copy_1696CC69A, "BuildModeDialog", "Copy", Copy_140496C30);
    Install(message, g_Paste_1696CC6AC, "BuildModeDialog", "Paste", Paste_140496C90);
    Install(message, g_EnableSaveButton_1696CC68B, "BuildModeDialog", "EnableSaveButton", EnableSaveButton_140496C3C);
    Install(message, g_Close_1696CC6A8, "BuildModeDialog", "Close", Close_140496BDC);
    Install(message, g_PanelMoved_1696CC68D, "BuildModeDialog", "PanelMoved", PanelMoved_140496C48);
    Install(message, g_TextKillFocus_1696CC689, "BuildModeDialog", "TextKillFocus", TextKillFocus_140496BE8);
    Install(message, g_ReloadLocalization_1696CC6B1, "BuildModeDialog", "ReloadLocalization", ReloadLocalization_140496C54);
    Install(message, g_CreateNewControl_1696CC6AA, "BuildModeDialog", "CreateNewControl", CreateNewControl_140496BF4, 1, "text");
    Install(message, g_SetClipboardText_1696CC69D, "BuildModeDialog", "SetClipboardText", SetClipboardText_140496C60, 1, "text");
    Install(message, g_OnChangeChild_1696CC6AE, "BuildModeDialog", "OnChangeChild", OnChangeChild_140496C00, 2, "direction");

    self->selected[1] = -1;
    self->selected[0] = -1;
    {
        auto* system = g_Panels_14D40B358;
        auto** table = system->methods;
        void* panel = Call<0, void*>(self);
        reinterpret_cast<void (*)(Interface*, void*, int, int)>(table[0x78 / 8])(system, panel, 300, 256);
    }
    {
        auto* system = g_Panels_14D40B358;
        auto** table = system->methods;
        void* panel = Call<0, void*>(self);
        reinterpret_cast<void (*)(Interface*, void*, int, int)>(table[0x58 / 8])(system, panel, 300, 420);
    }
    self->control = nullptr;
    self->control0 = nullptr;
    self->control1 = nullptr;
    self->control2 = nullptr;
    self->control3 = nullptr;
    self->group = group;
    self->a = 0;
    self->b = 0;
    self->changed = false;
    {
        auto* system = g_Surface_14D40B3B0;
        auto** table = system->methods;
        void* panel = Call<0, void*>(self);
        reinterpret_cast<void (*)(Interface*, void*, bool, bool, bool, bool, bool)>(table[0x200 / 8])(system, panel, false, true, false, true, true);
    }
    SetTitle_1404A5E40(self, "VGUI Build Mode Editor", true);
    Init_140491960(self);
    void* scheme = Call<0x80, void*>(g_Scheme_14D40B370, "BuildModeDialog", 0);
    char* previous = self->name;
    MemAlloc_Get()->FreeImpl(previous);
    auto* name = static_cast<char*>(MemAlloc_Get()->AllocImpl(16));
    assert(name);
    self->name = name;
    Copy_1411BD6D0(name, "BuildModeDialog", 16);
    name[15] = 0;
    self->index = 0;
    if (scheme)
        Call<0x310>(self, scheme);

    auto& dialogs = g_Dialogs_1641E4F70;
    int found = -1;
    if (dialogs.Count() > 0)
    {
        Dialog** current = dialogs.Base();
        for (int i = 0; i < dialogs.Count(); ++i, ++current)
        {
            if (*current == self)
            {
                found = i;
                break;
            }
        }
    }
    if (found == -1)
    {
        const int index = dialogs.m_Size;
        auto& storage = dialogs.m_Memory;
        s64 required = index + 1;
        if (required - storage.m_nAllocationCount > 0)
            Reserve(storage, required);
        ++dialogs.m_Size;
        dialogs[index] = self;
    }
    Call<0xf0>(g_Panels_14D40B358, self->panel, 0);
    Call<0x80>(g_Command_141F0A4A8, 1);
    return self;
}
}
