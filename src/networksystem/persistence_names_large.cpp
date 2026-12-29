// Source Engine networksystem: interns persistence field name strings.
#include "tier0/platform.h"
#include <string.h>
#include <ctype.h>

namespace PersistenceStrings
{
extern "C" size_t g_Count_167110C20;
extern "C" size_t g_Used_167110C28;
extern "C" char g_Data_167110C30[0x30000];
extern "C" const char* g_Names_167168C40[4096];
extern "C" void Error_140464C60(const char*, ...);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" int Lower_1411BC5AC(int);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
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
using namespace PersistenceStrings;

// @decomp va=0x14035d650 symbol=InternPersistenceName_14035D650 status=cleaned name=InternPersistenceName subsys=network
extern "C" DECOMP_NOINLINE const char* InternPersistenceName_14035D650(const char* name)
{
    for (size_t i = 0; i < g_Count_167110C20; ++i)
    {
        if (!Compare_140466D30(g_Names_167168C40[i], name))
            return g_Names_167168C40[i];
    }

    size_t length = strlen(name) + 1;
    if (sizeof(g_Data_167110C30) - g_Used_167110C28 < length || g_Count_167110C20 >= 4096)
    {
        Error_140464C60("PERSISTENT DATADEF: Out of room allocating '%s'. %llu/%llu strings already allocated, %llu/%llu bytes already used.\n",
            name, g_Count_167110C20, 4096ull, g_Used_167110C28, 0x30000ull);
        return nullptr;
    }

    char* buffer = g_Data_167110C30 + g_Used_167110C28;
    Copy_1411BD6D0(buffer, name, length);
    if (s64(length) > 0)
        buffer[length - 1] = 0;
    char* p = buffer;
    if (p && length)
    {
        for (size_t left = length - 1; left; --left)
        {
            if (!*p)
                goto done;
            *p = char(Lower_1411BC5AC(*p));
            ++p;
        }
        *p = 0;
    }
done:
    g_Used_167110C28 += length;
    g_Names_167168C40[g_Count_167110C20++] = buffer;
    return buffer;
}
