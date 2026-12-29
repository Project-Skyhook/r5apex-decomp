// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cmath>
#include "vscript/script_instance.h"
#include "vscript/script_numeric.h"
#include <algorithm>
#include <random>
#include <immintrin.h>
#include <stdarg.h>

// --- Merged from sw1_angular_move_large.cpp ---
namespace src_u0 {
// Server start angular move.

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte gap[0x64];
    struct Flags { byte pad[0x40]; short bits[65536]; }* flags;
};
struct Mover;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void UpdateMovement_140C217E0(Mover*, bool);

struct Vector { float x, y, z; };
static FORCEINLINE float Max(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
extern "C" const Vector& GetAbsAngles_140B38640(Mover*);
extern "C" Vector g_zero_167215070;
extern "C" void SetAngularVelocity_140D026B0(Mover*, const Vector&);
struct Mover
{
    struct Methods
    {
        void* slots[0x9c0/8];
        void (*Start)(Mover*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x560 - 0x5a];
    Vector local;
    byte pad5[0x158c - 0x56c];
    int moveMode;
    bool useLocal;
    byte pad6[3];
    Vector start;
    byte pad7[12];
    float startTime;
    byte pad8[12];
    Vector first;
    float speed;
    bool physics;


    FORCEINLINE void Changed()
    {
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[id], 0x200);
    }

    FORCEINLINE void Set(Vector& dest, const Vector& source)
    {
        if (source.x != dest.x || source.y != dest.y || source.z != dest.z)
        {
            Changed();
            dest.x = source.x;
            _WriteBarrier();
            dest.y = source.y;
            dest.z = source.z;
        }
    }
};
}

// @decomp va=0x140c23ca0 symbol=StartAngularMove_140C23CA0 status=cleaned name=StartAngularMove subsys=server_and_world
extern "C" DECOMP_NOINLINE void StartAngularMove_140C23CA0(Mover* __restrict self, const Vector& first, float speed)
{
    if (self->physics)
        return Error_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
    float x = float(std::fabs(double(first.x)));
    float y = float(std::fabs(double(first.y)));
    float z = float(std::fabs(double(first.z)));
    if (Max(Max(x, y), z) <= 0.01f || speed == 0)
    {
        if (self->moveMode != 0)
        {
            self->Changed();
            self->moveMode = 0;
        }
        SetAngularVelocity_140D026B0(self, g_zero_167215070);
    }
    else
    {
        UpdateMovement_140C217E0(self, true);
        if (self->moveMode != 2)
        {
            self->Changed();
            self->moveMode = 2;
        }
        if (self->useLocal)
            self->Set(self->start, self->local);
        else
            self->Set(self->start, GetAbsAngles_140B38640(self));
        const float& time = g_globals_14D4EC368->time;
        if (self->startTime != time)
        {
            self->Changed();
            self->startTime = time;
        }
        self->Set(self->first, first);
        if (self->speed != speed)
        {
            self->Changed();
            self->speed = speed;
        }
    }
    self->methods->Start(self);
}
} // namespace src_u0

// --- Merged from sw1_dispatch_spawn_large.cpp ---
namespace src_u1 {
// Server script dispatch spawn.

namespace ScriptDispatch
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct Entity;
struct Methods
{
    void* reserved[24];
    void (*Precache)(Entity*);
    void* gap[4];
    void (*Activate)(Entity*);
};
struct Entity
{
    Methods* methods;
    u8 pad[0x70];
    const char* className;
    u8 gap[0x4d4];
    Vector origin;
    u8 gap2[0xd8];
    bool spawned;
};
struct Script { u8 pad[0x18]; u32 errorType; };
struct Message { char pad[9]; char text[0x117]; };
extern "C" SQTypeTag g_entityTag_1423A29D0;
extern "C" bool g_precache_14D4E6F1B;
extern "C" Script* g_script_14D4EA680;
extern "C" int DispatchSpawn_140E39180(Entity*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" Message* Format_140222110(Message*, const char*, ...);

static FORCEINLINE bool Finite(float f)
{
    u32 bits;
    std::memcpy(&bits, &f, sizeof(bits));
    return (bits & 0x7f800000) != 0x7f800000;
}

static DECOMP_NOINLINE bool ValidVector_1401F9060(const Vector& v)
{
    return Finite(v.x) && Finite(v.y) && Finite(v.z);
}
}
using namespace ScriptDispatch;

// @decomp va=0x140c46100 symbol=ScriptDispatchSpawn_140C46100 status=cleaned name=ScriptDispatchSpawn subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptDispatchSpawn_140C46100(VM* vm)
{
    Entity* entity;
    {
        Value arg = vm->args[1];
        entity = static_cast<Entity*>(CastType(vm, &arg, &g_entityTag_1423A29D0));
    }
    if (!entity)
    {
        Error_1408DDB70("DispatchSpawn: First parameter is not a valid entity");
        return -1;
    }
    if (entity->spawned)
    {
        Error_1408DDB70("Attempting to DispatchSpawn an entity for a second time.\n");
        return -1;
    }
    if (g_precache_14D4E6F1B)
        entity->methods->Precache(entity);

    if (!(ValidVector_1401F9060(entity->origin) && entity->origin.x >= -65536.0f && entity->origin.x <= 65536.0f &&
          entity->origin.y >= -65536.0f && entity->origin.y <= 65536.0f && entity->origin.z >= -65536.0f && entity->origin.z <= 65536.0f))
    {
        Message msg;
        Error_1408DDB70("Spawning entity at invalid origin %s",
                        Format_140222110(&msg, "(%f, %f, %f)", entity->origin.x, entity->origin.y, entity->origin.z)->text);
        return -1;
    }
    if (DispatchSpawn_140E39180(entity) == -1)
    {
        if (g_script_14D4EA680->errorType == 0x1000001)
            Error_1408DDB70("VScript error: failed to spawn entity of type %s\n", entity->className ? entity->className : "");
        return -1;
    }
    entity->methods->Activate(entity);
    Value success;
    std::memset(&success.object, 0, sizeof(success.object));
    success.tag = 0x1000008;
    success.integer = 1;
    PushValue(vm, success);
    return 1;
}
} // namespace src_u1

// --- Merged from sw1_lightweight_ctor_large.cpp ---
namespace src_u2 {
// Server construct script mover lightweight.

namespace LightweightMover
{
struct Globals
{
    u8 pad[0x78];
    struct Flags { u8 pad[0x40]; short bits[1]; }* flags;
};
extern "C" Globals* g_globals_14D4EC368;
struct Vector { float x, y, z; void Init() { x = y = z = 0; } };
template<class T, int Offset, class Owner>
struct NetworkVar
{
    volatile T data;
    FORCEINLINE void Init(T value)
    {
        auto* owner = reinterpret_cast<Owner*>(reinterpret_cast<u8*>(this) - Offset);
        owner->Changed();
        data = value;
    }
};
struct ScriptMoverLightweight
{
    void* methods;
    u8 pad[0x50];
    short index;
    u8 gap[0x4e6];
    int cellWidth;
    u8 gap2[0xcac];
    void* moverMethods;
    u8 gap3[0x1b8];
    void* doorMethods;
    u8 gap4[0x228];
    NetworkVar<bool, 0x15e0, ScriptMoverLightweight> useNonPhysicsMoveInterpolation;
    NetworkVar<int, 0x15e4, ScriptMoverLightweight> cellX;
    NetworkVar<int, 0x15e8, ScriptMoverLightweight> cellY;
    NetworkVar<int, 0x15ec, ScriptMoverLightweight> cellZ;
    Vector localOrigin, linearVelocity, localAngles, angularVelocity;

