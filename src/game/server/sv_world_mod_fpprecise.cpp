// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "mathlib/vector.h"
#include <cstring>
#include <new>
#include <xmmintrin.h>
#include <string.h>
#include <math.h>
#include "vscript/script_instance.h"
#include <float.h>

// --- Merged from fs4_physics_prop_damage.cpp ---
namespace src_m0 {
// CPhysicsProp::vfunc_176: updates sleep state, fires sleep/damage outputs, wakes physics, and updates collision flags.

namespace PhysicsPropUpdate
{
struct Globals
{
    u8 pad0[0x10];
    float curtime;
    u8 pad14[0x64];
    short* entityFlags;
};

struct ConVarRef
{
    u8 pad[0x6c];
    int value;
};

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

    Variant() = default;

    void Assign(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};

extern "C"
{
    extern Globals* g_globals_14D4EC368;
    extern ConVarRef* g_cvar_1427BC988;

    void BaseVFunc176_140B5D260(u8* self, void* arg);
    void FireOutput_140D0D140(u8* output, const Variant& val, u8* activator, u8* caller, float delay);
    bool CheckPropState_140CF95F0(u8* self);
    void UpdatePhysicsProp_140B5E8C0(u8* self, int flag);
}

static FORCEINLINE void NetworkStateChanged(u8* self)
{
    int index = *reinterpret_cast<u16*>(self + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(g_globals_14D4EC368->entityFlags + short(index) + 32, 0x200);
}

static FORCEINLINE void NetworkStateChanged(u8* self, Globals* globals)
{
    int index = *reinterpret_cast<u16*>(self + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(globals->entityFlags + short(index) + 32, 0x200);
}

template<typename T>
static FORCEINLINE void SetNetField(u8* self, size_t offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
    {
        NetworkStateChanged(self);
        field = value;
    }
}
}
using namespace PhysicsPropUpdate;

// @decomp va=0x140dff340 symbol=PhysicsProp_VFunc176_140DFF340 status=cleaned name=CPhysicsProp::vfunc_176 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PhysicsProp_VFunc176_140DFF340(u8* self, void* arg)
{
    BaseVFunc176_140B5D260(self, arg);

    using IsAwakeFn = bool (*)(void*);
    bool sleeping = !(*reinterpret_cast<IsAwakeFn**>(arg))[2](arg);
    SetNetField<u8>(self, 0x1424, sleeping);

    void* physObj = *reinterpret_cast<void**>(self + 0x3b8);
    NetworkStateChanged(self);

    Variant values[2], arguments[2];
    if ((self[0x5b4] & 1) && self[0x1424])
    {
        Variant& value = values[0];
        value.integer = 0;
        value.handle = ~0u;
        value.type = 0;
        arguments[0].Assign(value);
        FireOutput_140D0D140(self + 0x1320, arguments[0], self, self, 0.0f);

        SetNetField<u32>(self, 0x5b4, *reinterpret_cast<u32*>(self + 0x5b4) & ~1u);

        if (physObj)
        {
            using CheckPhysFn = bool (*)(void*);
            if ((*reinterpret_cast<CheckPhysFn**>(physObj))[7](physObj))
                self[0x1418] = 1;
        }
    }

    Globals* globals = g_globals_14D4EC368;
    u8 recentlyMoved = (globals->curtime - *reinterpret_cast<float*>(self + 0x1420) < 0.5f) && self[0x1424] != 0;
    if (self[0x1426] != recentlyMoved)
    {
        NetworkStateChanged(self, globals);
        self[0x1426] = recentlyMoved;
    }

    if (self[0x1410] && !self[0x1424])
        self[0x1410] = 0;

    if (!CheckPropState_140CF95F0(self))
    {
        Variant& value = values[1];
        value.integer = 0;
        value.handle = ~0u;
        value.type = 0;
        arguments[1].Assign(value);
        FireOutput_140D0D140(self + 0x13c0, arguments[1], self, self, 0.0f);
    }

    using CheckPhysFn = bool (*)(void*);
    if (!(self[0x1424] && physObj && (*reinterpret_cast<CheckPhysFn**>(physObj))[7](physObj)))
    {
        if (self[0x1418] && (self[0x5b6] & 1))
        {
            if (g_globals_14D4EC368->curtime < *reinterpret_cast<float*>(self + 0x141c))
                goto after_wake;
            void* obj = *reinterpret_cast<void**>(self + 0x3b8);
            *reinterpret_cast<float*>(self + 0x141c) = g_globals_14D4EC368->curtime + 0.5f;
            using SetPhysFn = void (*)(void*, int);
            (*reinterpret_cast<SetPhysFn**>(obj))[12](obj, 0);
        }
    }
after_wake:

    if (g_cvar_1427BC988->value == 0)
        return;

    if (u8(*reinterpret_cast<u32*>(self + 0x5b4) >> 2) & 1)
        return;

    if (self[0x1424])
    {
        SetNetField<u32>(self, 0x3a4, 0x11);
    }
    else
    {
        if (*reinterpret_cast<int*>(self + 0x1278) == 2)
            UpdatePhysicsProp_140B5E8C0(self, 1);
        else
            UpdatePhysicsProp_140B5E8C0(self, 0);
    }
}
} // namespace src_m0

// --- Merged from sr15_weaponx_update_sound_band.cpp ---
namespace src_m1 {
// Weapon sound band state update and loop transition helper.

extern "C" void sub_140C79FD0(void* weapon, u16 sndId);
extern "C" bool sub_140FFAFB0(void* weapon);
extern "C" bool sub_140FFD790(void* weapon);
extern "C" void sub_141010310(void* weapon, const char* snd1, const char* snd2, bool flag);
extern "C" void sub_141010570(void* weapon, const char* snd1, const char* snd2);
extern "C" bool sub_14101C430(void* weapon);
extern "C" bool sub_14101E070(void* weapon);

struct CEntInfo
{
    u8* m_pEntity;
    u32 m_SerialNumber;
    u8 pad0C[0x24];
};

struct CGlobalVarsBase
{
    u8 pad0[0x10];
    float curtime;      // +0x10 (16)
    u8 pad14[0x14];
    float frameTime;    // +0x28 (40)
};

struct SoundNode
{
    u8 pad0[0x08];
    SoundNode* next;    // +0x08
    u8 pad10[0x08];
    u8* ent;            // +0x18 (24)
};

extern "C" char g_Global_141324120[];
extern "C" CEntInfo g_Global_14241F1A8[];
extern "C" CGlobalVarsBase* g_Global_14D4EC368;
extern "C" SoundNode* g_Global_14D4ED1C0;
extern "C" float g_Global_14D4ED1E8;
extern "C" float g_Global_169582EE8;
extern "C" u8 g_Global_169582EEC;

// @decomp va=0x141010750 symbol=Func_141010750 status=cleaned name=sub_141010750 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_141010750(u8* weapon)
{
    if (sub_140FFD790(weapon))
        return;

    float tolerance = 0.0f;
    float speedF;
    if (g_Global_169582EEC)
    {
        speedF = g_Global_169582EE8;
    }
    else
    {
        speedF = g_Global_14D4ED1E8;
        if (speedF == 0.0f)
            speedF = g_Global_14D4EC368->curtime;
    }
    double speed = speedF;

    u32 ownerHandle = *reinterpret_cast<u32*>(weapon + 4592);
    u8* owner;
    if (ownerHandle == 0xFFFFFFFFu)
    {
        owner = nullptr;
    }
    else
    {
        CEntInfo* s = &g_Global_14241F1A8[static_cast<u16>(ownerHandle)];
        if (s->m_SerialNumber != static_cast<u16>(ownerHandle >> 16))
        {
            owner = nullptr;
        }
        else
        {
            owner = s->m_pEntity;
            if (owner && !owner[1177])
            {
                float t = g_Global_14D4EC368->frameTime;
                if (t >= *reinterpret_cast<float*>(owner + 5556) && *reinterpret_cast<float*>(owner + 5560) >= t)
                {
                    if (weapon[10600])
                    {
                        if (weapon[10601])
                            sub_140C79FD0(weapon, 0x229u);
                        else
                            sub_140C79FD0(weapon, 0x22Fu);
                    }
                    return;
                }
            }
        }
    }

    if (sub_140FFAFB0(weapon))
    {
        for (SoundNode* node = g_Global_14D4ED1C0; node; node = node->next)
            node->ent = owner;
    }

    if (sub_14101C430(weapon))
        tolerance = 0.1f;

    bool inBand = (speed >= *reinterpret_cast<float*>(weapon + 10604))
               && ((tolerance + *reinterpret_cast<float*>(weapon + 10608)) >= speed);

    bool suppress = false;
    if (weapon[10601])
    {
        int actId = *reinterpret_cast<int*>(weapon + 4636);
        if (actId == 240 || static_cast<u32>(actId - 484) <= 8 || static_cast<u32>(actId - 593) <= 7)
            suppress = true;
    }
    else if (owner)
    {
        typedef bool (*IsPlayerFn)(void*);
        if ((*reinterpret_cast<IsPlayerFn**>(owner))[744 / 8](owner) && !*reinterpret_cast<int*>(weapon + 6164))
        {
            int mask = (*reinterpret_cast<int*>(weapon + 10544) == 1) ? 196608 : 1;
            if ((mask & *reinterpret_cast<int*>(owner + 24796)) != 0 && *reinterpret_cast<int*>(weapon + 4660) == 9)
                if (sub_14101E070(weapon))
                    suppress = true;
        }
    }

    if (inBand)
    {
        const char* snd1 = g_Global_141324120;
        bool switched = false;
        const char* snd1Arg = g_Global_141324120;
        const char* snd2 = g_Global_141324120;
        const char* snd2Arg = g_Global_141324120;

        if (weapon[10599])
        {
            if (*reinterpret_cast<int*>(weapon + 10616) != *reinterpret_cast<int*>(weapon + 10612))
            {
                weapon[10599] = 0;
                sub_140C79FD0(weapon, 0x22Cu);
                const char* wasSound = *reinterpret_cast<const char**>(weapon + 8344);
                if (*wasSound)
                {
                    bool netOpt = sub_140FFD790(weapon);
                    sub_141010310(weapon, wasSound, g_Global_141324120, !netOpt);
                }
            }
        }

        if (!weapon[10599])
        {
            snd1 = *reinterpret_cast<const char**>(weapon + 8328);
            snd2 = *reinterpret_cast<const char**>(weapon + 8336);
            *reinterpret_cast<int*>(weapon + 10616) = *reinterpret_cast<int*>(weapon + 10612);
            weapon[10599] = 1;
            switched = true;
        }

        bool needPlay = switched;
        if (!weapon[10600])
        {
            weapon[10600] = 1;
            typedef bool (*IsPlayerFn)(void*);
            bool notPlayer = !owner || !(*reinterpret_cast<IsPlayerFn**>(owner))[744 / 8](owner);
            weapon[10601] = notPlayer;
            if (notPlayer)
            {
                snd1Arg = *reinterpret_cast<const char**>(weapon + 8304);
                snd2Arg = *reinterpret_cast<const char**>(weapon + 8312);
            }
            else
            {
                snd1Arg = *reinterpret_cast<const char**>(weapon + 8352);
                snd2Arg = *reinterpret_cast<const char**>(weapon + 8360);
            }
            needPlay = true;
        }
        if (needPlay)
        {
            sub_141010570(weapon, snd1, snd1Arg);
            sub_141010570(weapon, snd2, snd2Arg);
        }
    }
    else if (speed > (tolerance + *reinterpret_cast<float*>(weapon + 10608))
        && (*reinterpret_cast<int*>(weapon + 5468) <= 0 || *reinterpret_cast<int*>(weapon + 5472) < 1)
        && !suppress)
    {
        bool stopped = false;
        const char* snd = g_Global_141324120;
        const char* arg = g_Global_141324120;
        if (weapon[10599])
        {
            weapon[10599] = 0;
            sub_140C79FD0(weapon, 0x22Cu);
            snd = *reinterpret_cast<const char**>(weapon + 8344);
            stopped = true;
        }
        bool play = stopped;
        if (weapon[10600])
        {
            u16 sndId = (!weapon[10601]) ? 559 : 553;
            weapon[10600] = 0;
            sub_140C79FD0(weapon, sndId);
            if (weapon[10601])
                arg = *reinterpret_cast<const char**>(weapon + 8320);
            else
                arg = *reinterpret_cast<const char**>(weapon + 8368);
            play = true;
        }
        if (play)
            sub_141010570(weapon, snd, arg);
    }

    for (SoundNode* node = g_Global_14D4ED1C0; node; node = node->next)
        node->ent = nullptr;
}
} // namespace src_m1

// --- Merged from sr1_func_movelinear_draw_debug_overlays.cpp ---
namespace src_m2 {
// CFuncMoveLinear::DrawDebugTextOverlays implementation.

extern "C" void sub_14047CBE0(char* buf, int maxLen, const char* fmt, ...);
extern "C" void sub_140CE53E0(void* ent, int line, const char* text, float duration, int r, int g, int b, int a);
extern "C" int sub_140CE5C70(void* ent);

struct CFuncMoveLinear_Debug
{
    u8 _pad0[0x554];
    Vector m_vecLocalOrigin; // 0x554
    u8 _pad560[0x80];
    u32 m_debugOverlays;     // 0x5E0
    u8 _pad5E4[0x53C];
    Vector m_vecPos1;        // 0xB20
    Vector m_vecPos2;        // 0xB2C
    u8 _padB38[0x2C];
    Vector m_vecTarget;      // 0xB64
};

// @decomp va=0x140d539d0 symbol=CFuncMoveLinear_DrawDebugTextOverlays status=cleaned name=CFuncMoveLinear::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE int CFuncMoveLinear_DrawDebugTextOverlays(CFuncMoveLinear_Debug* self)
{
    int line = sub_140CE5C70(self);
    if (self->m_debugOverlays & 1)
    {
        char buffer[512];
        float dx = self->m_vecPos1.x - self->m_vecPos2.x;
        float dy = self->m_vecPos1.y - self->m_vecPos2.y;
        float dz = self->m_vecPos1.z - self->m_vecPos2.z;
        float totalDist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((dy * dy) + (dx * dx) + (dz * dz))));

