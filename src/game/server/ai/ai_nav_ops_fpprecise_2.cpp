// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

// --- Merged from ai_nav_ops_fpprecise_4.cpp ---
namespace ag_u0 {
// Source Engine AI assault, range check, and deflection helpers (/fp:precise).

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
};

struct EntBounds
{
    u8    pad[0x10];
    float minX, minY, minZ;
    float maxX, maxY, maxZ;
};

struct BaseEnt;
struct EntEntry
{
    BaseEnt* entity;
    u32      serial;
    u8       pad[0x24];
};
static_assert(sizeof(EntEntry) == 0x30, "EntEntry size");
} // namespace

extern "C" EntEntry g_Entities_14241f1a8[];

namespace
{
struct Handle
{
    unsigned value;

    BaseEnt* Get() const
    {
        if (value == ~0u)
            return nullptr;
        EntEntry& entry = g_Entities_14241f1a8[value == ~0u ? 65535 : static_cast<int>(value & 65535)];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};

struct BaseEnt
{
    struct Methods
    {
        void* slots[115];
        bool(__fastcall* StopsDeflection)(BaseEnt*);
    }* methods;
    u8        pad_08[0x228];
    u32       flags230;
    u8        pad_234[0xdc];
    Handle    owner310;
    u8        pad_314[0x14];
    EntBounds bounds328;
    u8        pad_350[0xf18 + 0x10c];
    bool      solid1374;
    u8        pad_1375[0x13db];
    u32       state2750;
};
static_assert(__builtin_offsetof(BaseEnt, owner310) == 0x310, "owner310");
static_assert(__builtin_offsetof(BaseEnt, bounds328) == 0x328, "bounds328");
static_assert(__builtin_offsetof(BaseEnt, solid1374) == 0x1374, "solid1374");
static_assert(__builtin_offsetof(BaseEnt, state2750) == 0x2750, "state2750");

struct TargetMemory
{
    u8     pad[0x44];
    Handle handle;
};

struct RangeNPC
{
    struct Methods
    {
        void* slots[127];
        BaseEnt*(__fastcall* GetEnemy)(RangeNPC*);
        void* more[203];
        TargetMemory*(__fastcall* GetTargetMemory)(RangeNPC*);
        void* remaining[108];
        bool(__fastcall* CheckEnemy)(RangeNPC*, BaseEnt*);
    }* methods;
    u8  base[0x59a0 - 8];
    s32 schedule;
    u8  scheduleState[0x5a38 - 0x59a4];
    u32 conditions;
    u8  rangeState[0x5ba0 - 0x5a3c];
    float distance;
};

struct AssaultNPC
{
    struct Methods
    {
        void* slots[361];
        float(__fastcall* GetWidth)(AssaultNPC*);
        float(__fastcall* GetHeight)(AssaultNPC*);
    }* methods;
    u8   base[0x230 - 8];
    u32  flags;
    u8   positionState[0x450 - 0x234];
    Vec3 position;
};

struct AssaultBehavior
{
    void*       methods;
    AssaultNPC* owner;
    u8          pad[0xa4 - 0x10];
    float       radius;
    float       height;
    float       overrideRadius;
};

struct DeflectionEnum
{
    void*      methods;
    BaseEnt*   mover;
    BaseEnt*   ignore;
    BaseEnt*   blocker;
    EntBounds* obstacles[32];
    s32        count;
};
} // namespace

extern "C" {
float       __fastcall sub_140cb6320(RangeNPC* self);
float       __fastcall sub_140cb6450(RangeNPC* self);
void        __fastcall sub_140d00790(AssaultNPC* npc);
const Vec3& __fastcall sub_140ee0210(AssaultBehavior* self);
}

// Check whether the NPC is within the assault behavior target radius and height.
// @decomp va=0x140ee0060 symbol=CAI_AssaultBehavior_IsWithinGoal_nm4 status=cleaned name=sub_140ee0060 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_AssaultBehavior_IsWithinGoal_nm4(AssaultBehavior* self)
{
    AssaultNPC* npc = self->owner;
    float radius = self->overrideRadius;
    if (radius == 0.0f)
    {
        const float difference = self->radius - npc->methods->GetWidth(npc);
        radius = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(difference), _mm_set_ss(4.0f)));
    }
    else
    {
        radius = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(radius), _mm_set_ss(self->radius)));
    }

    float height = npc->methods->GetHeight(npc) * 0.5f;
    if (!(height > radius))
        height = self->height;

    if (static_cast<u8>(npc->flags >> 11) & 1)
        sub_140d00790(npc);
    const Vec3& target = sub_140ee0210(self);
    const float dz = float(fabs(double(npc->position.z - target.z)));
    if (height >= dz)
    {
        const float dx = npc->position.x - target.x;
        const float dy = npc->position.y - target.y;
        if (dx * dx + dy * dy <= radius * radius)
            return true;
    }
    return false;
}