    FORCEINLINE void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[index], 0x200);
    }
    static FORCEINLINE int Cell(float pos, int width)
    {
        int value;
        if (pos < 0)
            value = int(pos + 65536.0f) / width;
        else
            value = int(pos) / width + 65536 / width;
        return value;
    }
};
extern "C" void ConstructScriptMover_140C21900(ScriptMoverLightweight*);
extern "C" void* g_methods_1414EF018[];
extern "C" void* g_moverMethods_1414F6630[];
extern "C" void* g_doorMethods_1414F6620[];
}
using namespace LightweightMover;

// @decomp va=0x140c1eec0 symbol=ConstructScriptMoverLightweight_140C1EEC0 status=cleaned name=ConstructScriptMoverLightweight subsys=server_and_world
extern "C" DECOMP_NOINLINE ScriptMoverLightweight* ConstructScriptMoverLightweight_140C1EEC0(ScriptMoverLightweight* self)
{
    ConstructScriptMover_140C21900(self);
    self->methods = g_methods_1414EF018;
    self->moverMethods = g_moverMethods_1414F6630;
    self->doorMethods = g_doorMethods_1414F6620;
    self->localOrigin.Init();
    self->linearVelocity.Init();
    self->localAngles.x = 0;
    self->localAngles.y = 0;
    self->localAngles.z = 0;
    self->angularVelocity.Init();
    self->useNonPhysicsMoveInterpolation.Init(true);
    int width = int(float(self->cellWidth));
    self->cellX.Init(self->Cell(self->localOrigin.x, width));
    self->cellY.Init(self->Cell(self->localOrigin.y, width));
    self->cellZ.Init(self->Cell(self->localOrigin.z, width));
    return self;
}
} // namespace src_u2

// --- Merged from sw1_listen_large.cpp ---
namespace src_u3 {
// Server listen.

namespace ServerSenses
{
struct Vector
{
    float x, y, z;
    FORCEINLINE float DistToSqr(const Vector& b) const
    {
        float dx = x - b.x, dy = y - b.y, dz = z - b.z;
        return dy * dy + dx * dx + dz * dz;
    }
};
struct NPC;
struct Methods
{
    void* pad[153];
    Vector* (*EarPosition)(NPC*, Vector*);
    void* gap[270];
    int (*GetSoundInterests)(NPC*);
};
struct NPC
{
    Methods* methods;
    u8 pad[0x5ac];
    int spawnFlags;
};
struct Entry { NPC* entity; u32 serial; u8 pad[0x24]; };
extern "C" Entry g_entities_14241F1A8[];
struct Sound
{
    u32 owner;
    u32 reserved;
    float volume, expire;
    int flags, type;
    Vector origin;
    s16 next;
    FORCEINLINE NPC* Owner() const
    {
        if (owner == 0xffffffff)
            return nullptr;
        Entry& entry = g_entities_14241F1A8[u16(owner)];
        return entry.serial == (owner >> 16) ? entry.entity : nullptr;
    }
};
struct SoundEnt { u8 pad[0xb14]; int active; Sound pool[256]; };
struct Globals { u8 pad[0x10]; float time; };
extern "C" SoundEnt* g_soundEnt_14D4ECC58;
extern "C" Globals* g_globals_14D4EC368;
extern "C" const Vector& GetSoundOrigin_140E067C0(Sound*);
extern "C" bool QueryHearSound_140E88270(NPC*, Sound*);
extern "C" void OnListened_140E88A20(NPC*);

struct Senses
{
    void* methods;
    NPC* outer;
    u8 pad[0x18];
    float sensitivity;
    int audible;
    int next[256];

    FORCEINLINE bool CanHearSound(Sound* sound)
    {
        if (sound->Owner() == outer)
            return false;
        float distance = sound->volume * sensitivity;
        Vector ear;
        Vector* position = outer->methods->EarPosition(outer, &ear);
        if (GetSoundOrigin_140E067C0(sound).DistToSqr(*position) <= distance * distance)
            return QueryHearSound_140E88270(outer, sound);
        return false;
    }
};
}
using namespace ServerSenses;

// @decomp va=0x140ca1290 symbol=Listen_140CA1290 status=cleaned name=Listen subsys=server_and_world
extern "C" DECOMP_NOINLINE void Listen_140CA1290(Senses* self)
{
    self->audible = -1;
    int mask = self->outer->methods->GetSoundInterests(self->outer);
    if (mask && !(self->outer->spawnFlags & 1))
    {
        int index = g_soundEnt_14D4ECC58 ? g_soundEnt_14D4ECC58->active : -1;
        while (index != -1)
        {
            Sound* sound;
            if (!g_soundEnt_14D4ECC58)
                sound = nullptr;
            else
                sound = &g_soundEnt_14D4ECC58->pool[index];
            if (sound && sound->expire > g_globals_14D4EC368->time && (sound->type & mask) && self->CanHearSound(sound))
            {
                self->next[index] = self->audible;
                self->audible = index;
            }
            index = sound->next;
        }
    }
    OnListened_140E88A20(self->outer);
}
} // namespace src_u3

// --- Merged from sw1_move_to_large.cpp ---
namespace src_u4 {
// Server move to.

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte gap[0x64];
    struct Flags { byte pad[0x40]; short bits[65536]; }* flags;
};
struct Mover;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void UpdateMovement_140C217E0(Mover*, bool);

struct Vector { float x, y, z; };
extern "C" bool ValidTime_14088FDD0(float, float, float);
extern "C" bool IsFinite_1401F9060(const Vector*);
extern "C" const Vector& GetAbsolute_140B38600(Mover*);
struct Mover
{
    struct Methods
    {
        void* slots[0x9c0/8];
        void (*Start)(Mover*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x230 - 0x5a];
    u32 flags;
    byte pad3[0x450 - 0x234];
    Vector absolute;
    byte pad4[0x554 - 0x45c];
    Vector local;
    byte pad5[0x14dc - 0x560];
    int moveMode;
    bool useLocal;
    byte pad6[3];
    Vector start;
    Vector end;
    float startTime;
    float endTime, accel, decel;
    Vector first, second;
    byte pad9[0x15cc - 0x1524];
    bool physics;

    FORCEINLINE void Changed()
    {
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[id], 0x200);
    }

    FORCEINLINE void Set(Vector& dest, const Vector& source)
    {
        if (source.x != dest.x || source.y != dest.y || source.z != dest.z)
        {
            Changed();
            dest.x = source.x;
            _WriteBarrier();
            dest.y = source.y;
            dest.z = source.z;
        }
    }
};
}