        float cdx = self->m_vecPos1.x - self->m_vecLocalOrigin.x;
        float cdy = self->m_vecPos1.y - self->m_vecLocalOrigin.y;
        float cdz = self->m_vecPos1.z - self->m_vecLocalOrigin.z;
        float curDist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((cdy * cdy) + (cdx * cdx) + (cdz * cdz))));
        sub_14047CBE0(buffer, 512, "Current Pos: %3.3f", curDist / totalDist);
        sub_140CE53E0(self, line, buffer, 0.0f, 255, 255, 255, 255);
        ++line;

        float tdx = self->m_vecPos1.x - self->m_vecTarget.x;
        float tdy = self->m_vecPos1.y - self->m_vecTarget.y;
        float tdz = self->m_vecPos1.z - self->m_vecTarget.z;
        float tgtDist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((tdy * tdy) + (tdx * tdx) + (tdz * tdz))));
        sub_14047CBE0(buffer, 512, "Target Pos: %3.3f", tgtDist / totalDist);
        sub_140CE53E0(self, line, buffer, 0.0f, 255, 255, 255, 255);
        ++line;
    }
    return line;
}
} // namespace src_m2

// --- Merged from zq2s_helicopter_death.cpp ---
namespace src_m3 {
namespace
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
        std::memcpy(&position, &rhs.position, sizeof(position));
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);

struct Damage { byte pad[0x2c]; unsigned attacker; };
struct Vector { float x, y, z; };
struct Entity
{
    struct Methods
    {
        void* pad[0x6f8 / 8];
        void (*Changed)(Entity*, void*);
        void* pad2[(0x7a0 - 0x700) / 8 + 3];
        void (*HealthChanged)(Entity*, int*);
        void* slots[(0x7e8 - 0x7c0) / 8];
        void (*LifeChanged)(Entity*, byte*);
    } *methods;
    unsigned handle;
    byte pad[0x38 - 12];
    void (*think)(Entity*);
    byte gap[0x18];
    short index;
    byte pad2[0x68 - 0x5a];
    const char* model;
    byte gap2[0xdd - 0x70];
    byte renderMode;
    byte gap3[0x230 - 0xde];
    unsigned eflags, flags;
    byte pad3[0x310 - 0x238];
    unsigned parent;
    byte gapParent[0x328 - 0x314];
    byte collision[0x3c4 - 0x328];
    unsigned ground;
    byte pad4[0x3dc - 0x3c8];
    Vector velocity;
    byte pad5[0x488 - 0x3e8];
    int maxHealth;
    int health;
    void* touch;
    byte pad6;
    byte life;
    byte gap6[0x4a4 - 0x49a];
    byte takeDamage;
    byte pad7[3];
    int invulnerable;
    byte pad7b[0x4f0 - 0x4ac];
    Output death;
    byte gap7[0x5b4 - 0x518];
    unsigned spawnFlags;
    float gravity;
};
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
struct Changes { byte pad[0x40]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float time; byte gap[0x64]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern "C" void SetMovement_140CFA4A0(Entity*, int, int);
extern "C" void NotifyDeath_140BB4BC0(Entity*, Entity*, const Damage*);
extern "C" void RemoveEffect_140B59DB0(Entity*, int);
extern "C" void DyingThink_140E0FF80(Entity*);
extern "C" void BaseKilled_140CD6CF0(Entity*, const Damage*);
struct Gravity { byte pad[0x68]; float value; };
extern "C" Gravity* g_gravity_14231ED78;

static FORCEINLINE Entity* Resolve(const unsigned& handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535u : handle & 65535u];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}
template<class T>
static FORCEINLINE void Set(Entity* self, T& field, T value)
{
    if (field != value)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
        field = value;
    }
}
}

