// Source Engine: Physics entity target position lookup.
#include "tier0/platform.h"

struct PhysTargetVtbl
{
    u8 pad00[0x110];
    bool (__fastcall* HasOverride)(void* self, s32 idx); // +0x110
};

struct PhysTargetGlobal
{
    PhysTargetVtbl* vtbl;
};

struct PhysPosEnt
{
    u8 pad00[0x2240];
    u8* pFlags;     // +0x2240
    u8 pad2248[0xc02];
    u8 bUseCached;  // +0x2e4a
    u8 pad2e4b[0x9d];
    f32 pos[3];     // +0x2ee8
};

struct Vec3Copy_5ad580
{
    f32 x, y, z;
};

extern u32 g_PhysFlagOff;             // 0x1423880e0
extern PhysTargetGlobal g_PhysTarget; // 0x1422d0710
extern "C" void __fastcall Ent_GetDefaultPos(PhysPosEnt* ent, f32* out); // 0x140869640

// @decomp va=0x1405ad580 symbol=Phys_GetEntityTargetPos status=cleaned name=Phys_GetEntityTargetPos subsys=physics
extern "C" DECOMP_NOINLINE f32* Phys_GetEntityTargetPos(f32* out, PhysPosEnt* ent)
{
    s32 val = *(s32*)(ent->pFlags + g_PhysFlagOff);
    if ((val == 1 || val == 3) && g_PhysTarget.vtbl->HasOverride(&g_PhysTarget, -1) && ent->bUseCached)
    {
        *(Vec3Copy_5ad580*)out = *(Vec3Copy_5ad580*)ent->pos;
        return out;
    }
    Ent_GetDefaultPos(ent, out);
    return out;
}