// Select range schedule transition based on enemy distance and target state.
// @decomp va=0x140ed98f0 symbol=CAI_RangeNPC_SelectSchedule_nm4 status=cleaned name=sub_140ed98f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_RangeNPC_SelectSchedule_nm4(RangeNPC* __restrict self)
{
    BaseEnt* enemy = self->methods->GetEnemy(self);
    if (enemy)
    {
        BaseEnt* target = self->methods->GetTargetMemory(self)->handle.Get();
        if (target && target->state2750 - 1 > 4)
        {
            if (self->schedule == 35)
            {
                const float range = sub_140cb6320(self);
                if (self->distance > range &&
                    !(static_cast<u8>(self->conditions >> 3) & 1) &&
                    !self->methods->CheckEnemy(self, enemy))
                    return 34;
            }
            else
            {
                const float range = sub_140cb6450(self);
                if (self->distance > range)
                    return 35;
            }
        }
    }
    return 0;
}

// Enumerate entities that obstruct or deflect movement.
// @decomp va=0x140eec700 symbol=CAI_DeflectionEnum_EnumElement_nm4 status=cleaned name=sub_140eec700 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_DeflectionEnum_EnumElement_nm4(DeflectionEnum* self, BaseEnt* entity)
{
    if (entity)
    {
        if (entity->methods->StopsDeflection(entity) && !entity->solid1374)
        {
            self->blocker = entity;
        }
        else
        {
            const BaseEnt* mover = self->mover;
            if (entity != mover && (static_cast<u8>(entity->flags230 >> 27) & 1) &&
                entity->owner310.Get() != mover && entity != self->ignore)
            {
                EntBounds* bounds = &entity->bounds328;
                const float x = bounds->maxX - bounds->minX;
                const float y = bounds->maxY - bounds->minY;
                const float diagonal = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y * y + x * x + 0.0f)));
                if (!(0.0f >= diagonal * 0.5f))
                {
                    self->obstacles[self->count++] = bounds;
                    return self->count >= 32;
                }
            }
        }
    }
    return 0;
}
} // namespace ag_u0

// --- Merged from ai_nav_ops_fpprecise_5.cpp ---
namespace ag_u1 {
// Source Engine AI and navigation helpers (/fp:precise).

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
};

struct SortKey
{
    u64   pad_00;
    s32   prio08;
    u8    flag0c;
    u8    pad_0d[3];
    float dist10;
    float val14;
};

struct BaseEnt;
struct EntEntry
{
    BaseEnt* entity;
    u32      serial;
    u8       pad[0x24];
};
static_assert(sizeof(EntEntry) == 0x30, "EntEntry size");

struct MotionObj
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual bool IsMoving() = 0;
};

struct Handle32
{
    u32 value;

    BaseEnt* Get() const;
};

struct BaseEnt
{
    void**     vtbl;
    u8         pad_08[0x308];
    Handle32   owner310;
    u8         pad_314[0xa4];
    MotionObj* motion3b8;
    u8         pad_3c0[0x1d4];
    s32        team594;
    u8         pad_598[0x57c];
    Vec3       prevPosB14;
    bool       activeB20;
    u8         pad_b21[0x57df];
    s32        state6300;
};

union FrameTime
{
    u32   bits;
    float seconds;
};

struct Countdown
{
    s32   event;
    float expires;
};

struct SquadGroup
{
    u8        pad_00[0x100];
    Countdown timers[2];
};

struct ReactNPC
{
    u8          pad_00[0x5a34];
    u32         primaryConditions;
    u8          pad_5a38[4];
    u32         events;
    u8          pad_5a40[0x1bc];
    u8          flags;
    u8          pad_5bfd[0x1d3];
    SquadGroup* group;
    u8          pad_5dd8[0x140];
    FrameTime   eventTime;
};

