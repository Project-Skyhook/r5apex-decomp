// Server setup parents for spawn list.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "vscript/script_instance.h"
#include <intrin.h>

using namespace ScriptBinding;

namespace SpawnList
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

struct Entry
{
    u8* entity;
    unsigned serial;
    u8 pad[12];
    Entry* next;
    const char* name;
    const char* className;
};

extern "C" Entry g_entities_14241F1A8[65536];
extern "C" Entry* g_first_14271F1A8;
struct Globals
{
    u8 pad[0x34];
    int maxClients;
    u8 pad2[0x40];
    u8* entries;
};
extern Globals* globals_14D4EC368;
extern u8* FindPicker_140DC23C0(u8*, void*);

static FORCEINLINE u8* Player()
{
    if (globals_14D4EC368->maxClients < 1)
        return nullptr;
    u8* player = *reinterpret_cast<u8**>(globals_14D4EC368->entries + 0x3c048);
    if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
        return player;
    return nullptr;
}

static DECOMP_NOINLINE bool Match_140CE36B0(const char* pattern, const char* name)
{
    while (*name && *pattern)
    {
        char a = *name, b = *pattern;
        if (a != b)
        {
            if (a >= 'A' && a <= 'Z') a += 32;
            if (b >= 'A' && b <= 'Z') b += 32;
            if (a != b)
                break;
        }
        ++name;
        ++pattern;
    }
    if (!*pattern)
        return !*name;
    if (*pattern == '*')
    {
        while (*++pattern == '*') {}
        if (!*pattern)
            return true;
        while (*name)
        {
            if (Match_140CE36B0(pattern, name))
                return true;
            ++name;
        }
    }
    return false;
}

static FORCEINLINE Entry* Next(u8* previous)
{
    if (previous)
    {
        int handle = *reinterpret_cast<int*>(previous + 8);
        return g_entities_14241F1A8[handle == -1 ? 0xffff : handle & 0xffff].next;
    }
    return g_first_14271F1A8;
}

static DECOMP_NOINLINE u8* FindByName_140D37240(void*, u8* current, const char* name, u8* self, u8* activator, u8* caller, void*)
{
    if (!name || !*name)
        return nullptr;
    if (*name == '!')
    {
        if (current)
            return nullptr;
        if (!Compare_140466D30(name + 1, "player"))
            return Player();
        if (!Compare_140466D30(name + 1, "activator"))
            return activator;
        if (!Compare_140466D30(name + 1, "caller"))
            return caller;
        if (!Compare_140466D30(name + 1, "picker"))
        {
            u8* picked = nullptr;
            if (Player())
                picked = FindPicker_140DC23C0(Player(), nullptr);
            return picked;
        }
        return !Compare_140466D30(name + 1, "self") ? self : nullptr;
    }

    for (Entry* entry = Next(current); entry; entry = entry->next)
    {
        if (entry->entity && entry->name &&
            (entry->name == name || Match_140CE36B0(name, entry->name)))
            return entry->entity;
    }
    return nullptr;
}

__declspec(dllexport) u8* FindNamedEntity(u8* current, const char* name, u8* self, u8* activator, u8* caller)
{
    return FindByName_140D37240(g_entities_14241F1A8, current, name, self, activator, caller, nullptr);
}

struct Entity
{
    struct Methods { void* pad[31]; void (*SetParent)(Entity*, Entity*, int); };
    Methods* methods;
    char pad[0x50];
    short index;
    char gap[0x478 - 0x5a];
    const char* parent;
};
struct Spawn
{
    Entity* entity;
    int depth, order;
    Entity* deferredParent;
    const char* attachment;
};
struct StringPool;
extern StringPool g_Pool_1657893A8;
extern const char* Pool_14047BDA0(StringPool*, const char*);
extern const char* FindChar_14119E744(const char*, int);
inline const char* String(const char* name) { return name ? name : ""; }
inline Entity* Find(const char* name)
{
    return reinterpret_cast<Entity*>(FindByName_140D37240(g_entities_14241F1A8, nullptr, String(name), nullptr, nullptr, nullptr, nullptr));
}
inline const char* NextToken(char* out, const char* text)
{
    if (!text || !*text)
    {
        *out = 0;
        return nullptr;
    }
    while (*text != ',' && *text)
        *out++ = *text++;
    *out = 0;
    if (!*text)
        return text;
    return ++text;
}
inline const char* Pooled(const char* text)
{
    if (*text)
    {
        const char* pooled = Pool_14047BDA0(&g_Pool_1657893A8, text);
        if (!pooled || !*pooled)
            return nullptr;
        return pooled;
    }
    return nullptr;
}
}
using namespace SpawnList;

// @decomp va=0x140d670c0 symbol=SetupParentsForSpawnList status=cleaned name=SetupParentsForSpawnList subsys=server_and_world
extern "C" void SetupParentsForSpawnList(int count, Spawn* list)
{
    for (int i = count - 1; i >= 0; --i)
    {
        Entity* entity = list[i].entity;
        if (!entity)
            continue;
        if (FindChar_14119E744(String(entity->parent), ','))
        {
            char token[256];
            const char* attachment = NextToken(token, String(entity->parent));
            entity->parent = Pooled(token);
            list[i].deferredParent = Find(entity->parent);
            list[i].attachment = attachment;
        }
        else
        {
            Entity* parent = Find(entity->parent);
            if (parent && parent->index != -1)
                entity->methods->SetParent(entity, parent, -1);
        }
    }
}
