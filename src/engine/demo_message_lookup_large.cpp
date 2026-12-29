// Source Engine: Case-insensitive lookup for demo message descriptors including __DEMOMESSAGE__.

#include "tier0/platform.h"

namespace
{
struct Message
{
    byte pad[48];
    const char* name;
    byte reserved[32];
};
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" Message g_DemoMessage_141718500;
extern "C" Message* g_Messages_14B383418;
extern "C" int g_Count_14B383370;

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

// @decomp va=0x1402817c0 symbol=FindDemoMessage_1402817C0 status=cleaned name=FindDemoMessage_1402817C0 subsys=engine_core
extern "C" DECOMP_NOINLINE Message* FindDemoMessage_1402817C0(const char* name)
{
    if (!Compare_140466D30(name, "__DEMOMESSAGE__"))
        return &g_DemoMessage_141718500;
    for (int i = 0; i < g_Count_14B383370; ++i)
    {
        if (!Compare(name, g_Messages_14B383418[i].name))
            return &g_Messages_14B383418[i];
    }
    return nullptr;
}