// @decomp va=0x140c22d50 symbol=MoveTo_140C22D50 status=cleaned name=MoveTo subsys=server_and_world
extern "C" DECOMP_NOINLINE void MoveTo_140C22D50(Mover* __restrict self, const Vector& dest, float duration, float accel, float decel)
{
    if (self->physics)
        return Error_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
    if (!ValidTime_14088FDD0(duration, accel, decel))
        return;
    if (!IsFinite_1401F9060(&dest))
        return Error_1408DDB70("Destination isn't finite (%g, %g, %g)\n", dest.x, dest.y, dest.z);
    const float limit = 131072.0f;
    if (!(dest.x >= -limit && dest.x <= limit && dest.y >= -limit &&
          dest.y <= limit && dest.z >= -limit && dest.z <= limit))
        return Error_1408DDB70("Destination is outside max range of %g (%g, %g, %g)\n", 65536.0, dest.x, dest.y, dest.z);
    UpdateMovement_140C217E0(self, true);
    if (self->moveMode != 1)
    {
        self->Changed();
        self->moveMode = 1;
    }
    if (self->useLocal)
        self->Set(self->start, self->local);
    else
        self->Set(self->start, GetAbsolute_140B38600(self));
    const float& time = g_globals_14D4EC368->time;
    if (self->startTime != time)
    {
        self->Changed();
        self->startTime = time;
    }
    float endTime = g_globals_14D4EC368->time + duration;
    if (self->endTime != endTime)
    {
        self->Changed();
        self->endTime = endTime;
    }
    self->Set(self->end, dest);
    if (self->accel != accel)
    {
        self->Changed();
        self->accel = accel;
    }
    if (self->decel != decel)
    {
        self->Changed();
        self->decel = decel;
    }
    self->methods->Start(self);
}
} // namespace src_u4

// --- Merged from sw1_script_mover_ctor_large.cpp ---
namespace src_u5 {
// Server construct script mover.

namespace ScriptMoverCtor
{
struct Globals
{
    u8 pad[0x78];
    struct Flags { u8 pad[0x40]; short bits[1]; }* flags;
};
extern "C" Globals* g_globals_14D4EC368;
struct Vector { float x, y, z; void Init() { x = y = z = 0; } };
struct Angles { float x, y, z; void Init() { x = 0; y = 0; z = 0; } };
struct CScriptMover
{
    void* methods;
    u8 pad[0x50];
    short index;
    u8 gap[0x1d6];
    u32 flags;
    u8 gap2[0x21c];
    Vector absoluteOrigin;
    u8 gap3[0xd94];
    void* moverMethods;
    u8 gap4[0x1b8];
    void* doorMethods;
    u8 gap5[8];
    int mode;
    volatile int target;
    Vector origin;
    u8 gap6[4];
    Vector offset;
    float duration, easeIn, easeOut, startTime, speed;
    bool other, enabled, running, reserved, active, initialized;
    u8 gap7[0xa];
    void* callback;
    u8 gap8[0xc];
    Angles start, end;
    u8 gap9[0x70];
    int state;
    bool visible;
    u8 gap10[7];
    void* controllerMethods;
    volatile int count;
    u8 gap11[0xc];
    volatile int parent, parentIndex;
    u8 gap12[0xc];
    int moveMode;
    bool moveLocal;
    Vector moveFrom, moveTo;
    float moveStartTime, moveEndTime, moveEaseIn, moveEaseOut;
    Vector trainFrom, trainTo;
    float trainStartTime, trainStopTime, trainStartDistance;
    int trainCurrentNode, trainStopNode;
    float trainInitialSpeed, trainGoalSpeed, trainAcceleration;
    int trainLastNode;
    float trainLastDistance, trainLastSpeed;
    int trainFollowMover;
    float trainFollowDistance;
    int trainBreadcrumb[8];
    int trainBreadcrumbBegin, trainBreadcrumbCount;
    float rollStrength, rollLookAhead, rollMax;
    int rotateMode;
    bool rotateLocal;
    Angles rotateFrom, rotateTo;
    float rotateStartTime, rotateEndTime, rotateEaseIn, rotateEaseOut;
    Vector rotateAxis;
    float rotateSpeed;
    bool useRotation;
    int rotateTarget;

    template<class T>
    FORCEINLINE void Set(T& field, T value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&g_globals_14D4EC368->flags->bits[index], 0x200);
            field = value;
        }
    }
};
static_assert(offsetof(CScriptMover, rotateTarget) == 0x15d0, "rotation layout");
extern "C" void ConstructBase_140DFB330(CScriptMover*);
extern "C" void CalcAbsolutePosition_140D00790(CScriptMover*);
extern "C" void* g_methods_1414EB690[];
extern "C" void* g_moverMethods_1414F5968[];
extern "C" void* g_doorMethods_1414EB478[];
extern "C" void* g_controllerMethods_1414DA970[];
}
using namespace ScriptMoverCtor;

// @decomp va=0x140c21900 symbol=ConstructScriptMover_140C21900 status=cleaned name=ConstructScriptMover subsys=server_and_world
extern "C" DECOMP_NOINLINE CScriptMover* ConstructScriptMover_140C21900(CScriptMover* self)
{
    ConstructBase_140DFB330(self);
    self->methods = g_methods_1414EB690;
    self->moverMethods = g_moverMethods_1414F5968;
    self->doorMethods = g_doorMethods_1414EB478;
    self->target = -1;
    self->count = 0;
    self->parent = -1;
    self->parentIndex = 0;
    self->moveFrom.Init();
    self->moveTo.Init();
    self->moveStartTime = 0;
    self->moveEndTime = 0;
    self->moveEaseIn = 0;
    self->moveEaseOut = 0;
    self->trainFrom.Init();
    self->trainTo.Init();
    self->trainStartTime = 0;
    self->trainStopTime = 0;
    self->trainStartDistance = 0;
    self->controllerMethods = g_controllerMethods_1414DA970;
    self->trainCurrentNode = -1;
    self->trainStopNode = -1;
    self->trainInitialSpeed = 0;
    self->trainGoalSpeed = 0;
    self->trainAcceleration = 0;
    self->trainLastNode = -1;
    self->trainLastDistance = 0;
    self->trainLastSpeed = 0;
    self->trainFollowMover = -1;
    self->trainFollowDistance = 0;
    self->trainBreadcrumb[0] = -1;
    self->trainBreadcrumb[1] = -1;
    self->trainBreadcrumb[2] = -1;
    self->trainBreadcrumb[3] = -1;
    self->trainBreadcrumb[4] = -1;
    self->trainBreadcrumb[5] = -1;
    self->trainBreadcrumb[6] = -1;
    self->trainBreadcrumb[7] = -1;
    self->rollStrength = 0;
    self->rollLookAhead = 0;
    self->rollMax = 0;
    self->rotateFrom.Init();
    self->rotateTo.Init();
    self->rotateStartTime = 0;
    self->rotateEndTime = 0;
    self->rotateEaseIn = 0;
    self->rotateEaseOut = 0;
    self->rotateAxis.Init();
    self->rotateSpeed = 0;
    self->rotateTarget = -1;
    _ReadWriteBarrier();
    bool dirty = (self->flags & 0x800) != 0;
    self->useRotation = true;

    if (dirty)
        CalcAbsolutePosition_140D00790(self);
    self->origin.x = self->absoluteOrigin.x;
    self->origin.y = self->absoluteOrigin.y;
    self->origin.z = self->absoluteOrigin.z;
    self->mode = 3;
    self->Set(self->moveMode, 0);
    self->Set(self->moveLocal, false);
    self->Set(self->rotateMode, 0);
    self->Set(self->rotateLocal, false);
    self->enabled = false;
    self->running = false;
    self->active = false;
    self->initialized = true;
    self->offset.x = 0;
    self->offset.y = 0;
    self->offset.z = 0;
    self->startTime = 0;
    self->speed = 350;
    self->duration = 3;
    self->easeIn = 2;
    self->easeOut = 2;
    self->callback = nullptr;
    self->start.Init();
    self->end.Init();
    self->state = 0;
    self->visible = true;
    self->Set(self->rollMax, 90.0f);
    return self;
}
} // namespace src_u5