// @decomp va=0x140d2f2b0 symbol=HelicopterKilled_140D2F2B0 status=cleaned name=CBaseHelicopter::Event_Killed subsys=server_and_world
extern "C" DECOMP_NOINLINE void HelicopterKilled_140D2F2B0(Entity* __restrict self, const Damage* info)
{
    NotifyDeath_140BB4BC0(self, self, info);
    if (self->life != 2)
    {
        self->methods->LifeChanged(self, &self->life);
        self->life = 2;
    }
    if (!Resolve(self->parent))
        SetMovement_140CFA4A0(self, 5, 0);
    float gravity = g_gravity_14231ED78->value;
    self->gravity = gravity > 0.0f ? 240.0f / gravity : 0.0f;
    self->think = DyingThink_140E0FF80;
    SetNextThink_140B5CEC0(self, g_server_14D4EC368->time + 0.1f, nullptr);
    RemoveEffect_140B59DB0(self, 32);
    if (self->health)
    {
        self->methods->HealthChanged(self, &self->health);
        self->health = 0;
    }
    Set(self, self->takeDamage, byte(0));
    unsigned flags = self->flags & ~0x800;
    if (self->flags != flags)
    {
        self->methods->Changed(self, &self->flags);
        self->flags = flags;
    }

    const u32 handle = info->attacker;
    Entity* attacker;
    if (handle != ~0u)
    {
        u64 slot = u16(handle);
        u64 offset = slot * (sizeof(Entry) / 8);
        auto* entries = reinterpret_cast<u64*>(g_Entries_14241F1A8);
        if (*reinterpret_cast<const u32*>(&entries[offset + 1]) == (handle >> 16))
            attacker = reinterpret_cast<const Entry*>(&entries[offset])->entity;
        else
            attacker = nullptr;
    }
    else
        attacker = nullptr;
    Variant value;
    Fire_140D0D140(&self->death, value, attacker, self, 0.0f);
    BaseKilled_140CD6CF0(self, info);
}
} // namespace src_m3

// --- Merged from zq2s_player_angles.cpp ---
namespace src_m4 {
namespace PlayerAngles
{
struct Angles { float pitch, yaw, roll; };
struct Message { u8 header[9]; char text[0x10f]; };
extern "C" Message* StudioLog_CtorFormat(Message*, const char*, ...);
extern "C" void Miles_SetScriptError_141057610(void*, const char*);
extern "C" void* g_vm_14D4EA680;
struct Layer { char pad[0x12c]; int sequence; char gap[0x1c0 - 0x130]; };
struct Layers { Layer items[12]; s64 count; };
struct Controller { char pad[0x7b60]; int mode; };
struct Animation
{
    char pad[12];
    Angles angles;
    char gap[0x70 - 0x18];
    float current;
    char gap2[8];
    float previous;
    char gap3[0x1c0 - 0x80];
    Controller* controller;
};
struct Player
{
    char pad[0x230];
    unsigned flags;
    char gap[0x45c - 0x234];
    Angles angles;
    char gap2[0xce8 - 0x468];
    Layers* layers;
    char gap3[0x7238 - 0xcf0];
    Animation* state;
};
extern __declspec(noalias) void Teleport_140CFD140(Player*, void*, Angles*, void*, bool, bool, bool, bool);
extern "C" void ResetEntityHeight(Player*);
extern void Calculate_140D00790(Player*);
extern __declspec(noalias) void EyeAngles_140BE0A20(Player*, Angles*);
extern __declspec(noalias) void SetAngles_140D018F0(Player*, const Angles&);
extern void Update_140DBF710(Player*);
inline const Angles& GetAngles(Player* self)
{
    if (u8(self->flags >> 11) & 1)
        Calculate_140D00790(self);
    return self->angles;
}
}
using namespace PlayerAngles;

// @decomp va=0x140db86e0 symbol=SetPlayerAngles status=cleaned name=sub_140db86e0 subsys=server_and_world
extern "C" void SetPlayerAngles(Player* self, const Angles* input)
{
    {
        Message messages[3];
        Angles angles = { input->pitch, input->yaw, input->roll };
        if (!(angles.pitch >= -360.0f && angles.pitch <= 360.0f))
        {
            Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[2], "Pitch (%f) must be between -360.0 and 360.0.\n", angles.pitch)->text);
            return;
        }
        if (!(angles.yaw >= -360.0f && angles.yaw <= 360.0f))
        {
            Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[1], "Yaw (%f) must be between -360.0f and 360.0f.\n", angles.yaw)->text);
            return;
        }
        if (!(angles.roll >= -360.0f && angles.roll <= 360.0f))
        {
            Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[0], "Roll (%f) must be between -360.0f and 360.0f.\n", angles.roll)->text);
            return;
        }
        Teleport_140CFD140(self, nullptr, &angles, nullptr, true, false, true, false);
    }
    Layers* layers = self->layers;
    if (layers)
        for (int i = 0; i < layers->count; ++i)
            layers->items[i].sequence = -9999;
    ResetEntityHeight(self);
    Animation* state = self->state;
    if (!state->controller->mode)
    {
        {
            Angles absolute = GetAngles(self);
            state->angles.roll = 0.0f;
            state->angles.yaw = absolute.yaw;
            new (&state->angles.pitch) float(0.0f);
        }
        {
            Angles eye;
            EyeAngles_140BE0A20(self, &eye);
            state->current = eye.yaw;
            state->previous = eye.yaw;
        }
        Angles result = GetAngles(self);
        Angles eye;
        EyeAngles_140BE0A20(self, &eye);
        result.yaw = eye.yaw;
        SetAngles_140D018F0(self, result);
    }
    Update_140DBF710(self);
}

// @decomp va=0x140db8910 symbol=SetPlayerAbsoluteAngles status=cleaned name=sub_140db8910 subsys=server_and_world
extern "C" void SetPlayerAbsoluteAngles(Player* self, const Angles* input)
{
    Message messages[3];
    Angles angles = { input->pitch, input->yaw, input->roll };
    if (!(angles.pitch >= -360.0f && angles.pitch <= 360.0f))
    {
        Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[2], "Pitch (%f) must be between -360.0 and 360.0.\n", angles.pitch)->text);
        return;
    }
    if (!(angles.yaw >= -360.0f && angles.yaw <= 360.0f))
    {
        Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[1], "Yaw (%f) must be between -360.0f and 360.0f.\n", angles.yaw)->text);
        return;
    }
    if (!(angles.roll >= -360.0f && angles.roll <= 360.0f))
    {
        Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[0], "Roll (%f) must be between -360.0f and 360.0f.\n", angles.roll)->text);
        return;
    }
    Teleport_140CFD140(self, nullptr, &angles, nullptr, true, false, false, false);
    Layers* layers = self->layers;
    if (layers)
        for (int i = 0; i < layers->count; ++i)
            layers->items[i].sequence = -9999;
    ResetEntityHeight(self);
    Animation* state = self->state;
    if (!state->controller->mode)
    {
        {
            Angles absolute = GetAngles(self);
            state->angles.roll = 0.0f;
            state->angles.yaw = absolute.yaw;
            new (&state->angles.pitch) float(0.0f);
        }
        {
            Angles eye;
            EyeAngles_140BE0A20(self, &eye);
            state->current = eye.yaw;
            state->previous = eye.yaw;
        }
        Angles result = GetAngles(self);
        Angles eye;
        EyeAngles_140BE0A20(self, &eye);
        result.yaw = eye.yaw;
        SetAngles_140D018F0(self, result);
    }
    Update_140DBF710(self);
    SetAngles_140D018F0(self, angles);
}
} // namespace src_m4

// --- Merged from zq2s_player_remove.cpp ---
namespace src_m5 {
namespace PlayerCleanup
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    template<class T = int>
    __forceinline Player* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? T(65535) : T(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Player
{
    char pad[0x40];
    char network[0x18];
    short index;
    char gap[0x594 - 0x5a];
    int team;
    char gap2[0x11f0 - 0x598];
    Handle owner;
    char gap3[0x6120 - 0x11f4];
    Handle vehicle;
    char gap4[0x6924 - 0x6124];
    Handle blocker;
    char gap5[0x77d4 - 0x6928];
    Handle linked[4];
    int count;
    char gap6[0x7a80 - 0x77e8];
    Handle first, second;
    char gap7[0x7b60 - 0x7a88];
    int active;
    __forceinline void Clear(Handle& handle)
    {
        if (handle.Get())
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            handle.value = ~0u;
        }
    }
};
struct Team
{
    struct Methods { void* pad[0x8e0/8]; void (*Remove)(Team*, Player*); };
    Methods* methods;
};
extern Team** g_Teams_165C56460;
extern int g_Count_165C56478;
extern void Stop_140BFDF70(Player*);
extern void Reset_140DD3F80(Player*);
extern void Remove_140E37010(void*);
extern void Exit_140E3D290(Player*);
extern void Unlink_140E3D810(Player*, Player*);
extern void Detach_140DDD200(Player*, Player*);
extern "C" void ClearInventory_140CD5400(Player*);
inline Team* GetTeam(int id)
{
    if (id >= 0 && id < g_Count_165C56478)
        return g_Teams_165C56460[(size_t)id];
    return nullptr;
}
inline void Remove(Player* entity)
{
    if (entity)
        Remove_140E37010(entity->network);
}
}
using namespace PlayerCleanup;

