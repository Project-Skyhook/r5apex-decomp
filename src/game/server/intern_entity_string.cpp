#include <intrin.h>
// @decomp-ltcg
#include "tier1/utlvector.h"
#include <cstring>
#include "tier1/stricmp.h"

namespace
{
extern "C" CUtlVector<char*> g_EntityNames_165789558;
extern "C" void GrowVector_1401EE690(CUtlVector<char*>*, int);
extern "C" char* CopyName_1411BD6D0(char*, const char*, size_t);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

static FORCEINLINE void Terminate(char* dest, s64 n)
{
    unsigned __int64 length;
    _addcarry_u64(0, n - 1, 0, &length);
    dest[length] = 0;
}

static FORCEINLINE char* DuplicateName(const char* name)
{
    int size = static_cast<int>(strlen(name));
    IMemAlloc* alloc = MemAlloc_Get();
    s64 length = s64(size) + 1;
    char* copy = static_cast<char*>(alloc->AllocImpl(length));
    CopyName_1411BD6D0(copy, name, length);
    if (length > 0)
        Terminate(copy, length);
    return copy;
}
}

// @decomp va=0x140b657a0 symbol=InternEntityString_140B657A0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE int InternEntityString_140B657A0(const char* name)
{
    int idx = 0;
    int count = g_EntityNames_165789558.Count();
    if (count > 0)
    {
        char** p = g_EntityNames_165789558.Base();
        for (; idx < count; ++idx, ++p)
        {
            if (!Compare_140466D30(*p, name))
                return idx;
        }
    }
    char* copy = DuplicateName(name);
    s32 oldSize = g_EntityNames_165789558.Count();
    GrowVector_1401EE690(&g_EntityNames_165789558, 1);
    g_EntityNames_165789558[oldSize] = copy;
    return g_EntityNames_165789558.Count() - 1;
}
