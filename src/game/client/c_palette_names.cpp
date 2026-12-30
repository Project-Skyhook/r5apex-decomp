#include "tier0/platform.h"

namespace
{
struct Field { const char* name; int type, offset; };
struct Palette
{
    unsigned fields, rows;
    Field* columns;
    byte* data;
    void* reserved;
    int stride;
};
extern "C" Palette* g_Palette_167ED8588;

extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Define_1410572A0(void*, const char*, int);

static FORCEINLINE const char* ReadName(int index)
{
    Palette* table = g_Palette_167ED8588;
    if (table && unsigned(index) < table->rows && table->fields > 0)
    {
        Field& field = table->columns[0];
        if (field.type == 4)
        {
            auto* value = reinterpret_cast<const char**>(table->data + field.offset + table->stride * index);
            if (value)
                return *value;
        }
    }
    return nullptr;
}
}

// @decomp va=0x1408d5070 symbol=RegisterPaletteNames_1408D5070 status=cleaned name=RegisterPaletteNames subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterPaletteNames_1408D5070(void* vm)
{
    if (!g_Palette_167ED8588)
        return;
    int count = g_Palette_167ED8588->rows;
    for (int i = 0; i < count; ++i)
    {
        char name[128];
        Format_14047CBE0(name, sizeof(name), "COLORID_%s", ReadName(i));
        Define_1410572A0(vm, name, i);
    }
}
