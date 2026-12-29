// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Player;
struct Vector { float x, y, z; };
struct Trace
{
    byte pad[0x10];
    Vector position;
    byte pad1c[0x14];
    float fraction;
    byte pad34[0x14c];
};
struct Effects
{
    struct Methods
    {
        void* reserved[8];
        int (*Find)(Effects*, bool, const char*, int, void*);
    }* methods;
};
extern "C" Effects* g_Effects_14D4EC398;
extern "C" unsigned g_FirstSource_1423880F8, g_FirstTarget_142387888;
extern "C" unsigned g_SecondSource_142387FC0, g_SecondTarget_1423872C0;
extern "C" unsigned g_ThirdSource_142387F38, g_ThirdTarget_142386A88;
extern "C" unsigned g_FinalSource_142388248, g_FinalTarget_142387648;
extern "C" void TraceGrapple_140F97C50(void*, Player*, Trace*);
extern "C" int TraceHeight_140C427D0(Vector*, float, float, Trace*);
namespace Original
{
extern "C" bool DispatchTraceImpact_140E38F20(Trace*, int, int, Player*, void*);
}
extern "C" void CopySetting_140F98610(Player*, Player*, void*, void*);
extern "C" void ApplySetting_140F98530(Player*, Player*, void*, void*);

// Preserve the original calling convention, including its unused second parameter.
struct Unused {};
static DECOMP_NOINLINE bool DispatchTraceImpact_140E38F20(Trace* trace, Unused, int effect, Player* source, void* context)
{
    return Original::DispatchTraceImpact_140E38F20(trace, 0, effect, source, context);
}

static FORCEINLINE void* Setting(byte* state, unsigned offset)
{
    return *reinterpret_cast<void**>(state + offset);
}
}

extern "C" __declspec(dllexport) bool GrappleDispatchImpact(Trace* trace, int effect, Player* source, void* context)
{
    return DispatchTraceImpact_140E38F20(trace, {}, effect, source, context);
}

// @decomp va=0x140bf7a50 symbol=RefreshGrapple_140BF7A50 status=matched name=RefreshGrapple subsys=particles
extern "C" DECOMP_NOINLINE void RefreshGrapple_140BF7A50(Player* self)
{
    auto* player = reinterpret_cast<byte*>(self);
    if (player[0x6783])
        return;
    if (player[0x67b8] && player[0x6780])
    {
        Trace trace;
        Trace heightTrace;
        TraceGrapple_140F97C50(player + 0x6738, self, &trace);
        int effect;
        Trace* impact;
        if (player[0xad8])
        {
            const float z = trace.position.z;
            TraceHeight_140C427D0(&trace.position, z, z + 100.0f, &heightTrace);
            if (heightTrace.fraction == 1.0f)
                goto settings;
            effect = g_Effects_14D4EC398->methods->Find(g_Effects_14D4EC398, true, "grapple_extract", -1, nullptr);
            impact = &heightTrace;
        }
        else
        {
            effect = g_Effects_14D4EC398->methods->Find(g_Effects_14D4EC398, true, "grapple_extract", -1, nullptr);
            impact = &trace;
        }
        DispatchTraceImpact_140E38F20(impact, {}, effect, self, reinterpret_cast<void*>(0x400));
    }
settings:
    byte* state = *reinterpret_cast<byte**>(player + 0x5f08);
    CopySetting_140F98610(self, self, Setting(state, g_FirstSource_1423880F8), Setting(state, g_FirstTarget_142387888));
    CopySetting_140F98610(self, self, Setting(state, g_SecondSource_142387FC0), Setting(state, g_SecondTarget_1423872C0));
    CopySetting_140F98610(self, self, Setting(state, g_ThirdSource_142387F38), Setting(state, g_ThirdTarget_142386A88));
    ApplySetting_140F98530(self, self, Setting(state, g_FinalSource_142388248), Setting(state, g_FinalTarget_142387648));
}


