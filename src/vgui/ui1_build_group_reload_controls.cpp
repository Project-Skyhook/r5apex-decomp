// Source Engine vgui: BuildGroup_ReloadControlSettings implementation.
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

template <int Slot, typename Result, typename Receiver, typename... Args>
FORCEINLINE Result Invoke(Receiver* receiver, Args... args)
{
    using Method = Result (*)(Receiver*, Args...);
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(receiver))[Slot])(receiver, args...);
}
struct Panel
{
    struct Methods { void* (*Handle)(Panel*); }* methods;
};
struct BuildGroup
{
    void** methods;
    byte reserved[0x48];
    Panel* activePanel;
    byte reserved2[0x28];
    const char* pathId;
    s64 dialogHandle;
    byte reserved3[8];
    Panel* focusPanel;
    byte reserved4[0x18];
    int editState;
};
struct VGui
{
    struct Methods
    {
        void* slots0[19];
        void* (*ResolveHandle)(VGui*, s64);
        void* slots1[3];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
struct PanelManager;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" char g_PanelType_1428825B0[];
extern "C" char g_EditablePanelType_1428825D8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE Panel* ResolveDialog(s64 handle)
{
    if (handle != -1)
    {
        auto vgui = g_VGui_14D40B3C0;
        auto ptr = vgui->methods->ResolveHandle(vgui, handle);
        if (ptr)
            return Invoke<78, Panel*>(g_PanelManager_14D40B358, ptr, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x14048efd0 symbol=BuildGroup_ReloadControlSettings_14048EFD0 status=cleaned name=BuildGroup_ReloadControlSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildGroup_ReloadControlSettings_14048EFD0(BuildGroup* group, const char* resource)
{
    group->editState = 0;
    auto panel = group->focusPanel;
    group->activePanel = panel;
    auto editable = DynamicCast_14119FA5C(panel, 0, g_PanelType_1428825B0, g_EditablePanelType_1428825D8, 0);
    const char* pathId = group->pathId;
    if (editable)
        Invoke<239, void>(editable, resource, pathId, static_cast<KeyValues*>(nullptr), static_cast<KeyValues*>(nullptr));
    else
        Invoke<4, void>(group, resource, pathId, static_cast<KeyValues*>(nullptr), static_cast<KeyValues*>(nullptr));
    auto message = new KeyValues("SetActiveControl");
    auto selected = Invoke<3, Panel*>(group);
    auto field = FindKey_1404744E0(message, "PanelPtr", true);
    if (field)
    {
        field->data = selected;
        reinterpret_cast<byte*>(&field->type)[0] = 4;
    }
    auto dialog = ResolveDialog(group->dialogHandle);
    auto vgui = g_VGui_14D40B3C0;
    auto methods = vgui->methods;
    methods->PostMessage(vgui, dialog->methods->Handle(dialog), message, nullptr, 0.0f);
}

