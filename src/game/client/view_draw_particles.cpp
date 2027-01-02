// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct View;
struct RenderContext;
struct ParticleManager { byte pad[0x6e]; bool ready; };
struct ConVar { byte pad[0x6c]; int value; };

extern "C" ConVar* g_DrawParticles_1422E3BF8;
extern "C" ConVar* g_DrawParticlePass_1422DA138;
extern "C" ParticleManager* ParticleMgr_Get_14072C760();
extern "C" void DrawParticlePass_140B1C240(View*, View*, RenderContext*, int);
extern "C" void FinishParticles_1403FB040(View*);

static DECOMP_NOINLINE void DrawParticles(View*, View* view, RenderContext* context, int pass)
{
    DrawParticlePass_140B1C240(nullptr, view, context, pass);
}
}

// @decomp va=0x14075b750 symbol=DrawViewParticles_14075B750 status=cleaned name=DrawViewParticles subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawViewParticles_14075B750(View* view, RenderContext* context, int pass)
{
    if (g_DrawParticles_1422E3BF8->value && ParticleMgr_Get_14072C760()->ready && g_DrawParticlePass_1422DA138->value)
    {
        DrawParticles(view, view, context, pass);
        FinishParticles_1403FB040(view);
    }
}
