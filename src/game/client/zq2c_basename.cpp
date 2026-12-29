#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Engine
{
    struct Table
    {
        void* slots[0x690 / 8];
        const char* (*GetMapPath)(Engine*);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" char g_MapName_16A2DCA90[];
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" char* Lowercase_1411C1878(char*);

static FORCEINLINE const char* Path()
{
    return g_Engine_14D415040->methods->GetMapPath(g_Engine_14D415040);
}

static FORCEINLINE const char* Last(char match)
{
    const char* text = Path();
    const char* end = text;
    size_t count = strlen(text);
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(end), count, &address);
    end = reinterpret_cast<const char*>(address);
    while (count)
    {
        --end;
        --count;
        if (*end == match)
            return end;
    }
    return nullptr;
}
}

// @decomp va=0x1408b1a70 symbol=MapBaseName_1408B1A70 status=cleaned name=MapBaseName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* MapBaseName_1408B1A70()
{
    // Skip the last path separator, or use the entire path when neither occurs.
    const char* separator = (Last('/') > Last('\\') ? Last('/') : Last('\\'));
    const char* file = reinterpret_cast<const char*>(reinterpret_cast<u64>(separator) + 1);
    if (file <= Path())
        file = Path();
    const char* dot = Last('.');
    if (!dot)
    {
        size_t len = strlen(Path());
        dot = Path() + len;
    }
    size_t capacity = static_cast<int>(dot - file) + s64(1);
    Copy_1411BD6D0(g_MapName_16A2DCA90, file, capacity);
    if (static_cast<s64>(capacity) > 0)
        g_MapName_16A2DCA90[capacity - 1] = 0;
    Lowercase_1411C1878(g_MapName_16A2DCA90);
    return g_MapName_16A2DCA90;
}