// --- Merged from sw1_trace_entity_large.cpp ---
namespace src_u6 {
// Server trace entity.

namespace
{
struct Vector
{
    float x, y, z;
};

struct Trace
{
    u8 prefix[0x30];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Sweep(void*, Vector*, Vector*, int, void*, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" bool TraceCollision_140C41F70(byte*, Vector*, Vector*, int, void*, Trace*);
extern "C" void CopyTrace_140220BF0(Trace*, const Trace*);
}

// @decomp va=0x140c423a0 symbol=TraceEntity_140C423A0 status=cleaned name=TraceEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void TraceEntity_140C423A0(byte* entity, Vector* start, Vector* end,
    int mask, void* filter, Trace* result)
{
    if (!TraceCollision_140C41F70(entity, start, end, mask, filter, result))
    {
        Trace trace;
        g_EngineTrace_14D4EC380->Sweep(*reinterpret_cast<void**>(entity + 0x10), start, end, mask, filter, &trace);
        CopyTrace_140220BF0(result, &trace);
    }
}
} // namespace src_u6

// --- Merged from sw1_trace_fraction_inlined_large.cpp ---
namespace src_u7 {
// Server script trace fraction.

namespace
{
using namespace ScriptBinding;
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
static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    const float x = ray->delta.x = end->x - start->x;
    const float y = ray->delta.y = end->y - start->y;
    const float z = ray->delta.z = end->z - start->z;
    ray->isSwept = x * x + y * y + z * z != 0.0f;
    ray->extentYZ = 0;
    ray->extentX = 0;
    ray->extentPaddingAndAxisX = 0;
    ray->axisY = 0;
    ray->axisZAndPadding = 0x3f800000;
    ray->transform = nullptr;
    ray->isRay = true;
    ray->flags = 0;
    ray->user = nullptr;
    ray->offsetYZ = 0;
    ray->offsetX = 0;
    ray->start.x = start->x;
    ray->start.y = start->y;
    ray->start.z = start->z;
    ray->startPadding = 0;
    ray->deltaPadding = 0;
    ray->offsetPadding = 0;
}


struct Trace
{
    u8 prefix[0x30];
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
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

struct Filter
{
    void** table;
    int group;
    void* ignore;
    void* second;
    int flags;
};

extern "C" void* g_FilterTable_1414F5BE0;
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" void PushFloat_141061DA0(VM*, float);
}

// @decomp va=0x140c7daa0 symbol=Script_TraceFraction_140C7DAA0 status=cleaned name=Script_TraceFraction subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_TraceFraction_140C7DAA0(VM* vm)
{
    int count = Count(vm);
    Vector* start = VectorArg(vm->args[1]);
    Vector* end = VectorArg(vm->args[2]);
    void* ignore;
    bool valid;
    if (vm->args[3].type == 0x1000001)
    {
        ignore = nullptr;
        valid = true;
    }
    else
    {
        Value arg = vm->args[3];
        ignore = CastType(vm, &arg, &g_EntityTag_1423A29D0);
        valid = ignore != nullptr;
    }
    int result;
    if (valid)
    {
        void* other = nullptr;
        if (count >= 5)
        {
            Value arg = vm->args[4];
            other = arg.type == 0x1000001 ? nullptr : CastType(vm->args, &arg, &g_EntityTag_1423A29D0);
        }
        Filter filter;
        filter.table = &g_FilterTable_1414F5BE0;
        filter.group = 0;
        filter.second = nullptr;
        filter.ignore = ignore;
        filter.flags = 0;
        if (other)
            filter.second = other;
        Ray ray;
        ray.transform = nullptr;
        InitLineRay_1401D1EB0(&ray, start, end);
        ray.tail = 0;
        filter.group = 0;
        Trace trace;
        g_EngineTrace_14D4EC380->TraceRay(&ray, 0x2000b, &filter, &trace);
        if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
            DrawTrace_140B37D60(&trace, end);
        PushFloat_141061DA0(vm, trace.fractionLeftSolid == 0 || !trace.startSolid ? trace.fraction : 0.0f);
        result = 1;
    }
    else
    {
        Warn_1408DDB70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
        result = -1;
    }
    return Finish(vm, result);
}
} // namespace src_u7

// --- Merged from sw1_trace_line_large.cpp ---
namespace src_u8 {
// Server trace line.

namespace
{
using namespace ScriptBinding;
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
static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    const float x = ray->delta.x = end->x - start->x;
    const float y = ray->delta.y = end->y - start->y;
    const float z = ray->delta.z = end->z - start->z;
    ray->isSwept = x * x + y * y + z * z != 0.0f;
    ray->extentYZ = 0;
    ray->extentX = 0;
    ray->extentPaddingAndAxisX = 0;
    ray->axisY = 0;
    ray->axisZAndPadding = 0x3f800000;
    ray->transform = nullptr;
    ray->isRay = true;
    ray->flags = 0;
    ray->user = nullptr;
    ray->offsetYZ = 0;
    ray->offsetX = 0;
    ray->start.x = start->x;
    ray->start.y = start->y;
    ray->start.z = start->z;
    ray->startPadding = 0;
    ray->deltaPadding = 0;
    ray->offsetPadding = 0;
}


struct Trace
{
    u8 prefix[0x30];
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
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

struct Filter
{
    void** table;
    int group;
    void* ignore;
    void* second;
    int flags;
};

extern "C" void* g_FilterTable_1414F5BE0;
}
 
// @decomp va=0x140c41e00 symbol=TraceLine_140C41E00 status=cleaned name=TraceLine subsys=server_and_world
extern "C" DECOMP_NOINLINE void TraceLine_140C41E00(Vector* start, Vector* end, int mask,
    void* ignore, int group, int flags, int type, Trace* trace, void* second)
{
    Filter filter;
    filter.table = &g_FilterTable_1414F5BE0;
    filter.ignore = ignore;
    filter.flags = group;
    filter.group = 0;
    filter.second = nullptr;
    if (second)
        filter.second = second;
    Ray ray;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, start, end);
    ray.tail = flags;
    filter.group = type;
    g_EngineTrace_14D4EC380->TraceRay(&ray, mask, &filter, trace);
    if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
        DrawTrace_140B37D60(trace, end);
}
} // namespace src_u8

