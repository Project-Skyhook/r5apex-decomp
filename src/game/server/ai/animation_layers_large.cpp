// Server AI animation layer update helper.
#include <intrin.h>

namespace AILayers
{
struct Changes { char pad[0x40]; short words[65536]; };
struct Globals { char pad[0x78]; Changes* changes; };
struct Layer { char data[48]; };
struct NPC
{
    char pad[0x58];
    short index;
    char pad2[0x11f0 - 0x5a];
    int count;
    int pad3;
    Layer layers[10];
    char pad4[12];
    int activity[10];
};
extern Globals* globals_14D4EC368;
extern void UpdateLayer_140B424B0(Layer*, int, NPC*);
}
using namespace AILayers;

// @decomp va=0x140eb9c10 symbol=AI_UpdateAnimationLayers_140EB9C10 status=cleaned name=AI_UpdateAnimationLayers subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_UpdateAnimationLayers_140EB9C10(NPC* self)
{
    NPC* actor = reinterpret_cast<NPC*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(self))));
    for (int i = 0; i < actor->count; ++i)
    {
        if (self->activity[i] == -1)
            continue;
        Layer* layers = actor->layers;
        int slot = i != -1 ? i : 0;
        if (actor->index != -1)
            _InterlockedOr16(&globals_14D4EC368->changes->words[actor->index], 0x200);
        UpdateLayer_140B424B0(&layers[slot], i, actor);
    }
}
