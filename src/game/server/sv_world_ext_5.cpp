// Consolidated Source Engine decompilation unit.
#include <stdio.h>
#include <stdarg.h>
#include <intrin.h>
#include <float.h>
#include <math.h>
#include <string.h>
#include "tier0/platform.h"
#include <windows.h>
#include <malloc.h>
#include "tier1/utl_tree_ops.h"

// --- Merged from sw3_motion_large.cpp ---
namespace src_u0 {
// Server enable box motion.
namespace MotionSignals
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace MotionSignals;


struct Physics { void** methods; };
struct MotionSignals::Entity
{
    char pad[0x3b8];
    Physics* physics;
    char gap[0xc20 - 0x3c0];
    void* constraint;
    char reserved[0xc90 - 0xc28];
    Output onMotionEnabled;
};

// @decomp va=0x140d8bac0 symbol=EnableBoxMotion status=cleaned name=EnableBoxMotion subsys=server_and_world
extern "C" void EnableBoxMotion(Entity* self)
{
    Physics* physics = self->physics;
    if (physics)
    {
        using EnableMotion = void (*)(Physics*, bool);
        using Wake = void (*)(Physics*);
        reinterpret_cast<EnableMotion>(physics->methods[0x60 / 8])(physics, true);
        reinterpret_cast<Wake>(physics->methods[0xb8 / 8])(physics);
    }
    self->constraint = nullptr;
    Variant value;
    Fire_140D0D140(&self->onMotionEnabled, value, self, self, 0.0f);
}
} // namespace src_u0

// --- Merged from sw3_movehelper_large.cpp ---
namespace src_u1 {
// Server CMoveHelperServer helper: move helper console printf.

namespace ServerMoveHelper
{
struct Interface
{
    void** methods;
};
extern Interface* g_Engine_14D4EC388;
}
using namespace ServerMoveHelper;

// @decomp va=0x140d6b9c0 symbol=MoveHelperConsolePrintf status=cleaned name=CMoveHelperServer::vfunc_6 subsys=server_and_world
extern "C" void MoveHelperConsolePrintf(void*, int index, const char* format, ...)
{
    char text[8192];
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (static_cast<unsigned>(count) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    using Print = void (*)(Interface*, int, const char*);
    reinterpret_cast<Print>(g_Engine_14D4EC388->methods[0x100 / 8])(g_Engine_14D4EC388, index, text);
}
} // namespace src_u1

// --- Merged from sw3_movie_names_large.cpp ---
namespace src_u2 {
// Server set movie display names.
namespace MovieDisplay
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Display
{
    char pad[0x58];
    short index;
    char gap[0xbac - 0x5a];
    char movie[128];
    char gap2[0xcc0 - 0xc2c];
    char group[64];
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern void Copy_1411BD6D0(char*, const char*, int);
template<int N> void Set(char (&dest)[N], const char* value)
{
    Copy_1411BD6D0(dest, value, N);
    dest[N - 1] = 0;
}
}
using namespace MovieDisplay;

// @decomp va=0x140d6e4c0 symbol=SetMovieDisplayNames status=cleaned name=SetMovieDisplayNames subsys=server_and_world
extern "C" void SetMovieDisplayNames(Display* self, const char* movie, const char* group)
{
    self->Changed();
    Set(self->movie, movie);
    self->Changed();
    Set(self->group, group);
}
} // namespace src_u2

// --- Merged from sw3_pair_context_large.cpp ---
namespace src_u3 {
// Server clear pair contexts.

namespace PairSignals
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace PairSignals;


struct Entry { Entity* entity; unsigned serial; char reserved[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;

    __forceinline Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        const Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};

struct PairSignals::Entity
{
    char pad[0x40];
    char context[0xb3c - 0x40];
    Handle first, second;
    char gap[0xb80 - 0xb44];
    Output onClear;
};
extern void ClearContext_140E37010(void*);

// @decomp va=0x140ded2d0 symbol=ClearPairContexts status=cleaned name=ClearPairContexts subsys=server_and_world
extern "C" void ClearPairContexts(Entity* self)
{
    if (self->first.Get())
    {
        Variant value;
        Fire_140D0D140(&self->onClear, value, self, self, 0.0f);
        if (Entity* first = self->first.Get())
            ClearContext_140E37010(first->context);
        if (Entity* second = self->second.Get())
            ClearContext_140E37010(second->context);
    }
}
} // namespace src_u3

// --- Merged from sw3_path_pass_large.cpp ---
namespace src_u4 {
// Server path track input pass and forward pass.
namespace ServerOutputs
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; };
struct Entity { char pad[0xb40]; Output onPass; };
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace ServerOutputs;

// @decomp va=0x140d76810 symbol=PathTrackInputPass status=cleaned name=PathTrackInputPass subsys=server_and_world
extern "C" void PathTrackInputPass(Entity* self, const Input& input)
{
    Variant value;
    Fire_140D0D140(&self->onPass, value, input.activator, self, 0.0f);
}

// @decomp va=0x140d74a20 symbol=ForwardPass status=cleaned name=ForwardPass subsys=server_and_world
extern "C" void ForwardPass(Entity* self, const Input& input)
{
    Variant value;
    Fire_140D0D140(&self->onPass, value, input.activator, input.caller, 0.0f);
}
} // namespace src_u4

// --- Merged from sw3_play_third_person_animation_large.cpp ---
namespace src_u5 {
// Server play third person animation.
namespace ThirdPerson
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };
struct Player
{
    struct Methods { void* pad[0x2e8/8]; bool (*IsPlayer)(Player*); };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0xdc2 - 0x5a];
    unsigned char active;
    char gap3[0x5e60 - 0xdc3];
    Vector angles;
    char gap4[0x6914 - 0x5e6c];
    int mode;
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern void Warning_1408DDB70(const char*, ...);
extern void StopFirstPerson_140BF5750(Player*);
extern void Reset_140BF0BA0(Player*);
extern void StopThirdPerson_140DDC3D0(Player*);
extern void StopLinked_140DDC420(Player*, bool);
extern void StopAttached_140DDC5D0(Player*, bool);
extern void StopSpecial_140F9CD60(Player*);
extern __declspec(noalias) void GetAngles_140BF6D60(Player*, Vector*, const Vector&);
extern __declspec(noalias) void SetAngles_140D018F0(Player*, const Vector&);
extern void Play_140B46D60(Player*, const char*);
extern void Update_140CC91B0(Player*);
}
using namespace ThirdPerson;

