// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace Nearby
{
struct Vector { float x,y,z; };
struct Entity
{
    struct Methods
    {
        void* reserved[0x3f8 / 8];
        void* (*GetEnemy)(Entity*);
    }* methods;
    byte pad[0x228];
    u32 flags;
    byte gap[0x450-0x234];
    Vector origin;
    byte gap2[0x499-0x45c];
    bool inactive;
    byte gap3[0x594-0x49a];
    int team;
};
struct Team
{
    struct Methods {
        void* pad[0x8e8/8];
        int (*Count)(Team*);
        Entity* (*At)(Team*, int);
    }* methods;
};
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" bool Friendly_140BB6A40(int, int);
extern "C" Entity** entities_1657894A8;
extern "C" int count_1657894C0;
extern "C" Team** teams_165C56460;
extern "C" int teamCount_165C56478;

static FORCEINLINE const Vector& Origin(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    return entity->origin;
}

static FORCEINLINE float DistanceSquared(const Vector& a, const Vector& b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x*x + y*y + z*z;
}
}
using namespace Nearby;

// @decomp va=0x140cb6100 symbol=HasNeighbors_140CB6100 linkage=internal caller=CAI_BaseNPC_SelectGoalTask status=cleaned name=Entity_HasFriendlyNeighbors subsys=server_and_world
DECOMP_NOINLINE bool HasNeighbors_140CB6100(Entity* self, void*, float radius)
{
    float limit = radius * radius;
    const Vector& center = Origin(self);
    int team = self->team;
    int n = count_1657894C0;
    Entity** list = n > 0 ? entities_1657894A8 : nullptr;
    int hits = 0;
    for (int i = 0; i < n; ++i)
    {
        Entity* e = list[i];
        if (self == e || !Friendly_140BB6A40(e->team, team) || e->inactive)
            continue;
        if (DistanceSquared(Origin(e), center) < limit)
            ++hits;
        if (hits == 2)
            return true;
    }
    int index = self->team;
    Team* group = index >= 0 && index < teamCount_165C56478 ? teams_165C56460[index] : nullptr;
    if (group)
    {
        int size = group->methods->Count(group);
        for (int j = 0; j < size; ++j)
        {
            Entity* member = group->methods->At(group, j);
            if (!member->inactive && limit > DistanceSquared(Origin(member), center))
                ++hits;
            if (hits == 2)
                return true;
        }
    }
    return false;
}

extern "C" void AI_ReleaseSlot_140EC8D90(Entity*, float);

namespace
{
struct Goal { byte reserved[0x50]; int state; };
struct Timer { byte reserved[0x10]; int value; };

template <typename T> FORCEINLINE T& Field(Entity* self, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(self) + offset);
}
}

// @decomp va=0x140ed9260 symbol=CAI_BaseNPC_SelectGoalTask status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_BaseNPC_SelectGoalTask(Entity* self)
{
    if (!self->methods->GetEnemy(self))
        return 0;
    {
        auto* goal = Field<Goal*>(self, 0x5dd0);
        if (!goal || !(Field<u32>(self, 0x5bfc) & 4) || goal->state != 1)
            goto fail;
        if (Field<Timer*>(self, 0x5b48)->value <= 4 || HasNeighbors_140CB6100(self, nullptr, 400.0f))
            goto fail;
    }
    AI_ReleaseSlot_140EC8D90(self, 0.0f);
    return 0x20;
fail:
    return 0;
}
