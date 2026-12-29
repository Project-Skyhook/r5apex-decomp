// Source Engine filesystem: NextPath implementation.
#include "tier0/platform.h"

namespace
{
struct Pack
{
    byte reserved[0x68];
    bool temporary;
};
struct PathId
{
    bool restricted;
    u16 symbol;
};
struct SearchPath
{
    int storeId;
    PathId* pathId;
    byte reserved[0x10];
    Pack* pack;
    bool excluded;
};
struct VisitedPaths
{
    int* ids;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};
struct Search
{
    int index;
    u16 pathId;
    SearchPath* paths;
    size_t capacity;
    ptrdiff_t growth;
    int count;
    VisitedPaths visited;
    byte reserved[0x40];
    int mode;
};

extern "C" u16 g_TemporaryPathId_14172DC8C;
extern "C" u16 g_TemporaryPackId_14172DA2C;
extern "C" bool VisitedPaths_CheckAndAdd_14037DCF0(VisitedPaths*, const int*);
}

// @decomp va=0x14038bf60 symbol=NextPath_14038BF60 status=cleaned name=NextPath subsys=files_and_rpak
extern "C" DECOMP_NOINLINE SearchPath* NextPath_14038BF60(Search* search)
{
    ++search->index;
    SearchPath* path = nullptr;
    for (; search->index < search->count; ++search->index)
    {
        path = &search->paths[search->index];
        int mode = search->mode;
        if (mode == 1)
        {
            if (path->pack)
                continue;
        }
        else
        {
            if (static_cast<unsigned>(mode - 2) > 1)
                goto checkFour;
            if (!path->pack)
                continue;
            if (mode == 3)
                goto checkExcluded;
checkFour:
            if (mode != 4)
                goto checkId;
checkExcluded:
            if (path->excluded)
                continue;
        }

checkId:
        u16 id = search->pathId;
        PathId* actual = path->pathId;
        bool rejected;
        if (id == 0xffff)
            rejected = actual->restricted;
        else if (id == g_TemporaryPathId_14172DC8C)
        {
            u16 special = *reinterpret_cast<volatile u16*>(&g_TemporaryPackId_14172DA2C);
            if (actual->symbol != special || !path->pack || !path->pack->temporary)
                continue;
            goto visit;
        }
        else
            rejected = actual->symbol != id;
        if (rejected)
            continue;
visit:
        if (!VisitedPaths_CheckAndAdd_14037DCF0(&search->visited, &path->storeId))
            break;
    }
    return search->index < search->count ? path : nullptr;
}
