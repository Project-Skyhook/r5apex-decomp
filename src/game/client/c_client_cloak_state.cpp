// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    struct Methods { void* slots[0x328 / 8]; void (*Changed)(Entity*); }* methods;
    byte pad[0x198 - 8];
    bool active;
    byte gap[7];
    float start, end;
    byte reserved[8];
    float delay;
    byte pad2[0x394 - 0x1b4];
    unsigned flags;
};
struct Engine { struct Methods { void* slots[0x7e8 / 8]; bool (*Disabled)(Engine*); }* methods; };
struct Globals { byte pad[0x10]; float time; };
extern "C" Globals* g_Globals_14171F448;
extern "C" Engine* g_Engine_14D415040;
extern "C" void Update_1405F8AC0(Entity*);
}

// @decomp va=0x140608ba0 symbol=UpdateClientCloak_140608BA0 status=cleaned name=UpdateClientCloak subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateClientCloak_140608BA0(Entity* self)
{
    unsigned flag = self->flags >> 5;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(flag)) & 1)
    {
        if (self->active)
        {
            if (g_Globals_14171F448->time >= self->end || self->delay >= g_Globals_14171F448->time)
            {
                self->active = false;
                self->methods->Changed(self);
            }
        }
        else if (self->start > 0.0f && self->end > g_Globals_14171F448->time &&
            g_Globals_14171F448->time > self->start && g_Globals_14171F448->time > self->delay &&
            !g_Engine_14D415040->methods->Disabled(g_Engine_14D415040))
        {
            self->active = true;
            self->methods->Changed(self);
        }
    }
    Update_1405F8AC0(self);
}
