#include "tier0/platform.h"

namespace W8AnimationE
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

} // namespace W8AnimationE
using namespace W8AnimationE;

// Finds target in the 9-element entity handle array at offset +0x16B8; returns index or -1.
// @decomp va=0x1407d0800 symbol=FindHandleIn16B8_7d0800 status=cleaned name=FindEntityHandleInBank subsys=animation
extern "C" DECOMP_NOINLINE int FindHandleIn16B8_7d0800(EntCommon* self, void* target)
{
    if (!target)
        return -1;
    for (int i = 0; i < 9; ++i)
    {
        void* e = (static_cast<u32>(i) < 9u) ? ResolveEnt(self->list16B8[i]) : nullptr;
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
    if (ResolveEnt(self->parent118))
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

