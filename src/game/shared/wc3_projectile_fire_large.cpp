// Source Engine game/shared: FireWeaponProjectile implementation.
#include "tier0/platform.h"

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

extern "C" bool Predicted_140FFD790(void*);
extern "C" void FireProjectile_140FC59C0(void*, void*, void*);

// @decomp va=0x1410115d0 symbol=FireWeaponProjectile_1410115D0 status=cleaned name=FireWeaponProjectile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FireWeaponProjectile_1410115D0(void* self, void* first, void* second)
{
    if (!Predicted_140FFD790(self))
    {
        int seed = g_Random_14241D000.methods->GetSeed(&g_Random_14241D000);
        FireProjectile_140FC59C0(self, first, second);
        g_Random_14241D000.methods->Seed(&g_Random_14241D000, seed);
        g_Random_14241D000.methods->RandomInt(&g_Random_14241D000, 0, 1);
    }
}
