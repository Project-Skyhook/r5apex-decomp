// Source Engine game/shared: PlayWeaponSounds implementation.
#include "tier0/platform.h"

namespace
{
struct Weapon
{
    byte pad0[0x1224];
    int ammo;
    byte pad1[0x1564 - 0x1228];
    int mode;
    byte pad2[0x1814 - 0x1568];
    int threshold;
    byte pad3[0x1fb0 - 0x1818];
    bool suppressExtra;
    byte pad4[0x1fc8 - 0x1fb1];
    const char* sounds[4][4];
    const char* lowAmmo[2];
    const char* stageSounds[4][3];
    byte pad5[0x2967 - 0x20b8];
    bool suppressStage, skipStage;
};
extern "C" void PlayWeaponSound_141010CF0(Weapon*, const char*, const char*, const char*, const char*);

static FORCEINLINE void Play(Weapon* w, int i)
{
    PlayWeaponSound_141010CF0(w, w->sounds[0][i], w->sounds[1][i], w->sounds[2][i], w->sounds[3][i]);
}

static FORCEINLINE void PlayStage(Weapon* w, int i)
{
    PlayWeaponSound_141010CF0(w, w->stageSounds[0][i], w->stageSounds[1][i],
        w->stageSounds[2][i], w->stageSounds[3][i]);
}
}

// @decomp va=0x141010e30 symbol=PlayWeaponSounds_141010E30 status=cleaned name=PlayWeaponSounds subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayWeaponSounds_141010E30(Weapon* w, int stage)
{
    Play(w, 0);
    Play(w, 1);
    Play(w, 2);
    if (!w->mode)
        Play(w, 3);
    if (w->suppressExtra)
        return;
    if (*w->lowAmmo[0] && w->ammo < w->threshold)
        PlayWeaponSound_141010CF0(w, "", "", w->lowAmmo[0], w->lowAmmo[1]);
    else if (!w->suppressStage && !w->skipStage)
    {
        switch (stage)
        {
        case 1: PlayStage(w, 0); break;
        case 2: PlayStage(w, 1); break;
        case 3: PlayStage(w, 2); break;
        }
    }
}
