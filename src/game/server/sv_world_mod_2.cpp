// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <stddef.h>
#include <string.h>
#include "vscript/script_instance.h"
#include "vscript/script_numeric.h"

// --- Merged from sr8_vector_rotate.cpp ---
namespace src_m0 {
extern "C" void sub_140C1BFC0(void* matrix);

// @decomp va=0x140c1c240 symbol=VectorRotate_140C1C240 status=cleaned name=sub_140c1c240 subsys=server_and_world
extern "C" DECOMP_NOINLINE float* VectorRotate_140C1C240(float* out, float* matrix, const float* input)
{
    sub_140C1BFC0(matrix);
    out[0] = (matrix[1309] * input[1] + matrix[1308] * input[0]) + matrix[1310] * input[2];
    out[1] = (matrix[1313] * input[1] + matrix[1312] * input[0]) + matrix[1314] * input[2];
    out[2] = (matrix[1317] * input[1] + matrix[1316] * input[0]) + matrix[1318] * input[2];
    return out;
}
} // namespace src_m0

// --- Merged from sr9_particles_batch1.cpp ---
namespace src_m1 {
struct ParticleState_140BAE810
{
    u32 pad_00[141];
    u32 m_nFlags; // 0x234
};

// @decomp va=0x140bae810 symbol=Func_140BAE810 status=cleaned name=sub_140bae810 subsys=particles
extern "C" DECOMP_NOINLINE u32 Func_140BAE810(const ParticleState_140BAE810* state, u32* outPos, float* outInfo)
{
    const u32* s = reinterpret_cast<const u32*>(state);
    u32 res;
    float last;
    if (static_cast<bool>((state->m_nFlags >> 1) & 1))
    {
        outPos[0] = s[6533];
        outPos[1] = s[6534];
        outPos[2] = s[6535];
        reinterpret_cast<u32*>(outInfo)[0] = s[6536];
        res = s[6537];
        reinterpret_cast<u32*>(outInfo)[1] = res;
        last = reinterpret_cast<const float*>(s)[6538];
    }
    else
    {
        outPos[0] = s[6527];
        outPos[1] = s[6528];
        outPos[2] = s[6529];
        reinterpret_cast<u32*>(outInfo)[0] = s[6530];
        res = s[6531];
        reinterpret_cast<u32*>(outInfo)[1] = res;
        last = reinterpret_cast<const float*>(s)[6532];
    }
    outInfo[2] = last;
    return res;
}
} // namespace src_m1

// --- Merged from sr9_zipline_attach.cpp ---
namespace src_m2 {
extern "C" u8* sub_140B5E5F0(void* ent);

// @decomp va=0x140c61de0 symbol=IsAllowedToAttachZiplines_Impl_140C61DE0 status=cleaned name=IsAllowedToAttachZiplines_Impl subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsAllowedToAttachZiplines_Impl_140C61DE0(u8* entity)
{
    using PtrFn = void* (*)(u8*);
    if (!entity)
        return false;
    if ((*reinterpret_cast<PtrFn**>(entity))[0x298 / 8](entity))
        return false;
    if (!static_cast<bool>((*reinterpret_cast<u32*>(entity + 0xD8) >> 20) & 1))
        return false;
    u8* root = sub_140B5E5F0(entity);
    if (!(*reinterpret_cast<PtrFn**>(root))[0x258 / 8](root))
        return true;
    return static_cast<bool>((*reinterpret_cast<u32*>(root + 0xD8) >> 20) & 1);
}
} // namespace src_m2

