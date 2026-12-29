// Client animation list queries, entity flag filters, and beam render vfunc helpers.

#include "tier0/platform.h"
#include <intrin.h>

namespace AnimListQueries
{

struct EntityEntry
{
    void* ptr;              // +0x00
    u32 serial;             // +0x08
    u8 pad0C[0x14];
};
static_assert(sizeof(EntityEntry) == 0x20, "EntityEntry size");

extern "C" EntityEntry g_EntityList_141f33f58[];

static FORCEINLINE void* ResolveEnt(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntityEntry* e = &g_EntityList_141f33f58[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return e->ptr;
}

// --- 0x1407f12f0, 0x1407f15d0, 0x1407f1760 ---
struct DirtyOwner
{
    u8 pad00[0x08];
    u32 handle08;           // +0x08
    u8 pad0C[0x2C];
    u32 flag38;             // +0x38
    u8 pad3C[0x1C];
    u32 bits58;             // +0x58
    u8 pad5C[0x6E5];
    u8 b741;                // +0x741
    u16 idx742;             // +0x742
};

struct DirtyNode
{
    u8 pad00[0x08];
    DirtyOwner* owner;      // +0x08
    u8 pad10[0x26];
    char queued36;          // +0x36
    u8 dirty37;             // +0x37
    u8 blocked38;           // +0x38
    u8 pad39;
    s16 slot3A;             // +0x3A
    u8 pad3C[0x04];
    u16 mask40;             // +0x40
};

extern "C" u8 g_DirtyBase_1422ea3e0[];
extern "C" short g_DirtyMask_142302a10;
extern "C" int g_DirtyExtraCount_142302a14;
extern "C" long g_DirtyCount_142302a18;
extern "C" u16 g_DirtyMasks_1422fa7e0[];
extern "C" u32 g_DirtyHandles_1422ea3e0[];
extern "C" u32 g_FlagTable_1424352b64[];
extern "C" long g_FlagCount_16447abe8;
extern "C" u16 g_FlagList_164476be8[];

// --- 0x1407ce580 ---
struct HandleList15
{
    u8 pad00[0x08];
    u32 listA[9];           // +0x08..+0x28
    u32 listB[6];           // +0x2C..+0x40
};

// --- 0x1407d6f10 ---
struct NameEntry30
{
    u8 pad00[0x18];
    const char* name;       // +0x18
    u8 pad20[0x10];
};
static_assert(sizeof(NameEntry30) == 0x30, "NameEntry30 size");

struct NameTable
{
    u8 pad00[0x788];
    NameEntry30* entries;   // +0x788
    u8 pad790[0x10];
    int count;              // +0x7A0
};

// --- 0x1407d06c0, 0x1407cf1d0 ---
struct HandleList3
{
    u8 pad00[0x44];
    u32 handles[3];         // +0x44..+0x4C
};

struct EntBox
{
    u8 pad00[0x08];
    u32 handle;             // +0x08
};

// --- 0x1407c0f60 ---
struct SlotOwner
{
    u8 pad00[0xA8];
    s16 curA8;              // +0xA8
    u8 padAA[0xE3E];
    u8 disabledEE8;         // +0xEE8
    u8 padEE9[0x5B3];
    int arr149C[9];         // +0x149C
    int arr14C0[9];         // +0x14C0
};

struct SlotItem
{
    u8 pad00[0x08];
    SlotOwner* owner;       // +0x08
    int idx;                // +0x10
    u32 pad14;
};
static_assert(sizeof(SlotItem) == 0x18, "SlotItem size");

struct SlotContainer
{
    SlotItem items[1];      // indexed at idx + 0xCB
};

extern "C" void NotifySlot_1407d7e40(SlotOwner* owner, int code);

// --- 0x1407d8850 ---
struct ParentNode
{
    u8 pad00[0x118];
    u32 parent;             // +0x118
};

} // namespace AnimListQueries
using namespace AnimListQueries;

// Returns true if target matches any resolved entity handle in listA[9] or listB[6].
// @decomp va=0x1407ce580 symbol=HasEntityInLists_7ce580 status=cleaned name=HasEntityInHandleLists subsys=animation
extern "C" DECOMP_NOINLINE bool HasEntityInLists_7ce580(HandleList15* self, void* target)
{
    if (!target)
        return false;

    for (int i = 0; i < 9; ++i)
    {
        void* e = (static_cast<u32>(i) < 9u) ? ResolveEnt(self->listA[i]) : nullptr;
        if (target == e)
            return true;
    }
    for (int i = 0; i < 6; ++i)
    {
        void* e = (static_cast<u32>(i) < 6u) ? ResolveEnt(self->listB[i]) : nullptr;
        if (target == e)
            return true;
    }
    return false;
}

// Linear search over NameTable entries comparing up to 32 bytes; returns index or -1.
// @decomp va=0x1407d6f10 symbol=FindNameIndex_7d6f10 status=cleaned name=FindNameIndex32 subsys=animation
extern "C" DECOMP_NOINLINE int FindNameIndex_7d6f10(NameTable* self, const char* target)
{
    int count = self->count;
    for (int i = 0; i < count; ++i)
    {
        const char* name = self->entries[i].name;
        s64 rem = 32;
        const char* p = target;
        bool eq = true;
        while (rem > 0)
        {
            u8 c1 = static_cast<u8>(name[p - target]);
            --rem;
            if (c1 != static_cast<u8>(*p))
            {
                eq = false;
                break;
            }
            if (c1 == 0)
                break;
            ++p;
        }
        if (eq)
            return i;
    }
    return -1;
}

namespace AnimEntityFilters
{

struct EntityEntry
{
    void* ptr;              // +0x00
    u32 serial;             // +0x08
    u8 pad0C[0x14];
};
static_assert(sizeof(EntityEntry) == 0x20, "EntityEntry size");

extern "C" EntityEntry g_EntityList_141f33f58[];

static FORCEINLINE void* ResolveEnt(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntityEntry* e = &g_EntityList_141f33f58[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return e->ptr;
}

struct EntCommon
{
    void** vtbl;            // +0x00
    u8 pad08[0x50];
    u32 flags58;            // +0x58
    u8 pad5C[0xBC];
    u32 parent118;          // +0x118
    u8 pad11C[0x1D0];
    int val2EC;             // +0x2EC
    u8 pad2F0[0x24];
    u32 bits314;            // +0x314
    u8 pad318[0x7C];
    u32 bits394;            // +0x394
    u8 pad398[0x54];
    u32 bits3EC;            // +0x3EC
    u8 pad3F0[0x62];
    u8 b452;                // +0x452
    u8 pad453[0x85];
    int mode4D8;            // +0x4D8
    u32 mask4DC;            // +0x4DC
    u8 pad4E0[0x2C];
    int val50C;             // +0x50C
    u8 pad510[0x278];
    u8* arr788;             // +0x788
    u8 pad790[0x10];
    int count7A0;           // +0x7A0
    u8 pad7A4[0x58];
    u8 check7FC;            // +0x7FC
    u8 pad7FD[0x1EB];
    u64 bits9E8;            // +0x9E8
    u8 pad9F0[0x38];
    u32 flagsA28;           // +0xA28
    u8 padA2C[2];
    u8 enabledA2E;          // +0xA2E
    u8 padA2F[0xF1];
    int stateB20;           // +0xB20
    u8 padB24[0x0C];
    u64 qB30;               // +0xB30
    u64 qB38;               // +0xB38
    u64 qB40;               // +0xB40
    u64 qB48;               // +0xB48
    u8 padB50[0x20];
    u32 dB70;               // +0xB70
    u32 qB74_lo;            // +0xB74
    u32 qB74_hi;            // +0xB78
    u32 dB7C;               // +0xB7C
    u32 dB80;               // +0xB80
    u8 padB84[0xB0C];
    int val1690;            // +0x1690
    u8 pad1694[0x14];
    int val16A8;            // +0x16A8
    u8 pad16AC[0x0C];
    u32 list16B8[9];        // +0x16B8
    u8 pad16DC[0x48];
    int mode1724;           // +0x1724
    float timer1728;        // +0x1728
    u8 flag172C;            // +0x172C
};

struct HandleArr9_6
{
    u8 pad00[0x08];
    u32 listA[9];           // +0x08
    u32 listB[6];           // +0x2C
};

struct CGlobalVars
{
    u8 pad00[0x10];
    int curtime10;          // +0x10
    u8 pad14[0x14];
    int tickcount28;        // +0x28
};

struct ConVarPtr
{
    u8 pad00[0x6C];
    int value6C;            // +0x6C
};

struct SlotOwner
{
    u8 pad00[0xEE8];
    u8 padEE8[0x620];
    int arr1508[9];         // +0x1508
};

struct SlotItem
{
    u8 pad00[0x08];
    SlotOwner* owner;       // +0x08
    int idx;                // +0x10
    u32 pad14;
};
static_assert(sizeof(SlotItem) == 0x18, "SlotItem size");

struct SlotContainer
{
    SlotItem items[1];
};

struct SubAnimInfo
{
    u8 pad00[0xC0];
    int valC0;              // +0xC0
};

struct BaseAnimInfo
{
    u8 pad00[0x124];
    int val124;             // +0x124
};

struct AnimDesc
{
    u8 pad00[0x08];
    BaseAnimInfo* base;     // +0x08
    SubAnimInfo* sub;       // +0x10
};

struct FlagObj
{
    u8 pad00[0x3C];
    u8 flags3C;             // +0x3C
};

struct ModelHdr
{
    u8 pad00[0xC0];
    u32 countC0;            // +0xC0
    int offC4;              // +0xC4
};

struct ModelSub
{
    u8 pad00[0x08];
    void** arr;             // +0x08 (stride 0x18, ptr at +0x08)
};

struct ModelCtx
{
    u8 pad00[0x08];
    ModelHdr* hdr;          // +0x08
    ModelSub* sub;          // +0x10
};

struct TargetObj
{
    u8 pad00[0xF34];
    u8 dataF34;             // +0xF34
};

extern "C" CGlobalVars* g_pGlobals_14171f448;
extern "C" u8 g_WarnSuppressed_1423312e8;
extern "C" const char g_szWarnFmt_141433168[];
extern "C" const char g_szWarnArgA_141433a00[];
extern "C" const char g_szWarnArgB_1414339f0[];
extern "C" const char g_szWarnArgC_141433af8[];
extern "C" const char g_szWarnParent_141432428[];
extern "C" const char g_szWarnRange_141434098[];
extern "C" const char g_szWarnNeg_1414337c0[];
extern "C" void Warn_1408ddb70(const char*, ...);
extern "C" void UpdateMode_1407d1430(EntCommon*, bool);
extern "C" void NotifySlot_1407d7e40(SlotOwner*, int);
extern "C" void CallModel_1401d6000(ModelCtx*, void*, int, void*);

extern "C" u32 g_DirtyHandles_1422ea3e0[0x4100];
extern "C" u16 g_DirtyMasks_1422fa7e0[0x4100];
extern "C" u16 g_DirtyMask_142302a10;
extern "C" u64 g_DirtyState_142302a14;
extern "C" u32 g_DirtyTail_142302a1c;

extern "C" ConVarPtr* g_pCvA_1422e7f48;
extern "C" ConVarPtr* g_pCvB_142314e18;
extern "C" ConVarPtr* g_pCvC_142302c88;

} // namespace AnimEntityFilters
using namespace AnimEntityFilters;

// Finds target in the 9-element entity handle array at offset +0x16B8; returns index or -1.
// @decomp va=0x1407d0800 symbol=FindHandleIn16B8_7d0800 status=cleaned name=FindEntityHandleInBank subsys=animation
extern "C" DECOMP_NOINLINE int FindHandleIn16B8_7d0800(EntCommon* self, void* target)
{
    if (!target)
        return -1;
    for (int i = 0; i < 9; ++i)
    {
        void* e = (static_cast<u32>(i) < 9u) ? AnimEntityFilters::ResolveEnt(self->list16B8[i]) : nullptr;
        if (e == target)
            return i;
    }
    return -1;
}

// Checks enabledA2E and flagsA28 (0x408 bits) with parent entity fallback at +0x118.
// @decomp va=0x1407c3310 symbol=CheckEntityFlagsA28_7c3310 status=cleaned name=CheckEntityVisibilityFlags subsys=animation
extern "C" DECOMP_NOINLINE bool CheckEntityFlagsA28_7c3310(EntCommon* self)
{
    if (!self->enabledA2E)
        return false;
    u32 f = self->flagsA28;
    u32 m = f & 0x408u;
    if (m == 0x408u)
        return true;
    if (m == 0)
        return false;
    if (AnimEntityFilters::ResolveEnt(self->parent118))
        return ((f >> 10) & 1u) != 0;
    return ((f >> 3) & 1u) != 0;
}

// Returns true if anim desc is active, flag bit 2 is clear, and both gating ConVars are non-zero.
// @decomp va=0x1407c65c0 symbol=CanShowAnimDesc_7c65c0 status=cleaned name=CanShowAnimDesc subsys=animation
extern "C" DECOMP_NOINLINE bool CanShowAnimDesc_7c65c0(FlagObj* self, AnimDesc* desc)
{
    if (!desc)
        return false;
    int val = (!desc->sub) ? desc->base->val124 : desc->sub->valC0;
    if (val == 0)
        return false;
    if (self->flags3C & 2)
        return false;
    if (g_pCvA_1422e7f48->value6C == 0)
        return false;
    return g_pCvB_142314e18->value6C != 0;
}

namespace BeamRenderOps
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

} // namespace BeamRenderOps
using namespace BeamRenderOps;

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
