#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystemQuery::vfunc_10, C_ParticleSystemQuery::vfunc_40, and 2 more.
// ---------------------------------------------------------------------------

namespace ClientParticleOverlay
{
struct Vector { float x, y, z; };
struct Engine;
struct EngineMethods
{
    void* first;
    void (*query)(Engine*);
};
struct Engine { EngineMethods* methods; };
struct Overlay;
struct OverlayMethods
{
    void* reserved[2];
    void (*triangle)(Overlay*, const Vector&, const Vector&, const Vector&, int, int, int, int, bool, float);
    void* gap[2];
    void (*line)(Overlay*, const Vector&, const Vector&, int, int, int, bool, float);
    void* padding[18];
    void (*text)(Overlay*, const Vector&, int, float, int, int, int, int, const char*, ...);
};
struct Overlay { OverlayMethods* methods; };
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" Engine* g_Engine_14D415040;

// @decomp va=0x14083d3a0 symbol=ParticleEngineQuery_14083D3A0 status=cleaned name=C_ParticleSystemQuery::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void ParticleEngineQuery_14083D3A0(void*)
{
    g_Engine_14D415040->methods->query(g_Engine_14D415040);
}

// @decomp va=0x14083fe90 symbol=DebugDrawLine_14083FE90 status=cleaned name=C_ParticleSystemQuery::vfunc_40 subsys=client_entities
extern "C" DECOMP_NOINLINE void DebugDrawLine_14083FE90(void*, const Vector& start, const Vector& end,
                                                       int r, int g, int b, bool noDepthTest, float duration)
{
    g_Overlay_14D4ECC50->methods->line(g_Overlay_14D4ECC50, start, end, r, g, b, noDepthTest, duration);
}

// @decomp va=0x14083fe30 symbol=DebugDrawText_14083FE30 status=cleaned name=C_ParticleSystemQuery::vfunc_41 subsys=client_entities
extern "C" DECOMP_NOINLINE void DebugDrawText_14083FE30(void*, const Vector& origin, const char* text,
                                                       int r, int g, int b, bool, float duration)
{
    g_Overlay_14D4ECC50->methods->text(g_Overlay_14D4ECC50, origin, 0, duration, r, g, b, 255, "%s", text);
}

// @decomp va=0x14083feb0 symbol=DebugDrawTriangle_14083FEB0 status=cleaned name=C_ParticleSystemQuery::vfunc_42 subsys=client_entities
extern "C" DECOMP_NOINLINE void DebugDrawTriangle_14083FEB0(void*, const Vector& a, const Vector& b, const Vector& c,
                                                           int red, int green, int blue, int alpha, bool noDepthTest, float duration)
{
    g_Overlay_14D4ECC50->methods->triangle(g_Overlay_14D4ECC50, a, b, c, red, green, blue, alpha, noDepthTest, duration);
}
}
