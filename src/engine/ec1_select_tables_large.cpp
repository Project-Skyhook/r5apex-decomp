// Source Engine engine: SelectTables implementation.
#include "tier0/platform.h"

namespace
{
struct Tables
{
    byte reserved[64];
    bool alternate[2];
    byte padding[38];
    const void* code[2];
    unsigned mode[2];
    const void* lookup[2];
};
extern "C" const byte __ImageBase;
extern "C" const byte g_Code19_1412FE690[], g_Code17_1412FD910[], g_Code9_1412FD1A8[];
extern "C" const byte g_Lookup19_1412FDC10[], g_Lookup17_1412FCA80[], g_Lookup9_1412FCE30[];
}

// @decomp va=0x1401c1440 symbol=SelectTables_1401C1440 status=cleaned name=SelectTables subsys=engine_core
extern "C" DECOMP_NOINLINE unsigned SelectTables_1401C1440(Tables* t, unsigned index, unsigned mode, unsigned bits)
{
    if (mode < 18)
    {
        t->mode[index] = mode;
        t->code[index] = nullptr;
        auto standard = reinterpret_cast<const void* const*>(&__ImageBase + 0x12fdde0);
        auto alternate = reinterpret_cast<const void* const*>(&__ImageBase + 0x12fdeb0);
        t->lookup[index] = t->alternate[index] ? alternate[mode] : standard[mode];
        return bits;
    }
    switch (bits)
    {
    case 0:
        t->code[index] = g_Code9_1412FD1A8;
        t->mode[index] = 9;
        t->lookup[index] = g_Lookup9_1412FCE30;
        return 0;
    case 1:
        t->code[index] = g_Code17_1412FD910;
        t->mode[index] = 17;
        t->lookup[index] = g_Lookup17_1412FCA80;
        return 0;
    }
    t->code[index] = g_Code19_1412FE690;
    t->mode[index] = 19;
    t->lookup[index] = g_Lookup19_1412FDC10;
    return bits - 2;
}
