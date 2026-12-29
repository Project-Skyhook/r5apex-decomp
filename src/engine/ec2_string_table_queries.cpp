// Source Engine engine: CNetworkStringTable::FindStringTableIndex and CNetworkStringTable::VisitStringTableIndices helpers.
#include "tier0/platform.h"

namespace
{
struct StringDictionary
{
    struct Methods
    {
        void* reserved0;
        int (*Count)(StringDictionary*);
        void* reserved1[2];
        bool (*IsValidIndex)(StringDictionary*, int);
        void* reserved2;
        int (*Find)(StringDictionary*, const char*);
        void* reserved3[2];
        void* (*GetData)(StringDictionary*, int);
    }* methods;
};
struct StringTable
{
    struct Methods
    {
        void (*Destroy)(StringTable*, unsigned);
    }* methods;
    byte reserved0[0x18];
    int tick;
    byte reserved1[0x24];
    StringDictionary* names;
    StringDictionary* localNames;
};
}

// @decomp va=0x14025df30 symbol=FindStringTableIndex_14025DF30 status=cleaned name=CNetworkStringTable::FindStringTableIndex subsys=engine_core
extern "C" DECOMP_NOINLINE int FindStringTableIndex_14025DF30(StringTable* table, const char* value)
{
    int index = table->names->methods->Find(table->names, value);
    if (table->names->methods->IsValidIndex(table->names, index))
        return index;
    if (table->localNames)
    {
        index = table->localNames->methods->Find(table->localNames, value);
        if (table->localNames->methods->IsValidIndex(table->localNames, index))
            return -index;
    }
    return 0xffff;
}

// @decomp va=0x14025dfd0 symbol=VisitStringTableIndices_14025DFD0 status=cleaned name=CNetworkStringTable::VisitStringTableIndices subsys=engine_core
extern "C" DECOMP_NOINLINE void VisitStringTableIndices_14025DFD0(StringTable* table)
{
    for (int index = 0; index < table->names->methods->Count(table->names); ++index)
    {
    }
    if (table->localNames)
    {
        for (int index = 0; index < table->localNames->methods->Count(table->localNames); ++index)
        {
        }
    }
}

