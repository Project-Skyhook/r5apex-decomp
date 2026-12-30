// @decomp-ltcg
#include "tier1/stricmp.h"

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

// @decomp va=0x1409037f0 symbol=SortClientNames_1409037F0 status=cleaned name=SortClientNames subsys=client_entities
extern "C" DECOMP_NOINLINE void SortClientNames_1409037F0(const char** a, const char** b, const char** c)
{
    if (Compare_140466D30(*b, *a) < 0)
    {
        const char* temp = *b;
        *b = *a;
        *a = temp;
    }
    if (Compare_140466D30(*c, *b) < 0)
    {
        const char* temp = *c;
        *c = *b;
        *b = temp;
        if (Compare_140466D30(*b, *a) < 0)
        {
            temp = *b;
            *b = *a;
            *a = temp;
        }
    }
}

// @decomp va=0x1408e4940 symbol=ParseClientBoolean_1408E4940 status=cleaned name=ParseClientBoolean subsys=client_entities
extern "C" DECOMP_NOINLINE bool ParseClientBoolean_1408E4940(const char* text, bool* out)
{
    if (*text == '1' && !text[1])
    {
        *out = true;
        return true;
    }
    if (*text == '0' && !text[1])
    {
        *out = false;
        return true;
    }
    if (!Compare_140466D30(text, "true"))
    {
        *out = true;
        return true;
    }
    if (!Compare_140466D30(text, "false"))
    {
        *out = false;
        return true;
    }
    return false;
}

namespace
{
struct NameRecord { const char* name; u64 data[2]; };

FORCEINLINE void Swap(NameRecord* left, NameRecord* right)
{
    NameRecord temp = *left;
    *left = *right;
    *right = temp;
}
}

// @decomp va=0x140714480 symbol=SortNameRecords_140714480 status=cleaned name=SortNameRecords subsys=client_entities
extern "C" DECOMP_NOINLINE void SortNameRecords_140714480(NameRecord* a, NameRecord* b, NameRecord* c)
{
    if (Compare_140466D30(b->name, a->name) < 0)
        Swap(b, a);
    if (Compare_140466D30(c->name, b->name) < 0)
    {
        Swap(c, b);
        if (Compare_140466D30(b->name, a->name) < 0)
            Swap(b, a);
    }
}