// @decomp va=0x140db8340 symbol=PlayerUpdateOnRemove status=cleaned name=CPlayer::vfunc_134 subsys=server_and_world
extern "C" void PlayerUpdateOnRemove(Player* self)
{
    if (self->active)
        Stop_140BFDF70(self);
    Reset_140DD3F80(self);
    if (GetTeam(self->team))
    {
        int id = self->team;
        Team* team;
        if (id < 0 || id >= g_Count_165C56478)
            team = nullptr;
        else
            team = static_cast<Team* volatile*>(g_Teams_165C56460)[(size_t)id];
        team->methods->Remove(team, self);
    }
    if (self->first.Get())
    {
        Remove(self->first.Get<unsigned>());
        Remove(self->second.Get());
        self->Clear(self->first);
        self->Clear(self->second);
    }
    if (self->blocker.Get())
        Remove(self->blocker.Get<unsigned>());
    if (Player* vehicle = self->vehicle.Get())
    {
        if (self == vehicle->owner.Get())
            Exit_140E3D290(vehicle);
        else
            Unlink_140E3D810(vehicle, self);
    }
    while (self->count > 0)
        Detach_140DDD200(self, self->linked[self->count - 1].Get());
    ClearInventory_140CD5400(self);
}
} // namespace src_m5

// --- Merged from zq2s_player_reset.cpp ---
namespace src_m6 {
namespace PlayerReset
{
struct State
{
    virtual void Changed(void* field);
    float origin[3];
    bool flags[7];
    float values[17];

};
struct Player
{
    byte pad[0x6584];
    int mode[3];
    State state;
};
extern float g_Origin_167215060[3];
extern void ResetMode_140E5B730(int*, int);
}
using namespace PlayerReset;

struct Position
{
    float xyz[3];
    FORCEINLINE void Assign(const float* origin)
    {
        float val0 = origin[0];
        if (xyz[0] != val0)
        {
            reinterpret_cast<State*>(reinterpret_cast<byte*>(this) - 8)->Changed(&xyz[0]);
            xyz[0] = val0;
        }
        float val1 = origin[1];
        if (xyz[1] != val1)
        {
            reinterpret_cast<State*>(reinterpret_cast<byte*>(this) - 8)->Changed(&xyz[1]);
            xyz[1] = val1;
        }
        float val2 = origin[2];
        if (xyz[2] != val2)
        {
            reinterpret_cast<State*>(reinterpret_cast<byte*>(this) - 8)->Changed(&xyz[2]);
            xyz[2] = val2;
        }
    }
};

// @decomp va=0x140dc4cc0 symbol=ResetPlayerState_140DC4CC0 status=cleaned name=ResetPlayerState subsys=server_and_world
extern "C" void ResetPlayerState_140DC4CC0(Player* player)
{
    reinterpret_cast<Position*>(player->state.origin)->Assign(g_Origin_167215060);
    ResetMode_140E5B730(player->mode, 0);
    if (player->state.flags[0] != false)
    {
        player->state.Changed(&player->state.flags[0]);
        player->state.flags[0] = false;
    }
    if (player->state.flags[1] != false)
    {
        player->state.Changed(&player->state.flags[1]);
        player->state.flags[1] = false;
    }
    if (player->state.flags[2] != false)
    {
        player->state.Changed(&player->state.flags[2]);
        player->state.flags[2] = false;
    }
    if (player->state.flags[3] != false)
    {
        player->state.Changed(&player->state.flags[3]);
        player->state.flags[3] = false;
    }
    if (player->state.values[0] != 0.0f)
    {
        player->state.Changed(&player->state.values[0]);
        player->state.values[0] = 0.0f;
    }
    if (player->state.values[1] != 0.0f)
    {
        player->state.Changed(&player->state.values[1]);
        player->state.values[1] = 0.0f;
    }
    if (player->state.values[2] != 0.0f)
    {
        player->state.Changed(&player->state.values[2]);
        player->state.values[2] = 0.0f;
    }
    if (player->state.values[3] != 0.0f)
    {
        player->state.Changed(&player->state.values[3]);
        player->state.values[3] = 0.0f;
    }
    if (player->state.values[4] != 0.0f)
    {
        player->state.Changed(&player->state.values[4]);
        player->state.values[4] = 0.0f;
    }
    if (player->state.values[5] != 0.0f)
    {
        player->state.Changed(&player->state.values[5]);
        player->state.values[5] = 0.0f;
    }
    if (player->state.values[6] != 0.0f)
    {
        player->state.Changed(&player->state.values[6]);
        player->state.values[6] = 0.0f;
    }
    if (player->state.values[7] != 0.0f)
    {
        player->state.Changed(&player->state.values[7]);
        player->state.values[7] = 0.0f;
    }
    if (player->state.values[8] != 0.0f)
    {
        player->state.Changed(&player->state.values[8]);
        player->state.values[8] = 0.0f;
    }
    if (player->state.values[9] != 0.0f)
    {
        player->state.Changed(&player->state.values[9]);
        player->state.values[9] = 0.0f;
    }
    if (player->state.values[10] != 0.0f)
    {
        player->state.Changed(&player->state.values[10]);
        player->state.values[10] = 0.0f;
    }
    if (player->state.values[11] != 0.0f)
    {
        player->state.Changed(&player->state.values[11]);
        player->state.values[11] = 0.0f;
    }
    if (player->state.values[12] != 0.0f)
    {
        player->state.Changed(&player->state.values[12]);
        player->state.values[12] = 0.0f;
    }
    if (player->state.values[13] != 0.0f)
    {
        player->state.Changed(&player->state.values[13]);
        player->state.values[13] = 0.0f;
    }
    if (player->state.values[14] != 0.0f)
    {
        player->state.Changed(&player->state.values[14]);
        player->state.values[14] = 0.0f;
    }
    if (player->state.values[15] != 0.0f)
    {
        player->state.Changed(&player->state.values[15]);
        player->state.values[15] = 0.0f;
    }
    if (player->state.values[16] != 0.0f)
    {
        player->state.Changed(&player->state.values[16]);
        player->state.values[16] = 0.0f;
    }
    if (player->state.flags[5] != true)
    {
        player->state.Changed(&player->state.flags[5]);
        player->state.flags[5] = true;
    }
    if (player->state.flags[6] != false)
    {
        player->state.Changed(&player->state.flags[6]);
        player->state.flags[6] = false;
    }
}
} // namespace src_m6

// --- Merged from zq2s_spotlight_create.cpp ---
namespace src_m7 {
namespace Spotlight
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
        std::memcpy(&position, &rhs.position, sizeof(position));
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Endpoint;
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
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
extern float g_Epsilon_163FEA524;
struct Entry { Endpoint* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    template<class Index = unsigned> __forceinline Endpoint* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Index index = value == ~0u ? 65535 : value & 65535;
        Entry& entry = g_Entries_14241F1A8[index];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
extern void Calculate_140D00790(Entity*);
struct Entity
{
    char pad[0x230];
    unsigned flags;
    char gap[0x450 - 0x234];
    Vector origin;
    char gap2[0xb18 - 0x45c];

    const Vector& Origin()
    {
        if (static_cast<unsigned char>(flags >> 11) & 1)
            Calculate_140D00790(this);
        return origin;
    }
};
struct Endpoint : Entity
{
    Vector direction, source;
};
struct Light : Entity
{
    char gap3[8];
    Vector destination;
    char gapEnd[0xb40 - 0xb2c];
    Handle endpoint;
    int reserved;
    float length;
    char gap4[0xb58 - 0xb4c];
    Output onOn;

};
extern void Create_140DEC220(Light*);
extern Vector* EndPosition_140DECF20(Light*, Vector*);
extern void SetOrigin_140D01340(Entity*, const Vector&);
extern void SetMoveType_140CFA4A0(Entity*, int, int);
extern void Update_140DEB900(Light*);
inline float Normalize(Vector& v)
{
    float squared = v.x * v.x + v.y * v.y + v.z * v.z;
    float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(len), _mm_set_ss(g_Epsilon_163FEA524)));
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
    return len;
}
}
using namespace Spotlight;