// --- Merged from zq2s_breakable_touch.cpp ---
namespace src_m3 {
namespace
{
struct Damage { u64 data[16]; };
struct Vector { float x, y, z; };
struct Entity
{
    struct Methods
    {
        void* pad[0x88 / 8];
        bool (*CheckVelocity)(Entity*, const Vector*);
        void* pad2[(0x1f8 - 0x90) / 8];
        void (*TakeDamage)(Entity*, const Damage*);
        void* pad3[(0x2e8 - 0x200) / 8];
        bool (*IsPlayer)(Entity*);
        void* pad4[(0x6f8 - 0x2f0) / 8];
        void (*Changed)(Entity*, void*);
    } *methods;
    unsigned handle;
    byte pad[0x38 - 12];
    void (*think)(Entity*);
    byte gap[0x18];
    short index;
    byte pad2[0x230 - 0x5a];
    unsigned eflags, flags;
    byte pad3[0x3c4 - 0x238];
    unsigned ground;
    byte pad4[0x3dc - 0x3c8];
    Vector velocity;
    byte pad5[0x48c - 0x3e8];
    int health;
    void* touch;
    byte pad6[0x4a4 - 0x498];
    byte takeDamage;
    byte pad7[0x5b4 - 0x4a5];
    unsigned spawnFlags;
    byte pad8[0xb1c - 0x5b8];
    volatile unsigned breaker;
    byte pad9[0xb54 - 0xb20];
    volatile float delay;
};
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
struct Changes { byte pad[0x40]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float time; byte gap[0x64]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void CalcAbsVelocity_140D00F10(Entity*);
extern "C" Damage* InitDamage_140C37940(Damage*, Entity*, Entity*, float, unsigned);
extern "C" void DamageSound_140D4B820(Entity*);
extern "C" void BreakThink_140D88B64(Entity*);
extern "C" void SetNextThink_140B5CEC0(Entity*, float, const char*);
}

// @decomp va=0x140d4b920 symbol=BreakTouch_140D4B920 status=cleaned name=CBreakable::BreakTouch subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakTouch_140D4B920(Entity* __restrict self, Entity* other)
{
    if (byte(self->spawnFlags >> 1) & 1)
    {
        float amount = float(self->health);
        bool skip = false;
        if (other->methods->IsPlayer(other))
        {
            if (byte(other->eflags >> 12) & 1)
                CalcAbsVelocity_140D00F10(other);
            skip = self->methods->CheckVelocity(self, &other->velocity);
        }
        if (!skip)
        {
            if (self->takeDamage != 2)
            {
                if (self->index != -1)
                    _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
                self->takeDamage = 2;
            }
            unsigned flags = self->flags | 0x800;
            if (self->flags != flags)
            {
                self->methods->Changed(self, &self->flags);
                self->flags = flags;
            }
            self->touch = nullptr;
            Damage damage;
            self->methods->TakeDamage(self, InitDamage_140C37940(&damage, other, other, amount, 1));
        }
    }
    if (!(byte(self->spawnFlags >> 2) & 1))
        return;
    const u32 handle = other->ground;
    Entity* ground;
    if (handle != ~0u)
    {
        u64 slot = u16(handle);
        u64 offset = slot * (sizeof(Entry) / 8);
        auto* entries = reinterpret_cast<u64*>(g_Entries_14241F1A8);
        const Entry& entry = *reinterpret_cast<const Entry*>(&entries[offset]);
        if (*reinterpret_cast<const u32*>(&entries[offset + 1]) == (handle >> 16))
            ground = entry.entity;
        else
            ground = nullptr;
    }
    else
        ground = nullptr;
    if (ground == self)
    {
        DamageSound_140D4B820(self);
        self->breaker = other->handle;
        self->think = BreakThink_140D88B64;
        self->touch = nullptr;
        SetNextThink_140B5CEC0(self, self->delay + g_server_14D4EC368->time, nullptr);
    }
}
} // namespace src_m3

// --- Merged from zq2s_entity_positions.cpp ---
namespace src_m4 {
namespace
{
struct Vector
{
    float x, y, z;
};

struct Entity
{
    u8 reserved[0x230];
    unsigned flags;
    u8 pad[0x3dc - 0x234];
    Vector velocity;
    u8 pad2[0x450 - 0x3e8];
    Vector origin;
};

struct Entry
{
    unsigned handle;
    Vector position;
    u8 reserved[12];
    bool fixed;
    bool predict;
};

struct List
{
    Entry* items;
    u8 reserved[16];
    int count;
};

struct Slot
{
    Entity* entity;
    unsigned serial;
    u8 reserved[36];
};

extern "C" Slot g_slots_14241F1A8[];
extern "C" List g_first_165C54D70, g_second_165C4EAA8;
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" void CalcAbsVelocity_140D00F10(Entity*);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle != 0xffffffff)
    {
        Slot& slot = g_slots_14241F1A8[u16(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}
}

// @decomp va=0x140cb8340 symbol=UpdateEntityPositions_140CB8340 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateEntityPositions_140CB8340()
{
    List* lists[2];
    lists[0] = &g_first_165C54D70;
    lists[1] = &g_second_165C4EAA8;
    List** current = lists;
    for (size_t remaining = 2; remaining; ++current, --remaining)
    {
        List* list = *current;
        for (int i = 0; i < list->count; ++i)
        {
            Entry& entry = list->items[i];
            Entity* entity = Resolve(entry.handle);
            if (!entity)
            {
                if (list->count > 0)
                {
                    if (i != list->count - 1)
                        entry = *(list->items + list->count - 1);
                    --list->count;
                }
                --i;
                continue;
            }
            if (entry.fixed)
                continue;

            if ((u8(entity->flags >> 11) & 1))
                CalcAbsPosition_140D00790(entity);
            entry.position.x = entity->origin.x;
            entry.position.y = entity->origin.y;
            entry.position.z = entity->origin.z;
            _ReadWriteBarrier();
            if (entry.predict)
            {
                if ((u8(entity->flags >> 12) & 1))
                    CalcAbsVelocity_140D00F10(entity);
                const Vector& v = entity->velocity;
                Vector delta = { v.x, v.y, v.z };
                delta.x *= 0.4f;
                delta.y *= 0.4f;
                delta.z *= 0.4f;
                entry.position.x += delta.x;
                entry.position.y += delta.y;
                entry.position.z += delta.z;
            }
        }
    }
}
} // namespace src_m4

// --- Merged from zq2s_give_offhand.cpp ---
namespace src_m5 {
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


struct Vector { float x, y, z; };
struct Weapon { byte pad[0x15b0]; char name[1]; };
struct Slot { Weapon* weapon; unsigned serial; byte pad[36]; };
struct Entity
{
    struct Methods
    {
        void* pad[0x250 / 8];
        Weapon* (*AsWeapon)(Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte gap[0x450 - 0x234];
    Vector origin, angles;
    byte gap2[0x16b4 - 0x468];
    unsigned offhand[6];
};

extern Slot slots_14241F1A8[];
extern void SetMods_14101BAB0(Weapon*, unsigned);
extern void CalcPosition_140D00790(Entity*);
extern Entity* Spawn_140FEAFF0(const char*, unsigned, const Vector&, const Vector&, Entity*, bool, bool);
extern void Remove_140E37010(void*);
extern void SetOffhand_140CDA440(Entity*, Weapon*, int);
extern void Equip_140FFD5C0(Entity*, Entity*);
extern void Activate_14101E1E0(Weapon*);

static FORCEINLINE Weapon* GetOffhand(Entity* owner, int index)
{
    if (unsigned(index) >= 6)
        return nullptr;
    unsigned handle = owner->offhand[index];
    if (handle == 0xffffffff)
        return nullptr;
    Slot& slot = slots_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.weapon : nullptr;
}

static FORCEINLINE const Vector& Origin(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcPosition_140D00790(entity);
    return entity->origin;
}

static FORCEINLINE const Vector& Angles(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcPosition_140D00790(entity);
    return entity->angles;
}
}

// @decomp va=0x140cda4e0 symbol=GiveOffhand_140CDA4E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int GiveOffhand_140CDA4E0(Entity* self, const char* name, int index, unsigned mods)
{
    for (s64 i = 0; i < 6; ++i)
    {
        Weapon* current = GetOffhand(self, int(i));
        if (current && !Compare_140466D30(current->name, name))
        {
            if (index == i)
            {
                SetMods_14101BAB0(current, mods);
                return 0;
            }
            return 1;
        }
    }
    if (unsigned(index) < 6)
    {
        unsigned handle;
        _addcarry_u32(0, self->offhand[index], 0, &handle);
        if (handle != 0xffffffff)
        {
            unsigned serial = handle >> 16;
            u64 position;
            _addcarry_u64(0, u16(handle), 0, &position);
            Slot* slot = &slots_14241F1A8[position];
            if (slot->serial == serial && slot->weapon)
                return 2;
        }
    }

    Entity* entity = Spawn_140FEAFF0(name, mods, Origin(self), Angles(self), self, false, false);
    if (!entity)
        return 3;
    Weapon* weapon = entity->methods->AsWeapon(entity);
    if (!weapon)
    {
        Remove_140E37010(reinterpret_cast<byte*>(entity) + 0x40);
        return 4;
    }
    SetOffhand_140CDA440(self, weapon, index);
    Equip_140FFD5C0(entity, self);
    Activate_14101E1E0(weapon);
    return 0;
}
} // namespace src_m5

// --- Merged from zq2s_level_physics.cpp ---
namespace src_m6 {
namespace ServerPhysics
{
struct Hook { char pad[0x6c]; bool ready; };
struct Physics
{
    struct Methods { void* pad[8]; void* (*Create)(Physics*); };
    Methods* methods;
};
struct Material
{
    char pad[0x3c];
    unsigned short first;
    int firstId;
    unsigned short second;
    int secondId;
};
struct SurfaceProps
{
    struct Methods
    {
        void* pad[2];
        int (*Count)(SurfaceProps*);
        void* gap[2];
        bool (*Valid)(SurfaceProps*, int);
        Material* (*Get)(SurfaceProps*, int);
        const char* (*Name)(SurfaceProps*, unsigned short);
    };
    Methods* methods;
};
struct Strings
{
    struct Methods { void* pad[8]; int (*Add)(Strings*, bool, const char*, int, const void*); };
    Methods* methods;
};
struct State { char pad[0x20]; float x, y, z; };
struct ConVar { char pad[0x68]; float value; };
struct Queue { int count; void* head; };
struct Allocator
{
    struct Methods { void* unused; Queue* (*Allocate)(Allocator*, size_t); };
    Methods* methods;
};
extern Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern Physics* physics_14D4EB688;
extern void* g_Environment_14D4EA6B0;
extern void Init_140F5F320();
extern char g_Config_1427C5680, g_First_169587400, g_Second_165E28E20;
extern void Load_140AA2CD0(void*);
extern void Reset_140F69CD0(void*);
extern void Reset_140F6A590(void*);
extern SurfaceProps* g_SurfaceProps_14171F278;
extern Strings* g_Strings_14D4EC398;
extern float g_Step_165DB1CA8;
struct Step { float x, y; };
extern Step g_Time_165DB1CA0;
extern int g_Tick_165DB1CAC, g_Count_169582EE0;
extern bool g_Active_14D4ECF95, g_Ready_14D4ECF96;
extern char g_Callback_14241E1D0;
extern void* g_Handler_165DB1CB8;
extern ConVar* g_Gravity_14231ED78;
extern State** g_State_14172C018;
extern Queue* g_Queue_14D4ECBC0;
inline int Lookup(unsigned short id)
{
    const char* name = g_SurfaceProps_14171F278->methods->Name(g_SurfaceProps_14171F278, id);
    return g_Strings_14D4EC398->methods->Add(g_Strings_14D4EC398, true, name, -1, nullptr);
}
}
using namespace ServerPhysics;

// @decomp va=0x140d77200 symbol=InitLevelPhysics status=cleaned name=CPhysicsHook::vfunc_4 subsys=server_and_world
extern "C" void InitLevelPhysics(Hook* self)
{
    g_Environment_14D4EA6B0 = physics_14D4EB688->methods->Create(physics_14D4EB688);
    Init_140F5F320();
    Load_140AA2CD0(&g_Config_1427C5680);
    Reset_140F69CD0(&g_First_169587400);
    Reset_140F6A590(&g_Second_165E28E20);
    g_Time_165DB1CA0.x = g_Time_165DB1CA0.y = 0;
    g_Step_165DB1CA8 = 1.0f / 60;
    g_Tick_165DB1CAC = 0;
    auto* surfaces = g_SurfaceProps_14171F278;
    auto* methods = surfaces->methods;
    g_Active_14D4ECF95 = false;
    g_Ready_14D4ECF96 = false;
    int count = methods->Count(surfaces);
    for (int i = 0; i < count; ++i)
    {
        if (!g_SurfaceProps_14171F278->methods->Valid(g_SurfaceProps_14171F278, i))
            continue;
        Material* mat = g_SurfaceProps_14171F278->methods->Get(g_SurfaceProps_14171F278, i);
        mat->firstId = mat->first ? Lookup(mat->first) : 0;
        _ReadWriteBarrier();
        if (mat->second)
            mat->secondId = Lookup(mat->second);
        else
            mat->secondId = 0;
    }
    g_Handler_165DB1CB8 = &g_Callback_14241E1D0;
    g_Ready_14D4ECF96 = true;
    g_Count_169582EE0 = 0;
    float gravity = -g_Gravity_14231ED78->value;

    State* state = *g_State_14172C018;
    auto* alloc = g_Allocator_14D40B538;
    state->x = state->y = 0;
    state->z = gravity;
    if (!alloc)
        g_Allocator_14D40B538 = alloc = CreateGlobalMemAlloc();
    Queue* queue = alloc->methods->Allocate(alloc, sizeof(Queue));
    if (queue)
    {
        queue->head = nullptr;
        queue->count = 0;
        self->ready = true;
        g_Queue_14D4ECBC0 = queue;
    }
    else
    {
        self->ready = true;
        g_Queue_14D4ECBC0 = nullptr;
    }
}
} // namespace src_m6

// --- Merged from zq2s_mover_spawn.cpp ---
namespace src_m7 {
namespace MoverSpawn
{
struct Mover;
struct Methods
{
    void* slots[174];
    void (*Update)(Mover*);
    void* gap[78];
    void (*Changed)(Mover*, bool*);
};
struct Globals
{
    u8 pad[0x10];
    float time;
    u8 gap[0x64];
    struct Flags { u8 pad[0x40]; short bits[1]; }* flags;
};
struct ConVar { u8 pad[0x6c]; int value; };
struct Matrix { float row[3][4]; };
struct Controller
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void AttachObject(void*, bool) = 0;
};
struct Collision { u8 pad[0x28]; int flags; void AddFlags(int); };
extern "C" Globals* g_globals_14D4EC368;
extern "C" const char* g_defaultModel_165C4EAC8;
extern "C" ConVar* g_solidFlag_14241F0A8;
extern "C" bool g_suppressErrors_14D4EBF4D;
extern "C" void BaseSpawn_140DF8720(Mover*);
extern "C" void CalcAbsolutePosition_140D00790(Mover*);
extern "C" void SetCollisionFlags_140B72A90(Collision*, int);
extern "C" void SetMovement_140CFA4A0(Mover*, int, int);
extern "C" void* Entity_ApplyBodyAttachment_ag(Mover*, int, int, bool, void*, bool);
extern "C" const char* GetDebugName_140B61E30(Mover*);
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void Ent_ZeroHealthAndRemove_140E0FF80(Mover*);
extern "C" void SetNextThink_140B5CEC0(Mover*, float, const char*);
extern "C" Controller* CreateParticleObject_140F63990(void*);
extern "C" void MoverThink_140C21110(Mover*);

inline void Collision::AddFlags(int bits)
{
    SetCollisionFlags_140B72A90(this, flags | bits);
}

struct Mover
{
    Methods* methods;
    u8 pad[0x30];
    void (*think)(Mover*);
    u8 pad2[0x18];
    short index;
    u8 gap[14];
    const char* modelName;
    u8 gap2[0x1c0];
    u32 flags;
    u8 gap3[0xf4];
    Collision collision;
    u8 gap4[0xac];
    Matrix transform;
    u8 gap5[0x69];
    bool removed;
    u8 gap6[6];
    int moveFlags;
    u8 gap7[0xf0c];
    void* handler;
    Controller* controller;
    u8 gap8[0x28];
    float amplitude;
    u8 gap9[0x24];
    float offset[3];
    u8 gap11[0x24];
    Matrix initial;
    u8 gap10[0x15c];
    bool usePhysics;

