// Server find target.
#include "tier0/platform.h"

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


static FORCEINLINE byte Lower(byte value)
{
    return byte(value - 'A') <= 25 ? byte(value + 32) : value;
}

static DECOMP_NOINLINE bool Matches_140CE36B0(const char* pattern, const char* value)
{
    while (*value && *pattern)
    {
        if (*value != *pattern && Lower(*value) != Lower(*pattern))
            break;
        ++value;
        ++pattern;
    }
    if (!*pattern)
        return !*value;
    if (*pattern != '*')
        return false;
    while (*pattern == '*')
        ++pattern;
    if (!*pattern)
        return true;
    while (*value)
    {
        if (Matches_140CE36B0(pattern, value))
            return true;
        ++value;
    }
    return false;
}

struct Entity
{
    struct Methods
    {
        void* pad[0x230 / 8];
        bool (*IsAI)(Entity*);
        void* gap[(0x2e8 - 0x238) / 8];
        bool (*IsPlayer)(Entity*);
    } *methods;
    int handle;
    byte reserved[0x78 - 12];
    const char* className;
    byte gap[0x238 - 0x80];
    const char* name;
};
struct Entry
{
    Entity* entity;
    byte reserved[16];
    Entry* next;
    byte pad[16];
};
struct Slots { byte pad[0x3c040]; Entity* items[1]; };
struct Globals { byte pad[0x78]; Slots* slots; };
struct Context { byte pad[0x6c]; int index; };
extern "C" Context* g_context_1423A4CC8;
extern "C" Globals* g_server_14D4EC368;
extern "C" Entry g_Entries_14241F1A8[];
extern "C" Entry* g_First_14271F1A8;
extern "C" Entity* Current_140DC23C0(Entity*, int);
extern "C" int ParseInt_1411ADD80(const char*);

static FORCEINLINE Entity* Next(Entity* previous)
{
    Entry* entry;
    if (!previous)
        entry = g_First_14271F1A8;
    else
    {
        unsigned index = previous->handle == -1 ? 0xffffu : previous->handle & 0xffffu;
        entry = &g_Entries_14241F1A8[index];
        if (!entry)
            return nullptr;
        entry = entry->next;
    }
    return entry ? entry->entity : nullptr;
}

static FORCEINLINE bool Match(Entity* entity, const char* name)
{
    const char* target = entity->name;
    if (target && (target == name || (!Compare_140466D30("!player", name)
        ? entity->methods->IsPlayer(entity) : Matches_140CE36B0(name, target))))
        return true;
    const char* cls = entity->className;
    return cls && (cls == name || Matches_140CE36B0(name, cls));
}
}

// @decomp va=0x140d304c0 symbol=FindTarget_140D304C0 status=cleaned name=FindTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* FindTarget_140D304C0(Entity* player, const char* name, Entity* previous)
{
    if (!Compare_140466D30(name, ""))
    {
        if (previous)
            return nullptr;
        return player ? Current_140DC23C0(player, g_context_1423A4CC8->index) : nullptr;
    }
    int index = ParseInt_1411ADD80(name);
    if (index > 0)
    {
        if (previous)
            return nullptr;
        return short(index) == -1 ? nullptr : g_server_14D4EC368->slots->items[short(index)];
    }
    if (!Compare_140466D30(name, "ai"))
    {
        while ((previous = Next(previous)) != nullptr)
            if (previous->methods->IsAI(previous))
                return previous;
    }
    else
    {
        while ((previous = Next(previous)) != nullptr)
            if (Match(previous, name))
                return previous;
    }
    return nullptr;
}
