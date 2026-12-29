// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CTempEnts::vfunc_10 (PlayTempEntityBounceSound).
// ---------------------------------------------------------------------------

namespace
{
struct LocalTempEntity
{
    struct Methods
    {
        void* reserved0[8];
        const void* (*GetOrigin)(LocalTempEntity*);
        void* reserved1[79];
        int (*GetTeam)(LocalTempEntity*);
    }* methods;
    byte reserved0[0x133c - sizeof(void*)];
    int hitSound;
    byte reserved1[0x1398 - 0x1340];
    float verticalSpeed;
};

struct RandomStream
{
    struct Methods
    {
        void* reserved[3];
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream* g_RandomStream_14D415020;
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" void EmitTeamSound_1409A7380(int, const void*, const char*);
}

// @decomp va=0x1406d6310 symbol=PlayTempEntityBounceSound status=cleaned name=CTempEnts::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayTempEntityBounceSound(void*, LocalTempEntity* entity)
{
    const char* sound;
    int roll;
    switch (entity->hitSound)
    {
    case 1: sound = "Bounce.Glass"; break;
    case 2: sound = "Bounce.Metal"; break;
    case 4: sound = "Bounce.Flesh"; break;
    case 8: sound = "Bounce.Wood"; break;
    case 16: sound = "Bounce.Shrapnel"; break;
    case 128: sound = "Bounce.ShotgunShell"; goto shell;
    case 32: sound = "Bounce.Shell";
    shell:
        if (static_cast<int>(static_cast<float>(fabs(static_cast<double>(entity->verticalSpeed)))) >= 200)
            goto emit;
        roll = 3;
        goto randomize;
    case 64: sound = "Bounce.Concrete"; break;
    default: return;
    }
    roll = 5;
randomize:
    if (g_RandomStream_14D415020->methods->RandomInt(g_RandomStream_14D415020, 0, roll))
        return;
emit:
    const void* origin = entity->methods->GetOrigin(entity);
    const int team = entity->methods->GetTeam(entity);
    if (!*sound)
        return Warn_1408DDB70("%s: Sound name was empty string!\n", "EmitTeamSoundAtPositionForLocalPlayer");
    EmitTeamSound_1409A7380(team, origin, sound);
}
