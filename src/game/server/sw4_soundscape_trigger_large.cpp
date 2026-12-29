// Server CTriggerSoundscape trigger soundscape spawn.
#include "tier0/platform.h"

namespace SoundscapeTrigger
{
struct Trigger
{
    char pad[0x38];
    void (*think)(Trigger*);
    char reserved[0xcb0];
    char soundscapeName[128];
    int soundscape;
};
struct Globals { char pad[16]; float curtime; };
extern Globals* globals_14D4EC368;
extern byte system_1427B6EC8;
extern void Spawn_140CFA810(Trigger*);
extern int Lookup_140C95E10(void*, const char*);
extern void InitTrigger_140E271F0(Trigger*);
extern void Think_140E097B0(Trigger*);
extern void SetNextThink_140B5CEC0(Trigger*, float, const char*);
}
using namespace SoundscapeTrigger;

// @decomp va=0x140e09650 symbol=TriggerSoundscapeSpawn_140E09650 status=cleaned name=CTriggerSoundscape::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerSoundscapeSpawn_140E09650(Trigger* self)
{
    Spawn_140CFA810(self);
    if (self->soundscapeName[0])
        self->soundscape = Lookup_140C95E10(&system_1427B6EC8, self->soundscapeName);
    InitTrigger_140E271F0(self);
    self->think = Think_140E097B0;
    SetNextThink_140B5CEC0(self, float(globals_14D4EC368->curtime + 0.2), nullptr);
}