// @decomp va=0x140debd10 symbol=CreateSpotlight status=cleaned name=CreateSpotlight subsys=server_and_world
extern "C" void CreateSpotlight(Light* self)
{
    if (self->endpoint.Get())
        return;
    Create_140DEC220(self);
    {
        Vector result;
        self->destination.Assign(*EndPosition_140DECF20(self, &result));
    }
    SetOrigin_140D01340(self->endpoint.Get(), self->destination);
    const Vector& start = self->Origin();
    self->endpoint.Get()->source.Assign(start);
    Endpoint* target = self->endpoint.Get<int>();
    const Endpoint* base = self->endpoint.Get();
    const Vector& origin = self->endpoint.Get()->Origin();
    target->direction.x = origin.x - base->source.x;
    target->direction.y = origin.y - base->source.y;
    target->direction.z = origin.z - base->source.z;
    self->length = Normalize(self->endpoint.Get()->direction);
    SetMoveType_140CFA4A0(self->endpoint.Get(), 0, 0);
    Update_140DEB900(self);
    Variant value;
    Fire_140D0D140(&self->onOn, value, self, self, 0);
}
} // namespace src_m7

// --- Merged from zqnt_dispevents.cpp ---
namespace src_m8 {
namespace AnimationEvents
{
struct Studio { void* data; void* header; };
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Sequence { byte pad[0x18]; int count; };
struct Animating
{
    byte pad[0x80];
    float animTime;
    byte gap[0xde - 0x84];
    short model;
    byte gap2[0xb18 - 0xe0];
    float lastCycle;
    byte gap3[0xcf4 - 0xb1c];
    bool finished;
    bool unused;
    bool looping;
    byte gap4[0xfd8 - 0xcf7];
    Studio* studio;
    int sequence;
    float cycle;
    byte gap5[12];
    float playbackRate;
};
struct Event
{
    byte pad[0x10];
    float cycle;
    float time;
    const char* options;
    Animating* source;
};
struct Handler
{
    void** methods;
    template<int offset, typename T, typename... Args>
    FORCEINLINE T Call(Args... args)
    {
        return reinterpret_cast<T (*)(Handler*, Args...)>(methods[offset / 8])(this, args...);
    }
};
struct Time { byte pad[16]; float now; byte gap[28]; float frame; };
extern ModelInfo* g_Models_14D4EC360;
extern Time* g_Globals_14D4EC368;
extern bool g_UseFrameTime_169582EEC;
extern void LockStudio_140B4F170(Animating*);
extern Studio* GetStudio_140B38A40(Animating*);
extern bool HasSequences_14033D9C0(Studio*);
extern Sequence* Sequence_1401D1F80(Studio*, int);
extern float CycleRate_140B4D060(Animating*);
extern int NextEvent_140B41750(Studio*, int, Event*, float, float, int);
extern void Update_140CDF590(Handler*);

static DECOMP_NOINLINE float Interval_140B4D220(Animating* self)
{
    if (g_UseFrameTime_169582EEC)
        return g_Globals_14D4EC368->frame;
    __m128 elapsed = _mm_set_ss(g_Globals_14D4EC368->now - self->animTime);
    __m128 positive = _mm_max_ss(elapsed, _mm_setzero_ps());
    return _mm_cvtss_f32(_mm_min_ps(positive, _mm_set_ss(0.2f)));
}

static FORCEINLINE Studio* Current(Animating* self)
{
    if (!self->studio && g_Models_14D4EC360->GetModel(self->model))
        LockStudio_140B4F170(self);
    Studio* studio = self->studio;
    return studio && studio->header ? studio : nullptr;
}

// @decomp va=0x140cc5b70 symbol=DispatchAnimEvents_140CC5B70 status=cleaned name=DispatchAnimEvents subsys=server_and_world
extern "C" void DispatchAnimEvents_140CC5B70(Animating* self, Handler* target)
{
    if (self->playbackRate == 0)
        return;
    Studio* studio = GetStudio_140B38A40(self);
    if (!studio || !HasSequences_14033D9C0(studio) || !Sequence_1401D1F80(studio, self->sequence)->count)
        return;

    float playback = self->playbackRate;
    float rate = CycleRate_140B4D060(self) * playback;
    float start = self->lastCycle;
    float end = self->cycle;
    if (!self->looping && self->finished)
        end = 1.01f;
    self->lastCycle = end;
    Event event;
    int index = 0;
    do
    {
        index = NextEvent_140B41750(studio, self->sequence, &event, start, end, index);
        if (!index)
            break;
        event.source = self;
        if (rate > 0)
        {
            float cycle = event.cycle;
            if (cycle > self->cycle)
                cycle -= 1.0;
            event.time = self->animTime + (cycle - self->cycle) / rate + Interval_140B4D220(self);
        }
        target->Call<0x900, void>(&event, self->sequence);
        Handler* actor = target->Call<0x240, Handler*>();
        if (actor && !actor->Call<0x2e8, bool>())
            Update_140CDF590(actor);
    } while (Current(self) == studio);
}
}
} // namespace src_m8

// --- Merged from zqnt_helipoint.cpp ---
namespace src_m9 {
namespace HelicopterPath
{
struct Vector
{
    float x, y, z;
    Vector operator-(const Vector& v) const { return {x-v.x, y-v.y, z-v.z}; }
    float Dot(const Vector& v) const { return y*v.y + x*v.x + z*v.z; }
    float Length() const { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(Dot(*this)))); }
};
struct Waypoint
{
    Vector position;
    byte pad[0x20 - 12];
    unsigned flags;
    Waypoint* next;
};
struct Path { byte pad[0x10]; Waypoint* first; };
struct Navigator { byte pad[0x40]; Path* path; };
struct Settings { byte pad[0x1684]; float lookAhead; byte gap[0x1e10 - 0x1688]; };
struct Helicopter
{
    byte pad[0x230];
    unsigned flags;
    byte gap[0x450 - 0x234];
    Vector origin;
    byte gap2[0x5b40 - 0x45c];
    int type;
    byte gap3[0x5c28 - 0x5b44];
    Navigator* navigator;
    byte gap4[0x6650 - 0x5c30];
    Vector goal;
    byte gap5[16];
    int target;
    byte gap6[0x66a8 - 0x6670];
    bool following;
    byte gap7[0x6728 - 0x66a9];
    float progress;
    byte gap8[0x675c - 0x672c];
    float distance;
};
extern float g_Epsilon_163FEA524;
extern Settings* g_Settings_165E4B850;
extern void SetTarget_140CB12F0(Helicopter*, void*);
extern void CalcPosition_140D00790(Helicopter*);

// @decomp va=0x140d2ce10 symbol=FollowWaypoint_140D2CE10 status=cleaned name=FollowWaypoint subsys=server_and_world
extern "C" void FollowWaypoint_140D2CE10(Helicopter* self)
{
    Waypoint* first = self->navigator->path->first;
    self->target = -1;
    SetTarget_140CB12F0(self, nullptr);
    self->following = true;
    self->goal.x = first->position.x;
    self->goal.y = first->position.y;
    self->goal.z = first->position.z;
    self->progress = 0;
    self->distance = 0;

    Waypoint* point = self->navigator->path->first;
    if (!point)
        return;
    if (byte(self->flags >> 11) & 1)
        CalcPosition_140D00790(self);
    Vector dir = point->position - self->origin;
    float length = dir.Length();
    float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_Epsilon_163FEA524)));
    dir.x *= inv;
    dir.y *= inv;
    dir.z *= inv;
    float limit = g_Settings_165E4B850[self->type].lookAhead;
    while (Waypoint* next = point->next)
    {
        Vector delta = next->position - point->position;
        float along = delta.Dot(dir);
        if (along < 0)
            break;
        self->distance += along;
        if (self->distance + length > limit)
            break;
        float dist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z)));
        if (along < dist * 0.707106781187)
            break;
        point = next;
    }
    if (point->flags & 0x10)
        self->distance += limit;
}
}
} // namespace src_m9

// --- Merged from zqnt_xp.cpp ---
namespace src_m10 {
namespace
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;

static FORCEINLINE void NetworkStateChanged(u8* self)
{
    int index = *reinterpret_cast<u16*>(self + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + short(index) + 32, 0x200);
}


struct Engine
{
    struct Methods
    {
        void* pad[0x5c8 / 8];
        void (*Lookup)(Engine*, int, const char*, s64*);
        void* pad2[2];
        int (*Read)(Engine*, int, s64);
        void* pad3[6];
        void (*Write)(Engine*, int, s64, int);
    }* methods;
};
extern "C" Engine* g_Engine_14D4EC388;
extern "C" int Format_14047CBE0(char*, int, const char*, ...);

static FORCEINLINE void Lookup(int player, const char* name, s64& key)
{
    g_Engine_14D4EC388->methods->Lookup(g_Engine_14D4EC388, player, name, &key);
}

static FORCEINLINE int Read(int player, s64 key)
{
    return g_Engine_14D4EC388->methods->Read(g_Engine_14D4EC388, player, key);
}

static FORCEINLINE void Write(int player, s64 key, int value)
{
    g_Engine_14D4EC388->methods->Write(g_Engine_14D4EC388, player, key, value);
}
}

