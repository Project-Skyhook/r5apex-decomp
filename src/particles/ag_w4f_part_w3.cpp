// Source Engine entity, model attachment, AI setting, and decoy helpers.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" short _InterlockedOr16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedOr16)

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

struct EdictFlags
{
    u8  pad_00[0x40];
    s16 flags[1]; // +0x40
};

struct GlobalsEdict
{
    u8          pad_00[0x78];
    EdictFlags* edicts; // +0x78
};

struct IModelInfo
{
    virtual void Slot0() = 0;
    virtual void* GetModel(s32 idx) = 0; // +0x08
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual s32 GetModelType(void* model) = 0; // +0x60
};

struct AISettingsEntry
{
    u8    pad_00[0x19f0];
    s32   lockAttachValid; // +0x19f0
    s32   lockAttach;      // +0x19f4
    u8    pad_19f8[0x410];
    void* kv;              // +0x1e08
};
static_assert(sizeof(AISettingsEntry) == 0x1e10, "AISettingsEntry size");

struct KVNode
{
    u8 pad_00[0x28];
    u8 type; // +0x28
};

struct BaseEnt
{
    virtual void v00();
    u8    pad_08[0x50];
    s16   edict;       // +0x58
    u8    pad_5a[0x67];
    u8    bC1;         // +0xc1
    u8    pad_c2[0x1c];
    s16   modelIdx;    // +0xde
    u8    pad_e0[0x154];
    u32   flags234;    // +0x234
    u8    pad_238[0xd8];
    u32   hMoveParent; // +0x310
    u8    pad_314[0x185];
    u8    b499;        // +0x499
    u8    pad_49a[0x0a];
    u8    b4a4;        // +0x4a4
    u8    pad_4a5[0x10f];
    u32   flags5b4;    // +0x5b4
    u8    pad_5b8[0x6c];
    s32   d624;        // +0x624
    u8    pad_628[0x14];
    u8    b63c;        // +0x63c
    u8    pad_63d[0x8ef];
    s32   attLock;     // +0xf2c
    s32   attChest;    // +0xf30
    s32   cachedModel; // +0xf34
    u8    pad_f38[0xa8];
    s32   seq;         // +0xfe0
    u8    pad_fe4[0x254];
    u8    b1238;       // +0x1238
    u8    pad_1239[0x36f];
    u8*   weapInfo;    // +0x15a8
    u32   hPlayer;     // +0x15b0
    u8    pad_15b4[2];
    u8    b15b6;       // +0x15b6
    u8    pad_15b7;
    u32   hWeapon;     // +0x15b8
    u8    pad_15bc[0x128];
    u32   activeSlots[3]; // +0x16e4
    u8    pad_16f0[0xd64];
    s32   weapState;   // +0x2454
    u8    pad_2458[0x2f8];
    s32   itemType;    // +0x2750
    u8    pad_2754[0x1fc];
    u8    stateFlags[4]; // +0x2950
    u8    pad_2954[0x310d];
    u8    b5a61;       // +0x5a61
    u8    pad_5a62[0xde];
    s32   aiClassIdx;  // +0x5b40
};
static_assert(offsetof(BaseEnt, edict) == 0x58, "edict");
static_assert(offsetof(BaseEnt, bC1) == 0xc1, "bC1");
static_assert(offsetof(BaseEnt, modelIdx) == 0xde, "modelIdx");
static_assert(offsetof(BaseEnt, flags234) == 0x234, "flags234");
static_assert(offsetof(BaseEnt, hMoveParent) == 0x310, "hMoveParent");
static_assert(offsetof(BaseEnt, b499) == 0x499, "b499");
static_assert(offsetof(BaseEnt, b4a4) == 0x4a4, "b4a4");
static_assert(offsetof(BaseEnt, flags5b4) == 0x5b4, "flags5b4");
static_assert(offsetof(BaseEnt, d624) == 0x624, "d624");
static_assert(offsetof(BaseEnt, b63c) == 0x63c, "b63c");
static_assert(offsetof(BaseEnt, attLock) == 0xf2c, "attLock");
static_assert(offsetof(BaseEnt, seq) == 0xfe0, "seq");
static_assert(offsetof(BaseEnt, b1238) == 0x1238, "b1238");
static_assert(offsetof(BaseEnt, weapInfo) == 0x15a8, "weapInfo");
static_assert(offsetof(BaseEnt, hPlayer) == 0x15b0, "hPlayer");
static_assert(offsetof(BaseEnt, hWeapon) == 0x15b8, "hWeapon");
static_assert(offsetof(BaseEnt, activeSlots) == 0x16e4, "activeSlots");
static_assert(offsetof(BaseEnt, weapState) == 0x2454, "weapState");
static_assert(offsetof(BaseEnt, itemType) == 0x2750, "itemType");
static_assert(offsetof(BaseEnt, stateFlags) == 0x2950, "stateFlags");
static_assert(offsetof(BaseEnt, b5a61) == 0x5a61, "b5a61");
static_assert(offsetof(BaseEnt, aiClassIdx) == 0x5b40, "aiClassIdx");

