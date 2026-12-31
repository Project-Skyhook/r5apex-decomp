#include "tier0/index_bits.h"
#include "tier1/keyvalues_lookup.h"
#include <intrin.h>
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
    struct { u32 folded : 24; u32 symbol : 8; } keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    union { void* data; int integer; };
    u64 reserved2;
    struct { byte tag; byte reserved; u16 symbol; } type;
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
        keyName.folded = 0;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = {};
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName.folded = *static_cast<volatile int*>(&foldedSymbol);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        type.symbol = static_cast<u16>(symbol >> 8);
        if (auto key = KeyValueTree::FindKey<KeyValues>(this, "itemID", true))
        {
            key->integer = code;
            key->type.tag = 2;
        }
    }
};

static_assert(sizeof(KeyValues) == 80, "KeyValues size");

struct Item {
    struct Methods {
        void* slots[321];
        void (*Arm)(Item*);
        void (*Disarm)(Item*);
    }* methods;
};
struct Menu {
    struct Methods {
        void* slots[32];
        const char* (*Module)(Menu*);
        void* slots33[23];
        void (*PostActionSignal)(Menu*, KeyValues*);
    }* methods;
    byte pad[0x290];
    struct Row {
        Item* item;
        int previous, next;
    }* rows;
    unsigned allocated;
    byte pad2[12];
    int head;
    byte pad3[16];
    int last;
    byte pad4[0x90];
    int selected;
    int mode;

    FORCEINLINE bool IsValid(int index) const
    {
        return unsigned(index) < allocated && index <= last && (rows[index].previous != index || rows[index].next == index);
    }
};
struct PanelSystem {
    struct Methods {
        void* slots[78];
        Item* (*GetPanel)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" void Highlight_1404BD4A0(Item*);
}

// @decomp va=0x140510f40 symbol=Menu_Highlight_140510F40 status=cleaned name=vgui::Menu::OnCursorEnteredMenuItem subsys=vgui_and_input
extern "C" void Menu_Highlight_140510F40(Menu* self, void* handle)
{
    if (self->mode)
        return;
    auto module = self->methods->Module(self);
    if (!module)
        return;
    auto item = panels_14D40B358->methods->GetPanel(panels_14D40B358, handle, module);
    item->methods->Arm(item);
    Highlight_1404BD4A0(item);
    int id = -1;
    for (int i = self->head; i != -1; i = self->rows[i].next)
    {
        if (self->rows[i].item == item)
        {
            id = i;
            break;
        }
    }
    int idx = IndexOps::ThroughCarry(self->selected);
    if (id == idx)
        return;
    if (self->IsValid(idx))
    {
        auto old = self->rows[idx].item;
        old->methods->Disarm(old);
    }
    auto message = new KeyValues("MenuItemHighlight", id);
    self->methods->PostActionSignal(self, message);
    self->selected = id;
}