// @decomp va=0x140ddb7b0 symbol=PlayThirdPersonAnimation status=cleaned name=PlayThirdPersonAnimation subsys=server_and_world
extern "C" void PlayThirdPersonAnimation(Player* self, const char* name)
{
    if (!self || !self->methods->IsPlayer(self))
    {
        Warning_1408DDB70("PlayThirdPersonAnimation(): Given entity is not a player\n");
        return;
    }
    if (!name || !*name)
    {
        Warning_1408DDB70("PlayThirdPersonAnimation(): No animation given\n");
        return;
    }
    switch (self->mode)
    {
    case 1:
        StopFirstPerson_140BF5750(self);
        self->Changed();
        self->mode = 0;
        break;
    case 2: StopThirdPerson_140DDC3D0(self); break;
    case 3: StopLinked_140DDC420(self, true); break;
    case 4: StopAttached_140DDC5D0(self, true); break;
    case 5: StopSpecial_140F9CD60(self); break;
    }
    Reset_140BF0BA0(self);
    Vector angles;
    GetAngles_140BF6D60(self, &angles, self->angles);
    angles.z = angles.x = 0;
    SetAngles_140D018F0(self, angles);
    Play_140B46D60(self, name);
    Update_140CC91B0(self);
    if (self->active != 1)
    {
        self->Changed();
        self->active = true;
    }
    self->Changed();
    self->mode = 2;
}
} // namespace src_u5

// --- Merged from sw3_player_helpers_large.cpp ---
namespace src_u6 {
// Server CPlayer helpers: damage self, player has passive, update player value, and related helpers.

namespace PlayerHelpers
{
struct Vector { float x, y, z; };
struct Engine { void** methods; };
extern Engine* g_Engine_14D4EC388;
struct Player
{
    char pad[8];
    unsigned handle;
    char gap[0x58 - 12];
    short index;
    char unused[0x48c - 0x5a];
    int health;
    char gap2[9];
    char lifeState;
    char gap3[0x5ff0 - 0x49a];
    unsigned long long passive[2];
};
struct Damage
{
    char pad[0x2c];
    unsigned attacker;
    char gap[8];
    float amount;
    char gap2[16];
    int type;
    char gap3[16];
    int tag;
    char tail[28];
};
extern int g_Tag_14D4E9D48;
extern void Init_140C37840(Damage*);
extern void Damage_140CE7940(Player*, Damage*);
extern void Error_1408DDB70(const char*, ...);
extern void Set_140DD76C0(Player*, float, bool, int);
extern void Update_140DBD0C0(Player*);
extern void EyeAngles_140BE0A20(Player*, Vector*);
extern void AngleVectors_14042C150(const Vector&, Vector*);
}
using namespace PlayerHelpers;

// @decomp va=0x140dc1f90 symbol=DamageSelf_140DC1F90 status=cleaned name=DamageSelf subsys=server_and_world
extern "C" void DamageSelf_140DC1F90(Player* self)
{
    if (!self->lifeState)
    {
        Damage info;
        Init_140C37840(&info);
        info.attacker = self->handle;
        info.amount = float(self->health);
        info.type = 0x200000;
        info.tag = g_Tag_14D4E9D48;
        Damage_140CE7940(self, &info);
    }
}

// @decomp va=0x140dd5860 symbol=PlayerHasPassive status=cleaned name=PlayerHasPassive subsys=server_and_world
extern "C" bool PlayerHasPassive(Player* self, unsigned index)
{
    if (index > 127)
        Error_1408DDB70("Passive %d out of max range [0-%d)\n", index, 128);
    size_t key = index;
    return (self->passive[key >> 6] & (1ull << (index & 63))) != 0;
}

// @decomp va=0x140dd77a0 symbol=UpdatePlayerValue status=cleaned name=UpdatePlayerValue subsys=server_and_world
extern "C" void UpdatePlayerValue(Player* self, float value)
{
    using Read = float (*)(Engine*, int);
    float old = reinterpret_cast<Read>(g_Engine_14D4EC388->methods[0x1b0 / 8])(
        g_Engine_14D4EC388, self->index != -1 ? self->index : 0);
    Set_140DD76C0(self, value, true, 0);
    if (value > old)
        Update_140DBD0C0(self);
}

// @decomp va=0x140dd8140 symbol=PlayerForward2D status=cleaned name=CPlayer::vfunc_315 subsys=server_and_world
extern "C" Vector* PlayerForward2D(Player* self, Vector* out)
{
    Vector angles;
    EyeAngles_140BE0A20(self, &angles);
    AngleVectors_14042C150(angles, out);
    out->z = 0;
    float inv = 1.0f / (_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(out->x * out->x + out->y * out->y))) + FLT_MIN);
    out->x *= inv;
    out->y *= inv;
    return out;
}

// @decomp va=0x140ddad80 symbol=PlayerUsesWiFi status=cleaned name=PlayerUsesWiFi subsys=server_and_world
extern "C" int PlayerUsesWiFi(Player* self)
{
    using Read = const char* (*)(Engine*, int, const char*);
    const char* setting = reinterpret_cast<Read>(g_Engine_14D4EC388->methods[0x180 / 8])(
        g_Engine_14D4EC388, self->index != -1 ? self->index : 0, "net_wifi");
    return strcmp(setting, "1") == 0;
}
} // namespace src_u6

// --- Merged from sw3_player_precache_effects_large.cpp ---
namespace src_u7 {
// Server CPlayer player precache effects.

namespace
{
struct StringTable
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual int AddString(bool, const char*, int = -1, const void* = nullptr) = 0;
};
struct Player
{
    byte reserved[0x62fa];
    bool initHUD;
    int state;
};
extern "C" bool g_PrecacheEnabled_14D4E6F1B;
extern "C" bool g_InitHUD_1417242CE;
extern "C" StringTable* g_ParticleNames_14D4EC378;
extern "C" StringTable* g_Effects_14D4ECBF8;
extern "C" StringTable* g_Impacts_14D4EC398;
}

