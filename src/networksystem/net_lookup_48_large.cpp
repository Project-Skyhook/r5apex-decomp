// Source Engine networksystem: searches fixed 0x48-byte network record table.
#include "tier0/platform.h"

namespace
{
struct Record
{
    const char* name;
    byte pad[40];
};
struct Directory
{
    byte reserved[0x22530];
    Record records[40];
    size_t count;
};

static FORCEINLINE int Compare(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}

// @decomp va=0x14035da00 symbol=FindNetRecord_14035DA00 status=cleaned name=FindNetRecord48 subsys=network
extern "C" DECOMP_NOINLINE Record* FindNetRecord_14035DA00(const char* name, Directory* directory)
{
    for (size_t i = 0; i < directory->count; ++i)
    {
        Record& row = directory->records[i];
        if (!Compare(row.name, name))
            return &row;
    }
    return nullptr;
}