struct Globals
{
    u8        pad_00[0x10];
    FrameTime time;
    u8        pad_14[0x20];
    s32       maxClients34;
    s32       maxPlayers38;
    u8        pad_3c[0x3c];
    u8*       world78;
};

struct EventSettings
{
    u8    pad_00[0x68];
    float duration;
};

struct FollowState
{
    u8    pad_00[0x50];
    u32   target50;
    u8    pad_54[0x30];
    u8    monitor84[24];
    bool  unreachable9c;
    u8    pad_9d[0x2f];
    float deadlineCc;
    bool  delayedD0;
    float minDelayD4;
    float maxDelayD8;
    u8    pad_dc[0x50];
    float tolerance12c;
};

struct RandomStream
{
    struct Methods
    {
        void* slots[2];
        float(__fastcall* Uniform)(RandomStream*, float, float);
    }* methods;
};
} // namespace

extern "C" {
extern EntEntry       g_Entities_14241f1a8[];
extern Globals*       g_pGlobals_14d4ec368;
extern EventSettings* g_Settings_1427BF078;
extern RandomStream   g_Random_14241d000;
extern Vec3           g_InvalidPt_141f06de0;

bool        __fastcall sub_140bb6920(s32 teamA, s32 teamB);
Vec3*       __fastcall sub_140bf78f0(BaseEnt* ent, Vec3* out);
bool        __fastcall sub_140e87730(BaseEnt* self, BaseEnt* target, void* a, void* b, Vec3* pos, float f1, float f2);
bool        __fastcall sub_140e9a340(BaseEnt* npc, BaseEnt* target);
void        __fastcall sub_140edd150(ReactNPC* self, s32 a, s32 b);
void        __fastcall sub_140ca4660(SquadGroup* grp, s32 ev, float dur);
void        __fastcall sub_140e80f20(void* monitor, void* target, float tol);
void        __fastcall sub_140b5cec0(BaseEnt* self, float nextThink, s32 ctx);
const Vec3* __fastcall sub_140b38600(BaseEnt* self);
void        __fastcall sub_140efb170(BaseEnt* self, bool active);
}

static FORCEINLINE BaseEnt* ResolveHandleUnreach(u32 handle)
{
    if (handle != ~0u)
    {
        u32 index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle & 0xffff));
        u32 serial = handle >> 16;
        EntEntry& info = g_Entities_14241f1a8[index];
        return (info.serial == serial) ? info.entity : nullptr;
    }
    return nullptr;
}

inline BaseEnt* Handle32::Get() const
{
    if (value == ~0u)
        return nullptr;
    EntEntry& entry = g_Entities_14241f1a8[value == ~0u ? 65535 : static_cast<s32>(value & 65535)];
    return entry.serial == (value >> 16) ? entry.entity : nullptr;
}

// @decomp va=0x140e87b80 symbol=shared_vfunc_e87b80 status=cleaned name=shared_vfunc_e87b80 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool shared_vfunc_e87b80(BaseEnt* self, void* a, void* b, float f1, float f2, bool checkTeam)
{
    for (s32 i = 1; i <= g_pGlobals_14d4ec368->maxPlayers38; ++i)
    {
        if (i <= 0 || i > g_pGlobals_14d4ec368->maxClients34 || static_cast<s16>(i) == -1)
            continue;
        BaseEnt* player = *reinterpret_cast<BaseEnt**>(g_pGlobals_14d4ec368->world78 + static_cast<s64>(static_cast<s16>(i)) * 8 + 0x3c040);
        if (!player || player->state6300 == 2)
            continue;
        if (checkTeam)
        {
            using GetLifeFn = s32(__fastcall*)(BaseEnt*);
            if (reinterpret_cast<GetLifeFn>(player->vtbl[0x1e8 / 8])(player) != 3 && player->team594 >= 2)
            {
                if (sub_140bb6920(self->team594, player->team594))
                    continue;
            }
        }
        Vec3 center;
        Vec3* p = sub_140bf78f0(player, &center);
        if (sub_140e87730(self, player, a, b, p, f1, f2))
            return true;
    }
    return false;
}

