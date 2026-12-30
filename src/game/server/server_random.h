#pragma once

namespace ServerRandom
{
struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        int (*GetSeed)(RandomStream*);
        float (*RandomFloat)(RandomStream*, float, float);
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream g_Random_14241D000;
}
