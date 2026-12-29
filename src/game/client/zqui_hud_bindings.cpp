#include "tier0/platform.h"

namespace {
struct Scheme {
    struct Methods {
        void* slot;
        const char* (*String)(Scheme*, const char*);
        void* slot2;
        int (*Font)(Scheme*, const char*, bool);
    }* methods;
};
struct Scale {
    struct Methods {
        void* slots[11];
        int (*Proportional)(Scale*, int);
    }* methods;
};
struct Header {
    struct Methods {
        void* slots[254];
        void (*SetFont)(Header*, int);
    }* methods;
};
struct Column {
    byte pad[0xa4];
    int width;
    int unused;
};
struct Section {
    int id;
    int reserved;
    Header* header;
    Column* columns;
    byte pad[0x20];
};
struct List {
    struct Methods {
        void* slots[257];
        void (*SetFont)(List*, int, int);
        void* slots258[16];
        int (*Count)(List*);
        int (*ItemId)(List*, int);
    }* methods;
    byte pad[0x274];
    int indent;
    byte pad2[0x18];
    Section* sections;
    byte pad3[16];
    int count;
    byte pad4[0xc4];
    int headerFont;

    FORCEINLINE int Find(int id)
    {
        for (int i = 0; i < count; ++i)
            if (sections[i].id == id)
                return i;
        return -1;
    }
    FORCEINLINE void SetWidth(int id, int column, int width)
    {
        ptrdiff_t index = Find(id);
        Section& section = sections[index];
        if (index > 0)
            width -= indent;
        section.columns[column].width = width;
    }
    FORCEINLINE void SetHeaderFont(int font)
    {
        headerFont = font;
        for (int i = 0; i < count; ++i)
            sections[i].header->methods->SetFont(sections[i].header, font);
    }
};
struct Bindings {
    byte pad[0x3f0];
    List* list;
};
extern "C" Scale* scale_14D40B3A8;
extern "C" void BaseScheme_1404C98C0(Bindings*, Scheme*);
extern "C" int Parse_1411ADD80(const char*);

static FORCEINLINE int Width(Scheme* scheme, const char* name)
{
    auto scale = scale_14D40B3A8;
    return scale->methods->Proportional(scale, Parse_1411ADD80(scheme->methods->String(scheme, name)));
}
}

// @decomp va=0x1409a26d0 symbol=Bindings_Scheme_1409A26D0 status=cleaned name=KeyboardBindingsPanel::ApplySchemeSettings subsys=hud_and_rui
extern "C" void Bindings_Scheme_1409A26D0(Bindings* self, Scheme* scheme)
{
    BaseScheme_1404C98C0(self, scheme);
    int actionWidth = Width(scheme, "KeyBindings.ActionColumnWidth");
    int keyWidth = Width(scheme, "KeyBindings.KeyColumnWidth");
    int count = self->list->count;
    for (int i = 0; i < count; ++i)
    {
        int id = self->list->sections[i].id;
        self->list->SetWidth(id, 0, actionWidth);
        self->list->SetWidth(id, 1, keyWidth);
        self->list->SetWidth(id, 2, keyWidth);
    }
    auto headerFont = scheme->methods->String(scheme, "KeyBindings.HeaderFont");
    if (headerFont && *headerFont)
    {
        int font = scheme->methods->Font(scheme, headerFont, true);
        self->list->SetHeaderFont(font);
    }
    auto keyFont = scheme->methods->String(scheme, "KeyBindings.KeyFont");
    if (keyFont && *keyFont)
    {
        int font = scheme->methods->Font(scheme, keyFont, true);
        for (int i = 0; i < self->list->methods->Count(self->list); ++i)
        {
            int id = self->list->methods->ItemId(self->list, i);
            self->list->methods->SetFont(self->list, id, font);
        }
    }
}
