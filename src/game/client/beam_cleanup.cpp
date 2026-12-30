// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/pointer_bits.h"
#include "game/client/client_rumble.h"
#include "game/client/entity_root_parent.h"

namespace
{
struct Trail
{
    Trail* next;
    float die;
};
struct Beam
{
    byte reserved[0x48];
    Beam* next;
    int type;
    int flags;
    byte pad[0x90];
    float die;
    byte pad2[0x34];
    unsigned start;
    byte pad3[0x264];
    Trail* trail;
};
struct ViewRenderBeams
{
    void* methods;
    Beam* active;
};
extern "C" void FreeBeam_14076A0D0(ViewRenderBeams*, Beam*);

}

// @decomp va=0x14076a190 symbol=KillDeadBeams_14076A190 status=cleaned name=CViewRenderBeams::vfunc_6 subsys=client_entities
extern "C" DECOMP_NOINLINE void KillDeadBeams_14076A190(ViewRenderBeams* selfInput, void* entity)
{
    ViewRenderBeams* self = PointerOps::ThroughCarry(selfInput);
    Beam* beam = PointerOps::ThroughCarry(self->active);
    self = PointerOps::ThroughCarry(self);
    Beam* keep = nullptr;
    while (beam)
    {
        Beam* next = beam->next;
        if (ResolveClientHandle<false>(beam->start) == entity)
        {
            beam->flags &= ~3;
            if (beam->type != 4)
            {
                const ClientRumble::Globals* globals = ClientRumble::g_Globals_14171F448;
                beam->die = float(globals->time - 0.1);
                for (Trail* trail = beam->trail; trail; trail = trail->next)
                    trail->die = float(globals->time - 0.1);
                FreeBeam_14076A0D0(self, beam);
                beam = next;
                continue;
            }
        }
        beam->next = keep;
        keep = PointerOps::ThroughCarry(beam);
        beam = next;
    }
    self->active = keep;
}
