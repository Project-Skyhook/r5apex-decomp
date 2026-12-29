// @decomp-flags /Oi-
// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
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
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}

struct Key
{
    byte pad[3];
    byte low;
    byte reserved[0x26];
    u16 high;
};
struct ConVar
{
    byte pad[0x6c];
    int value;
};
extern "C"
{
    extern Object g_Keys_141F105C0;
    extern Object g_Hardware_141F03730;
    extern ConVar* g_LowFill_141885A68;
    extern ConVar* g_GpuLevel_1418845D8;
}
}

// @decomp va=0x1403db3f0 symbol=SkipMaterialKey_1403DB3F0 status=cleaned name=SkipMaterialKey subsys=rendering
extern "C" DECOMP_NOINLINE bool SkipMaterialKey_1403DB3F0(void*, Key* key, bool* conditional)
{
    const char* name = key ? Call<0x20, const char*>(&g_Keys_141F105C0, key->low | (key->high << 8)) : "";
    const char* end = strchr(name, '?');
    if (!end || end == name)
    {
        *conditional = false;
        return false;
    }
    *conditional = true;
    char condition[256];
    size_t length = end - name;
    memcpy(condition, name, length);
    condition[length] = 0;
    char prefix = condition[0];
    const char* test = prefix != '!' ? condition : condition + 1;
    bool skip = true;
    if (!Compare_140466D30(test, "lowfill"))
        skip = g_LowFill_141885A68->value == 0;
    else if (!Compare_140466D30(test, "hdr"))
        skip = !Call<0xb8, int>(&g_Hardware_141F03730);
    else if (!Compare_140466D30(test, "srgb"))
        skip = !Call<0xd0, bool>(&g_Hardware_141F03730);
    else if (!Compare_140466D30(test, "srgb_gameconsole"))
        skip = true;
    else if (!Compare_140466D30(test, "srgb_pc"))
        skip = !Call<0xd0, bool>(&g_Hardware_141F03730);
    else if (!Compare_140466D30(test, "ldr"))
        skip = Call<0xb8, int>(&g_Hardware_141F03730) != 0;
    else if (!Compare_140466D30(test, "GPU>=3"))
        skip = g_GpuLevel_1418845D8->value < 3;
    else if (!Compare_140466D30(test, "GPU>=2"))
        skip = g_GpuLevel_1418845D8->value < 2;
    else if (!Compare_140466D30(test, "GPU>=1"))
        skip = g_GpuLevel_1418845D8->value < 1;
    else if (!Compare_140466D30(test, "GPU<2"))
        skip = g_GpuLevel_1418845D8->value >= 2;
    else if (!Compare_140466D30(test, "GPU<3"))
        skip = g_GpuLevel_1418845D8->value >= 3;
    else if (!Compare_140466D30(test, "GPU<1"))
        skip = g_GpuLevel_1418845D8->value >= 1;
    else if (!Compare_140466D30(test, "360"))
        skip = true;
    else if (!Compare_140466D30(test, "SonyPS3"))
        skip = true;
    else if (!Compare_140466D30(test, "gameconsole"))
        skip = true;
    return (prefix == '!') ^ skip;
}
