// @decomp va=0x1401c1520 symbol=SelectMipLevel_1401C1520 status=cleaned subsys=engine_core
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
extern "C" const byte __ImageBase;

struct Tables
{
    u8 pad00[0x30];
    u32 dim[2];          // +0x30, +0x34
    u8 pad38[0x40 - 0x38];
    u8 alternate[2];     // +0x40, +0x41
    u8 pad42[0x50 - 0x42];
    u32 bits;            // +0x50
    u8 pad54[0x68 - 0x54];
    const void* code[2];   // +0x68, +0x70
    u32 mode[2];           // +0x78, +0x7c
    const void* lookup[2]; // +0x80, +0x88
};

extern "C" const byte g_Code19_1412FE690[];
extern "C" const byte g_Code17_1412FD910[];
extern "C" const byte g_Code9_1412FD1A8[];
extern "C" const byte g_Lookup19_1412FDC10[];
extern "C" const byte g_Lookup17_1412FCA80[];
extern "C" const byte g_Lookup9_1412FCE30[];

static DECOMP_NOINLINE unsigned SelectTables_1401C1440(Tables* t, unsigned index, unsigned mode, unsigned bits)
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
} // namespace

extern "C" DECOMP_NOINLINE void SelectMipLevel_1401C1520(Tables* t)
{
    u32 bits = t->bits;
    u32 m0 = t->dim[0] >> bits;
    if (m0 < 1)
        m0 = 1;
    u32 r0 = SelectTables_1401C1440(t, 0, m0, bits);

    u32 bits2 = t->bits;
    u32 m1 = t->dim[1] >> bits2;
    if (m1 < 1)
        m1 = 1;
    u32 r1 = SelectTables_1401C1440(t, 1, m1, bits2);

    if (r0 == r1)
    {
        t->bits = r0;
        return;
    }
    int idx = (r0 == t->bits) ? 1 : 0;
    t->code[idx] = g_Code9_1412FD1A8;
    t->lookup[idx] = g_Lookup9_1412FCE30;
    t->mode[idx] = 9;
}