// @decomp va=0x140dc1850 symbol=Player_PrecacheEffects_140DC1850 status=cleaned name=CPlayer::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_PrecacheEffects_140DC1850(Player* __restrict player)
{
    if (!g_PrecacheEnabled_14D4E6F1B)
        return;
    g_ParticleNames_14D4EC378->AddString(true, "slime_splash_01");
    g_ParticleNames_14D4EC378->AddString(true, "slime_splash_02");
    g_ParticleNames_14D4EC378->AddString(true, "slime_splash_03");
    player->state = 5;
    if (g_InitHUD_1417242CE)
        player->initHUD = true;
    g_Effects_14D4ECBF8->AddString(true, "waterripple");
    g_Effects_14D4ECBF8->AddString(true, "watersplash");
    g_Impacts_14D4EC398->AddString(true, "grapple");
    g_Impacts_14D4EC398->AddString(true, "grapple_extract");
    g_Impacts_14D4EC398->AddString(true, "grapple_disallowed");
}
} // namespace src_u7

// --- Merged from sw3_pose_large.cpp ---
namespace src_u8 {
// Server read pose.
namespace ServerPose
{
struct Vector { float x, y, z; };
struct Quaternion { float x, y, z, w; };
struct Model
{
    char pad[0xfe0];
    int first, second;
};
struct Entity { void** methods; };
struct Pose
{
    int id;
    Vector position;
    Quaternion rotation;
    float scale;
    int second, first;
};
extern void AngleQuaternion_14042EB10(const Vector&, Quaternion&);
}
using namespace ServerPose;

// @decomp va=0x140d81730 symbol=ReadPose_140D81730 status=cleaned name=ReadPose subsys=server_and_world
extern "C" void ReadPose_140D81730(Entity* self, Pose* pose, int id)
{
    using GetVector = Vector* (*)(Entity*, Vector*);
    using GetScale = float (*)(Entity*);
    using GetModel = Model* (*)(Entity*);
    pose->id = id;
    Vector pos;
    Vector* origin = reinterpret_cast<GetVector>(self->methods[0x610 / 8])(self, &pos);
    pose->position.x = origin->x;
    pose->position.y = origin->y;
    pose->position.z = origin->z;
    Vector angles;
    reinterpret_cast<GetVector>(self->methods[0x618 / 8])(self, &angles);
    AngleQuaternion_14042EB10(angles, pose->rotation);
    pose->scale = reinterpret_cast<GetScale>(self->methods[0x5e0 / 8])(self);
    Model* model = reinterpret_cast<GetModel>(self->methods[0x188 / 8])(self);
    if (model)
    {
        pose->second = model->second;
        pose->first = model->first;
    }
}
} // namespace src_u8

// --- Merged from sw3_purge_player_tree_large.cpp ---
namespace src_u9 {
// Server purge player tree.

namespace
{
struct Links
{
    u16 left, right, parent, color;
};
struct Node
{
    Links links;
    size_t key;
    void* value;
};
struct Tree
{
    void* compare;
    Node* nodes;
    size_t capacity, growSize;
    u16 root;
};
constexpr u16 Invalid = 0xffff;
extern "C" Tree g_Tree_1427BCB20;
extern "C" Links* Links_140E7DD00(Tree*, u16);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void ClearTree_140E5BA90();

static FORCEINLINE u16 Left(u16 i) { return Links_140E7DD00(&g_Tree_1427BCB20, i)->left; }
static FORCEINLINE u16 Right(u16 i) { return Links_140E7DD00(&g_Tree_1427BCB20, i)->right; }
static FORCEINLINE u16 Parent(u16 i) { return Links_140E7DD00(&g_Tree_1427BCB20, i)->parent; }

static FORCEINLINE u16 First(u16 i)
{
    while (Left(i) != Invalid)
        i = Left(i);
    return i;
}

static FORCEINLINE u16 Next(u16 i)
{
    if (Right(i) != Invalid)
        return First(Right(i));
    u16 parent = Parent(i);
    while (Right(Parent(i)) == i)
    {
        i = parent;
        if (i == Invalid)
            break;
        parent = Parent(i);
    }
    return parent;
}
}

// @decomp va=0x140d8ef70 symbol=PurgePlayerTree_140D8EF70 status=cleaned name=PurgePlayerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void PurgePlayerTree_140D8EF70()
{
    for (int i = First(g_Tree_1427BCB20.root); i != Invalid; i = Next(i))
        Delete_14117FCF0(g_Tree_1427BCB20.nodes[static_cast<u16>(i)].value, 0x6ae8);
    ClearTree_140E5BA90();
}
} // namespace src_u9

// --- Merged from sw3_push_trace_large.cpp ---
namespace src_u10 {
// Server can push entity.

namespace PushTrace
{
struct Vector { float x, y, z; };
struct Actor;
extern void CalcOrigin_140D00790(Actor*);
struct Actor
{
    void** methods;
    void* handle;
    void* collision;
    byte reserved[0x230 - 0x18];
    u32 flags;
    byte pad[0x3a4 - 0x234];
    int group;
    byte gap[0x450 - 0x3a8];
    Vector origin;

    FORCEINLINE const Vector& Origin()
    {
        if (byte(flags >> 11) & 1)
            CalcOrigin_140D00790(this);
        return origin;
    }
};
struct Trace
{
    byte pad[0x39];
    bool startSolid;
    byte rest[0x180 - 0x3a];
};
struct Filter
{
    void* methods;
    int flags;
    Actor* skip;
    void* callback;
    int group;
};
struct Engine { void** methods; };
extern byte g_Methods_141522538[];
extern Engine* g_Trace_14D4EC380;
extern bool Test_140C41F70(Actor*, const Vector&, const Vector&, int, Filter*, Trace*);
}
using namespace PushTrace;

// @decomp va=0x140d7e260 symbol=CanPushEntity status=cleaned name=CanPushEntity subsys=server_and_world
extern "C" bool CanPushEntity(void*, Actor* entity)
{
    Filter filter;
    filter.group = entity->group;
    filter.flags = 0;
    filter.methods = g_Methods_141522538;
    filter.callback = nullptr;
    filter.skip = entity;
    Trace fallback;
    Trace trace;
    const Vector& start = entity->Origin();
    const Vector& end = entity->Origin();
    using Mask = int (*)(Actor*);
    int mask = reinterpret_cast<Mask>(entity->methods[0x5d0 / 8])(entity);
    bool solid;
    if (!Test_140C41F70(entity, start, end, mask, &filter, &trace))
    {
        using Sweep = void (*)(Engine*, void*, const Vector&, const Vector&, int, Filter*, Trace*);
        reinterpret_cast<Sweep>(g_Trace_14D4EC380->methods[8])(g_Trace_14D4EC380, entity->collision,
            start, end, mask, &filter, &fallback);
        solid = fallback.startSolid;
    }
    else
        solid = trace.startSolid;
    return !solid;
}
} // namespace src_u10

