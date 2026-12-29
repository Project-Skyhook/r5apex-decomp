// Server CAI_Hint debug text rendering helper.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace AIHintOverlay
{
struct Globals { byte pad[0x10]; float time; };
extern Globals* globals_14D4EC368;
struct Hint
{
    byte entity[0x5e0];
    unsigned overlays;
    byte pad[0xb24 - 0x5e4];
    short type;
    byte pad2[0xb6c - 0xb26];
    float nextUse;
    byte pad3[0x1c];
    bool disabled;
};
extern int BaseText_140CE5C70(Hint*);
extern const char* TypeName_140EFC8C0(int);
extern int Format_14047CBE0(char*, int, const char*, ...);
extern void DrawLine_140CE53E0(Hint*, int, const char*, float, int, int, int, int);
}
using namespace AIHintOverlay;

// @decomp va=0x140efe430 symbol=AI_HintDrawDebugText_140EFE430 status=cleaned name=CAI_Hint::HintDrawDebugText subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_HintDrawDebugText_140EFE430(Hint* self)
{
    int line = BaseText_140CE5C70(self);
    if (self->overlays & 1)
    {
        char text[512];
        int type = self->type;
        Format_14047CBE0(text, sizeof(text), "%s (%i)", TypeName_140EFC8C0(type), type);
        DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
        float delay = self->nextUse - globals_14D4EC368->time;
        Format_14047CBE0(text, sizeof(text), "delay %f", 0.0f > delay ? 0.0f : delay);
        DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
        if (self->disabled)
        {
            Format_14047CBE0(text, sizeof(text), "DISABLED");
            DrawLine_140CE53E0(self, line++, text, 0, 255, 255, 255, 255);
        }
    }
    return line;
}
