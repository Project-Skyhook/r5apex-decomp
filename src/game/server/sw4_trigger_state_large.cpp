// Server gravity touch and set teleport target.
#include "tier0/platform.h"

namespace TriggerState
{
struct Entity;
struct Methods
{
    void* first[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
    void* next[(0x4f8 - 0x2f0) / 8];
    float (*GetGravity)(Entity*);
    void* rest[(0x898 - 0x500) / 8];
    void (*Enable)(Entity*);
    void (*Disable)(Entity*);
};
struct Entity
{
    Methods* methods;
    int handle;
    char reserved[0xc4];
    const char* target;
    char pad[0x278];
    unsigned solidFlags;
    char state[0x264];
    float gravity;
    char debug[0x24];
    unsigned overlays;
    char tail[0x52c];
    int activator;
    char more[0x34];
    int active;
};
struct Input { Entity* activator; Entity* caller; char parameter[24]; };
extern const char* GetString_140C947A0(void*);
}
using namespace TriggerState;


// @decomp va=0x140e2b2b0 symbol=GravityTouch_140E2B2B0 status=cleaned name=GravityTouch subsys=server_and_world
extern "C" DECOMP_NOINLINE void GravityTouch_140E2B2B0(Entity* self, Entity* other)
{
    if (other->methods->IsPlayer(other))
        other->gravity = self->methods->GetGravity(self);
}

// @decomp va=0x140e2ab10 symbol=SetTeleportTarget_140E2AB10 status=cleaned name=SetTeleportTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTeleportTarget_140E2AB10(Entity* self, Input* input)
{
    const char* name = GetString_140C947A0(input->parameter);
    self->target = name && *name ? name : nullptr;
}
