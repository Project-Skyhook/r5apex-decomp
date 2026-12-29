// Server CAI_AssaultBehavior debug overlay text helper.
#include "tier0/platform.h"

namespace BehaviorOverlay
{
struct NPC { byte base[0x5e0]; int overlays; };
struct Behavior
{
    void* methods;
    NPC* npc;
    byte pad[0xa3];
    bool active;
};
struct Vector { float x, y, z; };
struct Text { byte header[9]; char data[0x117]; };
extern int BaseText_140EDEB90(Behavior*, int);
extern const Vector* AssaultPoint_140EE0210(Behavior*);
extern Text* FormatPoint_140222110(Text*, const char*, ...);
extern int Format_14047CBE0(char*, int, const char*, ...);
extern void DrawLine_140CE53E0(NPC*, int, const char*, float, int, int, int, int);
}
using namespace BehaviorOverlay;

// @decomp va=0x140edfe00 symbol=AI_AssaultDebugText_140EDFE00 status=cleaned name=CAI_AssaultBehavior::AssaultDebugText subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_AssaultDebugText_140EDFE00(Behavior* self, int line)
{
    if (!self->active)
        return line;
    line = BaseText_140EDEB90(self, line);
    if (self->npc->overlays & 1)
    {
        Text point;
        char text[512];
        auto result = FormatPoint_140222110(&point, "(%f, %f, %f)",
            AssaultPoint_140EE0210(self)->x, AssaultPoint_140EE0210(self)->y,
            AssaultPoint_140EE0210(self)->z);
        Format_14047CBE0(text, sizeof(text), "Assault Point: %s", result->data);
        DrawLine_140CE53E0(self->npc, line++, text, 0, 255, 255, 255, 255);
    }
    return line;
}

