// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace WeaponSettings
{
struct Entry
{
    u16 type, name;
    u32 data;
};

struct Table
{
    const char* name;
    byte pad[0x24];
    int count;
    int stride;
    byte reserved[12];
    Table* layouts;
};

struct Field
{
    u32 offset;
    int expected;
    const char* name;
    Field* next;
};

struct Finder
{
    void* methods;
    const char* name;
    Table* table;
    int index;
    u32 offset;
    int count;
    int stride;
    Finder* child;
    Finder* next;
    Field* fields;
};

struct Settings
{
    void* reserved;
    Table* layout;
};
extern "C" Entry* WeaponTable_Find_140FB3E00(const Table*, const char*);
extern "C" const char* g_types_14131FDF0[];
extern "C" void Error_140464C60(const char*, ...);
}
using namespace WeaponSettings;

// @decomp va=0x140fb2d00 symbol=InitSettingsFields_140FB2D00 status=cleaned name=SettingsFieldLookup<10>::SettingsFieldLookupInit subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitSettingsFields_140FB2D00(Finder* self, Finder* parent, Settings* settings)
{
    if (parent)
    {
        const char* name = self->name;
        Entry* entry = WeaponTable_Find_140FB3E00(parent->table, name);
        if (!entry)
            Error_140464C60("Couldn't find array named \"%s\" nested inside \"%s\"\n", name, settings->layout->name);
        if (entry->type != 8 && entry->type != 9)
            Error_140464C60("Field \"%s\" is of type %s, but settings header finder requested type array (settings layout \"%s\")\n",
                            self->name, g_types_14131FDF0[entry->type], settings->layout->name);
        u32 offset = entry->data & 0xffffff;
        self->table = &parent->table->layouts[entry->data >> 24];
        if (self->index >= 0)
        {
            if (entry->type != 8)
                Error_140464C60("Field \"%s\" is a dynamic array, but settings header finder requested a specific array index (dynamic array lookup can only be done at runtime) (settings layout \"%s\")\n",
                                self->name, settings->layout->name);
            u32 stride = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->table->stride));
            self->offset = self->index * stride + offset;
            self->count = 1;
            self->stride = self->table->stride;
        }
        else
        {
            self->offset = offset;
            self->count = self->table->count;
            self->stride = self->table->stride;
            if (entry->type == 9)
                self->offset |= 0x80000000;
        }
    }
    else
    {
        self->table = settings->layout;
        self->offset = 0;
        self->count = self->table->count;
        self->stride = self->table->stride;
    }
    for (Field* field = self->fields; field; field = field->next)
    {
        const char* name = field->name;
        Entry* entry = WeaponTable_Find_140FB3E00(self->table, name);
        u16 type;
        if (!entry)
        {
            field->offset = ~0u;
            Error_140464C60("Couldn't find field \"%s\" in settings layout \"%s\"", name, settings->layout->name);
        }
        else
        {
            type = entry->type;
            field->offset = entry->data & 0xffffff;
        }
        if (field->expected != type && !(type == 6 && field->expected == 7))
            Error_140464C60("Field \"%s\" is of type %s, but settings field finder expects type %s (settings layout \"%s\")",
                            field->name, g_types_14131FDF0[type], g_types_14131FDF0[field->expected], settings->layout->name);
    }
    for (Finder* child = self->child; child; child = child->next)
        InitSettingsFields_140FB2D00(child, self, settings);
}
