#include <string.h>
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
extern "C" void SetString_140474FD0(KeyValues*, const char*);
struct KeyValues
{
    unsigned keyName : 24;
    unsigned symbolLow : 8;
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

    FORCEINLINE KeyValues(const char* name, const char* key, const char* text, const char* key2, const char* text2)
    {
        keyName = 0;
        symbolLow = 0;
        *reinterpret_cast<unsigned*>(&type) = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = foldedSymbol;
        symbolLow = static_cast<byte>(symbol);
        symbolHigh = static_cast<u16>(symbol >> 8);
        if (auto value = FindKey_1404744E0(this, key, true))
            SetString_140474FD0(value, text);
        if (auto value = FindKey_1404744E0(this, key2, true))
            SetString_140474FD0(value, text2);
    }
};

struct Tree
{
    byte reserved[0x27c];
    byte flags;
};
struct Label
{
    struct Methods
    {
        void* slots[46];
        Label* (*Parent)(Label*);
        void* slots47[9];
        void (*PostActionSignal)(Label*, KeyValues*);
        void* slots57[11];
        void (*SetCursor)(Label*, int);
        void* slots69[3];
        void (*InvalidateLayout)(Label*, bool, bool);
        void* slots73[166];
        void (*SetText)(Label*, const char*);
        void* slots240[2];
        void (*GetText)(Label*, char*, int);
        void* slots243[42];
        void (*SetEditable)(Label*, bool);
    }* methods;
    byte reserved[0x764];
    bool editing;
    byte pad[3];
    byte original[0x30];
    Tree* tree;
};
extern "C" const char* String_14047FB40(void*);
}

// @decomp va=0x140504310 symbol=TreeLabel_Finish_140504310 status=cleaned name=vgui::TreeNodeText::FinishEditing subsys=vgui_and_input
extern "C" void TreeLabel_Finish_140504310(Label* self, bool cancel)
{
    if (!self->editing)
        return;
    self->tree->flags &= ~0x10;
    self->methods->SetEditable(self, false);
    self->methods->SetCursor(self, 2);
    self->editing = false;
    char text[1024];
    self->methods->GetText(self, text, sizeof(text));
    if (!strcmp(text, String_14047FB40(self->original)))
        return;
    if (cancel)
    {
        self->methods->SetText(self, String_14047FB40(self->original));
        auto parent = self->methods->Parent(self);
        parent->methods->InvalidateLayout(parent, false, false);
    }
    else
    {
        auto message = new KeyValues("LabelChanged", "original", String_14047FB40(self->original), "changed", text);
        self->methods->PostActionSignal(self, message);
    }
}
