// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Node
{
    int left, right, parent, tag;
    const char* path;
    int state;
};
extern "C"
{
extern Node* g_Maps_14173CB98;
extern unsigned g_Capacity_14173CBA0;
extern int g_Count_14173CBB4, g_Last_14173CBBC;
const char* Search_14047C870(const char*, const char*);
void Copy_1411BD6D0(char*, const char*, size_t);
static DECOMP_NOINLINE Node* Links_14026E7C0(void*, int index)
{
    struct Nil : Node
    {
        Nil() { _ReadWriteBarrier(); left = right = parent = -1; tag = 1; }
    };
    static Nil invalid;
    return index == -1 ? &invalid : &g_Maps_14173CB98[index];
}
}
static FORCEINLINE bool Valid(int i)
{
    return unsigned(i) < g_Capacity_14173CBA0 && i <= g_Last_14173CBBC && Links_14026E7C0(nullptr, i)->left != i;
}
}

// @decomp va=0x14023e020 symbol=CopyMaps_14023E020 status=cleaned name=sub_14023e020 subsys=engine_core
extern "C" DECOMP_NOINLINE int CopyMaps_14023E020(const char* filter, bool twice, bool verbose, int max, int size, char (*out)[128])
{
    size_t len = 0;
    if (filter && *filter)
        len = strlen(filter);
    int found = 0;
    s64 position = 0;
    for (int pass = twice; pass >= 0; --pass)
    {
        if (position >= max)
            break;
        for (int i = 0; i < g_Count_14173CBB4; ++i)
        {
            if (position >= max)
                break;
            const char* path = Valid(i) ? g_Maps_14173CB98[i].path : "Invalid!!!";
            int state = Valid(i) ? g_Maps_14173CB98[i].state : 0;
            if (len && !Search_14047C870(path + 5, filter))
                continue;
            if (verbose)
            {
                char prefix[32];
                prefix[0] = 0;
                switch (state)
                {
                case 0:
                    Copy_1411BD6D0(prefix, "OUTDATED:  ", sizeof(prefix));
                    break;
                case 1:
                    Copy_1411BD6D0(prefix, "PENDING:  ", sizeof(prefix));
                    break;
                }
            }
            if (!state)
                continue;
            char* dest = out[position];
            if (size)
            {
                ptrdiff_t n = size;
                Copy_1411BD6D0(dest, path + 5, n);
                if (n > 0)
                    dest[n - 1] = 0;
            }
            ++found;
            ++position;
        }
    }
    return found;
}
