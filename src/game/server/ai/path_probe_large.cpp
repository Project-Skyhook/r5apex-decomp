// Server AI path reachability probe helper.
#include "tier0/platform.h"
#include <immintrin.h>
#include <cstring>

namespace AIPath
{
struct Vector { float x, y, z; };
struct NPC
{
    byte base[0x5c40];
    void* probe;
    byte pad[0x65c4 - 0x5c48];
    unsigned mask;
};
struct Pathfinder { void* methods; NPC* npc; };
struct Obstacle { void** methods; };
struct Trace
{
    int status;
    Vector end;
    byte reserved[16];
    Obstacle* blocker;
    byte padding[4];
    float remaining;
    byte tail[16];
};
extern void Probe_140F0A6F0(void*, int, const Vector&, const Vector&, unsigned, void*, float, int, Trace*);
extern bool Detour_140F31700(Pathfinder*, int, const Vector&, const Vector&, float, void*, Vector*);

}
using namespace AIPath;

// @decomp va=0x140f30970 symbol=AI_CanReach_140F30970 status=cleaned name=AI_CanReach subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CanReach_140F30970(Pathfinder* self, int mode, const Vector& start, const Vector& end)
{
    Trace trace;
    std::memset(&trace, 0, sizeof(trace));
    Probe_140F0A6F0(self->npc->probe, mode, start, end, self->npc->mask, nullptr, 100, 2, &trace);
    if (trace.status >= 0)
        return true;
    Vector detour;
    float x = end.x - start.x;
    float y = end.y - start.y;
    float z = end.z - start.z;
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
    if (Detour_140F31700(self, mode, start, end, distance - trace.remaining, nullptr, &detour))
        return true;
    using IsNPC = bool (*)(Obstacle*);
    if (trace.blocker && reinterpret_cast<IsNPC>(trace.blocker->methods[70])(trace.blocker))
    {
        Probe_140F0A6F0(self->npc->probe, mode, start, end, self->npc->mask & ~(1u << 25),
                       nullptr, 100, 0, &trace);
        if (trace.status >= 0)
            return true;
    }
    return false;
}