// --- Merged from sw1_trace_lines_job_large.cpp ---
namespace src_u9 {
// Server trace lines job.

namespace
{
using namespace ScriptBinding;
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
static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    const float x = ray->delta.x = end->x - start->x;
    const float y = ray->delta.y = end->y - start->y;
    const float z = ray->delta.z = end->z - start->z;
    ray->isSwept = x * x + y * y + z * z != 0.0f;
    ray->extentYZ = 0;
    ray->extentX = 0;
    ray->extentPaddingAndAxisX = 0;
    ray->axisY = 0;
    ray->axisZAndPadding = 0x3f800000;
    ray->transform = nullptr;
    ray->isRay = true;
    ray->flags = 0;
    ray->user = nullptr;
    ray->offsetYZ = 0;
    ray->offsetX = 0;
    ray->start.x = start->x;
    ray->start.y = start->y;
    ray->start.z = start->z;
    ray->startPadding = 0;
    ray->deltaPadding = 0;
    ray->offsetPadding = 0;
}


struct Trace
{
    u8 prefix[0x30];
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
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

struct Filter
{
    void** table;
    int group;
    void* ignore;
    void* second;
    int flags;
};

extern "C" void* g_FilterTable_1414F5BE0;
extern "C" int g_Count_165C41B28;
extern "C" long g_Clear_165C41B60;
extern "C" Vector* g_Starts_165C41B10;
extern "C" Vector* g_Ends_165C41B30;
extern "C" int g_Mask_165C41B50;
extern "C" int g_Group_165C41B54;
extern "C" void* g_Ignore_165C41B58;
}

// @decomp va=0x140c49b90 symbol=TraceLinesJob_140C49B90 status=cleaned name=TraceLinesJob subsys=server_and_world
extern "C" DECOMP_NOINLINE void TraceLinesJob_140C49B90(void* context)
{
    int chunk = g_Count_165C41B28 / 2;
    int first = int(reinterpret_cast<size_t>(context)) * chunk;
    int last = first + chunk;
    if (last >= g_Count_165C41B28)
        last = g_Count_165C41B28;
    for (int i = first; i < last; ++i)
    {
        if (_InterlockedCompareExchange(&g_Clear_165C41B60, 1, 1))
            break;
        Vector* end = g_Ends_165C41B30 + i;
        int mask = g_Mask_165C41B50;
        Filter filter;
        filter.group = 0;
        filter.table = &g_FilterTable_1414F5BE0;
        filter.ignore = g_Ignore_165C41B58;
        filter.second = nullptr;
        filter.flags = g_Group_165C41B54;
        Ray ray;
        ray.transform = nullptr;
        InitLineRay_1401D1EB0(&ray, g_Starts_165C41B10 + i, end);
        ray.tail = 0;
        filter.group = 1;
        Trace trace;
        g_EngineTrace_14D4EC380->TraceRay(&ray, mask, &filter, &trace);
        if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
            DrawTrace_140B37D60(&trace, end);
        if (trace.fraction == 1.0f)
        {
            _InterlockedExchange(&g_Clear_165C41B60, 1);
            break;
        }
    }
}
} // namespace src_u9

// --- Merged from sw1_trace_world_hull_large.cpp ---
namespace src_u10 {
// Server trace world hull.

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
    u8 prefix[0x30];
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
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
}

// @decomp va=0x140c41ed0 symbol=TraceWorldHull_140C41ED0 status=cleaned name=TraceWorldHull subsys=server_and_world
extern "C" DECOMP_NOINLINE void TraceWorldHull_140C41ED0(Vector* start, Vector* end, Vector* mins, Vector* maxs,
    int mask, Trace* trace)
{
    Vector up = {0, 0, 1.0f};
    Ray ray;
    ray.transform = nullptr;
    InitHullRay_140229510(&ray, start, end, mins, maxs, &up);
    g_EngineTrace_14D4EC380->TraceWorld(&ray, mask, trace);
    if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
        DrawTrace_140B37D60(trace, end);
}
} // namespace src_u10

// --- Merged from sw1_trace_world_large.cpp ---
namespace src_u11 {
// Server script trace world.

namespace
{
using namespace ScriptBinding;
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
static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    const float x = ray->delta.x = end->x - start->x;
    const float y = ray->delta.y = end->y - start->y;
    const float z = ray->delta.z = end->z - start->z;
    ray->isSwept = x * x + y * y + z * z != 0.0f;
    ray->extentYZ = 0;
    ray->extentX = 0;
    ray->extentPaddingAndAxisX = 0;
    ray->axisY = 0;
    ray->axisZAndPadding = 0x3f800000;
    ray->transform = nullptr;
    ray->isRay = true;
    ray->flags = 0;
    ray->user = nullptr;
    ray->offsetYZ = 0;
    ray->offsetX = 0;
    ray->start.x = start->x;
    ray->start.y = start->y;
    ray->start.z = start->z;
    ray->startPadding = 0;
    ray->deltaPadding = 0;
    ray->offsetPadding = 0;
}


struct Trace
{
    u8 prefix[0x30];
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
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

extern "C" int g_TraceType_142394D18;
extern "C" void NewStruct_141063280(VM*, int);
extern "C" void PushTrace_140C488F0(VM*, Trace*);
}

// @decomp va=0x140c7d940 symbol=Script_TraceWorld_140C7D940 status=cleaned name=Script_TraceWorld subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_TraceWorld_140C7D940(VM* vm)
{
    Vector* start = VectorArg(vm->args[1]);
    Vector* end = VectorArg(vm->args[2]);
    int mask = 0x2400b;
    if (Count(vm) >= 4)
    {
        const Value& arg = vm->args[3];
        if (arg.type & 0x4000000)
            mask = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    }
    Ray ray;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, start, end);
    ray.tail = 0;
    Trace trace;
    g_EngineTrace_14D4EC380->TraceWorld(&ray, mask, &trace);
    if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
        DrawTrace_140B37D60(&trace, end);
    NewStruct_141063280(vm, g_TraceType_142394D18);
    PushTrace_140C488F0(vm, &trace);
    SharedState* state = vm->shared;
    if (state->hasError)
    {
        SQ_HandleError_141055B50(state->errorHandler, vm);
        return -1;
    }
    return 1;
}
} // namespace src_u11

// --- Merged from sw1_vector_move_large.cpp ---
namespace src_u12 {
// Server start vector move.

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte gap[0x64];
    struct Flags { byte pad[0x40]; short bits[65536]; }* flags;
};
struct Mover;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void UpdateMovement_140C217E0(Mover*, bool);
extern "C" void CalcAbsolutePosition_140D00790(Mover*);

struct Vector { float x, y, z; };
struct Mover
{
    struct Methods
    {
        void* slots[0x9c0/8];
        void (*Start)(Mover*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x230 - 0x5a];
    u32 flags;
    byte pad3[0x450 - 0x234];
    Vector absolute;
    byte pad4[0x554 - 0x45c];
    Vector local;
    byte pad5[0x14dc - 0x560];
    int moveMode;
    bool useLocal;
    byte pad6[3];
    Vector start;
    byte pad7[12];
    float startTime;
    byte pad8[12];
    Vector first, second;
    byte pad9[0x15cc - 0x1524];
    bool physics;

    bool Dirty() const { return (flags >> 11) & 1; }

    FORCEINLINE void Changed()
    {
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_globals_14D4EC368->flags->bits[id], 0x200);
    }

    FORCEINLINE void Set(Vector& dest, const Vector& source)
    {
        if (source.x != dest.x || source.y != dest.y || source.z != dest.z)
        {
            Changed();
            dest.x = source.x;
            dest.y = source.y;
            dest.z = source.z;
        }
    }
};
}