    FORCEINLINE void AddMoveFlags(int bits)
    {
        int value = moveFlags | bits;
        if (moveFlags != value)
        {
            if (index != -1)
                _InterlockedOr16(&g_globals_14D4EC368->flags->bits[index], 0x200);
            moveFlags = value;
        }
    }
    FORCEINLINE bool Dirty() const { return ((flags >> 11) & 1) != 0; }
};
static_assert(offsetof(Mover, usePhysics) == 0x15cc, "mover layout");
extern "C" void Shake_SetMagnitude_140C1FCD0(Mover*, float);
}
using namespace MoverSpawn;

// @decomp va=0x140c21fc0 symbol=ScriptMoverSpawn_140C21FC0 status=cleaned name=CScriptMover::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMoverSpawn_140C21FC0(Mover* self)
{
    if (!self->modelName)
        self->modelName = g_defaultModel_165C4EAC8;
    BaseSpawn_140DF8720(self);
    if (self->removed)
    {
        self->methods->Changed(self, &self->removed);
        self->removed = false;
    }
    self->AddMoveFlags(1);
    if (self->Dirty())
        CalcAbsolutePosition_140D00790(self);
    _mm_storeu_ps(self->initial.row[0], _mm_loadu_ps(self->transform.row[0]));
    _mm_storeu_ps(self->initial.row[1], _mm_loadu_ps(self->transform.row[1]));
    _mm_storeu_ps(self->initial.row[2], _mm_loadu_ps(self->transform.row[2]));
    _ReadWriteBarrier();
    if (g_solidFlag_14241F0A8->value)
        self->collision.AddFlags(0x1000);
    if (self->usePhysics)
    {
        SetMovement_140CFA4A0(self, 7, 0);
        self->methods->Update(self);
        void* object = Entity_ApplyBodyAttachment_ag(self, 2, 16, false, nullptr, false);
        if (!object && !g_suppressErrors_14D4EBF4D)
        {
            const char* modelName = self->modelName;
            DevWarning_8ddb70("Unable to initialize physics for %s with model %s.\n", GetDebugName_140B61E30(self), modelName);
            self->think = Ent_ZeroHealthAndRemove_140E0FF80;
            SetNextThink_140B5CEC0(self, g_globals_14D4EC368->time, nullptr);
            return;
        }
        self->controller = CreateParticleObject_140F63990(&self->handler);
        self->controller->AttachObject(object, true);
        Shake_SetMagnitude_140C1FCD0(self, self->amplitude);
    }
    else
    {
        SetMovement_140CFA4A0(self, 0, 0);
    }
    self->think = MoverThink_140C21110;
}
} // namespace src_m7

// --- Merged from zq2s_player_overlay.cpp ---
namespace src_m8 {
namespace PlayerOverlays
{
struct Entity { void* methods; unsigned handle; char gap[0x58 - 0xc]; short index; };
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern "C" Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Animating
{
    char pad[0x1498];
    float weights[9];
};
struct Layer
{
    int index;
    char gap[0x1c];
    Animating* owner;
    char tail[8];
};
struct Player
{
    char pad[0x5e0];
    unsigned overlays;
    char gap[0x1200 - 0x5e4];
    Layer layers[9];
    char gap2[5];
    bool active[9];
    char gap3[0x13e4 - 0x13be];
    int sequences[9];
    float cycles[9];
    char gap4[0x16cc - 0x142c];
    Handle weapon;
};
struct ConVar { char pad[0x6c]; int value; };
extern "C" ConVar* g_Debug_1423A33E8;
extern "C" int DrawBase_140CCA830(Player*);
extern "C" const char* GetName_140B61E30(Entity*);
extern "C" __declspec(noalias) const char* StudioHdr_GetSeqName_ag(Player*, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void Draw_140CE53E0(Player*, int, const char*, float, int, int, int, int);
}
using namespace PlayerOverlays;

// @decomp va=0x140db8ef0 symbol=DrawPlayerDebugText status=cleaned name=CPlayer::vfunc_35 subsys=server_and_world
extern "C" int DrawPlayerDebugText(Player* self)
{
    int line = DrawBase_140CCA830(self);
    if (!(self->overlays & 1))
        return line;
    if (g_Debug_1423A33E8->value)
        return line;
    char text[1024];
    Entity* weapon = self->weapon.Get();
    Format_14047CBE0(text, sizeof(text), "Weapon: %s", weapon ? GetName_140B61E30(weapon) : "");
    Draw_140CE53E0(self, line++, text, 0, 255, 255, 0, 255);
    bool first = true;
    for (int i = 0; i < 9; ++i)
    {
        if (!self->active[i] || self->sequences[i] <= 0)
            continue;
        if (first)
        {
            Draw_140CE53E0(self, line++, "Overlays:", 0, 255, 255, 0, 255);
            first = false;
        }
        __int64 slot = i;
        int sequence = self->sequences[slot];
        float cycle = self->cycles[i];
        __int64 layerIndex = slot != -1 ? slot : 0;
        char* entry = (char*)self + layerIndex * sizeof(Layer);
        int index = *(int*)(entry + offsetof(Player, layers) + offsetof(Layer, index));
        Animating* owner = *(Animating**)(entry + offsetof(Player, layers) + offsetof(Layer, owner));
        float weight = owner->weights[index];
        Format_14047CBE0(text, sizeof(text), "    %2u: seq = %3d, cycle = %.2f, weight = %.2f %s",
            i, sequence, cycle, weight, StudioHdr_GetSeqName_ag(self, sequence));
        Draw_140CE53E0(self, line++, text, 0, 255, 255, 0, 255);
    }
    return line;
}
} // namespace src_m8

// --- Merged from zq2s_registered_entity_factory.cpp ---
namespace src_m9 {
// Allocate a server entity and register it before calling its initializer.

namespace ServerEntityFactory
{
struct RegisteredEntity
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(RegisteredEntity*, int);
        void* slots[23];
        bool (*Init)(RegisteredEntity*, const char*);
    }* methods;
    byte data[0xb10 - 8];
    int state;
    bool active;
    byte padding[11];
};

extern "C" RegisteredEntity::Methods g_Methods_14150C870;
// Construct the base entity before installing its derived methods.
extern "C" RegisteredEntity* sub_140d03e00(void*);

struct RegisteredEntityList
{
    RegisteredEntity** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(RegisteredEntityList& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<RegisteredEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(RegisteredEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(RegisteredEntity*);
        list.entries = static_cast<RegisteredEntity**>(Memory()->Alloc(bytes));
    }
}

extern "C" RegisteredEntityList g_Entities_165C4EBD0;

// @decomp va=0x140d122b0 symbol=CreateRegisteredEntity_140D122B0 status=cleaned name=CreateRegisteredEntity subsys=server_and_world
extern "C" RegisteredEntity* CreateRegisteredEntity_140D122B0(void*, const char* name)
{
    auto* storage = static_cast<RegisteredEntity*>(Memory()->Alloc(sizeof(RegisteredEntity)));
    memset(storage, 0, sizeof(RegisteredEntity));
    // Keep the storage pointer distinct from the constructed entity.
    auto* result = reinterpret_cast<RegisteredEntity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(storage))));
    if (storage)
    {
        sub_140d03e00(result);
        result->active = false;
        result->methods = &g_Methods_14150C870;
        result->state = 0;
        auto& list = g_Entities_165C4EBD0;
        int index = list.count;
        u64 difference;
        _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
        s64 extra = s64(difference);
        if (extra > 0)
            Grow(list, extra);
        ++list.count;
        list.entries[index] = result;
    }
    else
        result = nullptr;

