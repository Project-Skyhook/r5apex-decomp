#include "tier0/platform.h"

namespace
{
struct Parameters
{
    byte pad[0x78];
    int first, last;
    int count;
    int attribute, mode;
    byte gap[12];
    int start, end;
};

struct Definition
{
    byte pad[0xE0];
    int maxParticles;
};

static FORCEINLINE int Clamp(int value, int low, int high)
{
    return value < low ? low : value > high ? high : value;
}
}

// @decomp va=0x140ac8ac0 symbol=Particle_LimitParameters_140AC8AC0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void Particle_LimitParameters_140AC8AC0(Parameters* p, const Definition* def)
{
    if (p->first >= 0 && p->first > p->last)
    {
        int tmp = p->last;
        p->last = p->first;
        p->first = tmp;
    }
    if (p->count < 0)
        p->count = def->maxParticles < 5000 ? def->maxParticles : 5000;
    p->mode = Clamp(p->mode, 0, 2);
    p->attribute = Clamp(p->attribute, -1, 64);
    p->start = Clamp(p->start, 0, 64);
    p->end = Clamp(p->end, 0, 64);
}
