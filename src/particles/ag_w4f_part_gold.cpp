// Source Engine Squirrel array helpers and entity utility functions.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" short _InterlockedOr16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedOr16)

namespace
{
struct RefObj
{
    virtual void Slot0() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct SQVal
{
    u32     type;
    u32     pad_04;
    RefObj* ref;
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQArray
{
    u8     pad_00[0x48];
    SQVal* data; // +0x48
    s32    size; // +0x50
};

struct SQVM
{
    u8     pad_00[0x54];
    s32    stackBase; // +0x54
    SQVal* stack;     // +0x58
    u8     pad_60[0x18];
    s32    top;       // +0x78
};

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

struct BaseEnt
{
    virtual void v00();
    u8    pad_08[0x50];
    s16   edict;     // +0x58
    u8    pad_5a[0x1d6];
    u32   flags230;  // +0x230
    u8    pad_234[0xd4];
    u8    moveType;  // +0x308
    u8    pad_309[0x97];
    u32   hOwner;    // +0x3a0
    u8    pad_3a4[0x14];
    void* physObj;   // +0x3b8
    u8    pad_3c0[0xa0];
    u32   d460;      // +0x460
    u8    pad_464[0xdd0];
    u32   d1234;     // +0x1234
    u8    pad_1238[0x378];
    u32   hRider;    // +0x15b0
    u8    pad_15b4[0x3b1];
    u8    b1965;     // +0x1965
    u8    pad_1966[0x412a];
    u8    netObj[0x240]; // +0x5a90
    u8    b5cd0;     // +0x5cd0
    u8    pad_5cd1[8];
    u8    b5cd9;     // +0x5cd9
    u8    pad_5cda[6];
    u8    b5ce0;     // +0x5ce0
    u8    b5ce1;     // +0x5ce1
    u8    pad_5ce2[6];
    u8    b5ce8;     // +0x5ce8
    u8    pad_5ce9[0x7bf];
    u32   flags64a8; // +0x64a8
};
static_assert(offsetof(BaseEnt, edict) == 0x58, "edict");
static_assert(offsetof(BaseEnt, hOwner) == 0x3a0, "hOwner");
static_assert(offsetof(BaseEnt, physObj) == 0x3b8, "physObj");
static_assert(offsetof(BaseEnt, d460) == 0x460, "d460");
static_assert(offsetof(BaseEnt, hRider) == 0x15b0, "hRider");
static_assert(offsetof(BaseEnt, b1965) == 0x1965, "b1965");
static_assert(offsetof(BaseEnt, netObj) == 0x5a90, "netObj");
static_assert(offsetof(BaseEnt, b5cd0) == 0x5cd0, "b5cd0");
static_assert(offsetof(BaseEnt, b5ce8) == 0x5ce8, "b5ce8");
static_assert(offsetof(BaseEnt, flags64a8) == 0x64a8, "flags64a8");

struct SlotCtrl
{
    u8       pad_00[0x7c];
    u32      d7c;    // +0x7c
    u8       pad_80[0xc0];
    u32      d140;   // +0x140
    u8       b144;   // +0x144
    u8       pad_145[0x7b];
    BaseEnt* owner;  // +0x1c0
};
static_assert(offsetof(SlotCtrl, owner) == 0x1c0, "owner");

struct Vec3
{
    float x, y, z;
};
} // namespace

extern "C" {
extern EntityEntry   g_EntityList[];  // 0x14241f1a8
extern GlobalsEdict* g_pGlobalsEdict; // 0x14d4ec368

s32  __fastcall SQVM_RaiseError(SQVM* v, const char* fmt, ...);                 // 0x1410833a0
void __fastcall SQVM_PrintObjVal(SQVM* v, SQVal* val, SQVal* out);              // 0x14109aed0
void __fastcall sub_140b1d320(SQVM* v, SQVal* val);                             // 0x140b1d320
void __fastcall sub_140b1d8c0(SQArray* arr);                                    // 0x140b1d8c0
s32  __fastcall sub_1410651e0(SQVM* v, const char* msg);                        // 0x1410651e0
bool __fastcall sub_1401f9060(const Vec3* v);                                   // 0x1401f9060
void __cdecl    sub_1408ddb70(const char* fmt, ...);                            // 0x1408ddb70
void __fastcall sub_140d01d90(BaseEnt* ent, const Vec3* vel);                   // 0x140d01d90
void __fastcall sub_140b49c90(void* p);                                         // 0x140b49c90
void __fastcall sub_140dbf710(BaseEnt* ent);                                    // 0x140dbf710
void __fastcall sub_140d00790(BaseEnt* ent);                                    // 0x140d00790
void __fastcall sub_140f7b650(SlotCtrl* self, s32 idx);                         // 0x140f7b650
bool __fastcall sub_141013c30(BaseEnt* ent);                                    // 0x141013c30
bool __fastcall sub_141008170(BaseEnt* ent, s32 a2);                            // 0x141008170
void __fastcall sub_140b52170(BaseEnt* self, BaseEnt* item);                    // 0x140b52170
bool __fastcall sub_141007ad0(BaseEnt* item, u8 flag);                          // 0x141007ad0
}

static FORCEINLINE void ReleaseSQVal(SQVal* v)
{
    if ((v->type & 0x08000000u) && --v->ref->refs == 0)
        v->ref->Release();
}

static FORCEINLINE s32 SqBoolRet(s32 r)
{
    return ((r >> 31) & -2) + 1;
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

static FORCEINLINE void MarkNetDirty(BaseEnt* e)
{
    if (e->edict != -1)
        _InterlockedOr16(&g_pGlobalsEdict->edicts->flags[e->edict], 0x200);
}

static FORCEINLINE void NotifyByte(SlotCtrl* self, u8* pField)
{
    if (*pField)
    {
        typedef void (__fastcall* NotifyFn)(void*, void*);
        void* net = self->owner->netObj;
        reinterpret_cast<NotifyFn>(**reinterpret_cast<void***>(net))(net, pField);
        *pField = 0;
    }
}




// @decomp va=0x140f7aaa0 symbol=SlotCtrl_Reset_ag status=cleaned name=sub_140f7aaa0 subsys=particles
extern "C" DECOMP_NOINLINE void SlotCtrl_Reset_ag(SlotCtrl* self)
{
    NotifyByte(self, &self->owner->b5cd0);
    NotifyByte(self, &self->owner->b5cd9);
    self->d140 = 0xffffffffu;
    self->b144 = 0;
    NotifyByte(self, &self->owner->b5ce8);
    NotifyByte(self, &self->owner->b5ce0);
    NotifyByte(self, &self->owner->b5ce1);

    BaseEnt* owner = self->owner;
    if (static_cast<u8>(owner->flags230 >> 11) & 1)
        sub_140d00790(owner);

    self->d7c = owner->d460;
    for (s32 i = 0; i < 9; ++i)
        sub_140f7b650(self, i);
}


// @decomp va=0x140b52050 symbol=Entity_EquipSlot_ag status=cleaned name=shared_vfunc_b52050 subsys=particles
extern "C" DECOMP_NOINLINE bool Entity_EquipSlot_ag(BaseEnt* self, s32 slot, BaseEnt* item)
{
    if (!item)
        return false;

    typedef u32* (__fastcall* GetSlotsFn)(BaseEnt*);
    typedef bool (__fastcall* CanEquipFn)(BaseEnt*, BaseEnt*, bool);
    typedef void (__fastcall* SetSlotFn)(BaseEnt*, s32, BaseEnt*);

    u32* slots = reinterpret_cast<GetSlotsFn>((*reinterpret_cast<void***>(self))[0xa58 / 8])(self);
    BaseEnt* cur = GetEnt(slots[slot + 0x44 / 4]);
    if (cur && cur->d1234 == 11)
        return false;

    if (cur == item)
    {
        if (sub_141013c30(item))
            return false;
        return sub_141007ad0(item, 0);
    }

    if (!reinterpret_cast<CanEquipFn>((*reinterpret_cast<void***>(self))[0xa18 / 8])(self, item, false))
        return false;
    if (cur && !sub_141008170(cur, 0))
        return false;
    reinterpret_cast<SetSlotFn>((*reinterpret_cast<void***>(self))[0xa40 / 8])(self, slot, item);
    if (static_cast<u32>(*reinterpret_cast<s32*>(reinterpret_cast<u8*>(item) + 0x2750) - 1) > 4u && slot == 0)
        sub_140b52170(self, item);
    return sub_141007ad0(item, cur ? cur->b1965 : 0);
}