    if (!result->methods->Init(result, name))
    {
        result->methods->Destroy(result, 1);
        return nullptr;
    }
    return result;
}
}
} // namespace src_m9

// --- Merged from zq2s_server_record_lists.cpp ---
namespace src_m10 {
// Insert empty record lists before the requested index.

namespace
{
struct Record
{
    void* ptr;
    s64 capacity, grow;
    int count;
};
static_assert(sizeof(Record) == 32, "Record size");

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Record* m_pMemory;       // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            nAllocationCount = nNewSize - 1;
            nAllocationCount -= nAllocationCount % nGrowSize;
            _addcarry_u64(0, nAllocationCount, nGrowSize, &result);
            nAllocationCount = result;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (Record*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Record*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                    // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
    }

};

extern "C" TailVector<sizeof(Record)> g_Records_165C55790;
}

// @decomp va=0x140d88230 symbol=InsertRecordLists_140D88230 status=cleaned name=InsertRecordLists subsys=server_and_world
extern "C" int InsertRecordLists_140D88230(void*, int index, int n)
{
    auto* list = &g_Records_165C55790;
    if (!n)
        return index;
    list->ReserveTail(list->m_Size, n);
    list->m_Size += n;
    s64 remain = list->m_Size - index - n;
    if (remain > 0 && n > 0)
    {
        memmove(list->m_Memory.m_pMemory + (index + n), list->m_Memory.m_pMemory + index, remain * sizeof(Record));
    }
    for (int i = 0; i < n; ++i)
    {
        Record& rec = list->m_Memory.m_pMemory[index + i];
        rec.ptr = nullptr;
        rec.capacity = 0;
        rec.grow = 0;
        rec.count = 0;
    }
    return index;
}
} // namespace src_m10

// --- Merged from zq2s_spawn_hierarchy.cpp ---
namespace src_m11 {
namespace SpawnHierarchy
{
struct Entity;
struct Animating
{
    struct Table
    {
        byte gap[0x1b0];
        int (*LookupAttachment)(Animating*, const char*);
    }* table;
};
struct Entity
{
    struct Table
    {
        byte gap[0xe8];
        void (*Activate)(Entity*);
        void* reserved;
        void (*SetParent)(Entity*, Entity*, int);
        byte gap2[0x188 - 0x100];
        Animating* (*GetAnimating)(Entity*);
    }* table;
    byte pad[0x230 - 8];
    byte flags;
};
struct Spawn
{
    Entity* entity;
    int depth;
    Entity* parent;
    const char* attachment;
};
static_assert(sizeof(Spawn) == 32, "spawn record");
struct Heap
{
    struct Table
    {
        void* reserved;
        void* (*Alloc)(Heap*, size_t);
    }* table;
};
struct Priorities { void* map; };
extern "C" Heap* heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" Priorities* priorities_14D4ECBC8;
extern "C" Priorities* Init_140C95FA0(void*);
extern "C" void Destroy_140C95F10(Priorities*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void Insert_1401B4CB0(void*, const char*, const int&);
extern "C" void ComputeDepths_140D66F60(int, Spawn*);
extern "C" void ResolveParents_140D670C0(int, Spawn*);
extern "C" int Compare_140D66D50(const Spawn*, const Spawn*);
extern "C" void Sort_140907740(Spawn*, Spawn*, size_t, decltype(&Compare_140D66D50));
extern "C" int nesting_14D4ECC74;
extern "C" int DispatchSpawn_140E39180(Entity*);
extern "C" void Cleanup_140D36D50();

static FORCEINLINE void Add(Priorities* table, const char* name, int priority)
{
    int value = priority;
    Insert_1401B4CB0(table->map, name, value);
}

// @decomp va=0x140d680a0 symbol=SpawnHierarchicalList_140D680A0 status=cleaned name=SpawnHierarchicalList subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnHierarchicalList_140D680A0(int count, Spawn* list, bool activate)
{
    ComputeDepths_140D66F60(count, list);
    if (!heap_14D40B538)
        heap_14D40B538 = GetHeap_140462930();
    void* memory = heap_14D40B538->table->Alloc(heap_14D40B538, sizeof(Priorities));
    Priorities* created = memory ? Init_140C95FA0(memory) : nullptr;
    void* map = created->map;
    priorities_14D4ECBC8 = created;
    {
        int priority = 9;
        Insert_1401B4CB0(map, "scripted_sequence", priority);
    }
    Add(priorities_14D4ECBC8, "phys_hinge", 8);
    Add(priorities_14D4ECBC8, "phys_ballsocket", 8);
    Add(priorities_14D4ECBC8, "phys_slideconstraint", 8);
    Add(priorities_14D4ECBC8, "phys_constraint", 8);
    Add(priorities_14D4ECBC8, "phys_pulleyconstraint", 8);
    Add(priorities_14D4ECBC8, "phys_lengthconstraint", 8);
    Add(priorities_14D4ECBC8, "phys_ragdollconstraint", 8);
    Add(priorities_14D4ECBC8, "prop_physics", 7);
    size_t length = count;
    if (length >= 2)
        Sort_140907740(list, list + length, sizeof(Spawn), Compare_140D66D50);
    if (Priorities* table = priorities_14D4ECBC8)
    {
        Destroy_140C95F10(table);
        Delete_14117FCF0(table, sizeof(Priorities));
    }
    priorities_14D4ECBC8 = nullptr;
    ResolveParents_140D670C0(count, list);
    ++nesting_14D4ECC74;
    for (int i = 0; i < count; ++i)
    {
        Entity* parent = list[i].parent;
        Entity* entity = list[i].entity;
        if (parent)
        {
            int attachment = -1;
            if (Animating* anim = parent->table->GetAnimating(parent))
                attachment = anim->table->LookupAttachment(anim, list[i].attachment);
            entity->table->SetParent(entity, parent, attachment);
        }
        if (entity && DispatchSpawn_140E39180(entity) < 0)
        {
            for (int j = 0; j < count; ++j)
            {
                if (list[j].entity && (list[j].entity->flags & 1))
                    list[j].entity = nullptr;
            }
            Cleanup_140D36D50();
            list[i].entity = nullptr;
        }
    }
    --nesting_14D4ECC74;
    if (activate)
    {
        for (int i = 0; i < count; ++i)
        {
            Entity* entity = list[i].entity;
            if (entity)
                entity->table->Activate(entity);
        }
    }
}
}
} // namespace src_m11

// --- Merged from zq2s_status_effect_types.cpp ---
namespace src_m12 {
// Load the server status effect list and resolve the built-in effect indices.

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
    unsigned swapped : 2;
};
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct Reader
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(Reader*, const char*, const char*, Buffer*, ptrdiff_t, ptrdiff_t, void*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved[73];
        const char* (*NextToken)(FileSystem*, const char*, char*, int);
    }* methods;
    Reader reader;
};

extern "C" FileSystem* g_FS_14D4ECC48;
extern "C" FileSystem* g_Parser_14D4EC388;
extern "C" byte g_Strings_1657893A8;
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" const char* g_Names_169514B30[128];
extern "C" int g_Count_14D4EB698;
extern "C" int FindNameIndex_140C32920(const char*);
extern "C" int g_anti_slow_16950CFB4;
extern "C" int g_turn_slow_1695075E0;
extern "C" int g_move_slow_16950D024;
extern "C" int g_dodge_speed_slow_16950D028;
extern "C" int g_dodge_regen_slow_1695067C8;
extern "C" int g_frozencontrols_1695067C0;
extern "C" int g_grapple_slow_1695075E4;
extern "C" int g_speed_boost_14D4E9D58;
extern "C" int g_stim_visual_effect_16950CFB0;
extern "C" int g_timeshift_visual_effect_1694FE7B8;
extern "C" int g_enemy_only_threat_vision_1694FE664;
extern "C" int g_threat_vision_1695067C4;
extern "C" int g_disable_wall_run_and_double_jump_16951AF34;
extern "C" int g_hunt_mode_16950B7A0;
extern "C" int g_gravity_grenade_visual_14D4E9D5C;
extern "C" int g_flamethrower_14D4EA6DC;

constexpr const char* path = "scripts/status_effect_types.txt";

static FORCEINLINE void Require(int& id, const char* name)
{
    id = FindNameIndex_140C32920(name);
    if (id < 0)
        Error_140464C60("Code expects a status effect of type '%s', but it has not been defined in '%s'.\n", name, path);
}
}

