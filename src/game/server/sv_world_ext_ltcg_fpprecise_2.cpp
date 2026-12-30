// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "vscript/script_instance.h"
#include <intrin.h>

// --- Merged from sw3_start_observer_large.cpp ---
namespace src_u0 {
// Server start observer mode.
namespace ObserverMode
{
struct Vector { float x, y, z; };
struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Player* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x68 - 0x5a];
    const char* model;
    void* reserved;
    const char* className;
    char gap2[0x310 - 0x80];
    Handle parent;
    char gap3[0x628c - 0x314];
    Vector position;
};
struct Engine
{
    struct Methods { void* pad[0x1b0/8]; float (*Replay)(Engine*, int); };
    Methods* methods;
};
extern Engine* g_Engine_14D4EC388;
extern Vector g_Invalid_141F06DE0;
extern const char* Name_140B61E30(Player*);
extern void Warning_1408DDB70(const char*, ...);
extern void SetMode_140DBC760(Player*, int);
extern void Update_140DBD0C0(Player*);
inline const char* String(const char* name) { if (!name) return ""; return name; }
}
using namespace ObserverMode;

// @decomp va=0x140dd5f20 symbol=StartObserverMode status=cleaned name=StartObserverMode subsys=server_and_world
extern "C" void StartObserverMode(Player* self, int mode)
{
    if (mode < 1 || mode > 8)
    {
        Warning_1408DDB70("Invalid mode %d specified", mode);
        return;
    }
    if ((mode == 2 || mode == 3) && g_Invalid_141F06DE0.x == self->position.x &&
        g_Invalid_141F06DE0.y == self->position.y && g_Invalid_141F06DE0.z == self->position.z)
    {
        Warning_1408DDB70("Cannot start a static observer mode until the static position/angles have been initialized. See SetObserverModeStaticPosition");
        return;
    }
    if (Player* parent = self->parent.Get())
    {
        const char* name = Name_140B61E30(self);
        const char* type = String(self->className);
        const char* model = String(self->model);
        const char* parentName = Name_140B61E30(parent);
        const char* parentType = String(parent->className);
        const char* parentModel = String(parent->model);
        Warning_1408DDB70("Cannot enter observer mode while parented. %s (class %s, model %s) is still parented to %s (class %s, model %s).",
            name, type, model, parentName, parentType, parentModel);
        return;
    }
    if (mode == 5 && g_Engine_14D4EC388->methods->Replay(g_Engine_14D4EC388, self->index != -1 ? self->index : 0) == 0)
    {
        Warning_1408DDB70("Cannot enter OBS_MODE_IN_EYE without being in a replay.");
        return;
    }
    SetMode_140DBC760(self, mode);
    Update_140DBD0C0(self);
}
} // namespace src_u0

// --- Merged from sw4_view_proxy_large.cpp ---
namespace src_u1 {
// Server CTriggerViewProxy helper: spawn view proxy.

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
} // namespace src_u1

// --- Merged from sw4_wildcard_large.cpp ---
namespace src_u2 {
// Server get ent array by name wild card.

using namespace ScriptBinding;

namespace WildcardSearch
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

extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE const char* Name(VM* vm)
{
    auto& arg = vm->args[1];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return nullptr;
    }
    return arg.stringObject + 0x40;
}
}
using namespace WildcardSearch;

