// Server CTriggerViewProxy helper: spawn view proxy.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "vscript/script_instance.h"
#include <intrin.h>

using namespace ScriptBinding;

namespace FireTargets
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
    u8 pad[16];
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

extern void Spawn_140CFA810(u8*);
extern void SetMoveType_140CFA4A0(u8*, int, int);
extern void SetSolid_140B72690(void*, int);
extern void UpdateTransform_140D00790(u8*);
struct Vector { float x, y, z; };
extern Vector zero_167215060;

static FORCEINLINE void CopyOrigin(u8* entity, Vector& dest)
{
    if (u8(*reinterpret_cast<unsigned*>(entity + 0x230) >> 11) & 1)
        UpdateTransform_140D00790(entity);
    auto origin = reinterpret_cast<unsigned*>(entity + 0x450);
    auto data = reinterpret_cast<unsigned*>(&dest);
    data[0] = origin[0];
    data[1] = origin[1];
    data[2] = origin[2];
}

static FORCEINLINE void SetByte(u8* self, int offset, byte value)
{
    if (self[offset] != value)
    {
        short index = *reinterpret_cast<short*>(self + 0x58);
        if (index != -1)
            _InterlockedOr16(reinterpret_cast<short*>(globals_14D4EC368->entries) + index + 32, 0x200);
        self[offset] = value;
    }
}
}
using namespace FireTargets;

// @decomp va=0x140e2dc90 symbol=SpawnViewProxy_140E2DC90 status=cleaned name=CTriggerViewProxy::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnViewProxy_140E2DC90(u8* self)
{
    Spawn_140CFA810(self);
    SetMoveType_140CFA4A0(self, 9, 0);
    SetSolid_140B72690(self + 0x328, 0);
    SetByte(self, 0xe3, 0);
    SetByte(self, 0xdd, 2);
    CopyOrigin(self, *reinterpret_cast<Vector*>(self + 0xb3c));
    auto name = *reinterpret_cast<const char**>(self + 0xb20);
    auto& target = *reinterpret_cast<u8**>(self + 0xb18);
    target = FindByName_140D37240(g_entities_14241F1A8, nullptr, name ? name : "", nullptr, nullptr, nullptr, nullptr);
    *reinterpret_cast<int*>(self + 0xb34) = 0;
    auto& weight = *reinterpret_cast<float*>(self + 0xb6c);
    weight = weight < 0 ? 0 : weight > 1 ? 1 : weight;
    auto entity = target;
    auto& offset = *reinterpret_cast<Vector*>(self + 0xb60);
    offset.x = zero_167215060.x;
    _ReadWriteBarrier();
    offset.y = zero_167215060.y;
    _ReadWriteBarrier();
    offset.z = zero_167215060.z;
    if (entity)
        CopyOrigin(entity, *reinterpret_cast<Vector*>(self + 0xb48));
}
