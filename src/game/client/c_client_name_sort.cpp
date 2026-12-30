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