// @decomp va=0x140e46d50 symbol=GetEntArrayByNameWildCard_140E46D50 status=cleaned name=GetEntArrayByNameWildCard subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetEntArrayByNameWildCard_140E46D50(VM* vm)
{
    const char* name = Name(vm);
    if (!name || !*name)
    {
        Error_1408DDB70("GetEntArrayByNameWildCard: Empty or null string given.\n");
        return 0;
    }
    NewArray_141062040(vm, 0);
    u8* entity = FindByName_140D37240(g_entities_14241F1A8, nullptr, name, nullptr, nullptr, nullptr, nullptr);
    while (entity)
    {
        if (!(u8(*reinterpret_cast<u32*>(entity + 0xd8) >> 6) & 1))
        {
            Value* instance = GetInstance_140B5EB70(entity);
            if (!instance)
                continue;
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
        entity = FindByName_140D37240(g_entities_14241F1A8, entity, name, nullptr, nullptr, nullptr, nullptr);
    }
    return 1;
}

namespace
{
struct PathTrack
{
    u8 pad[0xb10];
    int target;
    int limit;
    int count;
};
struct PathCorner
{
    byte pad[0xb18];
    const char* nextName;
    int reserved;
    int track;
};
extern "C" PathTrack** g_PathTracks_165C561A8;
extern "C" u8 g_BaseEntityType_142895798[];
extern "C" u8 g_PathCornerType_142899510[];
extern "C" PathCorner* CastPathCorner_14119FA5C(u8*, int, void*, void*, int);
}

// @decomp va=0x140d74dc0 size=145 symbol=PathCorner_FindNext_140D74DC0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE PathCorner* PathCorner_FindNext_140D74DC0(PathCorner* self)
{
    const char* name = self->nextName;
    if (!name)
        return nullptr;
    u8* entity = FindByName_140D37240(g_entities_14241F1A8, nullptr, name, nullptr, nullptr, nullptr, nullptr);
    PathCorner* next = CastPathCorner_14119FA5C(entity, 0, g_BaseEntityType_142895798, g_PathCornerType_142899510, 0);
    if (!next || next->track == -1)
        return nullptr;
    PathTrack* track = g_PathTracks_165C561A8[next->track];
    if (!track || track->count >= track->limit || track->target == -1)
        return nullptr;
    return next;
}

extern "C" const char* GetKeyStr_140C947A0(u8*);
extern "C" void TriggerThink_140E2D520(u8*);
extern "C" void EntSetNextThink_140B5CEC0(u8*, float, const char*);

// @decomp va=0x140e2be70 size=203 symbol=CTriggerTarget_InputSetTarget_140E2BE70 status=cleaned name=sub_140e2be70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerTarget_InputSetTarget_140E2BE70(u8* self, u8* input)
{
    const char* s = GetKeyStr_140C947A0(input + 0x10);
    if (!s || s[0] == '\0')
        s = nullptr;
    *reinterpret_cast<const char**>(self + 0xd0) = s;
    const char* name = GetKeyStr_140C947A0(input + 0x10);

    const char* lookupName = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(name))));
    u8* target = FindByName_140D37240(g_entities_14241F1A8, nullptr, lookupName, nullptr, nullptr, nullptr, nullptr);
    u32& handle = *reinterpret_cast<u32*>(self + 0xb14);
    handle = target ? *reinterpret_cast<u32*>(target + 8) : ~0u;
    *reinterpret_cast<u32*>(self + 0xb70) = 0;
    u32 value = handle;
    if (value == ~0u)
        return;
    Entry& slot = g_entities_14241F1A8[u32(u16(value))];
    if (slot.serial == value >> 16 && slot.entity)
    {
        *reinterpret_cast<void (**)(u8*)>(self + 0x38) = TriggerThink_140E2D520;
        EntSetNextThink_140B5CEC0(self, *reinterpret_cast<float*>(globals_14D4EC368->pad + 0x10), nullptr);
    }
}

// @decomp va=0x140d69590 size=128 symbol=Entity_FindAndCheckTarget_140D69590 status=cleaned name=sub_140d69590 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_FindAndCheckTarget_140D69590(u8* self, u8* arg)
{
    const char* name = *reinterpret_cast<const char**>(self + 0xb10);
    if (name)
    {
        u8* ent = FindByName_140D37240(g_entities_14241F1A8, nullptr, name, nullptr, arg, nullptr, nullptr);
        using Flags = u32 (*)(u8*);
        using Allows = bool (*)(u8*, u8*);
        return !ent || !(reinterpret_cast<Flags>((*reinterpret_cast<void***>(ent))[32])(ent) & (1u << 28)) ||
            reinterpret_cast<Allows>((*reinterpret_cast<void***>(ent))[69])(ent, arg);
    }
    return true;
}

extern "C" const char* LookupKey_14047BDA0(void*, const char*);
extern "C" u8 g_Dict1_1657893A8[];
extern "C" const char* GetEntDebugName_140B61E30(void*);
extern "C" void FatalError_140464C60(const char*, ...);
extern "C" const char* FindCharacter_14119E744(const char*, int);

static FORCEINLINE u8* LookupNamedParent(const char* name)
{
    if (FindCharacter_14119E744(name, ','))
    {
        char buf[0x100];
        char* dst = buf;
        if (*name)
        {
            while (*name != ',' && *name)
                *dst++ = *name++;
            *dst = 0;
        }
        else
            buf[0] = 0;
        if (buf[0])
        {
            const char* found = LookupKey_14047BDA0(g_Dict1_1657893A8, buf);
            name = (found && found[0]) ? found : nullptr;
        }
        else
        {
            name = nullptr;
        }
    }
    return FindByName_140D37240(g_entities_14241F1A8, nullptr, name ? name : "", nullptr, nullptr, nullptr, nullptr);
}

// @decomp va=0x140d66e40 size=286 symbol=Entity_GetParentDepth_140D66E40 status=cleaned name=sub_140d66e40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Entity_GetParentDepth_140D66E40(u8* self)
{
    if (!self)
        return 1;
    const char* name = *reinterpret_cast<const char**>(self + 0x478);
    if (name)
    {
        u8* parent = LookupNamedParent(name);
        if (parent)
        {
            if (parent == self)
                FatalError_140464C60("LEVEL DESIGN ERROR: Entity %s is parented to itself!\n", GetEntDebugName_140B61E30(self));
            else
                return Entity_GetParentDepth_140D66E40(parent) + 1;
        }
    }
    return 1;
}