// --- Merged from sw3_pushed_finish_large.cpp ---
namespace src_u11 {
// Server finish pushed entities.

namespace PushedEntities
{
struct Vector { float x, y, z; };
struct Entity
{
    void** methods;
    void Update(float time)
    {
        using Fn = void (*)(Entity*, float);
        reinterpret_cast<Fn>(methods[0x5b0 / 8])(this, time);
    }
};
struct Record { Entity* entity; Vector origin; };
template<class T>
struct List
{
    T* data;
    s64 capacity;
    s64 growSize;
    int count;
};
struct Globals { byte pad[0x30]; float interval; };
extern Globals* gpGlobals_14D4EC368;
extern List<Record> g_Pushed_1423CAE30;
extern List<Entity*> g_Others_1423CAE50;
extern void FinishPush_140B5E900(Entity*, const Vector*);
}
using namespace PushedEntities;

// @decomp va=0x140d7ebe0 symbol=FinishPushedEntities status=cleaned name=FinishPushedEntities subsys=server_and_world
extern "C" void FinishPushedEntities()
{
    int count = g_Pushed_1423CAE30.count;
    for (int i = 0; i < count; ++i)
    {
        Record& record = g_Pushed_1423CAE30.data[i];
        if (record.entity)
            FinishPush_140B5E900(record.entity, &record.origin);
    }
    for (int i = 0; i < g_Others_1423CAE50.count; ++i)
    {
        if (Entity* entity = g_Others_1423CAE50.data[i])
            FinishPush_140B5E900(entity, nullptr);
    }
    for (int i = 0; i < count; ++i)
    {
        if (Entity* entity = g_Pushed_1423CAE30.data[i].entity)
            entity->Update(gpGlobals_14D4EC368->interval);
    }
    for (int i = 0; i < g_Others_1423CAE50.count; ++i)
    {
        if (Entity* entity = g_Others_1423CAE50.data[i])
            entity->Update(gpGlobals_14D4EC368->interval);
    }
    g_Pushed_1423CAE30.count = 0;
    g_Others_1423CAE50.count = 0;
}
} // namespace src_u11

// --- Merged from sw3_record_sort_large.cpp ---
namespace src_u12 {
// Server stable sort records.

namespace ServerRecords
{
struct ByPriority {};
struct Record { int id, priority; void* data; };
struct Buffer { Record* data; s64 capacity; };
extern void InsertionSort_140D87900(Record*, Record*);
extern void BufferedSort_140D87D80(Record*, Record*, s64, Buffer&, ByPriority);
extern void Merge_140D88130(Record*, Record*, Record*, s64, s64, Buffer&, ByPriority);
}
using namespace ServerRecords;

// @decomp va=0x140d879d0 symbol=StableSortRecords status=cleaned name=StableSortRecords subsys=server_and_world
extern "C" DECOMP_NOINLINE void StableSortRecords(Record* first, Record* last, s64 count, Buffer& buffer, ByPriority pred)
{
    if (count <= 32)
    {
        InsertionSort_140D87900(first, last);
        return;
    }
    s64 left = (count >> 1) + (count & 1);
    Record* mid = first + left;
    if (left <= buffer.capacity)
    {
        BufferedSort_140D87D80(first, mid, left, buffer, pred);
        BufferedSort_140D87D80(mid, last, count - left, buffer, pred);
    }
    else
    {
        StableSortRecords(first, mid, left, buffer, pred);
        StableSortRecords(mid, last, count - left, buffer, pred);
    }
    Merge_140D88130(first, mid, last, left, count - left, buffer, pred);
}
} // namespace src_u12