// @decomp va=0x140c329a0 symbol=LoadStatusEffects_140C329A0 status=cleaned name=sub_140c329a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void LoadStatusEffects_140C329A0()
{
    alignas(16) Buffer buf;
    buf.swapped = 0;
    buf.data = nullptr;
    buf.capacity = 0;
    buf.grow = 0;
    buf.error = buf.flags = 0;
    buf.get = 0;
    buf.put = 0;
    buf.tabs = 0;
    buf.offset = 0;
    buf.maxPut = 0;
    buf.getOverflow = GetOverflow_1401F9930;
    buf.putOverflow = PutOverflow_14047F000;
    Reader& reader = g_FS_14D4ECC48->reader;
    if (!reader.methods->Read(&reader, path, "game", &buf, 0, 0, nullptr))
        Error_140464C60("Couldn't read '%s'!\n", path);

    char token[128];
    const char* text = g_Parser_14D4EC388->methods->NextToken(g_Parser_14D4EC388,
        reinterpret_cast<char*>(buf.data), token, sizeof(token));
    Clear_14119FFD0(g_Names_169514B30, 0, sizeof(g_Names_169514B30));
    int count = 0;
    unsigned initial;
    _addcarry_u32(0, count, 0, &initial);
    count = initial;
    g_Count_14D4EB698 = count;
    while (text)
    {
        if (count >= 128)
        {
            Error_140464C60("Too many status effects in '%s', can't add '%s'.", path, token);
            count = g_Count_14D4EB698;
        }
        const char*& slot = g_Names_169514B30[count];
        const char* name;
        if (*token)
        {
            name = Intern_14047BDA0(&g_Strings_1657893A8, token);
            if (!name || !*name)
                name = nullptr;
            count = g_Count_14D4EB698;
        }
        else
            name = nullptr;
        slot = name;
        unsigned next;
        _addcarry_u32(0, count, 1, &next);
        count = next;
        g_Count_14D4EB698 = count;
        text = g_Parser_14D4EC388->methods->NextToken(g_Parser_14D4EC388, text, token, sizeof(token));
        if (!text)
            break;
        count = g_Count_14D4EB698;
    }

    Require(g_anti_slow_16950CFB4, "anti_slow");
    Require(g_turn_slow_1695075E0, "turn_slow");
    Require(g_move_slow_16950D024, "move_slow");
    Require(g_dodge_speed_slow_16950D028, "dodge_speed_slow");
    Require(g_dodge_regen_slow_1695067C8, "dodge_regen_slow");
    Require(g_frozencontrols_1695067C0, "frozencontrols");
    Require(g_grapple_slow_1695075E4, "grapple_slow");
    Require(g_speed_boost_14D4E9D58, "speed_boost");
    Require(g_stim_visual_effect_16950CFB0, "stim_visual_effect");
    Require(g_timeshift_visual_effect_1694FE7B8, "timeshift_visual_effect");
    Require(g_enemy_only_threat_vision_1694FE664, "enemy_only_threat_vision");
    Require(g_threat_vision_1695067C4, "threat_vision");
    Require(g_disable_wall_run_and_double_jump_16951AF34, "disable_wall_run_and_double_jump");
    Require(g_hunt_mode_16950B7A0, "hunt_mode");
    Require(g_gravity_grenade_visual_14D4E9D5C, "gravity_grenade_visual");
    Require(g_flamethrower_14D4EA6DC, "flamethrower");

    if (buf.grow >= 0 && buf.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, buf.data);
    }
}
} // namespace src_m12

// --- Merged from zq2s_trace_collision.cpp ---
namespace src_m13 {
namespace
{
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    u32 startPadding;
    Vector delta;
    u32 deltaPadding;
    u32 offsetX;
    u64 offsetYZ;
    u32 offsetPadding;
    u32 extentX;
    u64 extentYZ;
    u64 extentPaddingAndAxisX;
    u32 axisY;
    volatile u64 axisZAndPadding;
    void* transform;
    u32 flags;
    volatile bool isRay;
    bool isSwept;
    u16 reserved;
    union
    {
        void* user;
        struct { u32 low, tail; };
    };
};
#pragma pack(pop)
struct Trace
{
    u8 prefix[0x10];
    Vector end;
    u8 gap1[0x14];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
    virtual void TraceWorld(Ray*, int, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" byte* g_Debug_142394A18;
extern "C" void Particles_ApplyFade_140B37D60(Trace*, Vector*);

extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
}


// @decomp va=0x140c41f70 symbol=TraceCollision_140C41F70 status=cleaned name=sub_140c41f70 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TraceCollision_140C41F70(byte* entity, Vector* start, Vector* end,
    int mask, void* filter, Trace* trace)
{
    byte* collision;
    if (entity[0x308] == 7 && (collision = *reinterpret_cast<byte**>(entity + 0x3b8)) != nullptr)
    {
        auto owner = *reinterpret_cast<byte**>(collision + 8);
        auto* __restrict body = **reinterpret_cast<byte***>(owner + 0xd0);
        Vector center = *reinterpret_cast<Vector*>(body + 0x2e9c);
        auto* __restrict pos = *reinterpret_cast<Vector**>(body + 0x80);
        Vector origin = *pos;
        Vector offset = {center.x - origin.x, center.y - origin.y, center.z - origin.z};
        float radius = *reinterpret_cast<float*>(body + 0x2ea8);
        radius = radius >= 1.0f ? radius * 0.9f : 0.0f;
        int flags = entity[0x354];
        Vector mins = {-radius, -radius, -radius};
        Vector maxs = {radius, radius, radius};
        Vector first = {offset.x + start->x, offset.y + start->y, offset.z + start->z};
        Vector last = {offset.x + end->x, offset.y + end->y, offset.z + end->z};
        Vector up = {0, 0, 1};
        Ray ray;
        ray.transform = nullptr;
        InitHullRay_140229510(&ray, &first, &last, &mins, &maxs, &up);
        ray.low = flags;
        ray.tail = 0;
        g_EngineTrace_14D4EC380->TraceRay(&ray, mask, filter, trace);
        if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
            Particles_ApplyFade_140B37D60(trace, &last);
        trace->end.x -= offset.x;
        trace->end.y -= offset.y;
        trace->end.z -= offset.z;
        return true;
    }
    return false;
}
} // namespace src_m13

// --- Merged from zq2s_user_command.cpp ---
namespace src_m14 {
namespace
{
struct Vector3
{
    float x, y, z;
    void Set(const Vector3& src) { x = src.x; y = src.y; z = src.z; }
    void Clear() { x = 0; y = 0; z = 0; }
};

struct CommandEntry
{
    u32 state[2];
    u32 color;
    int index;
    u32 values[3];
};

struct UserCommand
{
    int number;
    u32 input[12];
    u32 flags;
    signed char selector;
    u8 pad39;
    s16 slot;
    int target;
    byte controls[3];
    byte auxiliary[3];
    byte pad46[2];
    byte samples[0x90];
    u8 count;
    int index;
    Vector3 start, end;
    float time;
    Vector3 origin, angles;
    CommandEntry entries[4];
    u32 extra;
    byte options[6];
    byte pad18e[2];
    Vector3 vectors[2];
    bool active;
    Vector3 offset;
    bool enabled;
    u32 state[8];
};

static_assert(offsetof(UserCommand, entries) == 0x114, "command entry layout");
static_assert(offsetof(UserCommand, state) == 0x1bc, "command state layout");
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" Vector3 g_Zero_167215060;
}

// @decomp va=0x140c3c300 symbol=ResetUserCommand_140C3C300 status=cleaned name=ResetUserCommand subsys=server_and_world
extern "C" DECOMP_NOINLINE int ResetUserCommand_140C3C300(UserCommand* cmd)
{
    cmd->number = -1;
    cmd->input[0] = 0;
    cmd->input[1] = 0;
    cmd->input[2] = 0;
    cmd->input[3] = 0;
    cmd->input[4] = 0;
    cmd->input[5] = 0;
    cmd->input[6] = 0;
    cmd->input[7] = 0;
    cmd->input[8] = 0;
    cmd->input[9] = 0;
    cmd->input[10] = 0;
    cmd->input[11] = 0;
    cmd->flags = 0xffff00;
    cmd->selector = -1;
    cmd->slot = -1;
    cmd->target = -1;
    cmd->extra = 0;
    cmd->state[7] = 0;
    auto reset = [](CommandEntry& entry) {
        entry.state[0] = 0;
        entry.state[1] = 0;
        entry.color = 0xffffff;
        entry.index = -1;
        entry.values[0] = 0;
        entry.values[1] = 0;
        entry.values[2] = 0;
    };
    reset(cmd->entries[0]);
    reset(cmd->entries[1]);
    reset(cmd->entries[2]);
    reset(cmd->entries[3]);
    cmd->controls[0] = cmd->controls[1] = 0;
    cmd->controls[2] = 0;
    Clear_14119FFD0(cmd->samples, 0, sizeof(cmd->samples));
    cmd->count = 0;
    cmd->index = -1;
    cmd->start.Set(g_Zero_167215060);
    cmd->end.Set(g_Zero_167215060);
    cmd->time = -1;
    cmd->origin.Set(g_Zero_167215060);
    cmd->angles.Set(g_Zero_167215060);
    cmd->options[0] = cmd->options[1] = 0;
    cmd->options[3] = cmd->options[4] = 0;
    cmd->options[2] = 0;
    cmd->vectors[0].Clear();
    cmd->vectors[1].Clear();
    cmd->active = false;
    cmd->offset.Clear();
    cmd->enabled = false;
    for (int i = 0; i < 7; ++i)
        cmd->state[i] = 0;
    cmd->options[5] = 0;
    std::memset(cmd->auxiliary, 0, sizeof(cmd->auxiliary));
    return 0;
}
} // namespace src_m14

