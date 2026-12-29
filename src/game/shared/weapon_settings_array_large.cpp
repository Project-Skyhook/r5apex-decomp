// Source Engine: Returns array metadata for a weapon settings layout entry.
#include "tier0/platform.h"

namespace WeaponSettingsArray
{
struct Entry
{
    u16 type;
    u16 name;
    u32 data;
};

struct Layout
{
    u8 pad[0x2c];
    int count;
    u8 reserved[0x18];
};

struct Table
{
    u8 pad[0x40];
    Layout* layouts;
};

struct Array
{
    int count;
    u32 offset;
};

extern "C" Entry* WeaponTable_Find_140FB3E00(const Table*, const char*);
}
using namespace WeaponSettingsArray;

// @decomp va=0x140fb3ed0 symbol=GetSettingsArrayInfo_140FB3ED0 status=cleaned name=GetSettingsArrayInfo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetSettingsArrayInfo_140FB3ED0(const Table* table, const char* name, const u8* data, const Layout** layout, const u8** values, int* count)
{
    const Entry* entry = WeaponTable_Find_140FB3E00(table, name);
    if (!entry)
        return 1;

    u32 offset = entry->data & 0xffffff;
    const Layout* info = &table->layouts[entry->data >> 24];
    *layout = info;
    if (entry->type == 9)
    {
        const Array* array = reinterpret_cast<const Array*>(data + offset);
        *count = array->count;
        offset = array->offset;
    }
    else if (entry->type == 8)
    {
        *count = info->count;
    }
    else
        return 2;
    *values = data + offset;
    return 0;
}
