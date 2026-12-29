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

struct KeyValues;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    byte type, flags;
    u16 symbolHigh;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name, int code)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = flags = 0;
        symbolHigh = 0;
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
        symbolHigh = static_cast<u16>(symbol >> 8);
        if (auto key = FindKey_1404744E0(this, "col", true))
        {
            *reinterpret_cast<int*>(&key->data) = code;
            key->type = 2;
        }
    }
};

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Header {
    struct Methods {
        void* slots[240];
        void (*GetText)(Header*, char*, int);
    }* methods;
};
struct Column {
    Header* header;
    byte pad[0x21];
    bool hidden, fixed;
    byte reserved[0x4d];
};
struct List {
    byte pad[0x288];
    Column* columns;
    byte pad2[0x40];
    byte* order;
    byte pad3[16];
    int count;
    byte pad4[0x98];
    byte flags;
};
struct Item {
    byte pad[0x478];
    bool checkable, checked;
};
struct Menu {
    struct Methods {
        void* (*Handle)(Menu*);
        void* slots1[37];
        void (*SetVisible)(Menu*, bool);
        void* slots39[210];
        int (*AddCheckable)(Menu*, const char*, KeyValues*, List*, void*);
        void* slots250[19];
        void (*SetEnabled)(Menu*, int, bool);
    }* methods;
    byte pad[0x290];
    struct Row { Item* item; int prev, next; }* rows;
};
struct Input {
    struct Methods {
        void* slots[8];
        void (*GetCursorPos)(Input*, int&, int&);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" Input* input_14D40B3B8;
extern "C" Menu* MenuInit_14050C1B0(void*, List*, const char*);
}

// @decomp va=0x1404b55d0 symbol=List_ColumnMenu_1404B55D0 status=cleaned name=vgui::ListPanel::OpenColumnChoiceMenu subsys=vgui_and_input
extern "C" void List_ColumnMenu_1404B55D0(List* self)
{
    if (!(self->flags & 0x20))
        return;
    void* memory = Memory()->Allocate(0x598);
    auto menu = memory ? MenuInit_14050C1B0(memory, self, "ContextMenu") : nullptr;
    int x, y;
    input_14D40B3B8->methods->GetCursorPos(input_14D40B3B8, x, y);
    const int py = y, px = x;
    auto system = panels_14D40B358;
    system->methods->SetPos(system, menu->methods->Handle(menu), px, py);
    for (int i = 0; i < self->count; ++i)
    {
        Column& column = self->columns[self->order[i]];
        char text[128];
        column.header->methods->GetText(column.header, text, sizeof(text));
        auto message = new KeyValues("ToggleColumnVisible", self->order[i]);
        int id = menu->methods->AddCheckable(menu, text, message, self, nullptr);
        Item* item = menu->rows[id].item;
        if (item->checkable)
            item->checked = !column.hidden;
        if (column.fixed)
            menu->methods->SetEnabled(menu, id, false);
    }
    menu->methods->SetVisible(menu, true);
}