// --- Merged from zq2s_weapon_callbacks.cpp ---
namespace src_m15 {
namespace WeaponScriptCallbacks
{
struct Weapon
{
    byte pad[5];
    bool initialized;
    char name[82];
    u16 offsets[45];
    byte gap[6];
    void* callbacks[45];
    u16 projectileOffsets[5];
    byte gap2[6];
    void* projectileCallbacks[5];
    byte rest[0x6f8 - 0x258];
    char strings[1];
};
struct Entry
{
    byte pad[16];
    Weapon* weapon;
};
struct VM
{
    byte pad[0x38];
    int context;
};
struct Setting
{
    const char* name;
    const char* signature;
    int flags;
};
extern "C" Entry* weapons_142391238;
extern "C" VM* vm_14D4EA680;
extern "C" Setting settings_14172C930[45];
extern "C" Setting projectiles_14172C2B0[5];
extern "C" void* FindFunction_141055900(VM*, const char*, const char*, bool);
extern "C" void Error_140464C60(const char*, ...);

static FORCEINLINE const char* ContextName()
{
    switch (vm_14D4EA680->context)
    {
    case 0: return "SERVER";
    case 1: return "CLIENT";
    case 2: return "UI";
    default: return "";
    }
}

// @decomp va=0x140c73500 symbol=InitWeaponCallbacks_140C73500 status=cleaned name=InitWeaponCallbacks subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitWeaponCallbacks_140C73500(u16 index)
{
    Weapon* w = weapons_142391238[index].weapon;
    if (!vm_14D4EA680)
    {
        memset(w->callbacks, 0, sizeof(w->callbacks));
        memset(w->projectileCallbacks, 0, sizeof(w->projectileCallbacks));
        return;
    }
    _ReadWriteBarrier();
    if (w->initialized)
        return;
    VM* script = vm_14D4EA680;
    w->initialized = true;
    int context = script->context;
    for (int i = 0; i < 45; ++i)
    {
        Setting& setting = settings_14172C930[i];
        const char* name = w->strings + w->offsets[i];
        w->callbacks[i] = nullptr;
        if (!*name)
            continue;
        void* fn = FindFunction_141055900(vm_14D4EA680, name, setting.signature, false);
        if (!fn)
        {
            if ((setting.flags & 2) && context != 1)
                continue;
            if ((setting.flags & 1) && context != 0)
                continue;
            Error_140464C60("Weapon '%s' - Couldn't find callback function '%s' for setting '%s', in [%s] script.\n", w->name, name, setting.name, ContextName());
        }
        if ((setting.flags & 2) && context != 1)
            Error_140464C60("Weapon '%s' - Client-only callback function '%s' (specified for '%s') was found in [%s] script. This is probably not intended.\n", w->name, name, setting.name, ContextName());
        if ((setting.flags & 1) && context != 0)
            Error_140464C60("Weapon '%s' - Server-only callback function '%s' (specified for '%s') was found in [%s] script. This is probably not intended.\n", w->name, name, setting.name, ContextName());
        w->callbacks[i] = fn;
    }
    for (int i = 0; i < 5; ++i)
    {
        Setting& setting = projectiles_14172C2B0[i];
        const char* name = w->strings + w->projectileOffsets[i];
        w->projectileCallbacks[i] = nullptr;
        if (!*name)
            continue;
        void* fn = FindFunction_141055900(vm_14D4EA680, name, setting.signature, false);
        if (!fn)
            Error_140464C60("Weapon '%s' - Couldn't find projectile callback function '%s' for setting '%s', in [%s] script.\n", w->name, name, setting.name, ContextName());
        w->projectileCallbacks[i] = fn;
    }
}
}
} // namespace src_m15

// --- Merged from zqnt_attacker.cpp ---
namespace src_m16 {
// Squirrel binding returning an attacker trace result table for a start/end vector pair.

namespace
{
using namespace ScriptBinding;
struct Entity;
struct Vector { float x, y, z; };
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" Entity* FindHit_140FC0220(Entity*, Vector*, Vector*, Vector*, void*, void*, bool);
extern "C" const Value g_Null_142348B20;
extern "C" int g_ResultType_142395098;
extern "C" int g_HitEntity_1423950B8;
extern "C" int g_HitPosition_142395068;
extern "C" void NewTable_141063280(VM*, int);
extern "C" Value* GetScriptObject_140B5EB70(Entity*);
extern "C" void PushObject_141065150(VM*, Value*);
extern "C" void SetField_1410633B0(VM*, int);
extern "C" void PushVector_141061D30(VM*, Vector*);

static FORCEINLINE Vector* GetVector(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}
}

// @decomp va=0x140c4ca40 symbol=GetAttackerTrace_140C4CA40 status=cleaned name=GetAttackerTrace subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetAttackerTrace_140C4CA40(VM* vm)
{
    Value* args = vm->args;
    Entity* attacker;
    union { Value arg; Vector hit; };
    if (args[1].type == 0x1000001)
        attacker = nullptr;
    else
    {
        arg = vm->args[1];
        attacker = static_cast<Entity*>(CastType(vm, &arg, &g_EntityTag_1423A29D0));
        if (attacker)
            args = vm->args;
        else
            goto invalid;
    }
    {
        Vector* start = GetVector(args[2]);
        if (!start)
        {
            Warn_1408DDB70("vecStart argument is not a vector.");
            return -1;
        }
        Vector* end = GetVector(args[3]);
        if (!end)
        {
            Warn_1408DDB70("vecEnd argument is not a vector.");
            return -1;
        }
        Entity* target = FindHit_140FC0220(attacker, start, end, &hit, nullptr, nullptr, false);
        if (!target)
        {
            u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (g_Null_142348B20.type & 0x08000000)
                ++g_Null_142348B20.object->refs;
            ReplaceSlot(*slot, g_Null_142348B20);
            return 1;
        }
        NewTable_141063280(vm, g_ResultType_142395098);
        alignas(16) Value value = *GetScriptObject_140B5EB70(target);
        PushObject_141065150(vm, &value);
        SetField_1410633B0(vm, g_HitEntity_1423950B8);
        PushVector_141061D30(vm, &hit);
        SetField_1410633B0(vm, g_HitPosition_142395068);
        return 1;
    }
invalid:
    Warn_1408DDB70("Invalid attacker parameter. Must be a valid entity or null type");
    return -1;
}
} // namespace src_m16

// --- Merged from zqnt_beamcache.cpp ---
namespace src_m17 {
extern "C" char* Append_1411C1A80(char*, const char*, size_t);

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

static FORCEINLINE bool Separator(char c)
{
    return c == '\\' || c == '/';
}

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

static FORCEINLINE void StripExtension(const char* path, char* out, ptrdiff_t size)
{
    ptrdiff_t dot = strlen(path) - 1;
    while (dot > 0 && path[dot] != '.' && (path[dot] != '/' && path[dot] != '\\'))
        --dot;
    if (dot > 0 && !Separator(path[dot]) && dot < size)
    {
        ptrdiff_t count = dot < size - 1 ? dot : size - 1;
        if (out != path)
            Copy_14119E100(out, path, count);
        out[count] = 0;
    }
    else if (out != path)
        CopyText(out, path, size);
}

namespace
{
struct Beam
{
    byte pad[0xbc4];
    int spriteIndex;
    byte gap[0xbf0 - 0xbc8];
    const char* sprite;
};
extern "C" byte g_StringPool_1657893A8[];
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" const char g_physicsName_1413AC130[];
extern "C" const char* g_propPhysics_14D4ECBB0;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" const char* FindInsensitive_14047C870(const char*, const char*);
extern "C" int PrecacheModel_140CFDCC0(const char*);

static FORCEINLINE const char* Intern(const char* name)
{
    const char* text = *name ? Intern_14047BDA0(g_StringPool_1657893A8, name) : nullptr;
    return text && *text ? text : nullptr;
}

static FORCEINLINE void DefaultExtension(char* path, size_t size)
{
    size_t length = strlen(path);
    // Sprite paths must contain at least one character.
    const char* end = path + length - 1;
    while (*end != '\\' && *end != '/' && end > path)
    {
        if (*end == '.')
            return;
        --end;
    }
    size_t count = size - length - 1;
    if (length + 4 < size)
        count = 4;
    _addcarry_u64(0, count, 0, &count);
    if (count)
        Append_1411C1A80(path, ".vmt", count)[size - 1] = 0;
}
}

// @decomp va=0x140d40b60 symbol=PrecacheBeam_140D40B60 status=cleaned name=CEnvBeam::Precache subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrecacheBeam_140D40B60(Beam* self)
{
    g_propPhysics_14D4ECBB0 = Intern(g_physicsName_1413AC130);
    const char* sprite = self->sprite;
    if (!sprite)
        return Error_1408DDB70("Trying to precache an env_beam entity that has no sprite name set\n");
    if (!FindInsensitive_14047C870(sprite, ".vmt"))
    {
        char path[512];
        CopyText(path, sprite, sizeof(path));
        StripExtension(path, path, sizeof(path));
        DefaultExtension(path, sizeof(path));
        self->sprite = sprite = Intern(path);
    }
    self->spriteIndex = PrecacheModel_140CFDCC0(sprite ? sprite : "");
}
} // namespace src_m17

