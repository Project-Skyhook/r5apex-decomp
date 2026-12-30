#pragma once
#include "tier1/utlvector.h"
#include <string.h>

namespace DataMapStorage
{
struct Names;
extern "C" void PhysPtrVector_Dtor(Names* names);
extern "C" void AppendName_1401B4AA0(CUtlVector<char*>* list, char** name);

struct Names
{
    const char* className;
    u64 length;
    CUtlVector<char*> entries;

    FORCEINLINE ~Names() { PhysPtrVector_Dtor(this); }

    template<size_t N>
    FORCEINLINE const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        value = static_cast<char*>(g_pMemAlloc_14D40B538->AllocImpl(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};
static_assert(sizeof(Names) == 0x30, "Data map names");
static_assert(offsetof(Names, entries) == 0x10, "Data map name vector");
}
