// @decomp-flags /d2SSAOptimizerCFG-
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, s32);
        void* slots[8];
        int (*InternName)(KeySystem*, int&, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName : 24;
    u32 caseSensitiveLow : 8;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    struct
    {
        u8 type;
        u8 flags;
        u16 caseSensitiveHigh;
    } typeInfo;
    u32 reserved3;
    KeyValues* sibling;
    KeyValues* child;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size) noexcept
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, static_cast<s32>(size));
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName = 0;
        caseSensitiveLow = 0;
        typeInfo = {};
        child = nullptr;
        sibling = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, foldedSymbol, name, true);
        keyName = static_cast<u32>(foldedSymbol);
        caseSensitiveLow = static_cast<u8>(symbol);
        typeInfo.caseSensitiveHigh = static_cast<u16>(symbol >> 8);
    }
};

static_assert(sizeof(KeyValues) == 0x50, "KeyValues ABI size");
static_assert(offsetof(KeyValues, typeInfo) == 0x28, "KeyValues metadata layout");

struct Menu;
struct Item {
    struct Methods {
        void* slots[321];
        void (*Highlight)(Item*);
    }* methods;
    byte pad[0x468];
    Menu* submenu;
};
struct Entry {
    Item* item;
    int prev, next;
};
struct Menu {
    struct Methods {
        void* slots[38];
        void (*Show)(Menu*, bool);
        void* slots2[17];
        void (*Post)(Menu*, KeyValues*);
        void* slots3[6];
        bool (*Enabled)(Menu*);
        void* slots4[215];
        void (*Activate)(Menu*, int);
        void* slots5[2];
        int (*Count)(Menu*);
    }* methods;
    byte pad[0x284];
    int page;
    void* reserved;
    Entry* entries;
    unsigned limit;
    byte gap[32];
    int last;
    byte pad2[0x90];
    int current;
    byte pad3[0x20];
    int mode;
    FORCEINLINE bool Valid(int id) {
        return unsigned(id) < limit && id <= last &&
            (entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(id))].prev != id ||
             entries[_mm_cvtsi128_si64(_mm_cvtsi64_si128(id))].next == id);
    }
};
static_assert(offsetof(Menu, current) == 0x358, "Menu selection slot");
static_assert(offsetof(Menu, entries) == 0x298, "Menu entry layout");
static_assert(offsetof(Item, submenu) == 0x470, "Menu item submenu slot");

struct Input {
    struct Methods {
        void* pad[18];
        bool (*Down)(Input*, int);
    }* methods;
};
extern "C" Input* input_14D40B3B8;
extern "C" int Normalize_1402298B0(int);
extern "C" void Key_1404C76A0(Menu*, int);
extern "C" Menu* Parent_140510470(Menu*);
extern "C" void Move_140511160(Menu*, int, int);
}

// @decomp va=0x14050eff0 symbol=Menu_Key_14050EFF0 status=cleaned name=vgui::Menu::OnKeyCodeTyped subsys=vgui_and_input
extern "C" void Menu_Key_14050EFF0(Menu* self, int code)
{
    int key = Normalize_1402298B0(code);
    if (!self->methods->Enabled(self))
        return;
    if (input_14D40B3B8->methods->Down(input_14D40B3B8, 81) ||
        input_14D40B3B8->methods->Down(input_14D40B3B8, 82)) {
        Key_1404C76A0(self, code);
        if (self->mode != 2)
            self->methods->Post(self, new KeyValues("MenuClose"));
    }
    int delta;
    switch (key) {
    case 70: case 116:
        self->methods->Show(self, false);
        return;
    case 88: case 243: case 262:
        delta = -1;
        Move_140511160(self, delta, 0);
        break;
    case 90: case 245: case 261:
        delta = 1;
        Move_140511160(self, delta, 0);
        break;
    case 91: case 244: case 259:
    {
        const int selected = self->current;
        if (!self->Valid(selected))
            goto invalidSelection;
        if (!self->entries[selected].item->submenu)
        {
            Key_1404C76A0(self, code);
            goto done;
        }
        self->methods->Activate(self, selected);
        goto done;
    }
    case 89: case 246: case 260:
        if (Parent_140510470(self)) {
            self->methods->Show(self, false);
            goto done;
        }
        _ReadBarrier();
        Key_1404C76A0(self, code);
        goto done;
    case 64: case 115:
    {
        const int selected = self->current;
        if (!self->Valid(selected))
            goto invalidSelection;
        self->methods->Activate(self, selected);
        goto done;
    }
    invalidSelection:
        Key_1404C76A0(self, code);
        goto done;
    case 76:
    {
        const int page = self->page;
        if (page > 1) {
            const int selected = self->current;
            const int up = static_cast<int>(0u - static_cast<u32>(selected));
            const int pageUp = ~page;
            delta = (selected >= page) ? pageUp : up;
        } else {
            delta = -1;
        }
        Move_140511160(self, delta, 0);
        break;
    }
    case 77:
        if (self->page > 1) {
            _ReadBarrier();
            int page = self->page;
            if (static_cast<int>(static_cast<u32>(self->current) + static_cast<u32>(page)) >= self->methods->Count(self))
                page = static_cast<int>(static_cast<u32>(self->methods->Count(self)) - static_cast<u32>(self->current));
            delta = static_cast<int>(static_cast<u32>(page) - 1u);
        } else {
            delta = 1;
        }
        Move_140511160(self, delta, 0);
        break;
    case 74:
        delta = static_cast<int>(0u - static_cast<u32>(self->current));
        Move_140511160(self, delta, 0);
        break;
    case 75:
        {
            int remaining = static_cast<int>(static_cast<u32>(self->methods->Count(self)) - static_cast<u32>(self->current));
            delta = static_cast<int>(static_cast<u32>(remaining) - 1u);
        }
        Move_140511160(self, delta, 0);
        break;
    default:
        goto done;
    }

    if (self->Valid(self->current)) {
        auto item = self->entries[self->current].item;
        item->methods->Highlight(item);
    }
done:
    _ReadWriteBarrier();
}
