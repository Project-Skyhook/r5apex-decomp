// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace AnimEventDispatch
{

struct EntityEntry
{
    void* ptr;              // +0x00
    u32 serial;             // +0x08
    u8 pad0C[0x14];
};

extern "C" EntityEntry g_EntityList_141f33f58[];

static FORCEINLINE void* ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntityEntry* e = &g_EntityList_141f33f58[h & 0xFFFFu];
    if (e->serial != (h >> 16))
        return nullptr;
    return e->ptr;
}

struct HandleBank
{
    u8 pad00[0x08];
    u32 weapons[9];         // +0x08
    u32 gadgets[6];         // +0x2C
    u32 slots44[3];         // +0x44
};

struct AnimEntity
{
    void** vtbl;            // +0x00
    u8 pad08[0x08];
    void* mdlOwner;         // +0x10
    u8 pad18[0x90];
    s16 modelIndex;         // +0xA8
    u8 padAA[0x1CE];
    u32 packedWeights[8];   // +0x278
    u8 pad298[0xE60];
    int lockAttach;         // +0x10F8
    int chestAttach;        // +0x10FC
    int cachedModelIdx;     // +0x1100
    u8 pad1104[0x274];
    float swingPos;         // +0x1378
    float swingVel;         // +0x137C
    float swingTime;        // +0x1380
    u8 pad1384[0x37C];
    u8 weaponSlotMap[2];    // +0x1700
    u8 pad1702[0x14];
    u8 gadgetSlotMap[3];    // +0x1716
    u8 gadgetFlags[3];      // +0x1719
    u8 pad171C[0x08];
    int allReadyFlag;       // +0x1724
    u8 pad1728[0x29];
    u8 slotReadyMask;       // +0x1751
    u8 pad1752[0x36];
    u32 hOwner1788;         // +0x1788
    u8 pad178C[0x2A8];
    int classIdx1A34;       // +0x1A34
};

struct ModelClassData
{
    u8 pad00[0x178C];
    int lockAttachCount;    // +0x178C
    int lockAttachIdx;      // +0x1790
    u8 pad1794[0x334];
};

extern "C" ModelClassData* g_ModelClassTable_16570c5c0;

struct SlotEntity
{
    u8 pad00[0x1354];
    int state1354;          // +0x1354
    u8 pad1358[0x0C];
    u8 flags1364;           // +0x1364
};

struct StateEntity
{
    u8 pad00[0x27E0];
    int mode27E0;           // +0x27E0
};

struct HandleHolder
{
    u8 pad00[0x08];
    u32 handle;             // +0x08
};

struct PropObj
{
    u8 pad00[0x08];
    AnimEntity* ent;        // +0x08
    u8 pad10[0x1C];
    u8 type2C;              // +0x2C
};

struct DirtyNode
{
    u8 pad00[0x36];
    u8 active36;            // +0x36
    u8 pad37[0x03];
    s16 idx3A;              // +0x3A
};

struct DirtySystem
{
    u8 pad00[0x10400];
    u16 nodeFlags[0x2000];  // +0x10400
    u8 pad14400[0x4200];
    u32 parentIdx[1];       // +0x18600
    u8 pad18604[0x1C];
    u16 dirtyMasks[1];      // +0x18620
};

extern "C" u8 g_DirtySys_1422ea3e0[];
extern "C" u16 g_GlobalDirtyMask_142302a10;
extern "C" int g_DirtyCount_142302a14;

extern "C" void ReportOutOfRange_1408ddb70(const char* fmt, int max, int idx);
extern "C" const char g_szOutOfRangeFmt[];

extern "C" const float g_Epsilon_163fea524;

struct AnimEventData
{
    u8 pad00[0x10];
    u8 param10[0x10];       // +0x10
    u8 param20[0x28];       // +0x20
    u8 byte48;              // +0x48
    u8 pad49[0x17];
    u64 arg60;              // +0x60
    u8 pad68[0x04];
    u32 arg6C;              // +0x6C
};

} // namespace AnimEventDispatch
using namespace AnimEventDispatch;

// Returns the entity handle resolved from weaponSlotMap[slot] via vtable slot 0x850 handle bank.
// @decomp va=0x1407cf710 symbol=GetWeaponInSlot_7cf710 status=cleaned name=GetWeaponInSlot subsys=animation
extern "C" DECOMP_NOINLINE void* GetWeaponInSlot_7cf710(AnimEntity* self, u32 slot)
{
    if (slot >= 2)
        return nullptr;

    u8 mapped = self->weaponSlotMap[slot];
    if (mapped == 0xFD || mapped == 0xFF)
        return nullptr;

    typedef HandleBank* (*GetBankFn)(AnimEntity*);
    HandleBank* bank = reinterpret_cast<GetBankFn>(self->vtbl[0x850 / 8])(self);
    if (mapped >= 9)
        return nullptr;

    return ResolveHandle(bank->weapons[static_cast<s8>(mapped)]);
}

#pragma float_control(pop)

// Forwards an AnimEventData record to vtable slot 0x430.
// @decomp va=0x1407d6bb0 symbol=DispatchAnimEvent_7d6bb0 status=cleaned name=DispatchAnimEvent subsys=animation
extern "C" DECOMP_NOINLINE void DispatchAnimEvent_7d6bb0(AnimEntity* self, AnimEventData* data, int a3, int a4, void* a5, void* a6)
{
    typedef void (*DispatchFn)(AnimEntity*, u64, AnimEventData*, void*, void*, u16, u32, int, int, void*, void*);
    reinterpret_cast<DispatchFn>(self->vtbl[0x430 / 8])(
        self,
        data->arg60,
        data,
        data->param10,
        data->param20,
        data->byte48,
        data->arg6C,
        a3,
        a4,
        a5,
        a6);
}
