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
    unsigned keyName : 24;
    unsigned symbolLow : 8;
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
        keyName = 0;
        symbolLow = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        alignas(8) int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = foldedSymbol;
        symbolLow = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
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
struct Panel {
    struct Methods {
        void* slots[5];
        void (*Repaint)(Panel*);
        void* slots6[4];
        Panel* (*Context)(Panel*);
        void* slots11[13];
        const char* (*Name)(Panel*);
        void* slots25[37];
        void (*SetEnabled)(Panel*, bool);
        void* slots63[32];
        void (*ApplySettings)(Panel*, KeyValues*);
        void* slots96[144];
        void (*GetText)(Panel*, char*, int);
        void* slot241;
        void (*GetEntryText)(Panel*, char*, size_t);
        void* slots243[64];
        void (*DoModal)(Panel*, void*);
        void (*SetPanel)(Panel*, Panel*);
    }* methods;
};
struct Field {
    void* label;
    Panel* entry;
    void* unused;
    Panel* combo;
    char name[64];
    int type;
    int pad;

};
struct Fields {
    Field* data;
    byte pad[16];
    int count;
};
struct Dialog : Panel {
    byte pad[0x3c0];
    Panel* current;
    Panel* group;
    byte pad2[0x18];
    Fields* fields;
    Panel* save;
    Panel* apply;
};
extern "C" Panel* FindPanel_14048F9E0(Panel*, const char*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" Panel* MessageBoxInit_1404BDD30(void*, const char*, const char*, Panel*);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
}

// @decomp va=0x140494d10 symbol=BuildDialog_Apply_140494D10 status=cleaned name=vgui::BuildDialog::ApplyDataToControls subsys=vgui_and_input
extern "C" void BuildDialog_Apply_140494D10(Dialog* selfInput)
{
    unsigned __int64 selfBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(selfInput)));
    Dialog* self = reinterpret_cast<Dialog*>(selfBits);
    char name[512];
    if (self->fields->data[0].entry)
        self->fields->data[0].entry->methods->GetEntryText(self->fields->data[0].entry, name, 512);
    else
        self->fields->data[0].combo->methods->GetText(self->fields->data[0].combo, name, 512);
    Panel* conflict = FindPanel_14048F9E0(self->group, name);
    if (conflict && conflict != self->current)
    {
        char text[255];
        Format_14047CBE0(text, 255, "Fieldname is not unique: %s\nRename it and try again.", name);
        void* memory = Memory()->Allocate(0x3f8);
        auto message = memory ? MessageBoxInit_1404BDD30(memory, "Cannot Apply", text, nullptr) : nullptr;
        message->methods->DoModal(message, nullptr);
        self->methods->SetPanel(self, self->current);
        self->apply->methods->SetEnabled(self->apply, false);
        return;
    }
    auto settings = new KeyValues(self->current->methods->Name(self->current));
    for (int i = 0; i < self->fields->count; ++i)
    {
        char text[512];
        const char* fieldName = self->fields->data[i].name;
        if (self->fields->data[i].entry)
            self->fields->data[i].entry->methods->GetEntryText(self->fields->data[i].entry, text, 512);
        else
            self->fields->data[i].combo->methods->GetText(self->fields->data[i].combo, text, 512);
        const int type = self->fields->data[i].type;
        switch (type)
        {
        case 4:
        case 5:
        {
            int number = ParseInt_1411ADD80(text);
            if (auto value = FindKey_1404744E0(settings, fieldName, true))
            {
                *reinterpret_cast<int*>(&value->data) = number;
                reinterpret_cast<byte*>(&value->type)[0] = 2;
            }
            break;
        }
        default:
            if (auto value = FindKey_1404744E0(settings, fieldName, true))
                SetString_140474FD0(value, text);
        }
    }
    self->current->methods->ApplySettings(self->current, settings);
    if (self->group->methods->Context(self->group))
    {
        auto context = self->group->methods->Context(self->group);
        context->methods->Repaint(context);
    }
    self->apply->methods->SetEnabled(self->apply, false);
    self->save->methods->SetEnabled(self->save, true);
}
