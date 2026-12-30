// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Input
{
    byte pad[0x10];
    union
    {
        float number;
        int integer;
        const char* text;
        bool boolean;
    };
    byte gap[0xc];
    int type;
};

struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte gap[0x3b8 - 0x234];
    struct Physics
    {
        void* methods;
        byte* data;
        byte gap[0x99 - 0x10];
        bool option;
    }* physics;
    byte gap2[0x5b4 - 0x3c0];
    u32 spawnFlags;
    byte gap3[0xb10 - 0x5b8];
    float values[2];
    const char* text;
    bool enabled;
};

struct Patrol
{
    byte pad[0x66a9];
    bool m_bPatrolling;
    bool m_bPatrolBreakable;
    bool m_bLeading;
    byte gap[0x66e0 - 0x66ac];
    float m_flLeadDistance;
};

struct LimitedEntity
{
    byte pad[0xb2e];
    u16 count;
    byte gap[0x10];
    bool unlimited;
    int limit;
    int initialLimit;
    int lastTick;
};

struct Globals
{
    byte gap[0x40];
    int tick;
};

extern "C" Globals* g_server_14D4EC368;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void UnlinkFromEntity_140D0A340(Entity*, Entity*);
extern "C" void ApplyMode_140D44BC0(Entity*, int);
}

// @decomp va=0x140d0a220 size=22 symbol=UnlinkFromEnt_140D0A220 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void UnlinkFromEnt_140D0A220(Entity* self, Entity* other)
{
    if (!other)
    {
        DevWarning_8ddb70("UnlinkFromEnt: Argument given is not an entity\n");
        return;
    }
    UnlinkFromEntity_140D0A340(self, other);
}

// @decomp va=0x140d0ad50 size=31 symbol=SetPhysicsOption_140D0AD50 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPhysicsOption_140D0AD50(Entity* self, bool enabled)
{
    if (self->physics)
        self->physics->option = enabled;
    else
        DevWarning_8ddb70("Entity has no physics object.");
}

// @decomp va=0x140d0ad20 size=45 symbol=SetPhysicsValue_140D0AD20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPhysicsValue_140D0AD20(Entity* self, float value)
{
    if (self->physics)
    {
        __m128 clamped = _mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(value));
        *reinterpret_cast<float*>(self->physics->data + 0x258) = _mm_cvtss_f32(clamped);
    }
}

// @decomp va=0x140d04900 size=33 symbol=SetEntityFlag26_140D04900 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityFlag26_140D04900(Entity* self, bool enabled)
{
    if (enabled)
        self->flags &= ~(1u << 26);
    else
        self->flags |= 1u << 26;
}

// @decomp va=0x140d04930 size=33 symbol=SetEntityFlag27_140D04930 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityFlag27_140D04930(Entity* self, bool enabled)
{
    if (enabled)
        self->flags |= 1u << 27;
    else
        self->flags &= ~(1u << 27);
}

// @decomp va=0x140d450c0 size=42 symbol=SelectSpawnMode_140D450C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SelectSpawnMode_140D450C0(Entity* self)
{
    if (u8(self->spawnFlags >> 6) & 1)
        ApplyMode_140D44BC0(self, 5);
    else
        ApplyMode_140D44BC0(self, (_mm_cvtsi128_si32(_mm_cvtsi32_si128(u8(self->spawnFlags >> 5))) & 1) << 2);
}

// @decomp va=0x140d45100 size=34 symbol=SetModeValue2_140D45100 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetModeValue2_140D45100(Entity* self, const Input& input)
{
    self->values[0] = input.type == 1 ? input.number : 0.0f;
    ApplyMode_140D44BC0(self, 2);
}

// @decomp va=0x140d45130 size=34 symbol=SetModeValue3_140D45130 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetModeValue3_140D45130(Entity* self, const Input& input)
{
    self->values[1] = input.type == 1 ? input.number : 0.0f;
    ApplyMode_140D44BC0(self, 3);
}

// @decomp va=0x140d6ac30 size=30 symbol=SetInputString_140D6AC30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetInputString_140D6AC30(Entity* self, const Input& input)
{
    self->text = input.type == 2 ? input.text : nullptr;
}

// @decomp va=0x140d6ac50 size=25 symbol=SetInputEnabled_140D6AC50 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetInputEnabled_140D6AC50(Entity* self, const Input& input)
{
    self->enabled = input.type == 6 ? input.boolean : false;
}

// @decomp va=0x140cb04d0 size=55 symbol=BeginLeading_140CB04D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void BeginLeading_140CB04D0(Patrol* self, const Input& input)
{
    self->m_bLeading = true;
    self->m_bPatrolling = false;
    self->m_flLeadDistance = float(input.type == 5 ? input.integer : 0);
}

// @decomp va=0x140c0e460 size=65 symbol=CanProcessInput_140C0E460 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CanProcessInput_140C0E460(LimitedEntity* self)
{
    if (self->unlimited || self->limit < 0)
        return true;
    if (!self->limit)
        return false;
    return self->lastTick != g_server_14D4EC368->tick || s64(self->count) < s64(self->limit);
}

// @decomp va=0x140c96590 size=74 symbol=CalculateDistance_140C96590 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE float CalculateDistance_140C96590(int includeHeight, const Vector& start, const Vector& end)
{
    float x = end.x - start.x;
    float y = end.y - start.y;
    float d = y * y + x * x;
    if (!includeHeight)
        return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(d)));
    float z = end.z - start.z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(z * z + d)));
}

// @decomp va=0x140c0e4b0 size=32 symbol=SetInputLimit_140C0E4B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetInputLimit_140C0E4B0(LimitedEntity* entity, const Input& input)
{
    int value = input.type == 5 ? input.integer : 0;
    entity->initialLimit = value;
    entity->limit = value;
}

// @decomp va=0x140c0e4d0 size=13 symbol=ResetInputLimit_140C0E4D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetInputLimit_140C0E4D0(LimitedEntity* entity)
{
    entity->limit = entity->initialLimit;
}

namespace
{
struct ColorEntity
{
    byte pad[0xb38];
    float values[2];
    byte gap[4];
    byte colors[2][4];
};
}

// @decomp va=0x140d69870 size=32 symbol=SetColorParameter0_140D69870 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetColorParameter0_140D69870(ColorEntity* entity, const Input& input)
{
    entity->values[0] = input.type == 1 ? input.number : 0.0f;
}

// @decomp va=0x140d69890 size=32 symbol=SetColorParameter1_140D69890 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetColorParameter1_140D69890(ColorEntity* entity, const Input& input)
{
    entity->values[1] = input.type == 1 ? input.number : 0.0f;
}
