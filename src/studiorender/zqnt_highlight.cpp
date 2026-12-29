// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Highlight
{
    byte inside, outline, radius;
    byte flags;
};
struct Entity
{
    struct Methods
    {
        void* prefix[0x138 / 8];
        bool (*IsNPC)(Entity*);
        bool (*IsPlayer)(Entity*);
        void* beforeClient[(0x3c8 - 0x148) / 8];
        bool (*IsClient)(Entity*);
    }* methods;
    byte beforeHighlight[0x278 - 8];
    Highlight highlights[8];
    byte beforeFade[0x2d0 - 0x298];
    float fade[6];
    int unused;
    float changed;
    byte beforeContext[0x310 - 0x2f0];
    int activeContext;
    byte beforeManaged[0x520 - 0x314];
    bool clientManaged;
};
struct Frame { byte prefix[16]; float time; };
extern "C" Frame* g_Frame_14171F448;
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

// @decomp va=0x1407d53e0 symbol=SetHighlightFunctions_1407D53E0 status=cleaned name=SetHighlightFunctions subsys=animation
extern "C" DECOMP_NOINLINE void SetHighlightFunctions_1407D53E0(Entity* self, int context, int inside, bool enabled, int outline, float radius, int state, volatile byte visible)
{
    if (!self->methods->IsClient(self) && !self->clientManaged && !self->methods->IsPlayer(self) && !self->methods->IsNPC(self))
        ScriptError_1408DDB70("Server entity should be managed from server script.\n");
    else if (context < 0 || context >= 8)
        ScriptError_1408DDB70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, context);
    else if (inside < 0 || inside >= 256)
        ScriptError_1408DDB70("Highlight: inside function slot should be >= 0 and < 256. Actual value is %d.\n", inside);
    else if (outline < 0 || outline >= 256)
        ScriptError_1408DDB70("Highlight: outline function slot should be >= 0 and < 256. Actual value is %d.\n", outline);
    else if (radius < 1.f || radius > 8.f)
        ScriptError_1408DDB70("Highlight: outline radius should be >= 1 and <= %g. Actual value is %g.\n", 8.0, radius);
    else if (state < 0 || state > 63)
        ScriptError_1408DDB70("Highlight: state should be >= 0 and <= %d. Actual value is %d.\n", 63, state);
    else
    {
        Highlight value = {};
        byte flags = byte((state & 63) | (enabled << 6));
        value.inside = byte(inside);
        value.outline = byte(outline);
        value.radius = byte(int(radius * 255.f / 8.f + 0.5f));
        value.flags = flags | byte(visible << 7);
        self->highlights[context] = value;
        self->changed = g_Frame_14171F448->time;
        if (context == self->activeContext)
            for (int i = 0; i < 6; ++i)
                self->fade[i] = 0;
    }
}
