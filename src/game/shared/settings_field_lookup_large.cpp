// Source Engine: Looks up a weapon/combat settings field metadata entry by name.
#include "tier0/platform.h"

namespace
{
struct Field { u16 type, name, offset, reserved; };
struct Entry { u16 index, label; };
struct Layout
{
    void* data;
    Field* fields;
    Entry* entries;
    int reserved;
    unsigned count;
    byte pad[24];
    const char* strings;
};

static FORCEINLINE int Compare(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}

// @decomp va=0x140fb3fb0 symbol=LookupSettingsField_140FB3FB0 status=cleaned name=LookupSettingsField subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool LookupSettingsField_140FB3FB0(const Layout* layout, const char* name, u16* type, u16* __restrict offset, const char** label)
{
    for (unsigned i = 0; i < layout->count; ++i)
    {
        const Entry& entry = layout->entries[i];
        const Field& field = layout->fields[entry.index];
        const char* strings = layout->strings;
        if (!Compare(name, strings + field.name))
        {
            *type = field.type;
            *offset = field.offset;
            *label = strings + entry.label;
            return true;
        }
    }
    return false;
}
