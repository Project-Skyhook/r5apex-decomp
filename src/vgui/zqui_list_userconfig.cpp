#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};


extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
static FORCEINLINE int GetInt(KeyValues* keys, const char* name)
{
    auto value = FindKey_1404744E0(keys, name, false);
    return value ? ReadInt(value) : 0;
}
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slot1[282];
        int (*GetRowHeight)(Panel*, int);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void* slots3[8];
        void (*SetSize)(PanelSystem*, void*, int, int);
        void (*GetSize)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Column
{
    Panel* header;
    byte pad[0x70];
};
struct ListPanel
{
    struct Methods {
        void* slots[255];
        void (*SetColumnVisible)(ListPanel*, int, bool);
    }* methods;
    byte pad[0x280];
    Column* columns;
    byte pad2[0x40];
    byte* order;
    byte pad3[16];
    int count;
    byte pad4[8];
    int lastBarWidth;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" int Format_1401B5A10(char*, int, const char*, ...);
}

// @decomp va=0x1404b5c00 symbol=ListPanel_Config_1404B5C00 status=cleaned name=vgui::ListPanel::ApplyUserConfigSettings subsys=vgui_and_input
extern "C" void ListPanel_Config_1404B5C00(ListPanel* self, KeyValues* config)
{
    self->lastBarWidth = GetInt(config, "lastBarWidth");
    for (int i = 0; i < self->count; ++i)
    {
        char key[64];
        Format_1401B5A10(key, sizeof(key), "%d_hidden", i);
        if (auto value = FindKey_1404744E0(config, key, false))
        {
            const int hidden = ReadInt(value);
            if (hidden == 0)
                self->methods->SetColumnVisible(self, i, true);
            else if (hidden == 1)
                self->methods->SetColumnVisible(self, i, false);
        }
        Format_1401B5A10(key, sizeof(key), "%d_width", i);
        if (auto value = FindKey_1404744E0(config, key, false))
        {
            const int width = ReadInt(value);
            if (width >= 0)
            {
                Panel* header = self->columns[self->order[i]].header;
                auto system = panels_14D40B358;
                int w, h;
                system->methods->GetSize(system, header->methods->Handle(header), w, h);
                const int height = h;
                system->methods->SetSize(system, header->methods->Handle(header), width, height);
            }
        }
    }
}
