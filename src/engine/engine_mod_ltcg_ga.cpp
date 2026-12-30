// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_ops.h"
#include <intrin.h>
#include "tier0/platform.h"
#include <cstring>

namespace src_m1 {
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
} // namespace src_m1

// --- Merged from zqec_list61.cpp ---
namespace src_m2 {
namespace
{
struct Node
{
    int left, right, parent, tag;
    const char* path;
    int state;
};
struct Cmd
{
    int source, count;
    s64 offset;
    char text[1024];
    const char* args[64];
};
extern "C"
{
extern Node* g_Maps_14173CB98;
extern unsigned g_Capacity_14173CBA0;
extern int g_Count_14173CBB4, g_Last_14173CBBC;
const char* Search_14047C870(const char*, const char*);
void Copy_1411BD6D0(char*, const char*, size_t);
int Count_14023DEA0(const char*, bool, int*);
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

// @decomp va=0x14023e490 symbol=ListMaps_14023E490 status=cleaned name=sub_14023e490 subsys=engine_core
extern "C" DECOMP_NOINLINE void ListMaps_14023E490(Cmd* cmd)
{
    const char* filter = nullptr;
    if (cmd->count != 2 && cmd->count != 3)
        return;
    if (cmd->count == 2)
    {
        filter = cmd->args[1];
        if (!filter || !*filter)
            return;
        if (*filter == '*')
            filter = nullptr;
    }
    int pass = 0;
    int max = Count_14023DEA0(filter, true, &pass);
    if (max <= 0)
        return;
    size_t len = 0;
    if (filter && *filter)
        len = strlen(filter);
    int found = 0;
    for (pass = 1; pass >= 0; --pass)
    {
        if (found >= max)
            break;
        for (int i = 0; i < g_Count_14173CBB4; ++i)
        {
            if (found >= max)
                break;
            const char* path = Valid(i) ? g_Maps_14173CB98[i].path : "Invalid!!!";
            int state = 0;
            if (Valid(i))
                state = g_Maps_14173CB98[i].state;
            if (len && !Search_14047C870(path + 5, filter))
                continue;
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
            if (state)
                ++found;
        }
    }
}
} // namespace src_m2