struct ParentEntry
{
    u8* pEnt;
    int nDepth;
    u8 reserved[20];
};

// @decomp va=0x140d66f60 size=343 symbol=Entity_ComputeParentDepths_140D66F60 status=cleaned name=sub_140d66f60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ComputeParentDepths_140D66F60(s32 count, ParentEntry* entries)
{
    for (s32 i = 0; i < count; ++i)
    {
        u8* ent = entries[i].pEnt;
        if (ent && !(u8(*reinterpret_cast<u32*>(ent + 0x230) >> 1) & 1))
        {
            const char* name = *reinterpret_cast<const char**>(ent + 0x478);
            if (name)
            {
                u8* parent = LookupNamedParent(name);
                if (parent)
                {
                    if (parent == ent)
                        FatalError_140464C60("LEVEL DESIGN ERROR: Entity %s is parented to itself!\n", GetEntDebugName_140B61E30(ent));
                    else
                    {
                        entries[i].nDepth = Entity_GetParentDepth_140D66E40(parent) + 1;
                        continue;
                    }
                }
            }
        }
        entries[i].nDepth = 1;
    }
}

extern "C" u8 g_TrackType_1428986B8[];

static FORCEINLINE const char* AlternateTrackName(u8* track)
{
    auto name = *reinterpret_cast<const char**>(track + 0xb30);
    return reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(name))));
}

// @decomp va=0x140d76470 size=318 symbol=CPathTrack_Activate_140D76470 status=cleaned name=CPathTrack::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPathTrack_Activate_140D76470(u8* self)
{
    if (!*reinterpret_cast<const char**>(self + 0x238))
        return;
    const char* nextName = *reinterpret_cast<const char**>(self + 0xd0);
    if (nextName)
    {
        u8* ent = FindByName_140D37240(g_entities_14241F1A8, nullptr, nextName, nullptr, nullptr, nullptr, nullptr);
        if (ent != self && ent)
        {
            u8* next = reinterpret_cast<u8*>(CastPathCorner_14119FA5C(ent, 0, g_BaseEntityType_142895798, g_TrackType_1428986B8, 0));
            *reinterpret_cast<u8**>(self + 0xb10) = next;
            if (next)
            {
                const char* a = *reinterpret_cast<const char**>(self + 0x238);
                const char* b = AlternateTrackName(next);
                if (Compare_140466D30(a ? a : "", b ? b : "") != 0)
                    *reinterpret_cast<u8**>(next + 0xb18) = self;
            }
        }
    }
    const char* altName = *reinterpret_cast<const char**>(self + 0xb30);
    if (altName)
    {
        u8* ent = FindByName_140D37240(g_entities_14241F1A8, nullptr, altName, nullptr, nullptr, nullptr, nullptr);
        if (ent)
        {
            u8* alt = reinterpret_cast<u8*>(CastPathCorner_14119FA5C(ent, 0, g_BaseEntityType_142895798, g_TrackType_1428986B8, 0));
            *reinterpret_cast<u8**>(self + 0xb20) = alt;
            const char* b = AlternateTrackName(alt);
            if (!b) b = "";
            const char* a = *reinterpret_cast<const char**>(self + 0x238);
            if (Compare_140466D30(a ? a : "", b) != 0)
                *reinterpret_cast<u8**>(alt + 0xb18) = self;
        }
    }
}

struct SquadLink
{
    SquadLink* next;
    const char* name;
};

struct SquadManager { void* reserved; SquadLink* first; };
extern "C" SquadManager g_SquadManager_165C4EEF0;
extern "C" void CreateSquad_140CA35C0(void*, const char*);

static DECOMP_NOINLINE SquadLink* FindSquad_140CA3550(void*, const char* name)
{
    for (SquadLink* squad = g_SquadManager_165C4EEF0.first; squad; squad = squad->next)
    {
        if (!Compare_140466D30(name ? name : "", squad->name ? squad->name : ""))
            return squad;
    }
    return nullptr;
}

// @decomp va=0x140d25c30 size=144 symbol=CreateNPCSquad_140D25C30 status=cleaned name=CreateNPCSquad subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CreateNPCSquad_140D25C30(VM* vm)
{
    const char* raw = vm->args[1].stringObject + 0x40;
    const char* name;
    if (raw && raw[0] != '\0')
    {
        const char* pooled = LookupKey_14047BDA0(g_Dict1_1657893A8, raw);
        name = (pooled && pooled[0] != '\0') ? pooled : nullptr;
    }
    else
    {
        name = nullptr;
    }
    if (!FindSquad_140CA3550(&g_SquadManager_165C4EEF0, name))
        CreateSquad_140CA35C0(&g_SquadManager_165C4EEF0, name);

    if (!vm->shared->hasError)
        return 0;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
} // namespace src_u2
