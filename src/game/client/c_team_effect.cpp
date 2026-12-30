#include "mathlib/vector.h"

namespace
{
struct TeamProvider
{
    struct Methods
    {
        void* reserved[3];
        void* (*GetEntity)(TeamProvider*, u32*);
    }* methods;
};
extern "C" TeamProvider g_TeamProvider_1421B3FA8;
extern "C" void SetClientEffect_1406EF280(u8*, const Vector*, float, int);
}

// @decomp va=0x1406ef360 symbol=ApplyTeamEffect_1406EF360 status=cleaned name=ApplyTeamEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyTeamEffect_1406EF360(u8* self)
{
    u32 handle = *reinterpret_cast<u32*>(self + 0x54);
    Vector up{0, 0, 1};
    void* entity = g_TeamProvider_1421B3FA8.methods->GetEntity(&g_TeamProvider_1421B3FA8, &handle);
    using Query = void* (*)(void*);
    using Team = int (*)(void*);
    void* owner = entity ? (*reinterpret_cast<Query**>(entity))[6](entity) : nullptr;
    int team = owner ? (*reinterpret_cast<Team**>(owner))[0x2c0 / 8](owner) : 0;
    SetClientEffect_1406EF280(self, &up, *reinterpret_cast<float*>(self + 0x58), team);
}
