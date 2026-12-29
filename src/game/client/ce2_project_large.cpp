// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ProjectAngle.
// ---------------------------------------------------------------------------

struct Viewport
{
    struct Functions
    {
        void *pad[53];
        void (*GetSize)(Viewport*, int&, int&);
    } *vt;
};

extern "C" Viewport *g_Viewport_14D40B3B0;
extern "C" float GetFov_140861560(void*);
extern "C" float Tan_1412042B0(float);

// @decomp va=0x14067afc0 symbol=ProjectAngle_14067AFC0 status=cleaned name=ProjectAngle subsys=client_entities
extern "C" float ProjectAngle_14067AFC0(void *player, float angle)
{
    int width, height;
    g_Viewport_14D40B3B0->vt->GetSize(g_Viewport_14D40B3B0, width, height);
    const float radians = 0.017453292f;
    float scale = Tan_1412042B0(GetFov_140861560(player) * 0.5f * radians);
    float value = Tan_1412042B0(angle * 0.5f * radians);
    return (value / scale) * (height * 0.5f);
}