// @decomp va=0x140c23530 symbol=StartVectorMove_140C23530 status=cleaned name=StartVectorMove subsys=server_and_world
extern "C" DECOMP_NOINLINE void StartVectorMove_140C23530(Mover* self, const Vector& first, const Vector& second)
{
    if (self->physics)
        return Error_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
    UpdateMovement_140C217E0(self, true);
    if (self->moveMode != 3)
    {
        self->Changed();
        self->moveMode = 3;
    }
    if (self->useLocal)
        self->Set(self->start, self->local);
    else
    {
        if (self->Dirty())
            CalcAbsolutePosition_140D00790(self);
        self->Set(self->start, self->absolute);
    }
    self->Set(self->first, first);
    self->Set(self->second, second);
    const float& time = g_globals_14D4EC368->time;
    if (self->startTime != time)
    {
        self->Changed();
        self->startTime = time;
    }
    self->methods->Start(self);
}
} // namespace src_u12

// --- Merged from sw2_highlight_140D160E0_large.cpp ---
namespace src_u13 {
// Server script get highlight.

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_HighlightError_141433EF0[];

// @decomp va=0x140d160e0 symbol=Script_GetHighlight_140D160E0 status=cleaned name=Script_GetHighlight subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_GetHighlight_140D160E0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    float value;
    if (unsigned(index) <= 7)
        value = static_cast<float>(static_cast<int>(((reinterpret_cast<volatile unsigned*>(static_cast<u8*>(entity) + 0x1e0)[index] >> 16) & 255))) * 8.0f / 255.0f;
    else
    {
        ScriptError_1408DDB70(g_HighlightError_141433EF0, 8, index);
        value = 0;
    }
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000004;
    result.number = value;
    return Push(vm, result);
}
} // namespace src_u13

// --- Merged from sw2_nearest_node_large.cpp ---
namespace src_u14 {
// Server find nearest node.

namespace
{
struct Point { float x, y, z; };
struct Node
{
    Point origin;
    byte reserved[8];
};
struct Network
{
    byte pad[0x1048];
    Node* nodes;
    unsigned count;
};
extern Network* network_14D4ECF30;
extern void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140cb51c0 symbol=FindNearestNode_140CB51C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int FindNearestNode_140CB51C0(const Point& origin)
{
    if (!network_14D4ECF30)
    {
        Error_1408DDB70("AI Node Network not loaded. Calling this function is not valid at this time, please defer it");
        return 0;
    }

    float best = 640000.0f;
    int nearest = -1;
    for (unsigned i = 0; i < network_14D4ECF30->count; ++i)
    {
        const Point& point = network_14D4ECF30->nodes[i].origin;
        float dx = point.x - origin.x;
        float dy = point.y - origin.y;
        float dz = point.z - origin.z;
        float distance = dx * dx + dy * dy + dz * dz;
        if (distance < best)
        {
            best = distance;
            nearest = i;
        }
    }
    return nearest;
}
} // namespace src_u14

// --- Merged from sw2_set_value_large.cpp ---
namespace src_u15 {
// Server VScript binding for set entity value.

using namespace ScriptBinding;
extern "C" void Invalidate_140B5DFD0(void*, int);
extern "C" void Update_140CCCCA0(void*);
extern "C" void Refresh_140B4E700(void*);

// @decomp va=0x140d21b00 symbol=SQ_SetEntityValue_140D21B00 status=cleaned name=SQ_SetEntityValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetEntityValue_140D21B00(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value& arg = vm->args[1];
    float value = arg.type == 0x05000004 ? arg.number : float(arg.integer);
    void* entity = receiver;
    float& current = *reinterpret_cast<float*>(static_cast<u8*>(entity) + 0xfe4);
    if (current != value)
    {
        current = value;
        Invalidate_140B5DFD0(entity, 8);
        Update_140CCCCA0(entity);
    }
    Refresh_140B4E700(entity);
    return Finish(vm, 0);
}
} // namespace src_u15

// --- Merged from sw2_shuffle_large.cpp ---
namespace src_u16 {
// Server shuffle entities.

namespace
{
struct Entity;
using RandomRange = std::_Rng_from_urng<ptrdiff_t, std::mt19937>;
}

// @decomp va=0x140d27ca0 symbol=ShuffleEntities_140D27CA0 status=cleaned name=ShuffleEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE void ShuffleEntities_140D27CA0(Entity** first, Entity** last, RandomRange& random)
{
    if (first == last)
        return;

    Entity** current = first;
    for (ptrdiff_t index = 1; ++current != last; ++index)
    {
        ptrdiff_t other = random(index + 1);
        if (other != index)
            std::iter_swap(current, first + other);
    }
}
} // namespace src_u16

// --- Merged from sw2_view_cone_large.cpp ---
namespace src_u17 {
// Server CBaseCombatCharacter helper: in view cone.

namespace CombatVision
{
struct Vector
{
    float x, y, z;
    FORCEINLINE float Dot(const Vector& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }
};
struct Entity;
struct Methods
{
    void* reserved[149];
    Vector* (*eyePosition)(Entity*, Vector*);
    void* gap[165];
    Vector* (*forward)(Entity*, Vector*);
};
struct Entity
{
    Methods* methods;
    byte pad[0x15f8 - 8];
    float fieldOfView;
};
}
using namespace CombatVision;

// @decomp va=0x140cd4840 symbol=InViewCone_140CD4840 status=cleaned name=CBaseCombatCharacter::vfunc_307 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool InViewCone_140CD4840(Entity* entity, const Vector& point)
{
    Vector eye;
    entity->methods->eyePosition(entity, &eye);
    eye.z = point.z;
    float limit = entity->fieldOfView;
    Vector temp;
    const Vector& forward = *entity->methods->forward(entity, &temp);
    Vector delta = { point.x - eye.x, point.y - eye.y, point.z - eye.z };
    float dot = delta.Dot(forward);
    if (limit <= 0)
    {
        if (dot > 0)
            return true;
        return delta.Dot(delta) * limit * limit >= dot * dot;
    }
    if (dot < 0)
        return false;
    return dot * dot >= delta.Dot(delta) * limit * limit;
}
} // namespace src_u17

