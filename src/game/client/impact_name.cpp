#include "tier0/platform.h"

namespace
{
struct ImpactEntry { char name[32]; byte data[0x3ef8 - 32]; };
extern "C" ImpactEntry g_ImpactTable_1681A1398[];
extern "C" void Impact_Reparse_1406E8B00(int, const char*);

extern "C" bool g_ParticleListDirty_14D413924;
}

// @decomp va=0x1405bd6a0 symbol=UpdateImpactName_1405BD6A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateImpactName_1405BD6A0(void*, void*, int index, const char* name)
{
    s64 remaining = 31;
    const char* input = name;
    const char* stored = g_ImpactTable_1681A1398[index].name;

    do
    {
        char ch = *stored;
        --remaining;
        if (ch != *input)
        {
            Impact_Reparse_1406E8B00(index, name);
            break;
        }
        if (!ch)
            break;
        ++stored;
        ++input;
    } while (remaining > 0);
    g_ParticleListDirty_14D413924 = true;
}