struct DamageInfo
{
    u8  pad_00[0x2c];
    u32 hAttacker; // +0x2c
};
} // namespace

extern "C" {
extern EntityEntry      g_EntityList[];     // 0x14241f1a8
extern GlobalsEdict*    g_pGlobalsEdict;    // 0x14d4ec368
extern IModelInfo*      g_pModelInfo;       // 0x14d4ec360
extern AISettingsEntry* g_aiSettingsTable;  // 0x165e4b850
extern const char       g_emptyStr[];       // 0x141324120

s32  __fastcall sub_14101b080(BaseEnt* weap, s32 act);                               // 0x14101b080
s32  __fastcall sub_14101aba0(BaseEnt* weap, s32 act);                               // 0x14101aba0
s32  __fastcall sub_140b4c6f0(BaseEnt* self, s32 act, void* a3, s32 a4);             // 0x140b4c6f0
s32  __fastcall sub_140cc8660(BaseEnt* self, s32 seq, s32 desired);                  // 0x140cc8660
void __fastcall sub_140b488b0(BaseEnt* self, s32 seq);                               // 0x140b488b0
const char* __fastcall sub_140b61e30(BaseEnt* self);                                 // 0x140b61e30
void __cdecl    sub_1408ddb70(const char* fmt, ...);                                 // 0x1408ddb70
KVNode* __fastcall KeyValues__FindKey(void* kv, const char* name, bool create);      // 0x1404744e0
const char* __fastcall sub_140474ae0(KVNode* kv, const char* name, const char* def); // 0x140474ae0
void __fastcall sub_140bda150(BaseEnt* self, DamageInfo* info);                      // 0x140bda150
void __fastcall sub_140bb4c90(void* a1, BaseEnt* self, DamageInfo* info);            // 0x140bb4c90
bool __fastcall sub_140b52d20(u32* slots, BaseEnt* item);                            // 0x140b52d20
}

static FORCEINLINE BaseEnt* GetEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntityEntry* e = &g_EntityList[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return reinterpret_cast<BaseEnt*>(e->ent);
}

static FORCEINLINE bool IsPlayer(BaseEnt* e)
{
    typedef bool (__fastcall* IsPlayerFn)(BaseEnt*);
    return reinterpret_cast<IsPlayerFn>((*reinterpret_cast<void***>(e))[0x2e8 / 8])(e);
}

static FORCEINLINE bool IsNPC(BaseEnt* e)
{
    typedef bool (__fastcall* IsNPCFn)(BaseEnt*);
    return reinterpret_cast<IsNPCFn>((*reinterpret_cast<void***>(e))[0x230 / 8])(e);
}

static FORCEINLINE void MarkNetDirty(BaseEnt* e)
{
    if (e->edict != -1)
        _InterlockedOr16(&g_pGlobalsEdict->edicts->flags[e->edict], 0x200);
}