// @decomp va=0x140e8bc40 symbol=sub_140e8bc40 status=cleaned name=sub_140e8bc40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 sub_140e8bc40(const SortKey* a, const SortKey* b)
{
    s32 diff = a->prio08 - b->prio08;
    if (diff != 0)
        return diff;
    if (a->flag0c == 0)
        return (b->flag0c != 0) ? 1 : 0;
    if (b->flag0c == 0)
        return -1;
    if (a->dist10 < 0.0f)
        return (b->dist10 < 0.0f) ? 0 : 1;
    if (b->dist10 < 0.0f)
        return -1;
    if (a->val14 < 600.0f)
    {
        if (b->val14 >= 600.0f)
            return -1;
    }
    if (b->val14 < 600.0f && a->val14 >= 600.0f)
        return 1;
    if (a->dist10 > b->dist10)
        return -1;
    return (b->dist10 > a->dist10) ? 1 : 0;
}

// @decomp va=0x140edc4a0 symbol=sub_140edc4a0 status=cleaned name=sub_140edc4a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 sub_140edc4a0(ReactNPC* self)
{
    if (!(self->primaryConditions & 0x18000) && (self->flags & 8) && (static_cast<u8>(self->events >> 6) & 1))
    {
        const Globals* frame = g_pGlobals_14d4ec368;
        self->eventTime.bits = frame->time.bits;
        SquadGroup* group = self->group;
        if (group)
        {
            const float time = frame->time.seconds;
            for (s64 i = 0; i < 2; ++i)
            {
                if (group->timers[i].expires > time && group->timers[i].event == 5)
                    return 0;
            }
            const s32 event = 5;
            sub_140edd150(self, event, event);
            sub_140ca4660(self->group, event, g_Settings_1427BF078->duration);
        }
        return 97;
    }
    return 0;
}

// @decomp va=0x140ee2a90 symbol=sub_140ee2a90 status=cleaned name=sub_140ee2a90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void sub_140ee2a90(FollowState* self, bool delay)
{
    self->unreachable9c = true;
    sub_140e80f20(self->monitor84, ResolveHandleUnreach(self->target50), self->tolerance12c);
    if (delay)
    {
        self->delayedD0 = true;
        float duration = self->maxDelayD8 != 0.0f ?
            g_Random_14241d000.methods->Uniform(&g_Random_14241d000, self->minDelayD4, self->maxDelayD8) :
            self->minDelayD4;
        self->deadlineCc = g_pGlobals_14d4ec368->time.seconds + duration;
    }
    else
    {
        self->delayedD0 = false;
    }
}

// @decomp va=0x140efafe0 symbol=sub_140efafe0 status=cleaned name=sub_140efafe0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void sub_140efafe0(BaseEnt* self)
{
    sub_140b5cec0(self, g_pGlobals_14d4ec368->time.seconds + 0.5f, 0);
    const u32 handle = self->owner310.value;
    if (handle == ~0u)
        return;
    const EntEntry& entry = g_Entities_14241f1a8[static_cast<u16>(handle)];
    if (entry.serial != handle >> 16 || !entry.entity)
        return;

    const bool moving = entry.entity->motion3b8->IsMoving();
    const bool active = self->activeB20;
    if (moving)
    {
        if (!active)
        {
            const Vec3* origin = sub_140b38600(self);
            self->prevPosB14.x = origin->x;
            self->prevPosB14.y = origin->y;
            self->prevPosB14.z = origin->z;
            sub_140efb170(self, true);
            self->activeB20 = true;
        }
        return;
    }

    if (active)
    {
        const Vec3* origin = sub_140b38600(self);
        const float x = origin->x - self->prevPosB14.x;
        const float y = origin->y - self->prevPosB14.y;
        const float z = origin->z - self->prevPosB14.z;
        const float distanceSquared = x * x + y * y + z * z;
        if (_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(distanceSquared))) < 18.0f)
            return;
    }

    if (g_InvalidPt_141f06de0.x != self->prevPosB14.x ||
        g_InvalidPt_141f06de0.y != self->prevPosB14.y ||
        g_InvalidPt_141f06de0.z != self->prevPosB14.z)
    {
        sub_140efb170(self, false);
        self->activeB20 = false;
        self->prevPosB14.x = g_InvalidPt_141f06de0.x;
        self->prevPosB14.y = g_InvalidPt_141f06de0.y;
        self->prevPosB14.z = g_InvalidPt_141f06de0.z;
    }
}
} // namespace ag_u1