// --- Merged from zqnt_cancel.cpp ---
namespace src_m18 {
namespace
{
struct Entity
{
    byte pad[0x78];
    const char* className;
    byte gap[0x238 - 0x80];
    const char* name;
};
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
extern "C" Entry g_entries_14241F1A8[];

struct Parameter
{
    int type;
    byte pad[12];
    int handle;
    int flags;
};
struct Event
{
    int kind;
    float time;
    const char* target;
    const char* input;
    int activator;
    unsigned caller;
    int output;
    int targetHandle;
    int scriptType;
    byte pad[12];
    Parameter argument;
    Parameter extra;
    Event* next;
    Event* prev;
};
static_assert(sizeof(Event) == 120, "Event size");
struct Pool
{
    int size, capacity, growth, count, peak;
    u16 alignment, blocks;
    void* reserved;
    Event* first;
};
struct Globals { byte pad[16]; float time; };
extern "C" Pool g_Pool_1423A32F0;
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Event g_Head_1423A55F0;
extern "C" void GrowPool_1404795B0(Pool*);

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


extern "C" void Destroy_140CCF4C0(Event*);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_entries_14241F1A8[u16(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
static FORCEINLINE const char* Text(const char* value)
{
    if (!value)
        return "";
    return value;
}
}

// @decomp va=0x140d0e990 symbol=CancelEvents_140D0E990 status=cleaned name=CancelEvents::CancelEvents subsys=server_and_world
extern "C" DECOMP_NOINLINE void CancelEvents_140D0E990(void* context, Entity* caller)
{
    _addcarry_u64(0, 0, reinterpret_cast<u64>(caller), reinterpret_cast<u64*>(&caller));
    if (!caller)
        return;
    Event* event = g_Head_1423A55F0.next;
    while (event)
    {
        bool remove = false;
        if (Resolve(event->caller) == caller &&
            !Compare_140466D30(Text(Resolve(event->caller)->name), Text(caller->name)) &&
            !Compare_140466D30(Text(Resolve(event->caller)->className), Text(caller->className)))
            remove = true;
        Event* current = event;
        event = event->next;
        if (remove)
        {
            current->prev->next = current->next;
            if (current->next)
                current->next->prev = current->prev;
            Destroy_140CCF4C0(current);
            --g_Pool_1423A32F0.count;
            *reinterpret_cast<Event**>(current) = g_Pool_1423A32F0.first;
            g_Pool_1423A32F0.first = current;
        }
    }
}
} // namespace src_m18

// --- Merged from zqnt_heliinit.cpp ---
namespace src_m19 {
extern "C" {
extern byte table_1414DA970, table_1415982D0, table_141590F38;
extern byte table_141596F08, table_141599368;
extern byte table_1415993E0, table_14159ADB8, table_141595950, table_1415930F8;
extern byte table_14151BD98, table_141524BD8, table_141523090;
extern float origin_167215060[3];
void Construct_140EB7120(byte*);
}

namespace
{
template<class T>
__forceinline T& Field(byte* p, int offset)
{
    return *reinterpret_cast<T*>(p + offset);
}

__forceinline void InitVector(byte* p)
{
    Field<float>(p, 0) = origin_167215060[0];
    Field<float>(p, 4) = origin_167215060[1];
    Field<float>(p, 8) = origin_167215060[2];
}

__forceinline void InitList(byte* p)
{
    Field<int>(p, 8) = 0;
    Field<volatile int>(p, 0x18) = -1;
    Field<int>(p, 0x1c) = 0;
    Field<void* volatile>(p, 0) = &table_1414DA970;
}

__forceinline void InitBehavior(byte* p, void* methods, void* secondary, int id)
{
    Field<void*>(p, 8) = nullptr;
    Field<void*>(p, 0x18) = nullptr;
    Field<void*>(p, 0x20) = nullptr;
    Field<void*>(p, 0x28) = nullptr;
    Field<int>(p, 0x30) = 0;
    Field<void* volatile>(p, 0) = methods;
    Field<void* volatile>(p, 0x10) = secondary;
    Field<void*>(p, 0x40) = nullptr;
    p[0x48] = 0;
    Field<int>(p, 0x4c) = id;
}

DECOMP_NOINLINE static byte* InitFirst_140EDFC40(byte* p)
{
    InitBehavior(p, &table_1415982D0, &table_141590F38, 1);
    Field<int>(p, 0x5c) = -1;
    InitList(p + 0xc0);
    InitVector(p + 0x50);
    Field<int>(p, 0x5c) = -1;
    Field<float>(p, 0xa4) = 1024;
    Field<float>(p, 0xa8) = 1024;
    Field<float>(p, 0xac) = 0;
    Field<float>(p, 0xa0) = 400;
    Field<void*>(p, 0x98) = nullptr;
    return p;
}

__forceinline void InitRange(byte* p, float low, float high)
{
    Field<float>(p, 0) = -1;
    Field<float>(p, 4) = low;
    Field<float>(p, 8) = high;
}

DECOMP_NOINLINE static byte* InitSecond_140EE1C50(byte* p)
{
    InitBehavior(p, &table_141596F08, &table_141599368, 2);
    Field<int>(p, 0x50) = -1;
    InitVector(p + 0x84);
    Field<float>(p, 0x90) = 1;
    Field<float>(p, 0x94) = 0;
    p[0x98] = 0;
    InitVector(p + 0xb0);
    Field<float>(p, 0xbc) = 1;
    Field<float>(p, 0xc0) = 0;
    p[0xc4] = 0;
    Field<float>(p, 0xcc) = -1;
    p[0xd0] = 0;
    Field<float>(p, 0xd4) = 4;
    Field<float>(p, 0xd8) = 5;
    Field<float>(p, 0xdc) = -1;
    InitRange(p + 0xe4, 0.5f, 1.5f);
    Field<float>(p, 0xf0) = -1;
    Field<float>(p, 0xf4) = 1;
    Field<void*>(p, 0xf8) = nullptr;
    InitRange(p + 0x100, 2, 4);
    InitRange(p + 0x10c, 3, 12);
    Field<void*>(p, 0x118) = nullptr;
    Field<void*>(p, 0x120) = nullptr;
    Field<int>(p, 0x128) = 0;
    Field<float>(p, 0x12c) = 32;
    Field<float>(p, 0x130) = 100;
    Field<float>(p, 0x134) = 100;
    for (int i = 0; i < 10; ++i)
        Field<int>(p, 0x54 + i * 4) = 0;
    p[0x9c] = p[0x9d] = p[0x9e] = 0;
    Field<int>(p, 0xc8) = 0;
    Field<int>(p, 0xac) = -1;
    return p;
}
}

// @decomp va=0x140d2c680 symbol=ConstructHelicopter_140D2C680 status=cleaned name=ConstructHelicopter subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* ConstructHelicopter_140D2C680(byte* p)
{
    Construct_140EB7120(p);
    Field<__int64>(p, 0x6668) = -1;
    Field<__int64>(p, 0x6670) = -1;
    InitList(p + 0x6700);
    Field<void* volatile>(p, 0) = &table_14151BD98;
    Field<void*>(p, 0x5960) = &table_141524BD8;
    Field<void*>(p, 0x5968) = &table_141523090;
    Field<int>(p, 0x6788) = -1;
    InitFirst_140EDFC40(p + 0x6790);
    InitSecond_140EE1C50(p + 0x6878);
    InitBehavior(p + 0x69b0, &table_1415993E0, &table_14159ADB8, 3);
    InitBehavior(p + 0x6a00, &table_141595950, &table_1415930F8, 4);
    InitVector(p + 0x6a50);
    InitVector(p + 0x6a5c);
    Field<float>(p, 0x6740) = 1000;
    Field<float>(p, 0x6744) = 300;
    Field<float>(p, 0x6748) = 120;
    Field<float>(p, 0x674c) = 300;
    Field<int>(p, 0x675c) = 0;
    return p;
}
} // namespace src_m19

// --- Merged from zqnt_linktarget.cpp ---
namespace src_m20 {
namespace LinkedTarget
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        unsigned serial = value >> 16;
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == serial ? entry.entity : nullptr;
    }
};
struct Entity
{
    struct Methods { void* pad[93]; bool (*CanLink)(Entity*); };
    Methods* methods;
    unsigned handle;
    char pad[0x58 - 0xc];
    short index;
    char gap[0xec0 - 0x5a];
    Handle owner;
    char gap2[0x6124 - 0xec4];
    Handle target;
    void Set(Handle& field, Entity* entity)
    {
        if (field.Get() != entity)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            if (entity)
                field.value = entity->handle;
            else
                field.value = ~0u;
        }
    }
};
}
using namespace LinkedTarget;

// @decomp va=0x140dd7410 symbol=LinkPlayerTarget status=cleaned name=LinkPlayerTarget subsys=server_and_world
extern "C" void LinkPlayerTarget(Entity* self, Entity* target)
{
    Entity* old = self->target.Get();
    if (old && old->methods->CanLink(old))
        old->Set(old->owner, nullptr);
    self->Set(self->target, target);
    if (target && target->methods->CanLink(target))
    {
        auto address = _mm_cvtsi64_si128(reinterpret_cast<size_t>(target));
        Entity* linked = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(address));
        target->Set(linked->owner, self);
    }
}
} // namespace src_m20

