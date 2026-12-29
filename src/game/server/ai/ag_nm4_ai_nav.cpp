// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Source Engine AI assault, range check, and deflection helpers (/fp:precise).
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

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