// @decomp va=0x140dd7ca0 symbol=AddMatchExperience status=cleaned name=AddMatchExperience subsys=server_and_world
extern "C" void AddMatchExperience(u8* self, int amount, int category)
{
    int player = *reinterpret_cast<short*>(self + 0x58) - 1;
    s64 key = -1;
    Lookup(player, "xp", key);
    int prior = Read(player, key);
    _ReadWriteBarrier();
    int xp = amount + prior;
    int& current = *reinterpret_cast<int*>(self + 0x634c);
    if (current != xp)
    {
        NetworkStateChanged(self);
        current = xp;
    }
    Write(player, key, current);
    char name[256];
    Format_14047CBE0(name, sizeof(name), "xp_match[%d]", category);
    Lookup(player, name, key);
    int total = Read(player, key) + _mm_cvtsi128_si32(_mm_cvtsi32_si128(amount));
    Write(player, key, total);
    Format_14047CBE0(name, sizeof(name), "xp_match_count[%d]", category);
    Lookup(player, name, key);
    int count = Read(player, key) + 1;
    Write(player, key, count);
}
} // namespace src_m10

// --- Merged from zqsl_serverpull.cpp ---
namespace src_m11 {
namespace
{
static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Engine
{
    struct Methods
    {
        byte pad[0x2e0];
        const char* (*GetOption)(Engine*, const char*);
    }* methods;
};
struct alignas(16) Entry
{
    char name[32];
    float values[4];
};
extern "C" Entry g_Classes_14D4E6FC0[];
extern "C" int g_Count_14D4EB6B8;
extern "C" bool g_Loaded_14D4E6F5B;
extern "C" Engine* g_Engine_14D4EC388;
extern "C" FileSystem* g_FS_14D40B390;
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void Copy_1401F9C10(char*, const char*, size_t);
extern "C" bool AllowOverrides_140BC0090();
extern "C" bool SkipComment_14047DD40(Buffer*);
extern "C" double ParseNumber_1411B2848(const char*, char**);

static FORCEINLINE float Option(const char* name)
{
    const char* value = g_Engine_14D4EC388->methods->GetOption(g_Engine_14D4EC388, name);
    return (float)(value ? ParseNumber_1411B2848(value, nullptr) : -1.0);
}

static FORCEINLINE void CopyClass(char* output, const char* name)
{
    size_t i = 0;
    while ((output[i] = name[i]) != 0)
    {
        if (++i == 32)
        {
            output[i - 1] = 0;
            char* last = output + 30;
            u32 continuation = 0;
            while ((static_cast<u8>(last[-static_cast<size_t>(continuation)]) & 0xc0) == 0x80)
                ++continuation;
            char* lead = last - continuation;
            const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
                *lead = 0;
            break;
        }
    }
}

static FORCEINLINE bool CheckGet(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE bool CheckLine(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    ptrdiff_t pos = b->get;
    u64 end;
    _addcarry_u64(0, size, pos, &end);
    if (b->maxPut < (s64)end)
    {
        b->error |= 2;
        return false;
    }
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(pos - b->offset)) + size;
    if (pos < b->offset || b->capacity < (s64)offset)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE void Skip(Buffer* b, ptrdiff_t n, ptrdiff_t capacity)
{
    u64 base;
    _subborrow_u64(0, b->get, capacity, &base);
    b->get = base + n - 1;
    ptrdiff_t pos = b->get;
    if (pos > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (pos < b->offset || pos + 1 > b->offset + b->capacity)
        b->getOverflow(b, -1);
}

extern "C" ptrdiff_t PeekLineLength_14047E0E0(Buffer*);

static FORCEINLINE void ReadLineBytes(Buffer* b, void* output, ptrdiff_t size)
{
    if (size > 0 && CheckLine(b, size))
    {
        memcpy(output, Cursor(b->data - b->offset) + b->get, size);
        b->get += size;
    }
}

static FORCEINLINE void GetLine(Buffer* b, char* output, ptrdiff_t capacity)
{
    if (b->error)
    {
        *output = 0;
        return;
    }
    ptrdiff_t n = PeekLineLength_14047E0E0(b);
    if (!n)
    {
        *output = 0;
        b->error |= 2;
    }
    else if (n <= capacity)
    {
        ReadLineBytes(b, output, n - 1);
        output[n - 1] = 0;
    }
    else
    {
        ReadLineBytes(b, output, capacity - 1);
        output[capacity - 1] = 0;
        Skip(b, n, capacity);
    }
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

template<bool Advance>
static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (Advance) lhs = Cursor(lhs + 1);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (Advance) lhs = Cursor(lhs);
            if (!Advance) rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[Advance ? 0 : 1];
        right = rhs[1];
        lhs = Cursor(lhs + (Advance ? 1 : 2));
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (Advance) lhs = Cursor(lhs);
            if (!Advance) rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

static FORCEINLINE void SkipSpaces(Buffer* b)
{
    if ((b->flags & 1) && !b->error)
    {
        while (CheckGet(b, 1))
        {
            int ch = Cursor(b->data - b->offset)[b->get];
            if (ch < 9 || (ch > 13 && ch != 32))
                break;
            ++b->get;
        }
    }
}
}

// @decomp va=0x140c71a10 symbol=LoadPullClasses_140C71A10 status=cleaned name=LoadPullClasses subsys=server_and_world
extern "C" DECOMP_NOINLINE void LoadPullClasses_140C71A10()
{
    Copy_1401F9C10(g_Classes_14D4E6FC0[0].name, "none", 32);
    _mm_store_ps(g_Classes_14D4E6FC0[0].values, _mm_setzero_ps());
    const char* filename = "cfg/aimassist/adspull_classes.txt";
    alignas(16) Buffer buffer;
    buffer.grow = 0;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    auto* methods = fs->table;
    g_Count_14D4EB6B8 = 1;
    if (!methods->Read(fs, filename, nullptr, &buffer, 0, 0, nullptr))
        Error_140464C60("Couldn't load aimassist adspull classfile '%s'\n", filename);
    float preciseInner = Option("ads_precise_innerScale");
    float preciseOuter = Option("ads_precise_outerScale");
    float broadInner = Option("ads_broad_innerScale");
    float broadOuter = Option("ads_broad_outerScale");
    char line[260];
    for (;;)
    {
        do
        {
            SkipSpaces(&buffer);
        } while (SkipComment_14047DD40(&buffer));
        GetLine(&buffer, line, sizeof(line));

        if (!*line)
            break;

        char name[260];
        float a, b, c, d;
        if (Scan_1401DBD60(line, "\"%255[^\"]\" %f %f %f %f", name, &a, &b, &c, &d) != 5)
            Error_140464C60("Error parsing line in '%s': %s\n", filename, line);
        if (AllowOverrides_140BC0090())
        {
            if (!strcmp(name, "broad"))
            {
                if (broadInner > -1) a = broadInner;
                if (broadOuter > -1) b = broadOuter;
            }
            else if (!strcmp(name, "precise"))
            {
                if (preciseInner > -1) a = preciseInner;
                if (preciseOuter > -1) b = preciseOuter;
            }
        }
        size_t length = strlen(name);
        if (length > 31)
            Error_140464C60("Classname '%s' is too long (%zu of %zu chars) for this entry in '%s': %s\n", name, length, size_t(31), filename, line);
        if (a < 0)
            Error_140464C60("Innerscale of '%.1f' is invalid for this entry in '%s': %s\n", a, filename, line);
        if (b < 0)
            Error_140464C60("Outerscale of '%.1f' is invalid for this entry in '%s': %s\n", b, filename, line);
        if (a > b)
            Error_140464C60("Innerscale of '%.1f' is larger than outerScale of '%.1f' for this entry in '%s': %s\n", a, b, filename, line);
        if (c < 0)
            Error_140464C60("Innerscale of '%.1f' is invalid for this entry in '%s': %s\n", c, filename, line);
        if (d < 0)
            Error_140464C60("Outerscale of '%.1f' is invalid for this entry in '%s': %s\n", d, filename, line);
        if (c > d)
            Error_140464C60("Innerscale of '%.1f' is larger than outerScale of '%.1f' for this entry in '%s': %s\n", c, d, filename, line);
        if (!CompareType<true>((const byte*)"none", (const byte*)name))
        {
            if (a != 0)
                Error_140464C60("Innerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", a, "none", filename, line);
            if (b != 0)
                Error_140464C60("Outerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", b, "none", filename, line);
            if (c != 0)
                Error_140464C60("Innerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", c, "none", filename, line);
            if (d != 0)
                Error_140464C60("Outerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", d, "none", filename, line);
            continue;
        }
        for (int i = 0; i < g_Count_14D4EB6B8; ++i)
            if (!CompareType<false>((const byte*)g_Classes_14D4E6FC0[i].name, (const byte*)name))
                Error_140464C60("File '%s' has duplicate entries for classname '%s'.", filename, name);
        Entry& entry = g_Classes_14D4E6FC0[g_Count_14D4EB6B8];
        CopyClass(entry.name, name);
        entry.values[0] = a;
        entry.values[1] = b;
        entry.values[2] = c;
        entry.values[3] = d;
        ++g_Count_14D4EB6B8;
    }
    g_Loaded_14D4E6F5B = true;
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
} // namespace src_m11

// --- Merged from zqsw_140c26ea0.cpp ---
namespace src_m12 {
// Server: advances a scalar value toward a target by a bounded step.
extern "C" float Approach_1404E1CC0(float, float, float);

// @decomp va=0x140c26ea0 symbol=Approach_140C26EA0 status=cleaned name=Approach subsys=server_and_world
extern "C" DECOMP_NOINLINE float Approach_140C26EA0(u8* self, float curTime)
{
    float endTime = *(float*)(self + 0x1528);
    float startTime = *(float*)(self + 0x1524);
    if (endTime >= startTime && curTime >= endTime)
        return 0.0f;
    float a = *(float*)(self + 0x1538);
    float b = *(float*)(self + 0x153c);
    if (a == b)
        return a;
    float elapsed = curTime - startTime;
    if (elapsed <= 0.0f)
        return a;
    float rate = *(float*)(self + 0x1540);
    if (rate == 0.0f)
        return a;
    float dist = (float)fabs((double)(b - a));
    if (elapsed >= dist / rate)
        return b;
    return Approach_1404E1CC0(b, a, rate * elapsed);
}
} // namespace src_m12

// --- Merged from zqsw_alt_0x140c84580.cpp ---
namespace src_m13 {
// Server script binding: returns an entity's normalized health fraction.

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140c84580 symbol=ScriptGetHealthFrac_140C84580 status=cleaned name=ScriptGetHealthFrac subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptGetHealthFrac_140C84580(VM* vm)
{
    Value arg = vm->args[1];
    byte* entity = static_cast<byte*>(CastType(vm, &arg, &g_entityClass_1423A29D0));
    float fraction;
    if (!entity)
    {
        Error_1408DDB70("GetHealthFrac: invalid ent\n");
        fraction = 0.0f;
    }
    else
    {
        float maximum = float(*reinterpret_cast<int*>(entity + 0x488));
        if (maximum <= 0.0f)
            fraction = 1.0f;
        else
            fraction = float(*reinterpret_cast<int*>(entity + 0x48c)) / maximum;
    }
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = fraction;
    arg.tag = 0x05000004;
    return Push(vm, arg);
}
} // namespace src_m13

// --- Merged from zqsw_broadcast.cpp ---
namespace src_m14 {
// Server world: dispatches an effect message to eligible recipients.

namespace PlayerBroadcast
{
struct Vector { float x, y, z; };
struct Recipient { int index; bool removed; };
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

extern "C" void* g_methods_141544DD0[];
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    s64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (players)
            {
                Allocator* allocator = g_allocator_14D40B538;
                void* allocation = players;
                if (!allocator)
                {
                    allocator = GetAllocator_140462930();
                    allocation = players;
                    g_allocator_14D40B538 = allocator;
                }
                allocator->Free(allocation);
                players = nullptr;
            }
            capacity = 0;
        }
    }

    FORCEINLINE ~Filter()
    {
        methods = g_methods_141544DD0;
        count = 0;
        Purge();
        Purge();
    }
};
extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

extern "C" bool g_eraseRecipients_1423A2C38;


struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0 && index <= globals->maxPlayers && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace PlayerBroadcast;

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}


static FORCEINLINE void AddRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

struct Entry
{
    u8* entity;
    u32 serial;
    u8 pad[36];
};
extern "C" Entry entries_14241F1A8[];
struct Owner
{
    u8 pad[0x11f8];
    u32 handles[4];
    unsigned count;
};

static FORCEINLINE u64 Address(u64 v)
{
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(v));
}

static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& item = entries_14241F1A8[Address(u16(handle))];
    return item.serial == (handle >> 16) ? item.entity : nullptr;
}