// @decomp va=0x140b4d110 symbol=Entity_UpdateAttachments_ag status=cleaned name=sub_140b4d110 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_UpdateAttachments_ag(BaseEnt* self)
{
    s32 modelIdx = self->modelIdx;
    if (modelIdx == self->cachedModel)
        return;

    typedef s32  (__fastcall* LookupAttFn)(BaseEnt*, const char*);
    typedef bool (__fastcall* BoolFn)(BaseEnt*);
    s32 chest = reinterpret_cast<LookupAttFn>((*reinterpret_cast<void***>(self))[0x1b0 / 8])(self, "CHESTFOCUS");
    s32 lock = reinterpret_cast<LookupAttFn>((*reinterpret_cast<void***>(self))[0x1b0 / 8])(self, "SMART_AMMO_LOCK");
    if (lock <= 0)
    {
        if (IsNPC(self))
        {
            BaseEnt* npc = IsNPC(self) ? self : nullptr;
            s32 idx = npc->aiClassIdx;
            if (g_aiSettingsTable[idx].lockAttachValid > 0)
                lock = g_aiSettingsTable[idx].lockAttach;
        }
        else if (IsPlayer(self))
        {
            lock = chest;
        }
        else if (reinterpret_cast<BoolFn>((*reinterpret_cast<void***>(self))[0x368 / 8])(self))
        {
            lock = reinterpret_cast<LookupAttFn>((*reinterpret_cast<void***>(self))[0x1b0 / 8])(self, "LIGHT");
        }
    }
    self->attLock = lock;
    self->attChest = chest;
    self->cachedModel = modelIdx;
}


// @decomp va=0x140b6a430 symbol=Entity_SelectWeaponSeq_ag status=cleaned name=sub_140b6a430 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_SelectWeaponSeq_ag(BaseEnt* self, void* mods, s32 modCount)
{
    BaseEnt* player = GetEnt(self->hPlayer);
    if (!player || !IsPlayer(player))
        player = nullptr;

    if (self->modelIdx == 0)
        return;

    u32 hw = self->hWeapon;
    BaseEnt* weap = (hw != 0xffffffffu && g_EntityList[static_cast<u16>(hw)].serial == (hw >> 16)) ? reinterpret_cast<BaseEnt*>(g_EntityList[static_cast<u16>(hw)].ent) : nullptr;
    s32 act;
    if (player->b5a61)
    {
        act = sub_14101b080(weap, 0x1cc);
    }
    else
    {
        s32 st = weap->weapState;
        s32 want;
        if (st >= 1 && st <= 3 && weap->stateFlags[st - 1])
            want = st + 0x1d0;
        else
            want = 0x1d0;
        act = sub_14101aba0(weap, want);
    }

    s32 seq = sub_140b4c6f0(self, act, mods, modCount);
    if (seq < 0)
        return;

    s32 prev = sub_140cc8660(self, self->seq, seq);
    if (prev >= 0)
        sub_140b488b0(self, prev);

    u8 diff = (prev != seq) ? 1 : 0;
    if (self->b15b6 != diff)
    {
        MarkNetDirty(self);
        self->b15b6 = diff;
    }
}


// @decomp va=0x140b3da50 symbol=AI_GetAssetSetting_ag status=cleaned name=sub_140b3da50 subsys=particles
extern "C" DECOMP_NOINLINE const char** AI_GetAssetSetting_ag(BaseEnt* self, const char** outVal, const char* key)
{
    void* kv = g_aiSettingsTable[self->aiClassIdx].kv;
    if (!kv)
    {
        s32 entIdx = (self->edict != -1) ? self->edict : 0;
        sub_1408ddb70("AI setting not set for '%s' %d", sub_140b61e30(self), entIdx);
        *outVal = g_emptyStr;
        return outVal;
    }

    KVNode* node = KeyValues__FindKey(kv, key, false);
    if (!node)
    {
        *outVal = g_emptyStr;
        return outVal;
    }

    if (node->type != 1)
    {
        s32 entIdx = (self->edict != -1) ? self->edict : 0;
        sub_1408ddb70("AI settings value not valid asset for key %s for '%s' %d", key, sub_140b61e30(self), entIdx);
        *outVal = g_emptyStr;
        return outVal;
    }

    *outVal = sub_140474ae0(node, nullptr, g_emptyStr);
    return outVal;
}