// --- Merged from sw4_event_group_large.cpp ---
namespace src_u18 {
// Server update group.

namespace ServerEvents
{
struct Entry
{
    unsigned id;
    float remaining;
    float decay;
    unsigned flags;
    unsigned priority;
};

struct Group
{
    Entry entries[10];
    s64 count;
    unsigned flags;
    unsigned previous;
    unsigned highest;
    int event;
};

struct State
{
    Group groups[30];
    byte pad[0x1a48 - 30 * sizeof(Group)];
    bool dirty;
};
extern float elapsed_165D2CB8C;
}
using namespace ServerEvents;

// @decomp va=0x140e218d0 symbol=UpdateGroup_140E218D0 status=cleaned name=UpdateGroup subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateGroup_140E218D0(State* self, int index)
{
    auto& group = self->groups[index];
    bool wasActive = (group.flags & 0x8000) != 0;
    group.flags = 0;
    group.highest = 0;
    group.event = -1;
    unsigned active = 0;
    for (s64 i = group.count; i > 0;)
    {
        auto& entry = group.entries[--i];
        entry.remaining -= elapsed_165D2CB8C * entry.decay;
        if (entry.remaining < 0.001f)
        {
            if (group.count > 0)
            {
                if (i != group.count - 1)
                    entry = group.entries[group.count - 1];
                --group.count;
            }
        }
        else if (entry.flags & 0x8000)
        {
            group.flags |= entry.flags;
            unsigned highest = static_cast<volatile Group&>(group).highest;
            unsigned priority = static_cast<volatile Entry&>(entry).priority;
            group.highest = priority < highest ? highest : priority;
            ++active;
        }
    }
    if ((group.flags & 0x38) == 0x38)
        group.flags |= 0x40;
    if (active)
    {
        if (active > 1)
            group.flags |= 1;
        if (group.previous && group.highest != group.previous)
        {
            group.event = 78;
            self->dirty = true;
        }
        else if (group.flags & 0x10000)
        {
            group.event = 77;
            self->dirty = true;
        }
    }
    else if (wasActive)
    {
        group.event = 79;
        self->dirty = true;
    }
}
} // namespace src_u18

// --- Merged from sw4_proximity_large.cpp ---
namespace src_u19 {
// Server measure proximity.

namespace TriggerProximity
{
struct Slot { byte* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    FORCEINLINE byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

struct Vector { float x,y,z; };
struct Globals { byte pad[16]; float time; };
struct Touch
{
    Handle entity;
    byte pad[12];
    Touch* next;
};
struct TouchList;
struct TouchMethods
{
    void* unused;
    Touch* (*Lookup)(TouchList*, byte*);
};
struct TouchList { TouchMethods* methods; };
extern TouchList* list_14238DC90;
extern Globals* globals_14D4EC368;
extern void Fire_140D85500(byte*, float, byte*, byte*);
extern void Schedule_140B5CEC0(byte*, float, const char*);

template<typename T>
static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}

static FORCEINLINE float Square(float v) { return v * v; }
}
using namespace TriggerProximity;

// @decomp va=0x140e2fbf0 symbol=MeasureProximity_140E2FBF0 status=cleaned name=MeasureProximity subsys=server_and_world
extern "C" DECOMP_NOINLINE void MeasureProximity_140E2FBF0(byte* self)
{
    Handle& target = Field<Handle>(self, 0xce0);
    if (target.Get() && Field<short>(target.Get(), 0x58) != -1)
    {
        byte* nearest = nullptr;
        float best = Field<float>(self, 0xcf0) + 100.f;
        if ((byte(Field<u32>(self, 0x22c) >> 1) & 1) && list_14238DC90)
        {
            Touch* head = list_14238DC90->methods->Lookup(list_14238DC90, self);
            if (head)
            {
                for (Touch* link = head->next; link != head; link = link->next)
                {
                    byte* entity = link->entity.Get();
                    using PassesFilter = bool (*)(byte*, byte*);
                    if (!entity || !(*reinterpret_cast<PassesFilter**>(self))[281](self, entity))
                        continue;
                    const Vector& a = Field<Vector>(entity, 0x554);
                    const Vector& b = Field<Vector>(target.Get(), 0x554);
                    float sum = Square(a.x-b.x) + Square(a.y-b.y) + Square(a.z-b.z);
                    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(sum)));
                    if (distance < best)
                    {
                        best = distance;
                        nearest = entity;
                    }
                }
            }
        }
        float radius = Field<float>(self, 0xcf0);
        if (best <= radius)
        {
            float fraction = best / radius;
            if (fraction != Field<float>(self, 0xd00))
                Fire_140D85500(self + 0xcf8, fraction, nearest, self);
        }
        Schedule_140B5CEC0(self, globals_14D4EC368->time, nullptr);
    }
    else
    {
        Field<void*>(self, 0x38) = nullptr;
        Schedule_140B5CEC0(self, -1.f, nullptr);
    }
}
} // namespace src_u19

// --- Merged from sw4_script_updates_large.cpp ---
namespace src_u20 {
// Server script entity.
using namespace ScriptBinding;

extern float GetFraction_140BF8FD0(void*);
extern void PushBool_141061CD0(VM*, int);
extern float* globals_14D4EC368;

// @decomp va=0x140e6cf30 symbol=ScriptEntity_140E6CF30 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E6CF30(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    PushBool_141061CD0(vm, GetFraction_140BF8FD0(receiver) < 1.0f);
    return Finish(vm, 1);
}

// @decomp va=0x140e6e4a0 symbol=ScriptEntity_140E6E4A0 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E6E4A0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    float& time = *reinterpret_cast<float*>(static_cast<byte*>(receiver) + 0x6c2c);
    time = time > globals_14D4EC368[4] ? time : globals_14D4EC368[4];
    return Finish(vm, 0);
}
} // namespace src_u20

// --- Merged from sw4_server_utils_large.cpp ---
namespace src_u21 {
// Server CPrecacheOtherList helpers: dispatch trace impact and destroy precache other list.

namespace GameUtils
{
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);
extern "C" u64* Options_1401B5A00();
extern char text_16A3370F0[1024];
struct Entity;
struct Trace;
struct Methods
{
    void* first[0x100 / 8];
    unsigned (*Capabilities)(Entity*);
    void* second[(0x228 - 0x108) / 8];
    bool (*IsTriggered)(Entity*, Entity*);
    void* third[(0x2d8 - 0x230) / 8];
    void (*Impact)(Entity*, Entity*, Trace*, void*, void*, u16, int, int, int, void*, void*);
};
struct Entity { Methods* methods; char pad[0x50]; short index; };
struct Trace
{
    char pad[0x10];
    byte position[16];
    byte normal[16];
    float fraction;
    char reserved[0x14];
    byte surface;
    byte unused;
    byte flags;
    byte more[0x15];
    Entity* entity;
    int extra;
    int hitbox;
};
extern byte* globals_14D4EC368;
extern void DestroyList_1404800A0(void*);
extern byte methods_1414D92F8;
extern void DestroySystem_140BBF470(void*);
extern void Free_14117FCF0(void*, size_t);
}
using namespace GameUtils;

// @decomp va=0x140e38f20 symbol=DispatchTraceImpact_140E38F20 status=cleaned name=DispatchTraceImpact subsys=server_and_world
extern "C" DECOMP_NOINLINE bool DispatchTraceImpact_140E38F20(Trace* trace, int, int type, void* source, void* context)
{
    Entity* entity = trace->entity;
    if (!entity || entity->index == -1)
        return false;
    byte* data = *reinterpret_cast<byte**>(globals_14D4EC368 + 0x78);
    if (!reinterpret_cast<short*>(data + 0x40)[entity->index] || (trace->flags & 4) || trace->fraction == 1.0f)
        return false;
    entity->methods->Impact(entity, entity, trace, trace->position, trace->normal, trace->surface,
                            trace->hitbox, 2, type, source, context);
    return true;
}

// @decomp va=0x140e38ff0 symbol=DestroyPrecacheOtherList_140E38FF0 status=cleaned name=CPrecacheOtherList::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* DestroyPrecacheOtherList_140E38FF0(byte* self, unsigned flags)
{
    DestroyList_1404800A0(self + 0x18);
    *reinterpret_cast<void**>(self) = &methods_1414D92F8;
    DestroySystem_140BBF470(self);
    if (flags & 1)
        Free_14117FCF0(self, 0x78);
    return self;
}
} // namespace src_u21

