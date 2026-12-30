#include "mathlib/vector.h"
#include "tier1/convar_ref.h"

namespace
{
struct ClientEntity
{
    u8 pad00[0x14c];
    Vector origin;
    u8 pad158[0x1d00 - 0x158];
    float refZ;
    u8 pad1D04[0x2690 - 0x1d04];
    s32 score;
    bool disabled;
};
struct VisibilityHelper
{
    void* methods;
    ClientEntity* entity;
    void* data;
    byte* params;
};
extern "C" void UpdateAbsPosition_14061F810(ClientEntity*);
extern "C" u32 g_HeightOffset_142387AE0;
extern "C" ConsoleVariable::ConVar* g_LowerLimit_1422E81C8;
extern "C" ConsoleVariable::ConVar* g_UpperLimit_1422E8B48;
}

// @decomp va=0x14081d800 symbol=GetClientVisibilityFactor_14081D800 status=cleaned name=GetClientVisibilityFactor subsys=client_entities
extern "C" DECOMP_NOINLINE float GetClientVisibilityFactor_14081D800(VisibilityHelper* self)
{
    if (self->entity->disabled)
        return 0.f;
    float maxHeight = *reinterpret_cast<float*>(self->params + g_HeightOffset_142387AE0);
    if (maxHeight >= 0.f)
    {
        auto* entity = self->entity;
        UpdateAbsPosition_14061F810(entity);
        Vector position = entity->origin;
        if (position.z - self->entity->refZ >= maxHeight)
            return 0.f;
    }
    float score = float(self->entity->score);
    float lo = g_LowerLimit_1422E81C8->number;
    if (lo >= score)
        return 1.f;
    float hi = g_UpperLimit_1422E8B48->number;
    if (!(score < hi))
        return 0.f;
    return (score - lo) / (hi - lo);
}
