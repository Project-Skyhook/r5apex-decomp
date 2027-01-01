// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace ServerAnimation
{
struct Entity
{
    u8 pad0[0x230];
    u32 movementFlags;
    u8 pad234[540];
    Vector origin;
    u8 pad45c[61];
    bool modelControlled;
    u8 pad49a[310];
    u32 pendingChanges;
    bool deferChanges;
    u8 pad5d5[2027];
    bool animated, motionEnabled, stepMode;
    u8 paddc3[545];
    float playback;
    u8 padfe8[0x5b00 - 0xfe8];
    float stepHeight;
    u8 pad5b04[0x692c - 0x5b04];
    float lastTime;
};
static_assert(offsetof(Entity, origin) == 0x450, "entity origin");
static_assert(offsetof(Entity, animated) == 0xdc0, "animation state");
static_assert(offsetof(Entity, lastTime) == 26924, "last animation time");
static_assert(offsetof(Entity, stepHeight) == 23296, "step height");
struct Query { alignas(8) u8 data[96]; };
struct Globals { u8 pad[16]; float time; };

extern "C" bool g_UseFixedAnimationTime_169582EEC;
extern "C" float g_FixedAnimationTime_169582EE8;
extern "C" float g_AnimationTime_14D4ED1E8;
extern "C" Globals* g_ServerGlobals_14D4EC368;
extern "C" bool ReadAnimationMovement_140B4EC30(Entity*, float, bool*, Vector*, Vector*);
extern "C" void InitTraceQuery_140BAE8A0(Entity*, void*, Query*);
extern "C" void RefreshOrigin_140D00790(Entity*);
extern "C" bool StepTrace_140BB1C00(Query*, const Vector*, const Vector*, float, bool, Vector*);
extern "C" void SetOrigin_140D01340(Entity*, const Vector*);
extern "C" void SetAngles_140D018F0(Entity*, const Vector*);
extern "C" void DispatchAnimation_140B44050(Entity*);
extern "C" void InvalidatePhysics_140B5DFD0(Entity*, u32);
extern "C" void AdvanceAnimation_140B44880(Entity*, float, bool);
}

// @decomp va=0x140bfd060 symbol=UpdateServerAnimation_140BFD060 status=cleaned name=UpdateServerAnimation subsys=particles
extern "C" void UpdateServerAnimation_140BFD060(ServerAnimation::Entity* self)
{
    using namespace ServerAnimation;
    float time;
    const bool animated = self->animated;
    if (!animated)
        time = g_ServerGlobals_14D4EC368->time;
    else if (g_UseFixedAnimationTime_169582EEC)
        time = g_FixedAnimationTime_169582EE8;
    else
    {
        time = g_AnimationTime_14D4ED1E8;
        if (time == 0.0f)
            time = g_ServerGlobals_14D4EC368->time;
    }

    const float previous = self->lastTime;
    self->lastTime = time;
    bool advance = true;
    if (self->modelControlled || (animated && self->motionEnabled))
    {
        bool movement;
        alignas(16) Vector destination, angles;
        const float elapsed = time - previous;
        if (elapsed > 0.0f && ReadAnimationMovement_140B4EC30(self, elapsed, &movement, &destination, &angles))
        {
            const bool stepMode = self->stepMode;
            const float height = self->stepHeight;
            Query query;
            InitTraceQuery_140BAE8A0(self, nullptr, &query);
            if (static_cast<u8>(self->movementFlags >> 11) & 1)
                RefreshOrigin_140D00790(self);
            Vector start = self->origin;
            alignas(16) Vector position;
            StepTrace_140BB1C00(&query, &start, &destination, height, stepMode, &position);
            SetOrigin_140D01340(self, &position);
            SetAngles_140D018F0(self, &angles);
        }
        advance = false;
    }

    // Accumulate physics changes while dispatching animation events.
    self->pendingChanges = 0;
    self->deferChanges = true;
    DispatchAnimation_140B44050(self);
    const u32 changes = self->pendingChanges;
    self->deferChanges = false;
    if (changes)
    {
        InvalidatePhysics_140B5DFD0(self, changes);
        self->pendingChanges = 0;
    }
    if (self->animated)
        AdvanceAnimation_140B44880(self, self->playback, advance);
}
