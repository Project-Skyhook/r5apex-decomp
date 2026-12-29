// Source Engine networksystem: CVmtTextEntry::vfunc_262 (OpenMaterialContextMenu) implementation.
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


struct TextEntry;

struct Menu
{
    struct Methods
    {
        void* reserved[242];
        int (*AddItem)(Menu*, const char*, KeyValues*, TextEntry*, KeyValues*);
        void* pad[23];
        void (*SetItemState)(Menu*, int, bool);
        void* pad2[3];
        void (*SetItemEnabled)(Menu*, const char*, bool);
    }* methods;
};

struct TextEntry
{
    struct Methods
    {
        void* reserved[312];
        bool (*GetSelectedRange)(TextEntry*, int*, int*);
    }* methods;
};

extern "C" Menu* TextEntry_GetPopupMenu_1404F5260(TextEntry*);
extern "C" void TextEntry_OpenContextMenu(TextEntry*);
}

// @decomp va=0x1402c5460 symbol=OpenMaterialContextMenu_1402C5460 status=cleaned name=CVmtTextEntry::vfunc_262 subsys=network
extern "C" DECOMP_NOINLINE void OpenMaterialContextMenu_1402C5460(TextEntry* entry)
{
    auto* menu = TextEntry_GetPopupMenu_1404F5260(entry);
    auto* action = new KeyValues("DoOpenVmtSelected");
    const int item = menu->methods->AddItem(menu, "Open VMT", action, entry, nullptr);
    menu->methods->SetItemState(menu, item, false);
    const auto* methods = menu->methods;
    int first, last;
    const bool selected = entry->methods->GetSelectedRange(entry, &first, &last);
    methods->SetItemEnabled(menu, "Open VMT", selected);
    TextEntry_OpenContextMenu(entry);
}
