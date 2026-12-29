// Source Engine: Looks up or inserts a named resource in CPrecacheSystem.
#include "tier0/platform.h"

namespace
{
struct Node
{
    virtual void Cache(void*, bool) = 0;
    const char* name;
    Node* next;
};
struct System
{
    void* vtable;
    Node* lists[1];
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

// @decomp va=0x1402a17d0 symbol=PrecacheSystem_Cache_1402A17D0 status=cleaned name=CPrecacheSystem::PrecacheSystem_Cache subsys=engine_core
extern "C" DECOMP_NOINLINE void PrecacheSystem_Cache_1402A17D0(System* system, void* context, int type, const char* name)
{
    for (Node* node = system->lists[type]; node; node = node->next)
    {
        if (!name || !Compare(name, node->name))
            node->Cache(context, true);
    }
}