// --- Merged from sw4_trigger_callbacks_large.cpp ---
namespace src_u22 {
// Server trigger once spawn, trigger hurt think, trigger hurt end touch, and related helpers.

namespace TriggerCallbacks
{
struct Entity;
struct Methods
{
    void* first[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
    void* skip[(0x418 - 0x2f0) / 8];
    void (*Touch)(Entity*, Entity*);
    void* entries[(0x8c8 - 0x420) / 8];
    bool (*PassesFilter)(Entity*, Entity*);
};
struct Entity
{
    Methods* methods;
    int handle;
    char pad[0x2c];
    void (*think)(Entity*);
    char state[0x450];
    void (*touch)(Entity*, Entity*);
    char rest[0x680];
    float wait;
};
struct Controller;
struct ControllerMethods
{
    void* first;
    void (*SetEventHandler)(Controller*, void*);
};
struct Controller { ControllerMethods* methods; };
struct Wind : Entity
{
    char reserved[0x30];
    Controller* controller;
    char handler[8];
};
struct Hurt : Entity
{
    char reserved[0x1c4];
    float damage;
    char more[0x68];
    char hurtEntities[32];
};
struct Globals { char pad[16]; float curtime; char more[20]; float time; };
extern Globals* gpGlobals_14D4EC368;
extern void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern void EndTouch_140E27840(Entity*, Entity*);
extern int HurtAllTouchers_140E29120(Hurt*, float);
extern int Find_140C7C040(void*, const int*);
extern void HurtEntity_140E28D50(Hurt*, Entity*, float);
extern void Restore_140CF9FD0(Entity*);
extern void Spawn_140CFA810(Entity*);
extern void InitTrigger_140E271F0(Entity*);
extern void MultiTouch_140E298C0(Entity*, Entity*);

static FORCEINLINE void SpawnOnce(Entity* self)
{
    Spawn_140CFA810(self);
    InitTrigger_140E271F0(self);
    if (self->wait == 0.0f)
        self->wait = 0.2f;
    self->touch = MultiTouch_140E298C0;
    self->wait = -1.0f;
}
}
using namespace TriggerCallbacks;

// @decomp va=0x140e29a70 symbol=TriggerOnceSpawn_140E29A70 status=cleaned name=CTriggerOnce::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerOnceSpawn_140E29A70(Entity* self)
{
    SpawnOnce(self);
}

// @decomp va=0x140e29050 symbol=TriggerHurtThink_140E29050 status=cleaned name=TriggerHurtThink subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerHurtThink_140E29050(Hurt* self)
{
    if (HurtAllTouchers_140E29120(self, 0.5f) <= 0)
        self->think = nullptr;
    else
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime + 0.5f, nullptr);
}

// @decomp va=0x140e290a0 symbol=TriggerHurtEndTouch_140E290A0 status=cleaned name=CTriggerHurt::vfunc_131 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerHurtEndTouch_140E290A0(Hurt* self, Entity* other)
{
    if (self->methods->PassesFilter(self, other))
    {
        int handle = other ? other->handle : -1;
        if (Find_140C7C040(self->hurtEntities, &handle) < 0)
            HurtEntity_140E28D50(self, other, float(self->damage * 0.5));
    }
    EndTouch_140E27840(self, other);
}

// @decomp va=0x140e30720 symbol=TriggerWindOnRestore_140E30720 status=cleaned name=CTriggerWind::vfunc_40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerWindOnRestore_140E30720(Wind* self)
{
    Restore_140CF9FD0(self);
    if (self->controller)
        self->controller->methods->SetEventHandler(self->controller, self->handler);
}
} // namespace src_u22

// --- Merged from sw4_trigger_point_large.cpp ---
namespace src_u23 {
// Server trigger contains point.

namespace TriggerPoint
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
static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    const float x = ray->delta.x = end->x - start->x;
    const float y = ray->delta.y = end->y - start->y;
    const float z = ray->delta.z = end->z - start->z;
    ray->isSwept = x * x + y * y + z * z != 0.0f;
    ray->extentYZ = 0;
    ray->extentX = 0;
    ray->extentPaddingAndAxisX = 0;
    ray->axisY = 0;
    ray->axisZAndPadding = 0x3f800000;
    ray->transform = nullptr;
    ray->isRay = true;
    ray->flags = 0;
    ray->user = nullptr;
    ray->offsetYZ = 0;
    ray->offsetX = 0;
    ray->start.x = start->x;
    ray->start.y = start->y;
    ray->start.z = start->z;
    ray->startPadding = 0;
    ray->deltaPadding = 0;
    ray->offsetPadding = 0;
}

static FORCEINLINE bool Finite(float f)
{
    return (*reinterpret_cast<unsigned*>(&f) & 0x7f800000) != 0x7f800000;
}

static DECOMP_NOINLINE bool Valid_1401F9060(const Vector* pos)
{
    return Finite(pos->x) && Finite(pos->y) && Finite(pos->z);
}

struct Trace
{
    byte pad[0x34];
    int contents;
    byte rest[0x180 - 0x38];
};
struct Collision
{
    struct Methods
    {
        void* reserved[7];
        void (*Bounds)(Collision*, Vector*, Vector*);
    }* methods;
};
struct Trigger
{
    byte pad[0x10];
    Collision* collision;
    byte fields[0x350 - 0x18];
    unsigned flags;
};
struct EngineTrace
{
    struct Methods
    {
        void* reserved[2];
        void (*ClipRay)(EngineTrace*, Ray*, int, Collision*, Trace*);
    }* methods;
};
extern EngineTrace* engineTrace_14D4EC380;
extern "C" void Error_1408DDB70(const char*, ...);
}
using namespace TriggerPoint;

// @decomp va=0x140e27b00 symbol=TriggerContainsPoint_140E27B00 status=cleaned name=TriggerContainsPoint subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TriggerContainsPoint_140E27B00(Trigger* self, const Vector* pos)
{
    if (!Valid_1401F9060(pos)
        || !(pos->x >= -65536.0f && pos->x <= 65536.0f
          && pos->y >= -65536.0f && pos->y <= 65536.0f
          && pos->z >= -65536.0f && pos->z <= 65536.0f))
    {
        Error_1408DDB70("Given point is out of bounds: <%f, %f, %f>", pos->x, pos->y, pos->z);
        return false;
    }
    if (static_cast<byte>(self->flags >> 7) & 1)
    {
        Vector mins, maxs;
        self->collision->methods->Bounds(self->collision, &mins, &maxs);
        if (pos->x > maxs.x || pos->x < mins.x
            || pos->y > maxs.y || pos->y < mins.y
            || pos->z > maxs.z || pos->z < mins.z)
            return false;
        return true;
    }
    Ray ray;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, pos, pos);
    Trace trace;
    constexpr int mask = 0x200420b;
    engineTrace_14D4EC380->methods->ClipRay(engineTrace_14D4EC380, &ray, mask, self->collision, &trace);
    return (trace.contents & mask) != 0;
}
} // namespace src_u23
