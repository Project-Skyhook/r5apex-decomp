// @decomp-ltcg
#include "game/server/script_damage_dispatch.h"
#include <cstddef>
namespace DamageEvent
{
static DECOMP_NOINLINE void DispatchEntityDamage_140BB4BC0(void* context, void* entity, void* info)
{
    Dispatch(context, entity, info);
}
}
namespace
{
struct EntityEntry
{
    u8* ent;
    u32 serial;
    u32 pad_0c;
    u8  pad_10[0x20];
};
static_assert(sizeof(EntityEntry) == 0x30, "EntityEntry size");

struct GlobalsBase
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct NPCVtbl
{
    void* slots[218];
    bool (__fastcall* IsAlive)(void* self, int mode);                          // +0x6d0
    void* slots2[34];
    void (__fastcall* OnBoolChanged)(void* self, bool* pField);      // +0x7e8
    void* slots3[133];
    void (__fastcall* SetOwner)(void* self, void* attacker);         // +0xc18
    void* slots4[12];
    s32 (__fastcall* GetActivity)(void* self, s32 act);              // +0xc80
    void* slots5[20];
    void (__fastcall* ClearState)(void* self, s32 arg);              // +0xd28
    void (__fastcall* SetActivity)(void* self, s32 act);             // +0xd30
};
static_assert(offsetof(NPCVtbl, SetOwner) == 0xc18, "SetOwner");
static_assert(offsetof(NPCVtbl, GetActivity) == 0xc80, "GetActivity");
static_assert(offsetof(NPCVtbl, ClearState) == 0xd28, "ClearState");
static_assert(offsetof(NPCVtbl, SetActivity) == 0xd30, "SetActivity");

struct BaseNPC
{
    NPCVtbl* vtbl;
    u8      pad_08[0x78];
    float   fl80;           // +0x80
    u8      pad_84[0x1b0];
    u32     flags234;
    u8      pad_238[0xd0];
    u8      moveType308;    // +0x308
    u8      pad_309[0x07];
    u32     hParent310;     // +0x310
    u8      pad_314[0x17c];
    u8*     pField490;      // +0x490
    u8      pad_498[0x01];
    bool    bDead499;       // +0x499
    u8      pad_49a[0x54fa];
    s32     i5994;          // +0x5994
    u8      pad_5998[0x9c];
    u32     flags5a34;      // +0x5a34
    u8      pad_5a38[0x4c];
    s32     state5a84;      // +0x5a84
    u8      pad_5a88[0x08];
    s32     i5a90;          // +0x5a90
    u8      pad_5a94[0x03];
    bool    b5a97;          // +0x5a97
    u8      pad_5a98[0xa8];
    s32     typeIdx5b40;    // +0x5b40
    u8      pad_5b44[0xb8];
    u32     flags5bfc;      // +0x5bfc
    u8      pad_5c00[0x28];
    void*   nav5c28;        // +0x5c28
    u8      pad_5c30[0xd8];
    float   lastAlert5d08;  // +0x5d08
    u8      pad_5d0c[0xf6];
    bool    b5e02;          // +0x5e02
    u8      pad_5e03[0x1d];
    u8      aiSched5e20[1]; // +0x5e20
    u8      pad_5e21[0x5d5];
    bool    b63f6;          // +0x63f6
    u8      pad_63f7[0x06];
    bool    b63fd;          // +0x63fd
};

struct TakeDamageInfo
{
    u8  pad_00[0x2c];
    u32 hAttacker; // +0x2c
    u8  pad_30[0x1c];
    u32 flags;     // +0x4c
};

struct NPCTypeInfo
{
    u8  pad_00[0x19ac];
    s32 i19ac;   // +0x19ac
    u8  pad_19b0[0x9f];
    u8  b1a4f;   // +0x1a4f
    u8  pad_1a50[0x3c0];
};
static_assert(sizeof(NPCTypeInfo) == 0x1e10, "NPCTypeInfo size");
} // namespace

extern "C" {
extern EntityEntry g_EntityList_14241F1A8[];             // 0x14241f1a8
extern GlobalsBase* g_pGlobals_14D4EC368;                // 0x14d4ec368
extern NPCTypeInfo* g_pNpcTypeInfo_165E4B850;
void __fastcall sub_140b5cec0(BaseNPC* self, float t, s32 flag);
s32 __fastcall sub_140ccebd0(BaseNPC* self, s32 act);
void __fastcall sub_140cced40(BaseNPC* self, s32 idx, float a, float b);
void __fastcall sub_140cd6cf0(BaseNPC* self, TakeDamageInfo* info);
void __fastcall sub_140d03e70(BaseNPC* self);
}

// @decomp va=0x140e868f0 symbol=NPC_HandleDeath_140E868F0 status=cleaned name=NPC_HandleDeath_140E868F0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NPC_HandleDeath_140E868F0(BaseNPC* self, TakeDamageInfo* info)
{
    if ((self->flags5bfc & 0x20) != 0)
        return;

    self->vtbl->ClearState(self, 0);
    sub_140b5cec0(self, g_pGlobals_14D4EC368->curtime, 0);
    self->fl80 = g_pGlobals_14D4EC368->curtime;
    self->i5a90 = 0;

    _ReadWriteBarrier();
    if (self->bDead499 != true)
    {
        self->vtbl->OnBoolChanged(self, &self->bDead499);
        self->bDead499 = true;
    }

    DamageEvent::DispatchEntityDamage_140BB4BC0(nullptr, self, info);

    if (self->b63f6 && g_pNpcTypeInfo_165E4B850[self->typeIdx5b40].i19ac > 0 && !self->vtbl->IsAlive(self, 0))
    {
        s32 idx = sub_140ccebd0(self, 0xd5);
        if (idx != -1)
            sub_140cced40(self, idx, 0.2f, 0.0f);
    }

    u32 h = info->hAttacker;
    void* attacker;
    if (h != 0xffffffffu)
    {
        EntityEntry* entry = &g_EntityList_14241F1A8[u16(h)];
        if (entry->serial == (h >> 16))
            attacker = entry->ent;
        else
            attacker = nullptr;
    }
    else
        attacker = nullptr;
    self->vtbl->SetOwner(self, attacker);

    if ((self->flags234 & 0x2000) != 0)
        self->pField490 = nullptr;

    sub_140cd6cf0(self, info);
    self->flags5a34 |= 0x8000;
    if (self->state5a84 != 7)
        self->state5a84 = 7;

    if ((info->flags & 0x200000) != 0)
        sub_140d03e70(self);
}
