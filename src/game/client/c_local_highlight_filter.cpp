// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Entity;
struct Slot
{
    Entity* entity;
    u32 serial;
    byte reserved[20];
};
union Handle
{
    u32 raw;
    struct { u16 index; u16 serial; } parts;
};
extern "C" Slot g_Slots_141F33F58[];
extern "C" volatile Handle g_Local_14172E9CC;

static FORCEINLINE Entity* LocalPlayer()
{
    const u32 handle = g_Local_14172E9CC.raw;
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    return slot.serial == g_Local_14172E9CC.parts.serial ? slot.entity : nullptr;
}

struct Entity
{
    struct Methods
    {
        void* reserved[0x2c0 / 8];
        int (*GetTeam)(Entity*);
        void* gap[(0x4b8 - 0x2c8) / 8];
        bool (*IsPlayer)(Entity*);
        void* gap2[(0x508 - 0x4c0) / 8];
        bool (*IsEligible)(Entity*);
        void* gap3[(0x598 - 0x510) / 8];
        bool (*IsTitan)(Entity*);
    }* methods;
    byte reserved[0x3f0 - 8];
    int team;
    byte gap[0x730 - 0x3f4];
    bool inactive;
    byte gap2[0x2ff5 - 0x731];
    bool recent;
    byte pad[2];
    float time;
};
struct Engine
{
    struct Methods
    {
        void* reserved[0x7e8 / 8];
        bool (*Enabled)(Engine*);
        void* pad;
        bool (*Blocked)(Engine*);
    }* methods;
};
struct Globals { byte reserved[16]; float time; };
extern "C" float g_Opacity_14D433B50;
extern "C" bool g_ShowAll_14D433B70;
extern "C" bool Enemy_14082D8A0(int, int);
extern "C" Engine* g_Engine_14D415040;
extern "C" Globals* g_Globals_14171F448;
extern "C" Entity* GetTarget_140672F50(Entity*, bool*);
}

// @decomp va=0x14066ce30 symbol=CheckPlayer_14066CE30 status=cleaned name=CheckPlayer subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckPlayer_14066CE30(Entity* self)
{
    if (!g_Engine_14D415040->methods->Enabled(g_Engine_14D415040) ||
        g_Engine_14D415040->methods->Blocked(g_Engine_14D415040))
        return false;
    bool valid;
    Entity* target = GetTarget_140672F50(self, &valid);
    if (!valid && self->recent)
    {
        if (!target || target->inactive || g_Globals_14171F448->time - self->time < 1.0f)
            return true;
    }
    if (!target)
        return false;
    return LocalPlayer() != target;
}

// @decomp va=0x140618de0 symbol=ShouldHighlight_140618DE0 status=cleaned name=ShouldHighlight subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldHighlight_140618DE0(Entity* self)
{
    if (FLT_EPSILON > g_Opacity_14D433B50)
        return false;
    Entity* local = LocalPlayer();
    if (!local)
        return false;
    if (!self->methods->IsPlayer(self) && !self->methods->IsTitan(self) && !self->methods->IsEligible(self))
        return false;
    if (CheckPlayer_14066CE30(local))
        return false;
    if (!g_ShowAll_14D433B70)
    {
        const int team = local->team;
        if (!Enemy_14082D8A0(self->methods->GetTeam(self), team))
            return false;
    }
    return true;
}
