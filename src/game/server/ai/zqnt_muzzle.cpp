// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
struct Shot { int burst, muzzle; };
struct WeaponData
{
    byte pad[0x264];
    int type;
};
struct Weapon
{
    byte pad[0x15a8];
    WeaponData* data;
    byte pad2[0x22a0 - 0x15b0];
    float limit;
    byte pad3[0x22cc - 0x22a4];
    float offset;
    byte pad4[0x2944 - 0x22d0];
    int attachment;
};
struct NPCSettings
{
    byte pad[0x1a2c];
    int count;
    int muzzles[8];
    byte pad2[0x1e10 - 0x1a50];
};
struct NPC
{
    struct Methods
    {
        void* pad[0x920/8];
        bool (*GetAttachment)(NPC*, int, Matrix*);
        void* pad2[(0xa30 - 0x928)/8];
        void (*ShootPosition)(NPC*, Vector*);
    }* methods;
    byte pad[0x5b40 - 8];
    int settings;
    byte pad2[0x5d28 - 0x5b44];
    int burst;
    byte pad3[0x5df8 - 0x5d2c];
    int muzzle;
};
extern "C" NPCSettings* g_Settings_165E4B850;
extern "C" void Fire_14101F8B0(Weapon*);
extern "C" void FireAt_14101FDC0(Weapon*, Vector*, Vector*, Shot*);
extern "C" void Aim_140EA36B0(NPC*, void*, Vector*, Weapon*, Vector*);
extern "C" void AngleVectors_14042C150(Vector*, Vector*);
extern "C" void MatrixAngles_14042AAA0(Matrix*, Vector*);
extern "C" void ClampAim_140E9E960(Vector*, Vector*, Vector*, float);
}

// @decomp va=0x140e9eb70 symbol=FireNPCWeapon_140E9EB70 status=cleaned name=FireNPCWeapon subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void FireNPCWeapon_140E9EB70(NPC* npc, void* target, Weapon* weapon)
{
    NPCSettings& settings = g_Settings_165E4B850[npc->settings];
    float limit = weapon->limit;
    if (weapon->data->type == 4)
    {
        Fire_14101F8B0(weapon);
        return;
    }
    if (settings.count == 1)
    {
        Vector direction, position;
        npc->methods->ShootPosition(npc, &position);
        Aim_140EA36B0(npc, target, &position, weapon, &direction);
        if (limit > -1.0f)
        {
            Matrix mat;
            npc->methods->GetAttachment(npc, settings.muzzles[npc->muzzle], &mat);
            Vector forward = {mat.m[0][0], mat.m[1][0], mat.m[2][0]};
            ClampAim_140E9E960(&direction, &position, &forward, limit);
        }
        FireAt_14101FDC0(weapon, &position, &direction, nullptr);
    }
    else
    {
        Vector direction;
        npc->muzzle = (npc->muzzle + 1) % settings.count;
        Matrix mat;
        npc->methods->GetAttachment(npc, settings.muzzles[npc->muzzle], &mat);
        Vector position = {mat.m[0][3], mat.m[1][3], mat.m[2][3]};
        if (weapon->offset == 0.0f)
            Aim_140EA36B0(npc, target, &position, weapon, &direction);
        else
        {
            Vector angles;
            MatrixAngles_14042AAA0(&mat, &angles);
            AngleVectors_14042C150(reinterpret_cast<Vector*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&angles)))), &direction);
        }
        if (limit > -1.0f)
        {
            Vector forward = {mat.m[0][0], mat.m[1][0], mat.m[2][0]};
            ClampAim_140E9E960(&direction, &position, &forward, limit);
        }
        Shot shot = {npc->burst, npc->muzzle};
        weapon->attachment = settings.muzzles[npc->muzzle];
        FireAt_14101FDC0(weapon, &position, &direction, &shot);
    }
}

