// Clears listed flags and marks platform items matching parsed list IDs.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Item
{
    byte platform;
    bool listed;
    byte pad[6];
    u64 id;
    byte details[32];
};

struct Node
{
    byte pad[16];
    const char* text;
    Node* next;
};

extern "C" Item g_Items_14C1174E0[200];
extern "C" const char* g_Names_1412FF740[8];
extern "C" const char* FindChar_14119E744(const char*, int);
extern "C" u64 ParseNumber_1411ADDDC(const char*, char**, int);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE int Compare_140466D30(const char* left, const char* right)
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

// @decomp va=0x140328d00 symbol=MarkListedItems_140328D00 status=cleaned name=MarkListedItems subsys=network
extern "C" DECOMP_NOINLINE void MarkListedItems_140328D00(Node* list)
{
    for (unsigned i = 0; i < 200; ++i)
        g_Items_14C1174E0[i].listed = false;

    for (; list; list = list->next)
    {
        const char* text = list->text;
        const char* separator = FindChar_14119E744(text, '-');
        if (!separator)
            continue;
        u64 id = ParseNumber_1411ADDDC(separator + 1, nullptr, 0);
        if (!id)
            continue;
        char name[17];
        size_t count = _mm_cvtsi128_si64(_mm_cvtsi64_si128(separator - text)) + 1;
        size_t length = count < sizeof(name) ? count : sizeof(name);
        Copy_1411BD6D0(name, text, length);
        if (s64(length) > 0)
            name[length - 1] = 0;

        byte platform;
        for (unsigned index = 0; index < 8; ++index)
            if (!Compare_140466D30(g_Names_1412FF740[index], name))
            {
                platform = byte(index);
                goto found;
            }
        _ReadWriteBarrier();
        platform = 8;
    found:
        _ReadWriteBarrier();
        if (platform == 8)
            continue;
        for (int i = 0; unsigned(i) < 200u; ++i)
        {
            if (g_Items_14C1174E0[i].id == id && g_Items_14C1174E0[i].platform == platform)
            {
                g_Items_14C1174E0[i].listed = true;
                break;
            }
        }
    }
}
