#include "tier0/platform.h"

namespace W8AnimationI
{

struct IVtblObj
{
    void** vtbl;
};

struct HandleEntry
{
    void* ptr;          // +0x00
    int serial;         // +0x08
    u8 pad0C[0x14];
};
static_assert(sizeof(HandleEntry) == 0x20, "HandleEntry size");

struct Slot40
{
    u32 id;             // +0x00
    u32 pad04;
    u8 flag08;          // +0x08
    u8 pad09[0x17];
    u8* obj20;          // +0x20
};
static_assert(sizeof(Slot40) == 0x28, "Slot40 size");

struct Entity
{
    void** vtbl;        // +0x00
    void* model8;       // +0x08
    IVtblObj sub10;     // +0x10
    u8 pad18[0x40];
    u32 flags58;        // +0x58
    u32 pad5C;
    u64 script60;       // +0x60
    u8 pad68[0x28];
    s16 nameIdx90;      // +0x90
    u8 pad92[0x86];
    u32 handle118;      // +0x118
    u8 pad11C[0x54];
    u32 v170;           // +0x170
    u32 v174;           // +0x174
    u8 pad178[0x214];
    u8 flag38C;         // +0x38C
    u8 pad38D[0x07];
    u32 flags394;       // +0x394
    u8 pad398[0x6C];
    int v404;           // +0x404
    u8 pad408[0x34];
    u32 parent43C;      // +0x43C
    u8 pad440[0x18];
    u8 coll458[0x40];   // +0x458
    u8 pad498[0x88];
    u8 flag520;         // +0x520
    u8 pad521[0x18F];
    void* p6B0;         // +0x6B0
    void* p6B8;         // +0x6B8
    u8 pad6C0[0x82];
    u16 w742;           // +0x742
    u8 pad744[0x28C];
    void* p9D0;         // +0x9D0
    u8 pad9D8[0x10];
    u64 mask9E8;        // +0x9E8
    u8 pad9F0[0x18];
    u8 colA08[3];       // +0xA08
    u8 padA0B[0x979];
    u8 flag1384;        // +0x1384
    u8 pad1385[0x03];
    u32 owner1388;      // +0x1388
    u8 pad138C[0x4C];
    u32 h13D8;          // +0x13D8
};

struct CollProp
{
    void** vtbl;        // +0x00
    Entity* ent8;       // +0x08
    u8 pad10[0x18];
    u32 flags28;        // +0x28
    u8 pad2C[0x12];
    u16 handle3E;       // +0x3E
};

extern "C" HandleEntry g_EntList_141f33f58[];
extern "C" void Warn_1408ddb70(const char* fmt, ...);
extern "C" void* GetScriptInst_1407d9330(Entity*);
extern "C" bool Call7ba010_1407ba010(u64*, void*);
extern "C" void Call7f1400_1407f1400(void*, void*, void*);
extern "C" void Call7f15d0_1407f15d0(void*, int);
extern "C" void Call7f12f0_1407f12f0(void*);
extern "C" void CallA1a790_140a1a790(Entity*, Entity*);
extern "C" void BaseGrenVf122_140621d70(Entity*);
extern "C" void* Call7e1810_1407e1810(u8*);
extern "C" void Call7dc660_1407dc660(u8*, u64);
extern "C" void BaseGrenVf75_1405fc7d0(Entity*);
extern "C" void Call7e1dc0_1407e1dc0(Entity*);
extern "C" void BaseCtor_1406161b0(Entity*);
extern "C" void Call5c8870_1405c8870(Entity*);
extern "C" int StrCmp_140466d30(const char*, const char*);
extern "C" void ParseColor_14047d7f0(int*, const char*);
extern "C" bool BaseKeyValue_1407d59c0(Entity*, const char*, const char*);
extern "C" void BaseBeamVf219_140621930(Entity*, void*, void*);
extern "C" void* DynamicCast_14119fa5c(void*, u32, void*, void*, u32);
extern "C" void BeamCtor_1407e8970(Entity*);
extern "C" void PickupDtor_1407eccd0(void*);
extern "C" void OpDelete_14117fcf0(void*, size_t);
extern "C" void ReleaseHandle_1402ee9d0(void*, u16);
extern "C" Entity* GetOwner_1407d8850(Entity*);
extern "C" void* CollVf17_1407ef950(void*, void*);
extern "C" void DoorBaseCtor_1406928a0(Entity*);
extern "C" bool CheckDoor_1407f6be0(Entity*, void*);
extern "C" void* FindSound_14047bda0(void*, const char*);
extern "C" void (*g_pLock_1412969c0)(void*);
extern "C" void (*g_pUnlock_1412969b0)(void*);
extern "C" void Call715cf0_140715cf0(void*, int, void*);
extern "C" void Call7dbe00_1407dbe00(Entity*, int);
extern "C" void* CallB1c760_140b1c760(void*);

extern "C" void* g_ScriptVM_14d4d9700;
extern "C" int g_WarnCount_1696e50bc;
extern "C" IVtblObj* g_ModelInfo_14d413e20;
extern "C" const char g_Empty_141324120[];
extern "C" const char g_Warn_1413bb620[];
extern "C" const char g_Warn_1414341a0[];
extern "C" const char g_Warn_141434ba0[];
extern "C" const char g_Warn_141435230[];
extern "C" const char g_StrColor_141435c48[];
extern "C" const char g_Warn_141437390[];
extern "C" const char g_Warn_141437520[];
extern "C" const char g_Warn_141437580[];
extern "C" const char g_StrDoorA_141437130[];
extern "C" const char g_StrDoorB_141437740[];
extern "C" const char g_StrDoorC_141437728[];

extern "C" void* g_Vtbl_1414474a8;
extern "C" void* g_Vtbl_14144abe8;
extern "C" void* g_Vtbl_14144bf50;
extern "C" void* g_Vtbl_14144a3f8;
extern "C" void* g_Vtbl_141445b60;
extern "C" void* g_Vtbl_141447ee8;
extern "C" void* g_Vtbl_14144aa38;
extern "C" void* g_Vtbl_1414492d0;
extern "C" void* g_Vtbl_14144c7b8;
extern "C" void* g_Vtbl_141445b30;
extern "C" void* g_Vtbl_1414490d8;
extern "C" void* g_Vtbl_141449398;
extern "C" void* g_Vtbl_1414463f0;
extern "C" void* g_Vtbl_14144c7f0;
extern "C" void* g_Vtbl_1414460f8;
extern "C" void* g_Vtbl_14144bf38;
extern "C" void* g_Vtbl_141329a98;
extern "C" void* g_Vtbl_1413e8a00;
extern "C" void* g_Vtbl_1413cb5f0;

extern "C" u8 g_TypeA_142888a58[];
extern "C" u8 g_TypeB_14288ca08[];
extern "C" u8 g_TypeC_142888d08[];
extern "C" u8 g_HandleMgr_14c01baa0[];
extern "C" u8 g_SoundSys_1647ccf48[];
extern "C" u8 g_Lock_16432bfc8[];
extern "C" Slot40 g_Slots_1647ccfd0[0x4B0];
extern "C" u8* g_Array_167ed8588;

static FORCEINLINE Entity* ResolveEnt(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    HandleEntry* e = &g_EntList_141f33f58[h & 0xFFFFu];
    if (e->serial != static_cast<int>(h >> 16))
        return nullptr;
    return static_cast<Entity*>(e->ptr);
}

} // namespace W8AnimationI
using namespace W8AnimationI;

// Calls base C_Beam::vfunc_219 and propagates flags58 bit 0 from the dynamic-cast target entity.
// @decomp va=0x1407eb6b0 symbol=Beam_vfunc_219 status=cleaned name=C_Beam::vfunc_219 subsys=animation
extern "C" DECOMP_NOINLINE bool Beam_vfunc_219(Entity* self, void* a, void* b)
{
    BaseBeamVf219_140621930(self, a, b);
    Entity* e = static_cast<Entity*>(DynamicCast_14119fa5c(b, 0, g_TypeA_142888a58, g_TypeB_14288ca08, 0));
    if (e && (e->flags58 & 1u))
    {
        self->flags58 |= 1u;
        return false;
    }
    return true;
}