// --- Merged from sw3_run_command_large.cpp ---
namespace src_u13 {
// Server player run command.
namespace PlayerCommands
{
struct Vector
{
    float x, y, z;
    void Assign(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct Command
{
    char pad[12];
    Vector angles;
    char gap[12];
    float forward, side, up;
    unsigned buttons;
    char impulse;
};
struct Globals { char pad[0x44]; float interval; };
extern Globals* gpGlobals_14D4EC368;
struct ConVar
{
    struct Methods { void* pad[16]; void (*Set)(ConVar*, int); };
    Methods* methods;
    char gap[0x6c - 8];
    int value;
};
extern ConVar* g_ForceDuck_1427BA268;
struct Entry { void* entity; unsigned serial; char pad[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    void* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Local
{
    struct Methods { void (*Changed)(Local*, bool*); };
    Methods* methods;
};
struct Duck
{
    bool value;
    void Clear()
    {
        if (value)
        {
            Local* owner = reinterpret_cast<Local*>(reinterpret_cast<char*>(this) - 0x18);
            owner->methods->Changed(owner, &value);
            value = false;
        }
    }
};
struct Player;
extern void Calculate_140D00790(Player*);
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x230 - 0x5a];
    unsigned flags, effects;
    char gap1[0x3c4 - 0x238];
    Handle ground;
    char gap2[0x450 - 0x3c8];
    Vector origin;
    char gap3[0x48c - 0x45c];
    int health;
    char gap4[0x5aa8 - 0x490];
    Duck duck;
    char gap5[0x5e60 - 0x5aa9];
    Vector angles;
    char gap6[0x6000 - 0x5e6c];
    int mode;
    char gap7[0x6128 - 0x6004];
    unsigned state;
    char gap8[0x6201 - 0x612c];
    bool canDuck;
    char gap9[0x62ac - 0x6202];
    int viewMode;
    char gap10[0x62c8 - 0x62b0];
    void* controller;
    char gap11[0x62f8 - 0x62d0];
    bool touched;
    char gap12[0x65f0 - 0x62f9];
    int movement;
    char gap13[0x6c3c - 0x65f4];
    Vector first, second, third;
    char gap14[0x78e8 - 0x6c60];
    unsigned buttons;
};
struct Movement
{
    struct Methods { void* pad; void (*Run)(Movement*, Player*, Command*, void*); };
    Methods* methods;
};
struct Engine
{
    struct Methods
    {
        void* pad[0x6e0/8];
        void (*Update)(Engine*, int, Vector*, Vector*, int, bool, bool, bool);
    };
    Methods* methods;
};
extern Movement g_Movement_1423A4B38;
extern Engine* g_Engine_14D4EC388;
extern void Update_140BF0600(Player*, Vector*, Vector*, Vector*, float);
}
using namespace PlayerCommands;

// @decomp va=0x140dbeb70 symbol=PlayerRunCommand status=cleaned name=PlayerRunCommand subsys=server_and_world
extern "C" void PlayerRunCommand(Player* self, Command* cmd, void* helper)
{
    self->touched = false;
    if (self->state & 1 || self->effects & 16)
    {
        cmd->forward = 0;
        cmd->side = 0;
        cmd->up = 0;
        cmd->buttons = 0;
        cmd->impulse = 0;
        cmd->angles.Assign(self->angles);
    }
    else if (!self->canDuck)
    {
        cmd->buttons &= ~4;
        self->duck.Clear();
    }
    else if (self->duck.value && g_ForceDuck_1427BA268->value)
    {
        self->duck.Clear();
        g_ForceDuck_1427BA268->methods->Set(g_ForceDuck_1427BA268, 0);
    }
    g_Movement_1423A4B38.methods->Run(&g_Movement_1423A4B38, self, cmd, helper);
    if (self->controller && self->viewMode != 2)
        Update_140BF0600(self, &self->first, &self->second, &self->third, gpGlobals_14D4EC368->interval);
    self->buttons |= cmd->buttons;
    bool mode = self->mode == 2;
    void* ground = self->ground.Get();
    bool movement = self->movement == 2;
    int health = self->health;
    if (static_cast<unsigned char>(self->flags >> 11) & 1)
        Calculate_140D00790(self);
    g_Engine_14D4EC388->methods->Update(g_Engine_14D4EC388, self->index - 1,
        &self->origin, &self->angles, health, movement, mode, !ground);
}
} // namespace src_u13

// --- Merged from sw3_server_string_tables_large.cpp ---
namespace src_u14 {
// Server CServerGameDLL helper: create server network string tables.

namespace ServerStringTables
{
struct Table
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual int AddString(bool server, const char* name, int size = -1, const void* data = nullptr) = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Configure(bool, void*, void*) = 0;
};
struct Container
{
    virtual void Slot0() = 0;
    virtual Table* CreateStringTable(bool, const char*, int, int, int, int) = 0;
};
struct SettingsAsset { const char* name; };
struct SettingsList
{
    CRITICAL_SECTION lock;
    SettingsAsset** items;
    s64 capacity;
    s64 growSize;
    int count;
};

extern "C" Container* g_Container_14D4ECBA0;
extern "C" SettingsList g_Settings_165E4A5C8;
extern "C" Table* g_ScreenTable_1423DCC98;
extern "C" Table* g_ExtraParticleFilesTable_14D4ECC00;
extern "C" Table* g_ParticleEffectNames_14D4EC378;
extern "C" Table* g_ImpactEffectTableNames_14D4EC398;
extern "C" Table* g_EffectDispatch_14D4ECBF8;
extern "C" Table* g_VguiScreen_14D4ECC10;
extern "C" Table* g_Materials_14D4EC4B8;
extern "C" Table* g_InfoPanel_14D4EC4D8;
extern "C" Table* g_Scenes_14D4ECAE0;
extern "C" Table* g_Movies_14D4ECAF8;
extern "C" Table* g_WeaponNames_14D4EC3A0;
extern "C" Table* g_ScriptNames_14D4EC370;
extern "C" Table* g_SettingsAssets_14D4EC4C8;
static Table* g_SoundIDs_14D4ECC20;

// @decomp va=0x140d58790 symbol=CreateServerNetworkStringTables status=cleaned name=CServerGameDLL::vfunc_16 subsys=server_and_world
extern "C" void CreateServerNetworkStringTables()
{
    g_ExtraParticleFilesTable_14D4ECC00 = g_Container_14D4ECBA0->CreateStringTable(true, "ExtraParticleFilesTable", 2048, 0, 0, 1);
    g_ParticleEffectNames_14D4EC378 = g_Container_14D4ECBA0->CreateStringTable(true, "ParticleEffectNames", 2048, 0, 0, 1);
    g_ImpactEffectTableNames_14D4EC398 = g_Container_14D4ECBA0->CreateStringTable(true, "ImpactEffectTableNames", 256, 0, 0, 1);
    g_EffectDispatch_14D4ECBF8 = g_Container_14D4ECBA0->CreateStringTable(true, "EffectDispatch", 1024, 0, 0, 0);
    g_VguiScreen_14D4ECC10 = g_Container_14D4ECBA0->CreateStringTable(true, "VguiScreen", 256, 0, 0, 0);
    g_Materials_14D4EC4B8 = g_Container_14D4ECBA0->CreateStringTable(true, "Materials", 1024, 0, 0, 1);
    g_InfoPanel_14D4EC4D8 = g_Container_14D4ECBA0->CreateStringTable(true, "InfoPanel", 128, 0, 0, 0);
    g_Scenes_14D4ECAE0 = g_Container_14D4ECBA0->CreateStringTable(true, "Scenes", 8192, 0, 0, 1);
    g_Movies_14D4ECAF8 = g_Container_14D4ECBA0->CreateStringTable(true, "Movies", 16, 0, 0, 1);
    g_WeaponNames_14D4EC3A0 = g_Container_14D4ECBA0->CreateStringTable(true, "WeaponNames", 256, 0, 0, 1);
    g_ScriptNames_14D4EC370 = g_Container_14D4ECBA0->CreateStringTable(true, "ScriptNames", 4096, 0, 0, 1);
    g_SettingsAssets_14D4EC4C8 = g_Container_14D4ECBA0->CreateStringTable(true, "SettingsAssets", 8192, 0, 0, 1);
    g_SoundIDs_14D4ECC20 = g_Container_14D4ECBA0->CreateStringTable(true, "SoundIDs", 1023, 0, 0, 2);

    g_SoundIDs_14D4ECC20->Configure(true, nullptr, nullptr);
    g_Materials_14D4EC4B8->AddString(true, "error");
    g_ParticleEffectNames_14D4EC378->AddString(true, "error");
    g_EffectDispatch_14D4ECBF8->AddString(true, "error");
    g_ImpactEffectTableNames_14D4EC398->AddString(true, "default");

    EnterCriticalSection(&g_Settings_165E4A5C8.lock);
    for (int i = 0; i < g_Settings_165E4A5C8.count; ++i)
        g_SettingsAssets_14D4EC4C8->AddString(true, g_Settings_165E4A5C8.items[i]->name);
    LeaveCriticalSection(&g_Settings_165E4A5C8.lock);
    g_ScreenTable_1423DCC98 = g_VguiScreen_14D4ECC10;
}
}
} // namespace src_u14

// --- Merged from sw3_shutdown_large.cpp ---
namespace src_u15 {
// Server CServerGameDLL helper: shutdown server state.
namespace ServerShutdown
{
struct Allocator
{
    struct Methods { void* pad[5]; void (*Free)(Allocator*, void*); };
    Methods* methods;
};
extern Allocator* g_Allocator_14D40B538;
extern Allocator* GetAllocator_140462930();
struct List
{
    void* memory;
    __int64 capacity, growth;
    int size;
    void Purge()
    {
        size = 0;
        if (growth >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = GetAllocator_140462930();
                g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Registry
{
    struct Methods { void* pad[10]; void (*Remove)(Registry*, void*); };
    Methods* methods;
    void Remove(void* item) { methods->Remove(this, item); }
};
struct System
{
    struct Methods { void* pad[11]; void (*Shutdown)(System*); };
    Methods* methods;
};
struct Listener
{
    struct Methods { void* pad[11]; void (*Remove)(Listener*, int); };
    Methods* methods;
};
extern unsigned char g_State_165E58260[0x252320];
extern Registry g_Registry_1423948C0;
extern char g_Item_1427B7930, g_Item_1427B05B0, g_Item_1427B69E8;
extern char g_Item_142391228, g_Item_142392EE0, g_Item_14238E340;
extern void* g_First_1657895E0;
extern void* g_Second_1657895A0;
extern List g_FirstList_1657892E8;
extern List g_SecondList_165789410;
extern int g_Generation_141724334;
extern List g_Objects_142371A98;
extern void* g_Context_14D4EC358;
extern System* g_System_14D40B3C0;
extern Listener* g_Listener_14D40B348;
extern bool g_Attached_14D40BB0A;
extern int g_Id_14171C19C;
extern void Release_1401B4DE0(void*);
extern void Cleanup_1403CC5E0(void*);
}
using namespace ServerShutdown;

// @decomp va=0x140d55a20 symbol=ShutdownServerState status=cleaned name=CServerGameDLL::vfunc_10 subsys=server_and_world
extern "C" void ShutdownServerState(void*)
{
    memset(g_State_165E58260, 0, sizeof(g_State_165E58260));
    g_Registry_1423948C0.Remove(&g_Item_1427B7930);
    g_Registry_1423948C0.Remove(&g_Item_1427B05B0);
    g_Registry_1423948C0.Remove(&g_Item_1427B69E8);
    g_Registry_1423948C0.Remove(&g_Item_142391228);
    g_Registry_1423948C0.Remove(&g_Item_142392EE0);
    g_Registry_1423948C0.Remove(&g_Item_14238E340);
    Release_1401B4DE0(g_First_1657895E0);
    g_FirstList_1657892E8.Purge();
    ++g_Generation_141724334;
    Release_1401B4DE0(g_Second_1657895A0);
    g_SecondList_165789410.Purge();
    for (int i = g_Objects_142371A98.size - 1; i >= 0; --i)
        Cleanup_1403CC5E0(static_cast<void**>(g_Objects_142371A98.memory)[i]);
    if (g_Context_14D4EC358)
        g_System_14D40B3C0->methods->Shutdown(g_System_14D40B3C0);
    if (g_Listener_14D40B348 && g_Attached_14D40BB0A)
    {
        g_Listener_14D40B348->methods->Remove(g_Listener_14D40B348, g_Id_14171C19C);
        g_Id_14171C19C = -1;
        g_Attached_14D40BB0A = false;
    }
}
} // namespace src_u15

// --- Merged from sw3_simple_physics_large.cpp ---
namespace src_u16 {
// Server spawn simple physics brush and spawn simple physics prop.
namespace SimplePhysics
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct Entity
{
    struct Methods { void* pad[223]; void (*Changed)(Entity*, unsigned*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0x68 - 0x5a];
    const char* model;
    char gap2[0x234 - 0x70];
    unsigned flags;
    char gap4[0x328 - 0x238];
    Collision collision;
    char gap5[0x4a4 - 0x354];
    unsigned char takeDamage;
    unsigned count;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern char g_Empty_141324120[];
extern void SetModel_140B61AB0(Entity*, const char*);
extern void Spawn_140DEFA00(Entity*);
extern void SetSolid_140B72690(Collision*, int);
extern void SetMoveType_140CFA4A0(Entity*, int, int);

__forceinline void Init(Entity* self)
{
    SetMoveType_140CFA4A0(self, 7, 0);
    SetSolid_140B72690(&self->collision, 6);
    if (self->takeDamage != 1)
    {
        self->Changed();
        self->takeDamage = 1;
    }
    unsigned flags = self->flags | 0x800;
    if (self->flags != flags)
    {
        self->methods->Changed(self, &self->flags);
        self->flags = flags;
    }
    if (self->count)
    {
        self->Changed();
        self->count = 0;
    }
}
}
using namespace SimplePhysics;

// @decomp va=0x140d8d450 symbol=SpawnSimplePhysicsBrush status=cleaned name=CSimplePhysicsBrush::vfunc_23 subsys=server_and_world
extern "C" void SpawnSimplePhysicsBrush(Entity* self)
{
    SetModel_140B61AB0(self, self->model ? self->model : g_Empty_141324120);
    Init(self);
}

// @decomp va=0x140d8d550 symbol=SpawnSimplePhysicsProp status=cleaned name=CSimplePhysicsProp::vfunc_23 subsys=server_and_world
extern "C" void SpawnSimplePhysicsProp(Entity* self)
{
    Spawn_140DEFA00(self);
    Init(self);
}
} // namespace src_u16

// --- Merged from sw3_spawned_large.cpp ---
namespace src_u17 {
// Server fire on entity spawned.
namespace TemplateSignals
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace TemplateSignals;


struct TemplateSignals::Entity { char pad[0xbd0]; Output onSpawned; };

// @decomp va=0x140d0d600 symbol=TriggerOutputZero_140D0D600 status=cleaned name=TriggerOutputZero subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerOutputZero_140D0D600(Output* output, Entity* activator, Entity* caller, float delay)
{
    Variant value;
    Fire_140D0D140(output, value, activator, caller, delay);
}

// @decomp va=0x140dee5a0 symbol=FireOnEntitySpawned status=cleaned name=FireOnEntitySpawned subsys=server_and_world
extern "C" void FireOnEntitySpawned(Entity* self)
{
    Variant value;
    Fire_140D0D140(&self->onSpawned, value, self, self, 0.0f);
}
} // namespace src_u17

// --- Merged from sw3_string_table_ops_large.cpp ---
namespace src_u18 {
// Server CStringTableSaveRestoreOps helpers: save table string and restore table string.

namespace StringTableOps
{
struct Table
{
    void* unused[8];
    int (*AddString)(Table**, bool, const char*, int, const void*);
    void* reserved;
    const char* (*GetString)(Table**, int);
};
struct Ops { void* methods; Table** table; };
struct Field { int* index; };

struct Save
{
    void* pad[12];
    void (*WriteInt)(Save**, const int*, int);
    void* reserved[9];
    void (*WriteString)(Save**, const char*);
};
struct Restore
{
    void* pad[14];
    int (*ReadInt)(Restore**);
    void* reserved[5];
    void (*ReadString)(Restore**, char*, int, int);
};
}
using namespace StringTableOps;

// @decomp va=0x140d53c80 symbol=SaveTableString status=cleaned name=CStringTableSaveRestoreOps::vfunc_0 subsys=server_and_world
extern "C" void SaveTableString(Ops* ops, Field* field, Save** save)
{
    const char* str = (*ops->table)->GetString(ops->table, *field->index);
    int length = int(strlen(str)) + 1;
    (*save)->WriteInt(save, &length, 1);
    (*save)->WriteString(save, str);
}

// @decomp va=0x140d53cf0 symbol=RestoreTableString status=cleaned name=CStringTableSaveRestoreOps::vfunc_1 subsys=server_and_world
extern "C" void RestoreTableString(Ops* ops, Field* field, Restore** restore)
{
    int* index = field->index;
    int length = (*restore)->ReadInt(restore);
    char* str = static_cast<char*>(_alloca((length + 15) & ~15));
    (*restore)->ReadString(restore, str, length, length);
    *index = (*ops->table)->AddString(ops->table, true, str, -1, nullptr);
}
} // namespace src_u18

// --- Merged from sw3_track_large.cpp ---
namespace src_u19 {
// Server CPathTrack path track spawn.
namespace PathTrack
{
struct Vector { float x, y, z; };
struct Track
{
    char pad[0x328];
    char collision[0xb10 - 0x328];
    Track* next;
    Track* previous;
};
extern void SetSolid_140B72690(void*, int);
extern void SetBounds_140B73330(void*, const Vector&, const Vector&);
}
using namespace PathTrack;

// @decomp va=0x140d763f0 symbol=PathTrackSpawn status=cleaned name=CPathTrack::vfunc_23 subsys=server_and_world
extern "C" void PathTrackSpawn(Track* track)
{
    SetSolid_140B72690(track->collision, 0);
    SetBounds_140B73330(track->collision, {-8.0f, -8.0f, -8.0f}, {8.0f, 8.0f, 8.0f});
    track->next = nullptr;
    track->previous = nullptr;
}
} // namespace src_u19

// --- Merged from sw3_view_large.cpp ---
namespace src_u20 {
// Server set server view and reset server view.
namespace ServerView
{
struct Vector
{
    float x, y, z;
    void Assign(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
struct Player
{
    char pad[0x58];
    short index;
    char pad2[0x230 - 0x5a];
    unsigned flags;
    char pad3[0x45c - 0x234];
    Vector angles;
    char pad4[0x5e18 - 0x468];
    int mode;
    Vector view;
    int target;
    Vector original;
    int tick;
    char gap[0x5e60 - 0x5e3c];
    Vector previous;
    char tail[0x6128 - 0x5e6c];
    unsigned state;
};
struct Globals { char pad[0x40]; int tick; };
extern Globals* gpGlobals_14D4EC368;
extern void GetAngles_140BF6A20(Player*, Vector*);
extern void CalcOrigin_140D00790(Player*);
}
using namespace ServerView;

// @decomp va=0x140db85c0 symbol=SetServerView status=cleaned name=SetServerView subsys=server_and_world
extern "C" __declspec(noinline) void SetServerView(Player* self, const Vector& angles)
{
    self->mode = 1;
    self->view.Assign(angles);
    self->target = self->index != -1 ? self->index : 0;
    self->original.Assign(angles);
    self->tick = gpGlobals_14D4EC368->tick;
    if (static_cast<unsigned char>(self->state >> 8) & 1)
        self->previous.Assign(angles);
    else
    {
        Vector previous;
        GetAngles_140BF6A20(self, &previous);
        self->previous.Assign(previous);
    }
}

// @decomp va=0x140db8b50 symbol=ResetServerView status=cleaned name=ResetServerView subsys=server_and_world
extern "C" void ResetServerView(Player* self)
{
    if (static_cast<unsigned char>(self->flags >> 11) & 1)
        CalcOrigin_140D00790(self);
    Vector angles = self->angles;
    SetServerView(self, angles);
}
} // namespace src_u20

// --- Merged from sw4_client_flags_large.cpp ---
namespace src_u21 {
// Server get player client flag.

namespace ServerClientFlags
{
struct Entity
{
    struct Methods
    {
        void* pad[93];
        bool (*isPlayer)(Entity*);
    }* methods;
    byte pad[0x50];
    short index;
};
struct Client { bool data[0x4a4c0]; };
extern Client clients_16073B200[];
}
using namespace ServerClientFlags;

// @decomp va=0x140e487c0 symbol=GetPlayerClientFlag_140E487C0 status=cleaned name=GetPlayerClientFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetPlayerClientFlag_140E487C0(Entity* entity)
{
    if (!entity || !entity->methods->isPlayer(entity))
        return false;
    auto client = clients_16073B200 + entity->index - 1;
    if (!client)
        return false;
    return client->data[0x5a4];
}

// @decomp va=0x140e48810 symbol=GetPlayerClientFlag_140E48810 status=cleaned name=GetPlayerClientFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetPlayerClientFlag_140E48810(Entity* entity)
{
    if (!entity || !entity->methods->isPlayer(entity))
        return false;
    auto client = clients_16073B200 + entity->index - 1;
    if (!client)
        return false;
    return client->data[0x5a5];
}
} // namespace src_u21

// --- Merged from sw4_destroy_managed_arrays_large.cpp ---
namespace src_u22 {
// Server destroy managed entity arrays.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Vector
{
    void* elements;
    size_t capacity;
    intptr_t grow;
    int count;

    FORCEINLINE void PurgeStorage()
    {
        if (grow < 0)
            return;
        if (elements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, elements);
            elements = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Purge()
    {
        count = 0;
        PurgeStorage();
    }

    FORCEINLINE void Shutdown()
    {
        Purge();
        PurgeStorage();
    }
};
extern "C" Vector arrays_165C56A00;
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x140e5de60 symbol=DestroyManagedEntityArrays_140E5DE60 status=cleaned name=DestroyManagedEntityArrays subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyManagedEntityArrays_140E5DE60()
{
    for (int i = 0; i < arrays_165C56A00.count; ++i)
    {
        auto list = static_cast<Vector**>(arrays_165C56A00.elements)[i];
        if (!list)
            continue;
        list->Shutdown();
        Delete_14117FCF0(list, sizeof(Vector));
    }
    arrays_165C56A00.Purge();
}
} // namespace src_u22

// --- Merged from sw4_destroy_spawner_large.cpp ---
namespace src_u23 {
// Server destroy spawner.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Vector
{
    void* elements;
    size_t capacity;
    intptr_t grow;
    s64 count;

    FORCEINLINE void PurgeStorage()
    {
        if (grow < 0)
            return;
        if (elements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, elements);
            elements = nullptr;
        }
        capacity = 0;
    }

};
using namespace UtlTree;
using Node = RBNode<u16, 72>;
using Tree = CUtlRBTree<u16, 72>;
extern "C" Node* Links_14052EC30(Tree*, u16);
extern "C" void DestroyPair_14044F540(void*);
extern "C" void DestroyBase_140CE49C0(byte*);
extern "C" void Release_140B34440(byte*, void*);
extern "C" byte* vm_14D4EA680;
extern "C" byte methods_1415460E0[];
struct List { byte* data[65536]; s64 count; };
extern "C" List list_165D2D670;

static FORCEINLINE s64 Find(byte* self)
{
    for (s64 i = 0; i < list_165D2D670.count; ++i)
        if (list_165D2D670.data[i] == self)
            return i;
    return -1;
}

template<typename Index, typename Count, size_t Size,
    RBNode<Index, Size>* (*Links)(CUtlRBTree<Index, Size>*, Index)>
static FORCEINLINE void RemoveKeys(CUtlRBTree<Index, Size>* tree)
{
    constexpr Index invalid = static_cast<Index>(-1);
    if (tree->m_LastAlloc == invalid)
        return;

    Index index = 0;
    index = static_cast<Count>(index) >= static_cast<Count>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        if (static_cast<Count>(index) < static_cast<Count>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && Links(tree, index)->m_Left != index)
        {
            DestroyPair_14044F540(tree->m_pElements[index].m_pad);
            static_assert(Size % sizeof(Index) == 0, "Node stride must be a multiple of the index size");
            const size_t offset = index * (Size / sizeof(Index));
            reinterpret_cast<Index*>(tree->m_pElements)[offset + 1] = tree->m_FirstFree;
            reinterpret_cast<Index*>(tree->m_pElements)[offset] = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        Index candidate = index + 1;
        if (sizeof(Index) == 2)
        {
            Index next = invalid;
            if (static_cast<Count>(candidate) < static_cast<Count>(tree->m_nNumAllocated))
                next = candidate;
            index = next;
        }
        else
            index = static_cast<Count>(candidate) < static_cast<Count>(tree->m_nNumAllocated) ? candidate : invalid;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}
}

// @decomp va=0x140e0c170 symbol=DestroySpawner_140E0C170 status=cleaned name=DestroySpawner subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroySpawner_140E0C170(byte* self)
{
    *reinterpret_cast<byte**>(self) = methods_1415460E0;
    s64 slot = Find(self);
    auto& list = list_165D2D670;
    if (slot != -1 && list.count > 0)
    {
        if (slot != list.count - 1)
            list.data[slot] = list.data[list.count - 1];
        --list.count;
    }

    auto script = *reinterpret_cast<u32**>(self + 0xb18);
    if (script && (*script & 0x08000000))
    {
        byte* vm = *reinterpret_cast<byte**>(vm_14D4EA680 + 8);
        byte* shared = *reinterpret_cast<byte**>(vm + 0x60);
        Release_140B34440(shared + 0x4050, script);
    }

    auto tree = reinterpret_cast<Tree*>(self + 0xb40);
    RemoveKeys<u16, u16, 72, Links_14052EC30>(tree);
    tree->m_FirstFree = 0xffff;
    auto nodes = reinterpret_cast<Vector*>(&tree->m_pElements);
    nodes->PurgeStorage();
    tree->m_LastAlloc = 0xffff;
    nodes->PurgeStorage();
    auto links = reinterpret_cast<Vector*>(self + 0xb20);
    links->count = 0;
    links->PurgeStorage();
    DestroyBase_140CE49C0(self);
}
} // namespace src_u23