extern "C" void Effect_14103F550(void*, float, void*, Filter*);

// @decomp va=0x140e3dd30 symbol=Dispatch_140E3DD30 status=cleaned name=Dispatch subsys=server_and_world
extern "C" DECOMP_NOINLINE void Dispatch_140E3DD30(Owner* owner, void* effect, void* params)
{
    Filter filter;
    filter.methods = g_methods_141544DD0;

    filter.players = nullptr;
    filter.capacity = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.growSize = 0;
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player);
    }
    for (unsigned i = 0; i < owner->count; ++i)
    {
        if (u8* player = Resolve(owner->handles[int(i)]))
        {
            short slot = *reinterpret_cast<short*>(player + 0x58);
            EraseRecipient(&filter, slot != -1 ? slot : 0);
        }
    }
    Effect_14103F550(effect, 0.0f, params, &filter);
}
} // namespace src_m14

// --- Merged from zqsw_network.cpp ---
namespace src_m15 {
// Server world: initializes networked entity table state.

namespace NetworkState
{
struct ChangeHandler
{
    virtual void Notify(void* field) = 0;
};
struct Entry { void* entity; unsigned serial; byte pad[36]; };
struct Matrix { float m[3][4]; };
struct Quaternion { float x, y, z, w; };
extern "C" Entry entries_14241F1A8[];
extern "C" Quaternion identity_141F06DA0;
extern "C" byte methods_14155DB80[];
extern "C" byte methods_14154C560[];
extern "C" byte methods_14155AB20[];
extern "C" byte methods_141558F78[];
extern "C" byte methods_14154BC80[];

template<typename T>
static FORCEINLINE T& Field(byte* object, size_t offset)
{
    return *reinterpret_cast<T*>(object + offset);
}

template<typename T>
static FORCEINLINE void Set(byte* self, size_t offset, const T& value, size_t owner = 0)
{
    T& field = Field<T>(self, offset);
    if (field != value)
    {
        reinterpret_cast<ChangeHandler*>(reinterpret_cast<byte*>(&field) - (offset - owner))->Notify(&field);
        field = value;
    }
}

template<bool fromField = false, typename T>
static FORCEINLINE void Assign(byte* self, size_t offset, const T& value)
{
    T& field = Field<T>(self, offset);
    auto* owner = reinterpret_cast<ChangeHandler*>(fromField ? reinterpret_cast<byte*>(&field) - offset : self);
    owner->Notify(&field);
    field = value;
}

static FORCEINLINE void InitList(byte* self)
{
    Field<u64>(self, 0x08) = 0;
    Field<u64>(self, 0x10) = 0;
    Field<u64>(self, 0x18) = 0;
    Field<u64>(self, 0x20) = 0;
    Field<u64>(self, 0x28) = 0;
    Field<u64>(self, 0x3c) = 0;
    Field<int>(self, 0x38) = 0;
    Field<int>(self, 0x44) = 0;
}

static FORCEINLINE void InitBlock(byte* self)
{
    Field<int>(self, 0x78) = 0;
    Field<int>(self, 0x94) = 0;
    Field<u64>(self, 0x9c) = 0;
    Field<int>(self, 0xa8) = 0;
}
}
using namespace NetworkState;

// @decomp va=0x140de1bb0 symbol=InitializeNetworkState_140DE1BB0 status=cleaned name=InitializeNetworkState subsys=server_and_world
extern "C" byte* InitializeNetworkState_140DE1BB0(byte* self)
{
    Field<void*>(self, 0) = methods_14155DB80;
    Field<u64>(self, 0x2c) = 0;
    Field<int>(self, 0x34) = 0;
    Field<int>(self, 0x38) = 0;
    Field<u64>(self, 0x3c) = 0;
    Field<int>(self, 0x48) = 0;
    Field<u64>(self, 0x60) = 0;
    Field<int>(self, 0x68) = 0;
    Field<int>(self, 0x70) = 0;
    Field<int>(self, 0x78) = 0;
    Field<int>(self, 0x84) = -1;
    InitList(self + 0xa0);
    InitList(self + 0xf0);
    InitBlock(self + 0x140);
    Field<void*>(self, 0xa0) = methods_14154C560;
    Field<void*>(self, 0x88) = methods_14155AB20;
    Field<void*>(self, 0xf0) = methods_141558F78;
    Field<void*>(self, 0x140) = methods_14154BC80;
    Field<int>(self, 0x1f4) = -1;
    Field<u64>(self, 0x204) = 0;
    Field<u64>(self, 0x20c) = 0;
    Field<int>(self, 0x214) = 0;
    Field<int>(self, 0x21c) = -1;
    Field<int>(self, 0x220) = 0;
    Field<u64>(self, 0x22c) = 0;
    Field<int>(self, 0x23c) = 0;
    Field<int>(self, 0x244) = 0;
    Field<int>(self, 0x254) = 0;
    Field<int>(self, 0x25c) = 0;
    Field<int>(self, 0x264) = 0;
    Field<u64>(self, 0x2bc) = 0;
    Field<int>(self, 0x2b8) = 0;
    Field<u64>(self, 0x2c4) = 0;
    Field<u64>(self, 0x2cc) = 0;
    Field<u64>(self, 0x2dc) = 0;
    Field<int>(self, 0x2d8) = 0;
    Field<u64>(self, 0x2e8) = 0;
    Field<int>(self, 0x2e4) = 0;
    Field<u64>(self, 0x2f4) = 0;
    Field<int>(self, 0x2f0) = 0;
    Field<u64>(self, 0x2fc) = -1;
    Field<int>(self, 0x304) = -1;
    Field<u64>(self, 0x308) = 0;
    Field<u64>(self, 0x310) = 0;
    Field<u64>(self, 0x318) = 0;
    Field<int>(self, 0x324) = -1;

    Set(self, 0x7c, 0);
    Set(self, 0x80, 0);
    Set(self, 0x1a8, 0, 0x140);
    Set(self, 0x1ac, 0, 0x140);
    Set(self, 0x1b0, 0, 0x140);
    Field<u64>(self, 0x58) = 0;
    Set(self, 0x6c, byte(1));
    Set(self, 0x38, 0.0f);
    Set(self, 0x3c, 0.0f);
    Set(self, 0x40, 0.0f);
    Set(self, 0x60, 1.0f);
    Set(self, 0x64, 1.0f);
    Set(self, 0x68, 1.0f);
    Set(self, 0x1dc, -FLT_MAX);
    Set(self, 0x1e0, -FLT_MAX);
    self[0x1e4] = 0;
    Set(self, 0x1e8, -1.0f);
    Set(self, 0x1ec, 0);
    Set(self, 0x1f0, -1);
    u32 handle = Field<u32>(self, 0x1f4);
    if (handle != ~0u)
    {
        u64 slot = u16(handle) * (sizeof(Entry) / sizeof(u64));
        Entry& entry = *reinterpret_cast<Entry*>(reinterpret_cast<u64*>(entries_14241F1A8) + slot);
        if (entry.serial == (handle >> 16) && entry.entity)
            Assign(self, 0x1f4, -1);
    }
    Set(self, 0x1f8, 0);
    Set(self, 0x1fc, 0);
    Set(self, 0x200, byte(0));
    Set(self, 0x234, byte(1));
    Set(self, 0x235, byte(1));
    Set(self, 0x78, 0.0f);
    float* matrix = reinterpret_cast<float*>(self + 0x268);
    memset(matrix, 0, sizeof(Matrix));
    matrix[0] = 1.0f;
    matrix[5] = 1.0f;
    matrix[10] = 1.0f;
    Assign(self, 0x298, identity_141F06DA0);
    Assign<true>(self, 0x2a8, identity_141F06DA0);
    Assign<true>(self, 0x2c4, 0.0f);
    Assign(self, 0x2c8, 0.0f);
    Assign(self, 0x2d0, 1.0f);
    Assign(self, 0x2d4, 1);
    return self;
}
} // namespace src_m15

