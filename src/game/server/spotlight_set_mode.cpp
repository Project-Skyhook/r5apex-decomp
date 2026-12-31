// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "game/server/entity_slot_handle.h"
#include "game/server/entity_parent_handle.h"
#include "game/server/player_lookup.h"

namespace
{
struct Spotlight
{
    byte pad00[0x38];
    void (*think)(Spotlight*);
    byte pad40[0x310 - 0x40];
    ServerHandles::SlotHandle beam;
    byte pad314[0xb11 - 0x314];
    bool active;
    byte padB12[0xb40 - 0xb12];
    ServerHandles::ParentHandle target;
};
extern "C" void SetMovement_140CFA4A0(byte*, int, int);
extern "C" void CPointSpotlight_ThinkUpdate_140DEC1A0(Spotlight*);
extern "C" void EntSetNextThink_140B5CEC0(Spotlight*, float, const char*);
}

// @decomp va=0x140dec0e0 symbol=SpotlightSetMode_140DEC0E0 status=cleaned name=CPointSpotlight::vfunc_124 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpotlightSetMode_140DEC0E0(Spotlight* self, int mode)
{
    if (mode != 2)
        return;
    if (!self->beam.Resolve<false>())
        return;
    self->active = false;
    _ReadWriteBarrier();
    const auto target = self->target;
    if (target.IsValid())
        SetMovement_140CFA4A0(target.GetAssigned(), 4, 0);
    self->think = CPointSpotlight_ThinkUpdate_140DEC1A0;
    EntSetNextThink_140B5CEC0(self, ServerPlayers::gpGlobals_14D4EC368->curtime + 0.1f, nullptr);
}