// --- Merged from zqnt_managedsearch.cpp ---
namespace src_m21 {
namespace ManagedArraySearch
{
using namespace ScriptBinding;
struct Handle;
struct Array { Handle* data; s64 capacity, growth; int count; };
struct Table { Array** data; s64 capacity, growth; int count; };
extern Table table_165C56A00;
struct Vector { float x, y, z; };
struct Entry { u8* entity; unsigned serial; u8 pad[36]; };
extern Entry slots_14241F1A8[];
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void Push_141065150(VM*, Value);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" const Vector* Origin_140B38600(u8*);

static FORCEINLINE void Integer(const Value& arg, int& result)
{
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000004 ? static_cast<int>(arg.number) : arg.integer;
}

struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    u8* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = slots_14241F1A8[index()];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};
}
using namespace ManagedArraySearch;

// @decomp va=0x140e478e0 symbol=GetScriptManagedEntArrayWithinCenter_140E478E0 status=cleaned name=GetScriptManagedEntArrayWithinCenter subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetScriptManagedEntArrayWithinCenter_140E478E0(VM* vm)
{
    int team = -1, id = -1;
    Integer(vm->args[1], id);
    if (id <= 0 || id >= table_165C56A00.count)
    {
        Error_1408DDB70("GetScriptManagedEntArrayWithinCenter: Invalid array %d\n", id);
        return 0;
    }
    if (!table_165C56A00.data[id])
    {
        Error_1408DDB70("GetScriptManagedEntArrayWithinCenter: array %d does not exist", id);
        return 0;
    }

    Integer(vm->args[2], team);
    auto& point = vm->args[3];
    const Vector* center = point.type == 0x40000 ? reinterpret_cast<const Vector*>(reinterpret_cast<const byte*>(&point) + 4) : nullptr;
    auto& distance = vm->args[4];
    // The script caller must provide a numeric radius. There is no fallback value.
    float radius;
    if (distance.type & 0x04000000)
        radius = distance.type == 0x05000002 ? float(distance.integer) : distance.number;
    float squared = radius * radius;
    NewArray_141062040(vm, 0);
    Array* array = table_165C56A00.data[id];
    bool cleanup = false;
    int count = array->count;
    for (int i = 0; i < count; ++i)
    {
        u8* entity = array->data[i].get();
        if (!entity || entity[0x230] & 1)
        {
            cleanup = true;
            continue;
        }
        if (s64(team) != -1 && team == *reinterpret_cast<int*>(entity + 0x594))
            continue;
        if (radius > 0)
        {
            auto origin = Origin_140B38600(entity);
            float x = origin->x - center->x;
            float y = origin->y - center->y;
            float z = origin->z - center->z;
            if (x*x + y*y + z*z > squared)
                continue;
        }
        Push_141065150(vm, *GetInstance_140B5EB70(entity));
        Append_1410621F0(vm, -2);
    }
    if (!cleanup)
        return 1;

    for (int i = count - 1; i >= 0; --i)
    {
        u8* entity = array->data[i].get();
        if ((!entity || entity[0x230] & 1) && array->count > 0)
        {
            if (i != array->count - 1)
                array->data[i] = array->data[array->count - 1];
            --array->count;
        }
    }
    return 1;
}
} // namespace src_m21

// --- Merged from zqnt_persistserver.cpp ---
namespace src_m22 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
using namespace ScriptNumeric;
struct Context { byte pad[0x34]; int singlePlayer; };
struct ConVar { byte pad[0x6c]; int value; };
struct Globals { byte pad[0x3c]; int mode; };
extern "C"
{
    extern ConVar* Disallowed_142320238;
    extern Globals* Globals_14D4EC368;
    extern Object* Engine_14D4EC388;
    extern const Value Null_142348B20;
    Context* Current_140C44B60();
    void Warn_1408DDB70(const char*, ...);
    bool Read_141061510(VM*, int, u32, Value**);
    void Bool_141061CD0(VM*, bool);
    void Integer_141061C70(VM*, int);
    void Float_141061DA0(VM*, float);
    void Text_141061A50(VM*, const char*, int);
}
}

// @decomp va=0x140c60b70 symbol=GetPersistentVar_140C60B70 status=cleaned name=GetPersistentVar subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetPersistentVar_140C60B70(VM* vm, void* key, void*, int client)
{
    if (Disallowed_142320238->value && Globals_14D4EC368->mode == 3 && Current_140C44B60()->singlePlayer > 0)
    {
        Warn_1408DDB70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!Call<0x5c0, bool>(Engine_14D4EC388, client))
    {
        Warn_1408DDB70("Persistent data not available.\n");
        return -1;
    }
    Value* slot = nullptr;
    const char* name = nullptr;
    if (Read_141061510(vm, 2, 0x8000010, &slot))
        name = slot->stringObject + 0x40;
    // The VM must supply a string in slot 2. The reader reports a type error otherwise.
    if (!*name)
    {
        Warn_1408DDB70("Invalid persistent var name \"\".\n");
        return -1;
    }
    if (!Call<0x5c8, bool>(Engine_14D4EC388, client, name, &key))
    {
        Warn_1408DDB70("Invalid persistent var name \"%s\".\n", name);
        return -1;
    }
    switch (Call<0x5d0, int>(Engine_14D4EC388, client, key))
    {
    case 0:
        Bool_141061CD0(vm, Call<0x5d8, bool>(Engine_14D4EC388, client, key));
        return 1;
    case 1:
        Integer_141061C70(vm, Call<0x5e0, int>(Engine_14D4EC388, client, key));
        return 1;
    case 2:
        Float_141061DA0(vm, Call<0x5e8, float>(Engine_14D4EC388, client, key));
        return 1;
    case 3:
        Text_141061A50(vm, Call<0x5f0, const char*>(Engine_14D4EC388, client, key), -1);
        return 1;
    case 4:
    {
        const char* text = Call<0x5f8, const char*>(Engine_14D4EC388, client, key);
        if (*text)
            Text_141061A50(vm, text, -1);
        else
        {
            u32 index = vm->top++;
            u64 ptr;
            _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &ptr);
            Value* output = reinterpret_cast<Value*>(ptr);
            if (Null_142348B20.type & 0x08000000)
                ++Null_142348B20.object->refs;
            ReplaceSlot(*output, Null_142348B20);
        }
        return 1;
    }
    case 5:
        Warn_1408DDB70("Specified var is a struct.");
    }
    return -1;
}
} // namespace src_m22

// --- Merged from zqnt_plbounds.cpp ---
namespace src_m23 {
namespace PlayerBounds
{
struct Vector { float x, y, z; };
struct Bounds { Vector mins, maxs; };
struct Player
{
    char pad[0x230];
    unsigned eflags, flags;
    char gap[0x450 - 0x238];
    Vector origin;
    char gap2[0x5f08 - 0x45c];
    char* data;
    char gap3[0x6280 - 0x5f10];
    int mode;
    char gap4[0x65fc - 0x6284];
    Bounds standing, crouching;
};
struct Query
{
    void* methods;
    Player* player;
    Vector origin;
    float range;
};
struct Box { __m128 mins[3], maxs[3]; };
extern unsigned g_Base_1423864AC, g_Mins_142387D60, g_Maxs_142387E38;
extern char g_QueryMethods_14153EF00, g_World_14C01BB10;
extern void Update_140CD7F10(Player*);
extern void CalcPosition_140D00790(Player*);
extern void Enumerate_1402F0FD0(void*, int, const Box*, bool, Query*);
inline const Vector& Mins(Player* p)
{
    if (p->mode != 0 && p->mode != 5)
        return *reinterpret_cast<Vector*>(p->data + g_Base_1423864AC + g_Mins_142387D60);
    if (static_cast<unsigned char>(p->flags >> 1) & 1)
        return p->crouching.mins;
    return p->standing.mins;
}
inline const Vector& Maxs(Player* p)
{
    if (p->mode != 0 && p->mode != 5)
        return *reinterpret_cast<Vector*>(p->data + g_Base_1423864AC + g_Maxs_142387E38);
    if (static_cast<unsigned char>(p->flags >> 1) & 1)
        return p->crouching.maxs;
    return p->standing.maxs;
}
}
using namespace PlayerBounds;

// @decomp va=0x140dd5070 symbol=QueryPlayerBounds status=cleaned name=CPlayer::vfunc_384 subsys=server_and_world
extern "C" void QueryPlayerBounds(Player* self)
{
    Update_140CD7F10(self);
    if (static_cast<unsigned char>(self->eflags >> 11) & 1)
        CalcPosition_140D00790(self);
    Query query = { &g_QueryMethods_14153EF00, self, self->origin, 3000.0f };
    const Vector& lo = Mins(self);
    Vector mins = { self->origin.x + lo.x, self->origin.y + lo.y, self->origin.z + lo.z };
    const Vector& hi = Maxs(self);
    Vector maxs = { self->origin.x + hi.x, self->origin.y + hi.y, self->origin.z + hi.z };
    int mask = _mm_cvtsi128_si32(_mm_cvtsi32_si128(1));
    Box box = {
        { _mm_set1_ps(mins.x), _mm_set1_ps(mins.y), _mm_set1_ps(mins.z) },
        { _mm_set1_ps(maxs.x), _mm_set1_ps(maxs.y), _mm_set1_ps(maxs.z) }
    };

    Enumerate_1402F0FD0(&g_World_14C01BB10, mask, &box, false, &query);
}
} // namespace src_m23
