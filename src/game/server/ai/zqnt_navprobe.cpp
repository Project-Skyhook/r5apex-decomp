// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Point { float x, y, z; };
struct Limits
{
    byte pad[8];
    float height;
    float step;
    byte gap[4];
    unsigned mask;
    unsigned options;
    unsigned flags;
};
struct Probe
{
    byte pad[0x10];
    Point hitPosition;
    byte gap[0xc];
    float clearance;
    byte tail[0x34];
    void* hitEntity;
    byte extra[4];
    int flags;
};
struct Actor { void** vtable; byte pad[0x3bc]; unsigned handle; };
struct Navigator { byte pad[8]; Actor* actor; };
struct EntityEntry { void* entity; unsigned serial; byte pad[36]; };
extern "C" EntityEntry g_Entities_14241F1A8[];
extern "C" bool g_DrawProbe_14D4ECF2B;
constexpr float kProbeDuration = 5.0f, kProbeSize = 32.0f, kMinClearance = 0.707f;
constexpr double kStepFactor = 0.5;
extern "C" byte g_BaseEntityType_142895798, g_PhysicsPropType_1428958D0;
extern "C" void DrawProbe_140B76E70(const Point*, float, int, int, int, bool, float);
extern "C" void* ProbeCast_14119FA5C(void*, int, byte*, byte*, int);
extern "C" bool CheckProbePosition_140F0AFB0(Navigator*, const Point*, unsigned);

static FORCEINLINE void* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entities_14241F1A8[u16(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}

// @decomp va=0x140f07640 symbol=ValidateNavigationProbe_140F07640 status=cleaned name=ValidateNavigationProbe subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ValidateNavigationProbe_140F07640(Navigator* self, const Limits* limits, const Probe* probe, void** __restrict blocker)
{
    void* hit = probe->hitEntity;
    Actor* actor = self->actor;
    void* related = Resolve(actor->handle);
    using CheckActor = bool (*)(Actor*, void*);
    if (hit != related && !reinterpret_cast<CheckActor>(actor->vtable[0x3e8 / 8])(actor, hit))
    {
        if (g_DrawProbe_14D4ECF2B)
            DrawProbe_140B76E70(&probe->hitPosition, kProbeSize, 255, 0, 0, true, kProbeDuration);
        *blocker = hit;
        return false;
    }
    const bool tooHigh = static_cast<double>(probe->hitPosition.z - limits->height) >
                         static_cast<double>(limits->step) * kStepFactor;
    if (((tooHigh && (probe->flags || ProbeCast_14119FA5C(hit, 0, &g_BaseEntityType_142895798, &g_PhysicsPropType_1428958D0, 0))) ||
         (limits->flags & 0x400)) && kMinClearance > probe->clearance)
    {
        *blocker = hit;
        if (g_DrawProbe_14D4ECF2B)
            DrawProbe_140B76E70(&probe->hitPosition, kProbeSize, 0, 0, 255, true, kProbeDuration);
        return false;
    }
    if ((limits->options & ~2u) &&
        !CheckProbePosition_140F0AFB0(self, &probe->hitPosition, limits->mask & ~(1u << 25)))
    {
        *blocker = hit;
        if (g_DrawProbe_14D4ECF2B)
            DrawProbe_140B76E70(&probe->hitPosition, kProbeSize, 255, 0, 255, true, kProbeDuration);
        return false;
    }
    return true;
}