// --- Merged from zqsw_printall.cpp ---
namespace src_m16 {
// Server world: broadcasts a text print message to eligible recipients.

namespace PrintBroadcast
{
struct Vector { float x, y, z; };
struct Recipient { int index; bool removed; };
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    u64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    ~Filter();
};
extern "C" bool g_eraseRecipients_1423A2C38;

extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0 && index <= globals->maxPlayers && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace PrintBroadcast;

extern "C" void Destroy_140E012D0(Filter*);
extern "C" void* g_methods_1414DC080[];

inline PrintBroadcast::Filter::~Filter()
{
    Destroy_140E012D0(this);
}

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}

static FORCEINLINE void AddRecipient(Filter* filter, u8* entity, Recipient& player)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        player.index = index;
        player.removed = false;
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

extern "C" void* all_1414DB6A0[];
extern "C" void Print_140E38850(Filter*, int, const char*);

// @decomp va=0x140e389f0 symbol=PrintAll_140E389F0 status=cleaned name=PrintAll subsys=server_and_world
extern "C" DECOMP_NOINLINE void PrintAll_140E389F0(int, const char* message, const char*, Recipient recipient)
{
    struct PrintContext
    {
        byte reserved[0x20];
        Filter recipients;
    } context;
    Filter& filter = context.recipients;
    filter.methods = g_methods_1414DC080;
    filter.players = nullptr;
    filter.capacity = 0;
    filter.growSize = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.reliable = filter.init = false;
    filter.useExclusion = filter.delay = false;
    filter.count = 0;
    for (int i = 1; i <= g_globals_14D4EC368->clientCount; ++i)
    {
        if (u8* player = GetPlayer(g_globals_14D4EC368, i))
            AddRecipient(&filter, player, recipient);
    }
    filter.methods = all_1414DB6A0;
    filter.reliable = true;
    Print_140E38850(&filter, 4, message);
}
} // namespace src_m16

// --- Merged from zqsw_targetevent.cpp ---
namespace src_m17 {
// Builds a recipient filter and dispatches a server target event with optional reliability.

namespace OwnerEvent
{
struct Recipient { int index; bool removed; };
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

extern "C" void* g_methods_141544DD0[];
struct Filter
{
    void* methods;
    bool reliable;
    bool init;
    u8 pad[6];
    Recipient* players;
    u64 capacity;
    s64 growSize;
    int count;
    int reserved3;
    bool useExclusion;
    bool delay;
    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (players)
            {
                Allocator* allocator = g_allocator_14D40B538;
                void* allocation = players;
                if (!allocator)
                {
                    allocator = GetAllocator_140462930();
                    allocation = players;
                    g_allocator_14D40B538 = allocator;
                }
                allocator->Free(allocation);
                players = nullptr;
            }
            capacity = 0;
        }
    }

    FORCEINLINE ~Filter()
    {
        methods = g_methods_141544DD0;
        count = 0;
        Purge();
        Purge();
    }
};
extern "C" int Append_1401B4AA0(Recipient**, const Recipient*);
extern "C" int g_depth_1423A2C3C;
extern "C" u8* g_excluded_1423A2C30;

extern "C" bool g_eraseRecipients_1423A2C38;


static FORCEINLINE int Find(Filter* filter, int index)
{
    for (size_t i = 0; i < size_t(filter->count); ++i)
    {
        if (filter->players[int(i)].index == index)
            return int(i);
    }
    return -1;
}
}
using namespace OwnerEvent;

static FORCEINLINE void EraseRecipient(Filter* filter, int index)
{
    int pos = Find(filter, index);
    if (pos != -1)
    {
        s64 after = filter->count - pos - 1;
        if (after > 0)
            memmove(filter->players + pos, filter->players + (pos + 1), sizeof(Recipient) * after);
        --filter->count;
    }
}

static FORCEINLINE void RemoveRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (g_eraseRecipients_1423A2C38)
        EraseRecipient(filter, index);
    else
    {
        int pos = Find(filter, index);
        if (pos != -1)
            filter->players[pos].removed = true;
    }
}


static FORCEINLINE void AddRecipient(Filter* filter, u8* entity)
{
    short slot = *reinterpret_cast<short*>(entity + 0x58);
    int index = slot != -1 ? slot : 0;
    if (Find(filter, index) == -1)
    {
        Recipient player = {index, false};
        Append_1401B4AA0(&filter->players, &player);
        if (filter->useExclusion && (g_depth_1423A2C3C > 0 ? nullptr : g_excluded_1423A2C30) == entity)
            RemoveRecipient(filter, entity);
    }
}

struct Entry
{
    u8* entity;
    u32 serial;
    u8 pad[36];
};
extern "C" Entry entries_14241F1A8[];
struct Owner
{
    u8 pad[0x11f8];
    u32 handles[4];
    unsigned count;
};

// Preserve the serial comparison register when extracting the handle bits.
static FORCEINLINE u32 HandleValue(u32 n)
{
    u32 result;
    _addcarry_u32(0, 0, n, &result);
    return result;
}
static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& item = (entries_14241F1A8)[u16(handle)];
    return item.serial == (HandleValue(handle) >> 16) ? item.entity : nullptr;
}

extern "C" void Event_140B81690(Owner*, int, int, int, Filter*);

// @decomp va=0x140e3e080 symbol=Dispatch_140e3e080 status=cleaned name=ServerEvent_DispatchToTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE void Dispatch_140e3e080(Owner* owner, int a, int b, int c, bool reliable)
{
    Filter filter;
    filter.methods = g_methods_141544DD0;

    _mm_storeu_si128(reinterpret_cast<__m128i*>(&filter.players), _mm_setzero_si128());
    filter.growSize = 0;
    filter.init = filter.reliable = false;
    filter.count = 0;
    filter.useExclusion = filter.delay = false;
    if (reliable)
        filter.reliable = true;
    // The original loop assumes that every selected handle is live.
    for (unsigned i = 0; i < owner->count; ++i)
        AddRecipient(&filter, Resolve(owner->handles[int(i)]));
    Event_140B81690(owner, a, b, c, &filter);
}
} // namespace src_m17
