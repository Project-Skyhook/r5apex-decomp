// Server CPathCorner helper: draw path corner.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "vscript/script_instance.h"
#include <intrin.h>

using namespace ScriptBinding;

namespace PathCorner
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

struct Vector { float x, y, z; };
struct __declspec(align(16)) Matrix { float m[3][4]; };
struct Debug
{
    struct Methods
    {
        void* pad;
        void (*Box)(Debug*, const Matrix&, const Vector&, const Vector&, int, int, int, int, bool, float);
        void* pad2[3];
        void (*Line)(Debug*, const Vector&, const Vector&, int, int, int, bool, float);
    };
    Methods* methods;
};
struct ConVar { char pad[0x6c]; int value; };
extern Debug* g_Debug_14D4ECC50;
extern ConVar* g_Box_14234A6C8;
extern ConVar* g_Line_1427C3E78;
extern Vector g_Zero_167215070;
extern void AngleMatrix_14042CFC0(const Vector&, Matrix&);
extern const Vector& GetOrigin_140B38600(u8*);
extern void Calculate_140D00790(u8*);
extern void DrawBase_140CE57B0(u8*);
inline void DrawBox(const Vector& pos, const Vector& mins, const Vector& maxs)
{
    Matrix mat;
    AngleMatrix_14042CFC0(g_Zero_167215070, mat);
    mat.m[0][3] = pos.x;
    mat.m[1][3] = pos.y;
    mat.m[2][3] = pos.z;
    if (g_Debug_14D4ECC50)
        g_Debug_14D4ECC50->methods->Box(g_Debug_14D4ECC50, mat, mins, maxs, 255, 100, 100, 0, !g_Box_14234A6C8->value, 0.0f);
}
inline void DrawLine(const Vector& start, const Vector& end, int depth, int green)
{
    if (g_Debug_14D4ECC50)
        g_Debug_14D4ECC50->methods->Line(g_Debug_14D4ECC50, start, end, 255, green, 100, !depth, 0.0f);
}
}
using namespace PathCorner;

// @decomp va=0x140d74b80 symbol=DrawPathCorner status=cleaned name=CPathCorner::vfunc_34 subsys=server_and_world
extern "C" void DrawPathCorner(u8* self)
{
    if (self[0x5e0] & 0x24)
    {
        Vector bounds[2];
        bounds[0].z = bounds[0].y = bounds[0].x = 10;
        _ReadWriteBarrier();
        bounds[1].z = bounds[1].y = bounds[1].x = -10;
        if (u8(*reinterpret_cast<unsigned*>(self + 0x230) >> 11) & 1)
            Calculate_140D00790(self);
        DrawBox(*reinterpret_cast<Vector*>(self + 0x450), bounds[1], bounds[0]);
        const char* name = *reinterpret_cast<const char**>(self + 0xd0);
        if (name)
        {
            u8* entity = FindByName_140D37240(g_entities_14241F1A8, nullptr, name, nullptr, nullptr, nullptr, nullptr);
            if (entity)
                DrawLine(GetOrigin_140B38600(self), GetOrigin_140B38600(entity), g_Line_1427C3E78->value, 100);
        }
        name = *reinterpret_cast<const char**>(self + 0xb18);
        if (name)
        {
            u8* entity = FindByName_140D37240(g_entities_14241F1A8, nullptr, name, nullptr, nullptr, nullptr, nullptr);
            if (entity)
                DrawLine(GetOrigin_140B38600(self), GetOrigin_140B38600(entity), g_Line_1427C3E78->value, 192);
        }
    }
    DrawBase_140CE57B0(self);
}
