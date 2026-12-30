// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "mathlib/vector.h"
#include <intrin.h>

// ============================================================================
// Client animation, entity state, weapon, beam, door, and collision helpers
// ============================================================================

struct CGlobalVarsSeq
{
    u8 m_Pad0[0x10];
    f32 m_flCurTime;                 // +0x10
    u8 m_Pad14[0x14];
    f32 m_flRealTime;                // +0x28
};

struct CSeqConVar
{
    u8 m_Pad0[0x68];
    f32 m_flVal;                     // +0x68
    s32 m_nIntVal;                   // +0x6C
};

struct IModelInfoSeq
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0; virtual void S1B() = 0;
    virtual void S1C() = 0; virtual void S1D() = 0; virtual void S1E() = 0; virtual void S1F() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0; virtual void S25() = 0;
    virtual void* GetModelKeyValues(void* pModel) = 0;  // +0x130 (slot 38 = 0x26)
};

struct CSeqAnimLayerData
{
    u8 m_Pad0[0xEE8];
    u8 m_bSuppressNotify;            // +0xEE8
    u8 m_PadEE9[0x547];
    u32 m_nLayerTimestamp[9];        // +0x1430
    f32 m_flLayerPrevCycle[9];       // +0x1454
    f32 m_flLayerCycle[9];           // +0x1478
    u8 m_Pad149C[0x48];
    f32 m_flLayerWeight[9];          // +0x14E4
    u8 m_Pad1508[0x90];
    f32 m_flLayerTargetCycle[9];     // +0x1598
};

static_assert(offsetof(CSeqAnimLayerData, m_flLayerCycle) == 0x1478, "off");
static_assert(offsetof(CSeqAnimLayerData, m_flLayerWeight) == 0x14E4, "off");
static_assert(offsetof(CSeqAnimLayerData, m_flLayerTargetCycle) == 0x1598, "off");

struct CSeqLayerSlotEntry
{
    u64 m_nPad0;                     // +0x00
    CSeqAnimLayerData* m_pOwner;     // +0x08
    s32 m_nIndex;                    // +0x10
    u32 m_nPad14;
};

struct CSeqLayerHost
{
    u8 m_Pad0[0x1308];
    CSeqLayerSlotEntry m_Layers[16]; // +0x1308
};

struct CWeaponEntStub
{
    u8 m_Pad0[0x1434];
    s32 m_nModIndex;                 // +0x1434
    u8 m_Pad1438[0x280];
    u8* m_pWeaponSettings;           // +0x16B8
    u8 m_Pad16C0[0x1146];
    u16 m_nAltModeFlag;              // +0x2806
};

struct CEntCollisionProp
{
    void** m_pVTable;                // +0x00
    struct CSeqEntity* m_pOuter;     // +0x08
    Vector m_vecMins;                // +0x10
    Vector m_vecMaxs;                // +0x1C
    u32 m_nSolidFlags;               // +0x28
    u8 m_nSolidType;                 // +0x2C
    u8 m_Pad2D[0x09];
    u8 m_bDirtyQueued;               // +0x36
    u8 m_Pad37;
    u8 m_nLockCount;                 // +0x38
    u8 m_Pad39;
    u16 m_nDirtyListIndex;           // +0x3A
    u16 m_Pad3C;
    u16 m_nPartitionHandle;          // +0x3E
    u16 m_nSpatialMask;              // +0x40
    u16 m_Pad42;
    f32 m_flRadius;                  // +0x44
};

static_assert(offsetof(CEntCollisionProp, m_nSolidFlags) == 0x28, "off");
static_assert(offsetof(CEntCollisionProp, m_flRadius) == 0x44, "off");

struct CSeqStudioSeqDesc208
{
    u8 m_Pad0[0xD0];
}; // 0xD0

struct CSeqVirtualSeqEntry24
{
    u64 m_nPad0;                     // +0x00
    CSeqStudioSeqDesc208* m_pDesc;   // +0x08
    u64 m_nPad10;                    // +0x10
}; // 0x18

struct CSeqStudioHdrData
{
    u8 m_Pad0[0x0C];
    s32 m_nNameOffset0C;             // +0x0C
    u8 m_Pad10[0xB0];
    s32 m_nNumLocalSeq;              // +0xC0
    s32 m_nLocalSeqIndex;            // +0xC4
    u8 m_PadC8[0x5C];
    s32 m_nNumPoseParams124;         // +0x124
};

struct CSeqStudioHdrExt
{
    u64 m_nPad0;
    CSeqVirtualSeqEntry24* m_pSeqTable; // +0x08
    u8 m_Pad10[0xB0];
    s32 m_nNumPoseParamsC0;          // +0xC0
};

struct CSeqStudioHdrWrap
{
    u64 m_nPad0;
    CSeqStudioHdrData* m_pStudioHdr;   // +0x08
    CSeqStudioHdrExt* m_pVirtualModel; // +0x10
};

struct CSeqDirtyListBlock
{
    u32 m_nHandles[0x4100];          // +0x00000
    u16 m_nMasks[0x4100];            // +0x10400
};

struct CSeqParticleSlot
{
    u32 m_nHandle;                   // +0x00
    u32 m_nPad04;
    u8 m_bPending;                   // +0x08
    u8 m_Pad09[0x17];
    void* m_pSystem;                 // +0x20
}; // 0x28

struct CSeqParticleSystem
{
    u8 m_Pad0[0xAD];
    u8 m_nFlagsAD;                   // +0xAD
    u8 m_PadAE[3];
    u8 m_bActiveB1;                  // +0xB1
    u8 m_PadB2[0xB6];
    CSeqParticleSystem* m_pNextSibling; // +0x168
    u8 m_Pad170[0x30];
    CSeqParticleSystem* m_pFirstChild;  // +0x1A0
};

struct ISeqRenderable
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0;
    virtual void* GetModel() = 0;                    // +0x58 (slot 11)
};

struct CSeqAttachmentMat3x4
{
    f32 m[3][4];
};

struct CSeqAttachmentEntry
{
    CSeqAttachmentMat3x4 m_Mat;      // +0x00..+0x2F
    u8 m_Pad30[0x20];                // +0x30..+0x4F
}; // 0x50

static_assert(sizeof(CSeqAttachmentEntry) == 0x50, "size");

#pragma pack(push, 4)
struct CSeqAnimResetTail
{
    u32 m_nAnimResetField70;         // +0xB70
    u64 m_nAnimResetNeg1A;           // +0xB74
    u32 m_nAnimResetNeg1B;           // +0xB7C
    u32 m_nAnimResetField80;         // +0xB80
};
#pragma pack(pop)

struct CSeqDormantEntry48
{
    u8 m_Pad0[0x24];
    s32 m_nState24;                  // +0x24
    u8 m_Pad28[0x08];
}; // 0x30

static_assert(sizeof(CSeqDormantEntry48) == 0x30, "size");

struct CSeqActivityInfo
{
    u32 m_nField00;                  // +0x00
    u8 m_Buf04[0x109];               // +0x04..+0x10C
    u8 m_Buf10D[0x100];              // +0x10D..+0x20C
    u8 m_Pad20D[3];
    u32 m_nField210;                 // +0x210
    u8 m_Buf214[0x100];              // +0x214..+0x313
    u64 m_nField314;                 // +0x314
};

struct CSeqEntity
{
    virtual void S000() = 0; virtual void S001() = 0; virtual void S002() = 0; virtual void S003() = 0;
    virtual void S004() = 0; virtual void S005() = 0; virtual void S006() = 0; virtual void S007() = 0;
    virtual const Vector* GetAbsOriginVFunc() = 0;   // +0x40 (slot 8)
    virtual const Vector* GetAbsAnglesVFunc() = 0;   // +0x48 (slot 9)
    virtual void S00A() = 0; virtual void S00B() = 0; virtual void S00C() = 0; virtual void S00D() = 0;
    virtual void S00E() = 0; virtual void S00F() = 0; virtual void S010() = 0; virtual void S011() = 0;
    virtual void S012() = 0; virtual void S013() = 0; virtual void S014() = 0; virtual void S015() = 0;
    virtual void S016() = 0; virtual void S017() = 0; virtual void S018() = 0; virtual void S019() = 0;
    virtual void S01A() = 0; virtual void S01B() = 0; virtual void S01C() = 0; virtual void S01D() = 0;
    virtual void S01E() = 0; virtual void S01F() = 0; virtual void S020() = 0; virtual void S021() = 0;
    virtual void* GetModelPtr110() = 0;              // +0x110 (slot 34 = 0x22)
    virtual void S023() = 0; virtual void S024() = 0; virtual void S025() = 0; virtual void S026() = 0;
    virtual bool IsMode138() = 0;                    // +0x138 (slot 39 = 0x27)
    virtual bool IsMode140() = 0;                    // +0x140 (slot 40 = 0x28)
    virtual void S029() = 0; virtual void S02A() = 0;
    virtual f32 GetEyeHeight158() = 0;               // +0x158 (slot 43 = 0x2B)
    virtual void S02C() = 0; virtual void S02D() = 0; virtual void S02E() = 0; virtual void S02F() = 0;
    virtual void S030() = 0; virtual void S031() = 0; virtual void S032() = 0; virtual void S033() = 0;
    virtual void S034() = 0; virtual void S035() = 0; virtual void S036() = 0; virtual void S037() = 0;
    virtual void S038() = 0; virtual void S039() = 0; virtual void S03A() = 0; virtual void S03B() = 0;
    virtual void S03C() = 0; virtual void S03D() = 0; virtual void S03E() = 0; virtual void S03F() = 0;
    virtual void S040() = 0; virtual void S041() = 0; virtual void S042() = 0; virtual void S043() = 0;
    virtual void S044() = 0; virtual void S045() = 0; virtual void S046() = 0; virtual void S047() = 0;
    virtual void S048() = 0; virtual void S049() = 0; virtual void S04A() = 0; virtual void S04B() = 0;
    virtual void S04C() = 0; virtual void S04D() = 0;
    virtual void GetBaseEyePos270(Vector* pOut) = 0; // +0x270 (slot 78 = 0x4E)
    virtual void S04F() = 0; virtual void S050() = 0; virtual void S051() = 0;
    virtual u32 GetEntityCollideFlags290() = 0;      // +0x290 (slot 82 = 0x52)
    virtual void S053() = 0; virtual void S054() = 0; virtual void S055() = 0; virtual void S056() = 0;
    virtual void S057() = 0; virtual void S058() = 0; virtual void S059() = 0; virtual void S05A() = 0;
    virtual void S05B() = 0; virtual void S05C() = 0; virtual void S05D() = 0; virtual void S05E() = 0;
    virtual void S05F() = 0; virtual void S060() = 0; virtual void S061() = 0; virtual void S062() = 0;
    virtual void S063() = 0; virtual void S064() = 0; virtual void S065() = 0; virtual void S066() = 0;
    virtual void S067() = 0; virtual void S068() = 0; virtual void S069() = 0; virtual void S06A() = 0;
    virtual void S06B() = 0; virtual void S06C() = 0; virtual void S06D() = 0; virtual void S06E() = 0;
    virtual void S06F() = 0; virtual void S070() = 0; virtual void S071() = 0; virtual void S072() = 0;
    virtual void S073() = 0; virtual void S074() = 0; virtual void S075() = 0; virtual void S076() = 0;
    virtual void S077() = 0;
    virtual bool IsMode3C0() = 0;                    // +0x3C0 (slot 120 = 0x78)
    virtual bool IsMode3C8() = 0;                    // +0x3C8 (slot 121 = 0x79)
    virtual void S07A() = 0; virtual void S07B() = 0; virtual void S07C() = 0; virtual void S07D() = 0;
    virtual void S07E() = 0; virtual void S07F() = 0; virtual void S080() = 0; virtual void S081() = 0;
    virtual void S082() = 0; virtual void S083() = 0; virtual void S084() = 0; virtual void S085() = 0;
    virtual void S086() = 0; virtual void S087() = 0; virtual void S088() = 0; virtual void S089() = 0;
    virtual void S08A() = 0; virtual void S08B() = 0; virtual void S08C() = 0; virtual void S08D() = 0;
    virtual void S08E() = 0; virtual void S08F() = 0; virtual void S090() = 0; virtual void S091() = 0;
    virtual void S092() = 0; virtual void S093() = 0; virtual void S094() = 0; virtual void S095() = 0;
    virtual void S096() = 0;
    virtual bool IsPlayer4B8() = 0;                  // +0x4B8 (slot 151 = 0x97)
    virtual bool IsTrigger4C0() = 0;                 // +0x4C0 (slot 152 = 0x98)
    virtual void S099() = 0; virtual void S09A() = 0;
    virtual bool IsMode4D8() = 0;                    // +0x4D8 (slot 155 = 0x9B)
    virtual void S09C() = 0; virtual void S09D() = 0; virtual void S09E() = 0; virtual void S09F() = 0;
    virtual void S0A0() = 0; virtual void S0A1() = 0; virtual void S0A2() = 0; virtual void S0A3() = 0;
    virtual void S0A4() = 0; virtual void S0A5() = 0; virtual void S0A6() = 0; virtual void S0A7() = 0;
    virtual void S0A8() = 0; virtual void S0A9() = 0;
    virtual void OnEffectFlagBit11() = 0;            // +0x550 (slot 170 = 0xAA)
    virtual void S0AB() = 0; virtual void S0AC() = 0; virtual void S0AD() = 0; virtual void S0AE() = 0;
    virtual void S0AF() = 0; virtual void S0B0() = 0; virtual void S0B1() = 0;
    virtual void* GetPhysObj590() = 0;               // +0x590 (slot 178 = 0xB2)
    virtual void OnCollisionCheck598() = 0;          // +0x598 (slot 179 = 0xB3)
    virtual void S0B4() = 0; virtual void S0B5() = 0; virtual void S0B6() = 0; virtual void S0B7() = 0;
    virtual void S0B8() = 0; virtual void S0B9() = 0; virtual void S0BA() = 0; virtual void S0BB() = 0;
    virtual void S0BC() = 0; virtual void S0BD() = 0; virtual void S0BE() = 0; virtual void S0BF() = 0;
    virtual void S0C0() = 0; virtual void S0C1() = 0; virtual void S0C2() = 0; virtual void S0C3() = 0;
    virtual void S0C4() = 0; virtual void S0C5() = 0; virtual void S0C6() = 0; virtual void S0C7() = 0;
    virtual void S0C8() = 0; virtual void S0C9() = 0; virtual void S0CA() = 0; virtual void S0CB() = 0;
    virtual void S0CC() = 0; virtual void S0CD() = 0; virtual void S0CE() = 0; virtual void S0CF() = 0;
    virtual void S0D0() = 0; virtual void S0D1() = 0; virtual void S0D2() = 0; virtual void S0D3() = 0;
    virtual void S0D4() = 0; virtual void S0D5() = 0; virtual void S0D6() = 0; virtual void S0D7() = 0;
    virtual void S0D8() = 0; virtual void S0D9() = 0; virtual void S0DA() = 0; virtual void S0DB() = 0;
    virtual void S0DC() = 0; virtual void S0DD() = 0; virtual void S0DE() = 0; virtual void S0DF() = 0;
    virtual void S0E0() = 0; virtual void S0E1() = 0; virtual void S0E2() = 0; virtual void S0E3() = 0;
    virtual void S0E4() = 0; virtual void S0E5() = 0; virtual void S0E6() = 0; virtual void S0E7() = 0;
    virtual void S0E8() = 0; virtual void S0E9() = 0; virtual void S0EA() = 0; virtual void S0EB() = 0;
    virtual void S0EC() = 0; virtual void S0ED() = 0; virtual void S0EE() = 0; virtual void S0EF() = 0;
    virtual void S0F0() = 0; virtual void S0F1() = 0; virtual void S0F2() = 0; virtual void S0F3() = 0;
    virtual void S0F4() = 0; virtual void S0F5() = 0; virtual void S0F6() = 0; virtual void S0F7() = 0;
    virtual void S0F8() = 0; virtual void S0F9() = 0; virtual void S0FA() = 0; virtual void S0FB() = 0;
    virtual void S0FC() = 0; virtual void S0FD() = 0; virtual void S0FE() = 0; virtual void S0FF() = 0;
    virtual bool SetupAttachmentsVFunc() = 0;        // +0x800 (slot 256 = 0x100)

    u32 m_hNetworkHandle;            // +0x08
    u32 m_nPad0C;
    void* m_pRenderableVTable;       // +0x10
    void* m_pNetworkableVTable;      // +0x18
    void* m_pThinkVTable;            // +0x20
    void* m_pExtraVTable;            // +0x28
    const char* m_pszModelName30;    // +0x30
    s32 m_nEntityIndex;              // +0x38
    u8 m_nFlags3C;                   // +0x3C
    u8 m_Pad3D[0x1B];
    u32 m_nEFlags;                   // +0x58
    u32 m_nPad5C;
    s64 m_hScriptInstance;           // +0x60
    u8 m_Pad68[0x30];
    u32 m_nFlags98;                  // +0x98
    u8 m_Pad9C[0x28];
    f32 m_flCycleC4;                 // +0xC4
    u8 m_PadC8[0x78];
    Vector m_vecWorldCenter140;      // +0x140
    Vector m_vecSavedViewOff14C;     // +0x14C
    u8 m_Pad158[0x60];
    Vector m_vecEffectSlots1B8[16];  // +0x1B8 (16 * 12 = 0xC0)
    u32 m_nStatusEffects278[8];      // +0x278..+0x297
    u8 m_Pad298[0x54];
    u32 m_nStatusTimestamp;          // +0x2EC
    u8 m_Pad2F0[0x24];
    u32 m_nNetFlagBits314;           // +0x314
    u8 m_Pad318[0x74];
    u8 m_bFadeEnabled38C;            // +0x38C
    u8 m_Pad38D[3];
    f32 m_flFadeScale390;            // +0x390
    u8 m_Pad394[0x28];
    Vector m_vecViewOffset;          // +0x3BC
    u8 m_Pad3C8[0x24];
    u32 m_nEffectFlags;              // +0x3EC
    u8 m_Pad3F0[0x68];
    CEntCollisionProp m_Collision;   // +0x458..+0x49F
    u8 m_Pad4A0[0x38];
    s32 m_nCollisionGroup;           // +0x4D8
    u32 m_nCollideMask4DC;           // +0x4DC
    u8 m_Pad4E0[0x26];
    u8 m_bViewOffInit506;            // +0x506
    u8 m_Pad507[5];
    s32 m_nDormantCount50C;          // +0x50C
    u8 m_Pad510[0x10];
    u8 m_bFadeAllowed;               // +0x520
    u8 m_Pad521[0x18F];
    const char* m_pszDoorHintA6B0;   // +0x6B0
    const char* m_pszDoorHintB6B8;   // +0x6B8
    u8 m_Pad6C0[0x70];
    u8 m_bPhaseDisabled730;          // +0x730
    u8 m_Pad731[0x1F];
    u32 m_nPhaseFlags750;            // +0x750
    u8 m_nTakeDamage754;             // +0x754
    u8 m_Pad755[0x33];
    CSeqDormantEntry48* m_pDormantList788; // +0x788
    u8 m_Pad790[0x10];
    s32 m_nDormantListCount7A0;      // +0x7A0
    u8 m_Pad7A4[0x58];
    u8 m_bClientPredicted;           // +0x7FC
    u8 m_Pad7FD[0x1EB];
    u64 m_nRealmMask;                // +0x9E8
    u8 m_Pad9F0[0x18];
    union
    {
        u32 m_nPickupIdA08;          // +0xA08
        u8 m_nBeamColorA08[4];       // +0xA08
    };
    u8 m_PadA0C[0x124];
    u64 m_nAnimResetBlock[4];        // +0xB30..+0xB4F
    u8 m_PadB50[0x20];
    CSeqAnimResetTail m_AnimResetTail; // +0xB70..+0xB83
    u8 m_PadB84[0x394];
    u32 m_nAnimTimeF18;              // +0xF18
    f32 m_flAnimCycleF1C;            // +0xF1C
    u8 m_PadF20[0x14];
    f32 m_flPoseParamsF34[24];       // +0xF34
    u8 m_PadF94[0x104];
    CSeqAttachmentEntry* m_pAttachments; // +0x1098
    u8 m_Pad10A0[0x10];
    s32 m_nAttachmentCount;          // +0x10B0
    u8 m_Pad10B4[0x2C];
    CSeqStudioHdrWrap* m_pStudioHdr; // +0x10E0
    u8 m_Pad10E8[0x268];
    f32 m_flDoorUseRadius1350;       // +0x1350
    u8 m_Pad1354[0x30];
    u8 m_bDoorLocked1384;            // +0x1384
    u8 m_Pad1385[3];
    u32 m_nDoorField1388;            // +0x1388
    u8 m_Pad138C[0x4C];
    u32 m_nDoorField13D8;            // +0x13D8
    u8 m_Pad13DC[0x10];
    f32 m_flDoorAngle13EC;           // +0x13EC
    f32 m_flDoorTime13F0;            // +0x13F0
    u8 m_Pad13F4[0x29C];
    s32 m_nEnergyCurrent1690;        // +0x1690
    u32 m_nPad1694;
    s32 m_nEnergyMin1698;            // +0x1698
    u8 m_Pad169C[0x0C];
    f32 m_flNextThink16A8;           // +0x16A8
    u8 m_Pad16AC[0x54];
    u8 m_nWeaponSwitchSlot1700[4];   // +0x1700
    u8 m_Pad1704[0x20];
    s32 m_nWeaponHolsterState;       // +0x1724
    f32 m_flWeaponDisableEndTime;    // +0x1728
    u8 m_bWeaponDisableFlag;         // +0x172C
    u8 m_Pad172D[0x0F];
    s32 m_nAnimGroup173C[16];        // +0x173C
    u8 m_Pad177C[0x14];
    f32 m_flPhaseStart1790;          // +0x1790
    f32 m_flPhaseEnd1794;            // +0x1794
    u8 m_Pad1798[0xAA8];
    u8* m_pPlayerPerks2240;          // +0x2240
};

static_assert(offsetof(CSeqEntity, m_vecEffectSlots1B8) == 0x1B8, "off");
static_assert(offsetof(CSeqEntity, m_nStatusEffects278) == 0x278, "off");
static_assert(offsetof(CSeqEntity, m_nNetFlagBits314) == 0x314, "off");
static_assert(offsetof(CSeqEntity, m_bFadeEnabled38C) == 0x38C, "off");
static_assert(offsetof(CSeqEntity, m_Collision) == 0x458, "off");
static_assert(offsetof(CSeqEntity, m_bViewOffInit506) == 0x506, "off");
static_assert(offsetof(CSeqEntity, m_pszDoorHintA6B0) == 0x6B0, "off");
static_assert(offsetof(CSeqEntity, m_bPhaseDisabled730) == 0x730, "off");
static_assert(offsetof(CSeqEntity, m_pDormantList788) == 0x788, "off");
static_assert(offsetof(CSeqEntity, m_nPickupIdA08) == 0xA08, "off");
static_assert(offsetof(CSeqEntity, m_nAnimTimeF18) == 0xF18, "off");
static_assert(offsetof(CSeqEntity, m_flPoseParamsF34) == 0xF34, "off");
static_assert(offsetof(CSeqEntity, m_pStudioHdr) == 0x10E0, "off");
static_assert(offsetof(CSeqEntity, m_flDoorUseRadius1350) == 0x1350, "off");
static_assert(offsetof(CSeqEntity, m_flDoorAngle13EC) == 0x13EC, "off");
static_assert(offsetof(CSeqEntity, m_nEnergyCurrent1690) == 0x1690, "off");
static_assert(offsetof(CSeqEntity, m_flNextThink16A8) == 0x16A8, "off");
static_assert(offsetof(CSeqEntity, m_nWeaponSwitchSlot1700) == 0x1700, "off");
static_assert(offsetof(CSeqEntity, m_nAnimGroup173C) == 0x173C, "off");
static_assert(offsetof(CSeqEntity, m_flPhaseStart1790) == 0x1790, "off");
static_assert(offsetof(CSeqEntity, m_pPlayerPerks2240) == 0x2240, "off");

struct CSeqColorTable
{
    u32 m_nReserved;
    u32 m_nCount;                    // +0x04
};

extern "C"
{
    extern CGlobalVarsSeq* g_pSeqGlobals;
    extern IModelInfoSeq* g_pSeqModelInfo;
    extern CSeqConVar* g_pSeqConVarA;
    extern CSeqConVar* g_pSeqConVarBonesA;
    extern CSeqConVar* g_pSeqConVarBonesB;
    extern CSeqConVar* g_pSeqConVarLayerEps;
    extern bool g_bSeqInPrediction;
    extern void* g_pSeqScriptVM;
    extern s32 g_nSeqScriptWarnCount;
    extern CSeqParticleSlot g_SeqParticleSlots[0x4B0];
    extern CSeqDirtyListBlock g_SeqDirtyBlock;
    extern volatile s32 g_nSeqDirtyCount;
    extern volatile s16 g_nSeqDirtyMask;
    extern CSeqColorTable* g_pSeqColorTable;
    extern CSeqAttachmentMat3x4 g_SeqAttachMatrixTmp;
    extern CSeqAttachmentMat3x4 g_SeqAttachMatrixOriginTmp;
    extern CSeqAttachmentMat3x4 g_SeqAttachMatrixAxisTmp;
    extern Vector g_vecSeqAttachAnglesTmp;
    extern Vector g_vecSeqAttachOriginTmp;
    extern Vector g_vecSeqAttachAxisTmp;
    extern Vector g_vecSeqZeroAngles;
    extern u8 g_SeqStringTable[64];
    extern u32 g_nSeqPerkIndex;

    extern void* g_pSeqVTablePickup0;
    extern void* g_pSeqVTablePickup1;
    extern void* g_pSeqVTablePickup2;
    extern void* g_pSeqVTablePickup3;
    extern void* g_pSeqVTablePickup4;
    extern void* g_pSeqVTableDoor0;
    extern void* g_pSeqVTableDoor1;
    extern void* g_pSeqVTableDoor2;
    extern void* g_pSeqVTableDoor3;
    extern void* g_pSeqVTableDoor4;

    extern void Seq_SetAnimLayerWeight(CSeqLayerSlotEntry* pSlot, f32 flWeight);
    extern void Seq_OnDataChanged(CSeqEntity* pEnt, u32 nFlags);
    extern void Seq_CreateScriptInstance(CSeqEntity* pEnt);
    extern u8 Seq_CheckScriptHandle(s64* pHandle);
    extern CSeqParticleSystem* Seq_ParticleStopChild(CSeqParticleSystem* pSys);
    extern void Seq_OnWeaponHolsterStateChanged(CSeqEntity* pEnt, bool bImmediate);
    extern void Seq_MatrixToAngles(const CSeqAttachmentMat3x4* pMat, Vector* pOutAngles);
    extern void Seq_SquirrelNewTable(void* pVM);
    extern void Seq_PushKeyValuesTable(void* pVM, void* pKV);
    extern void Seq_CollisionUpdateBounds(CEntCollisionProp* pProp);

    extern void Seq_CalcWorldSpaceCenter(CSeqEntity* pEnt);
    extern Vector* Seq_PlayerGetEyePosition(void* pPlayer, Vector* pOut);
    extern f32 Seq_CollisionCalcDistFromPoint(CEntCollisionProp* pProp, const Vector* pPt);
    extern bool Seq_CollisionShouldUseAngles(CEntCollisionProp* pProp);
    extern bool Seq_DoorIsClosed(CSeqEntity* pDoor);
    extern const char* Seq_StringTableAdd(void* pTable, const char* pStr);
    extern void Seq_CtorBasePickupInner(CSeqEntity* pEnt);
    extern void Seq_CtorBasePropInner(CSeqEntity* pEnt);
    extern f32 Seq_GetSeqDurationCore(CSeqStudioHdrWrap* pHdr, CSeqStudioSeqDesc208* pDesc, s32 nSeq, f32* pPoseParams);
    extern CSeqStudioHdrWrap* Seq_GetModelStudioHdr(void* pModel);
    extern void Seq_LockStudioHdr(CSeqEntity* pEnt);
    extern s32 Seq_FindBodygroupByNameCore(CSeqStudioHdrWrap* pHdr, const char* pName);
    extern CWeaponEntStub* Seq_GetActiveWeapon(CSeqEntity* pEnt);
    extern s32 Seq_WeaponGetAnimGroup(CWeaponEntStub* pWep);
    extern const Vector* Seq_BeamGetStartPos(CSeqEntity* pBeam);
    extern const Vector* Seq_BeamGetEndPos(CSeqEntity* pBeam);
    extern s32 Seq_StrCmpI(const char* a, const char* b);
    extern void Seq_ParseColorInts(s32* pOutRGBA, const char* pVal);
    extern bool Seq_BaseEntKeyValue(CSeqEntity* pEnt, const char* pKey, const char* pVal);
    extern void* Seq_MemSet(void* pDst, s32 nVal, u64 nSize);
    extern void Seq_SetBodygroup(CSeqEntity* pEnt, s32 nGroup, s32 nModel);
    extern void Seq_CollisionUpdateMask(CEntCollisionProp* pProp, u16 nMask);
    extern void Seq_CollisionWorldToLocal(CEntCollisionProp* pProp, const Vector* pWorldPt, Vector* pLocalPt);
    extern void Seq_CollisionLocalToWorld(CEntCollisionProp* pProp, const Vector* pLocalPt, Vector* pWorldPt);
    extern bool Seq_EntityCheckFlag7BE620(CSeqEntity* pEnt);
    extern s32 Seq_LookupActivityCore(void* pZero, void* pFn, CSeqStudioHdrWrap* pHdr, s32 nAct, bool bOne, void* pArg5, s32 nArg6, s32 nNegOne);
    extern void Seq_ActivityCompareCallback();
}

// ============================================================================
// Confirmed exact animation & entity helpers (20)
// ============================================================================

// @decomp va=0x1407c1090 symbol=BaseAnimating_SetLayerWeightIfChanged status=cleaned name=sub_1407c1090 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SetLayerWeightIfChanged(CSeqLayerHost* pThis, s32 nLayer, f32 flWeight)
{
    CSeqLayerSlotEntry* pSlot = &pThis->m_Layers[nLayer];
    if (pSlot->m_pOwner->m_flLayerWeight[pSlot->m_nIndex] != flWeight)
    {
        Seq_SetAnimLayerWeight(pSlot, flWeight);
    }
}

// @decomp va=0x1407c8c80 symbol=BaseAnimating_ResetAnimBlock status=cleaned name=shared_vfunc_7c8c80 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_ResetAnimBlock(CSeqEntity* pThis)
{
    pThis->m_nAnimResetBlock[0] = 0ull;
    pThis->m_nAnimResetBlock[1] = 0ull;
    pThis->m_nAnimResetBlock[2] = 0ull;
    pThis->m_nAnimResetBlock[3] = 0ull;
    pThis->m_AnimResetTail.m_nAnimResetField70 = 0u;
    pThis->m_AnimResetTail.m_nAnimResetNeg1A = ~0ull;
    pThis->m_AnimResetTail.m_nAnimResetNeg1B = ~0u;
    pThis->m_AnimResetTail.m_nAnimResetField80 = 0u;
}

// @decomp va=0x1407dc840 symbol=BaseEnt_IsInRealm status=cleaned name=sub_1407dc840 subsys=animation
extern "C" DECOMP_NOINLINE bool BaseEnt_IsInRealm(CSeqEntity* pThis, u32 nRealmIdx)
{
    if (nRealmIdx > 0x3Fu)
    {
        DevWarning_8ddb70("Invalid realm index %i for realm check. Should be from 0 to %d.", nRealmIdx, 0x3F);
    }
    return (pThis->m_nRealmMask & (1ull << nRealmIdx)) != 0;
}

// @decomp va=0x1407d4db0 symbol=BaseEnt_SetEffectFlagBit11 status=cleaned name=sub_1407d4db0 subsys=animation
extern "C" DECOMP_NOINLINE void BaseEnt_SetEffectFlagBit11(CSeqEntity* pThis, bool bClear)
{
    u32 nFlags = pThis->m_nEffectFlags;
    if (bClear)
    {
        pThis->m_nEffectFlags = nFlags & ~0x800u;
        return;
    }
    if ((nFlags & 0x800u) != 0 && g_pSeqConVarA->m_nIntVal != 0)
        return;
    pThis->m_nEffectFlags = nFlags | 0x800u;
    pThis->OnEffectFlagBit11();
}

// @decomp va=0x1407d93e0 symbol=BaseEnt_EnsureScriptInstance status=cleaned name=sub_1407d93e0 subsys=animation
extern "C" DECOMP_NOINLINE bool BaseEnt_EnsureScriptInstance(CSeqEntity* pThis)
{
    if (pThis->m_hScriptInstance != -1ll)
        return true;
    if (g_pSeqScriptVM == nullptr)
    {
        if (g_nSeqScriptWarnCount < 1)
            ++g_nSeqScriptWarnCount;
        return false;
    }
    Seq_CreateScriptInstance(pThis);
    return Seq_CheckScriptHandle(&pThis->m_hScriptInstance) != 0;
}

// @decomp va=0x1407fadd0 symbol=ParticlePool_DeactivateSlot status=cleaned name=sub_1407fadd0 subsys=animation
extern "C" DECOMP_NOINLINE void ParticlePool_DeactivateSlot(u32 nHandle)
{
    u32 nIdx = nHandle & 0xFFFFu;
    if (nIdx >= 0x4B0u)
        return;
    if (g_SeqParticleSlots[nIdx].m_nHandle != nHandle)
        return;
    CSeqParticleSystem* pSys = static_cast<CSeqParticleSystem*>(g_SeqParticleSlots[nIdx].m_pSystem);
    if (!pSys)
        return;
    pSys->m_nFlagsAD &= 0xFDu;
    pSys->m_bActiveB1 = 0;
    for (CSeqParticleSystem* pChild = pSys->m_pFirstChild; pChild != nullptr; pChild = Seq_ParticleStopChild(pChild)->m_pNextSibling)
    {
    }
}

// @decomp va=0x1407f9380 symbol=Anim_ValidateColorID status=cleaned name=sub_1407f9380 subsys=animation
extern "C" DECOMP_NOINLINE void Anim_ValidateColorID(s32 nColorID)
{
    if (nColorID < 0 || static_cast<u32>(nColorID) > 0xFFu)
    {
        DevWarning_8ddb70("The specified colorID %i is too large ( 0 to %d ). If you would like to use more than %d colors, please increase COLORPALETTE_COLORID_BITS.", nColorID, 0xFF, 0xFF);
    }
    u32 nMax = 0xFFFFFFFFu;
    if (g_pSeqColorTable)
        nMax = g_pSeqColorTable->m_nCount;
    if (static_cast<u32>(nColorID) >= nMax)
    {
        DevWarning_8ddb70("The specified colorID %i is out of range ( 0 to %d ).", nColorID, nMax);
    }
}

// @decomp va=0x1407c1020 symbol=BaseAnimating_SyncLayerCycle status=cleaned name=sub_1407c1020 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SyncLayerCycle(CSeqLayerHost* pThis, s32 nLayer)
{
    CSeqLayerSlotEntry* pSlot = &pThis->m_Layers[nLayer];
    u32 nTime = *reinterpret_cast<u32*>(&g_pSeqGlobals->m_flCurTime);
    f32 flTarget = pSlot->m_pOwner->m_flLayerTargetCycle[pSlot->m_nIndex];
    pSlot->m_pOwner->m_nLayerTimestamp[pSlot->m_nIndex] = nTime;
    pSlot->m_pOwner->m_flLayerPrevCycle[pSlot->m_nIndex] = flTarget;
    CSeqAnimLayerData* pOwner = pSlot->m_pOwner;
    if (pOwner->m_bSuppressNotify == 0)
    {
        Seq_OnDataChanged(reinterpret_cast<CSeqEntity*>(pOwner), 8u);
    }
}

// @decomp va=0x1407f1760 symbol=C_CollisionProperty_vfunc_29 status=cleaned name=C_CollisionProperty::vfunc_29 subsys=animation
extern "C" DECOMP_NOINLINE void C_CollisionProperty_vfunc_29(CEntCollisionProp* pThis)
{
    if (pThis->m_nLockCount != 0)
        return;
    CSeqEntity* pOuter = pThis->m_pOuter;
    u32 hEnt = pOuter->m_hNetworkHandle;
    if (hEnt == 0xFFFFFFFFu)
        return;
    if (pThis->m_nSpatialMask == 0)
        return;
    if (_InterlockedExchange8(reinterpret_cast<volatile char*>(&pThis->m_bDirtyQueued), 1) != 0)
        return;
    u16 nMask = pThis->m_nSpatialMask;
    u32 nIdx = static_cast<u32>(_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&g_nSeqDirtyCount), 1));
    g_SeqDirtyBlock.m_nMasks[nIdx] = nMask;
    g_SeqDirtyBlock.m_nHandles[nIdx] = hEnt;
    u16 nMask2 = pThis->m_nSpatialMask;
    pThis->m_nDirtyListIndex = static_cast<u16>(nIdx);
    _InterlockedOr16(&g_nSeqDirtyMask, static_cast<short>(nMask2));
}

// @decomp va=0x1407d0aa0 symbol=CombatChar_DisableWeaponScript status=cleaned name=sub_1407d0aa0 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_DisableWeaponScript(CSeqEntity* pThis)
{
    if (pThis->m_bClientPredicted && !g_bSeqInPrediction)
    {
        DevWarning_8ddb70("%s cannot be called from non-predicted client script.", "\"DisableWeapon\"");
        return;
    }
    f32 flEnd = pThis->m_flWeaponDisableEndTime;
    pThis->m_bWeaponDisableFlag = 1;
    bool bIsNegOne = (flEnd == -1.0f);
    if (pThis->m_nWeaponHolsterState == 1 && bIsNegOne)
        return;
    pThis->m_nWeaponHolsterState = 1;
    pThis->m_flWeaponDisableEndTime = -1.0f;
    Seq_OnWeaponHolsterStateChanged(pThis, true);
}

// @decomp va=0x1407d0b10 symbol=C_BaseCombatCharacter_Weapon_DisableWithSlowHolster_Script status=cleaned name=C_BaseCombatCharacter::Weapon_DisableWithSlowHolster_Script subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseCombatCharacter_Weapon_DisableWithSlowHolster_Script(CSeqEntity* pThis)
{
    if (pThis->m_bClientPredicted && !g_bSeqInPrediction)
    {
        DevWarning_8ddb70("%s cannot be called from non-predicted client script.", "\"DisableWeaponWithSlowHolster\"");
        return;
    }
    f32 flEnd = pThis->m_flWeaponDisableEndTime;
    pThis->m_bWeaponDisableFlag = 1;
    bool bIsNegOne = (flEnd == -1.0f);
    if (pThis->m_nWeaponHolsterState == 1 && bIsNegOne)
        return;
    pThis->m_nWeaponHolsterState = 1;
    pThis->m_flWeaponDisableEndTime = -1.0f;
    Seq_OnWeaponHolsterStateChanged(pThis, false);
}

// @decomp va=0x1407d0b80 symbol=CombatChar_EnableWeaponScript status=cleaned name=sub_1407d0b80 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_EnableWeaponScript(CSeqEntity* pThis)
{
    if (pThis->m_bClientPredicted && !g_bSeqInPrediction)
    {
        DevWarning_8ddb70("%s cannot be called from non-predicted client script.", "\"EnableWeapon\"");
        return;
    }
    f32 flEnd = pThis->m_flWeaponDisableEndTime;
    pThis->m_bWeaponDisableFlag = 0;
    bool bIsNegOne = (flEnd == -1.0f);
    if (pThis->m_nWeaponHolsterState == 0 && bIsNegOne)
        return;
    pThis->m_nWeaponHolsterState = 0;
    pThis->m_flWeaponDisableEndTime = -1.0f;
    Seq_OnWeaponHolsterStateChanged(pThis, true);
}

// @decomp va=0x1407d0bf0 symbol=C_BaseCombatCharacter_Weapon_EnableWithSlowDeploy_Script status=cleaned name=C_BaseCombatCharacter::Weapon_EnableWithSlowDeploy_Script subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseCombatCharacter_Weapon_EnableWithSlowDeploy_Script(CSeqEntity* pThis)
{
    if (pThis->m_bClientPredicted && !g_bSeqInPrediction)
    {
        DevWarning_8ddb70("%s cannot be called from non-predicted client script.", "\"EnableWeaponWithSlowDeploy\"");
        return;
    }
    f32 flEnd = pThis->m_flWeaponDisableEndTime;
    pThis->m_bWeaponDisableFlag = 0;
    bool bIsNegOne = (flEnd == -1.0f);
    if (pThis->m_nWeaponHolsterState == 0 && bIsNegOne)
        return;
    pThis->m_nWeaponHolsterState = 0;
    pThis->m_flWeaponDisableEndTime = -1.0f;
    Seq_OnWeaponHolsterStateChanged(pThis, false);
}

// @decomp va=0x1407d0c60 symbol=C_BaseCombatCharacter_Weapon_DelayEnableWithSlowDeploy_Script status=cleaned name=C_BaseCombatCharacter::Weapon_DelayEnableWithSlowDeploy_Script subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseCombatCharacter_Weapon_DelayEnableWithSlowDeploy_Script(CSeqEntity* pThis, f32 flDelay)
{
    if (flDelay < 0.0f)
    {
        DevWarning_8ddb70("DelayEnableWithSlowDeploy: Delay needs to be >= 0.0");
        return;
    }
    if (pThis->m_bClientPredicted && !g_bSeqInPrediction)
    {
        DevWarning_8ddb70("%s cannot be called from non-predicted client script.", "\"DelayEnableWeaponWithSlowDeploy\"");
        return;
    }
    f32 flEnd = pThis->m_flWeaponDisableEndTime;
    pThis->m_bWeaponDisableFlag = 0;
    bool bSame = (flEnd == flDelay);
    if (pThis->m_nWeaponHolsterState == 0 && bSame)
        return;
    pThis->m_nWeaponHolsterState = 0;
    if (flDelay != -1.0f)
        flDelay += g_pSeqGlobals->m_flCurTime;
    pThis->m_flWeaponDisableEndTime = flDelay;
    Seq_OnWeaponHolsterStateChanged(pThis, false);
}

// @decomp va=0x1407d99a0 symbol=BaseEnt_GetModelKeyValuesTable status=cleaned name=sub_1407d99a0 subsys=animation
extern "C" DECOMP_NOINLINE s32 BaseEnt_GetModelKeyValuesTable(CSeqEntity* pThis, void* pVM)
{
    void* pModel = reinterpret_cast<ISeqRenderable*>(&pThis->m_pRenderableVTable)->GetModel();
    if (!pModel)
    {
        DevWarning_8ddb70("Entity #%d has no model.", pThis->m_nEntityIndex);
        return 0;
    }
    Seq_SquirrelNewTable(pVM);
    void* pKV = g_pSeqModelInfo->GetModelKeyValues(pModel);
    if (pKV)
    {
        Seq_PushKeyValuesTable(pVM, pKV);
    }
    return 1;
}

// @decomp va=0x1407c4b20 symbol=BaseAnimating_GetAttachmentAngles status=cleaned name=sub_1407c4b20 subsys=animation
extern "C" DECOMP_NOINLINE Vector* BaseAnimating_GetAttachmentAngles(CSeqEntity* pThis, s32 nAttachIdx)
{
    if (nAttachIdx >= 1 && nAttachIdx <= pThis->m_nAttachmentCount && pThis->SetupAttachmentsVFunc())
    {
        g_SeqAttachMatrixTmp = pThis->m_pAttachments[nAttachIdx - 1].m_Mat;
    }
    else
    {
        DevWarning_8ddb70("Invalid attachment index %d", nAttachIdx);
    }
    Seq_MatrixToAngles(&g_SeqAttachMatrixTmp, &g_vecSeqAttachAnglesTmp);
    return &g_vecSeqAttachAnglesTmp;
}

// @decomp va=0x1407c4a70 symbol=BaseAnimating_GetAttachmentOrigin status=cleaned name=sub_1407c4a70 subsys=animation
extern "C" DECOMP_NOINLINE Vector* BaseAnimating_GetAttachmentOrigin(CSeqEntity* pThis, s32 nAttachIdx)
{
    if (nAttachIdx >= 1 && nAttachIdx <= pThis->m_nAttachmentCount && pThis->SetupAttachmentsVFunc())
    {
        g_SeqAttachMatrixOriginTmp = pThis->m_pAttachments[nAttachIdx - 1].m_Mat;
    }
    else
    {
        DevWarning_8ddb70("Invalid attachment index %d", nAttachIdx);
    }
    g_vecSeqAttachOriginTmp.x = g_SeqAttachMatrixOriginTmp.m[0][3];
    g_vecSeqAttachOriginTmp.y = g_SeqAttachMatrixOriginTmp.m[1][3];
    g_vecSeqAttachOriginTmp.z = g_SeqAttachMatrixOriginTmp.m[2][3];
    return &g_vecSeqAttachOriginTmp;
}

// @decomp va=0x1407c4bc0 symbol=BaseAnimating_GetAttachmentAxis status=cleaned name=sub_1407c4bc0 subsys=animation
extern "C" DECOMP_NOINLINE Vector* BaseAnimating_GetAttachmentAxis(CSeqEntity* pThis, s32 nAttachIdx, s32 nAxis)
{
    if (nAttachIdx >= 1 && nAttachIdx <= pThis->m_nAttachmentCount && pThis->SetupAttachmentsVFunc())
    {
        g_SeqAttachMatrixAxisTmp = pThis->m_pAttachments[nAttachIdx - 1].m_Mat;
    }
    else
    {
        DevWarning_8ddb70("Invalid attachment index %d", nAttachIdx);
    }
    g_vecSeqAttachAxisTmp.x = g_SeqAttachMatrixAxisTmp.m[0][nAxis];
    g_vecSeqAttachAxisTmp.y = g_SeqAttachMatrixAxisTmp.m[1][nAxis];
    g_vecSeqAttachAxisTmp.z = g_SeqAttachMatrixAxisTmp.m[2][nAxis];
    return &g_vecSeqAttachAxisTmp;
}

// @decomp va=0x1407d5210 symbol=BaseEnt_SetEffectFlagBit1 status=cleaned name=sub_1407d5210 subsys=animation
extern "C" DECOMP_NOINLINE void BaseEnt_SetEffectFlagBit1(CSeqEntity* pThis, bool bEnable)
{
    if (!pThis->IsMode3C8() && pThis->m_bFadeAllowed == 0 && !pThis->IsMode140() && !pThis->IsMode138())
    {
        DevWarning_8ddb70("Server entity should be managed from server script.\n");
        return;
    }
    u32 nFlags = pThis->m_nEffectFlags;
    if (bEnable)
    {
        if ((nFlags & 2u) == 0 || g_pSeqConVarA->m_nIntVal == 0)
        {
            pThis->m_nEffectFlags = nFlags | 2u;
            pThis->OnEffectFlagBit11();
        }
    }
    else
    {
        pThis->m_nEffectFlags = nFlags & ~2u;
    }
    pThis->m_nStatusTimestamp = *reinterpret_cast<u32*>(&g_pSeqGlobals->m_flCurTime);
}

// @decomp va=0x1407efea0 symbol=CollisionProp_SetBounds status=cleaned name=sub_1407efea0 subsys=animation
extern "C" DECOMP_NOINLINE void CollisionProp_SetBounds(CEntCollisionProp* pThis, const Vector* pMins, const Vector* pMaxs)
{
    if (pMins->x == pThis->m_vecMins.x && pMins->y == pThis->m_vecMins.y && pMins->z == pThis->m_vecMins.z &&
        pMaxs->x == pThis->m_vecMaxs.x && pMaxs->y == pThis->m_vecMaxs.y && pMaxs->z == pThis->m_vecMaxs.z)
    {
        return;
    }
    pThis->m_vecMins.x = pMins->x;
    pThis->m_vecMins.y = pMins->y;
    pThis->m_vecMins.z = pMins->z;
    pThis->m_vecMaxs.x = pMaxs->x;
    pThis->m_vecMaxs.y = pMaxs->y;
    pThis->m_vecMaxs.z = pMaxs->z;
    f32 dx = pMaxs->x - pMins->x;
    f32 dy = pMaxs->y - pMins->y;
    f32 dz = pMaxs->z - pMins->z;
    pThis->m_flRadius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx + dz * dz))) * 0.5f;
    Seq_CollisionUpdateBounds(pThis);
}

// ============================================================================
// Expanded clean animation & entity implementations (41B-139B)
// ============================================================================

// @decomp va=0x1407d1f50 symbol=CombatChar_IsInPhaseShift status=cleaned name=shared_vfunc_7d1f50 subsys=animation
extern "C" DECOMP_NOINLINE bool CombatChar_IsInPhaseShift(const CSeqEntity* pThis)
{
    if (pThis->m_bPhaseDisabled730 != 0)
        return false;
    f32 flNow = g_pSeqGlobals->m_flRealTime;
    return flNow >= pThis->m_flPhaseStart1790 && flNow <= pThis->m_flPhaseEnd1794;
}

// @decomp va=0x1407f61f0 symbol=PropDoor_IsPlayerInUseRange status=cleaned name=sub_1407f61f0 subsys=animation
extern "C" DECOMP_NOINLINE bool PropDoor_IsPlayerInUseRange(CSeqEntity* pThis, void* pPlayer)
{
    Vector vecEye;
    f32 flDist = Seq_CollisionCalcDistFromPoint(&pThis->m_Collision, Seq_PlayerGetEyePosition(pPlayer, &vecEye));
    return (pThis->m_flDoorUseRadius1350 + 40.0f) > flDist;
}

// @decomp va=0x1407d4ba0 symbol=BaseEnt_GetEyePositionWithHeight status=cleaned name=shared_vfunc_7d4ba0 subsys=animation
extern "C" DECOMP_NOINLINE Vector* BaseEnt_GetEyePositionWithHeight(CSeqEntity* pThis, Vector* pOut)
{
    pThis->GetBaseEyePos270(pOut);
    f32 flH = pThis->GetEyeHeight158();
    pOut->x += 0.0f;
    pOut->y += 0.0f;
    pOut->z += flH;
    return pOut;
}

// @decomp va=0x1407cabc0 symbol=BaseAnimating_FindBodygroupByName status=cleaned name=sub_1407cabc0 subsys=animation
extern "C" DECOMP_NOINLINE s32 BaseAnimating_FindBodygroupByName(CSeqEntity* pThis, const char* pName)
{
    if (!pThis->m_pStudioHdr)
    {
        if (reinterpret_cast<ISeqRenderable*>(&pThis->m_pRenderableVTable)->GetModel())
            Seq_LockStudioHdr(pThis);
    }
    CSeqStudioHdrWrap* pHdr = pThis->m_pStudioHdr;
    if (!pHdr)
    {
        DevWarning_8ddb70("FindBodygroupByName %s on entity with no model\n", pName);
        return -1;
    }
    return Seq_FindBodygroupByNameCore(pHdr, pName);
}

// @decomp va=0x1407e2d10 symbol=ViewModel_SyncBodygroup status=cleaned name=sub_1407e2d10 subsys=animation
extern "C" DECOMP_NOINLINE void ViewModel_SyncBodygroup(CSeqEntity* pOwner, CSeqEntity* pViewModel, const char* pGroupName, s32 nModelIdx)
{
    if (*pGroupName == '\0' || nModelIdx < 0)
        return;
    if (!Seq_GetModelStudioHdr(pViewModel))
        return;
    s32 nGroup = BaseAnimating_FindBodygroupByName(pViewModel, pGroupName);
    if (nGroup < 0)
        return;
    if (pOwner)
    {
        Seq_SetBodygroup(pOwner, nGroup, nModelIdx);
    }
    Seq_SetBodygroup(pViewModel, nGroup, nModelIdx);
}

// @decomp va=0x1407c84e0 symbol=BaseAnimating_LookupActivity status=cleaned name=sub_1407c84e0 subsys=animation
extern "C" DECOMP_NOINLINE s32 BaseAnimating_LookupActivity(CSeqEntity* pThis, s32 nAct, void* pArg5, s32 nArg6)
{
    if (!pThis->m_pStudioHdr)
    {
        if (reinterpret_cast<ISeqRenderable*>(&pThis->m_pRenderableVTable)->GetModel())
            Seq_LockStudioHdr(pThis);
    }
    return Seq_LookupActivityCore(nullptr, reinterpret_cast<void*>(&Seq_ActivityCompareCallback), pThis->m_pStudioHdr, nAct, true, pArg5, nArg6, -1);
}

// @decomp va=0x1407d4680 symbol=CombatChar_HasEnoughAmmoOrEnergy status=cleaned name=sub_1407d4680 subsys=animation
extern "C" DECOMP_NOINLINE bool CombatChar_HasEnoughAmmoOrEnergy(CSeqEntity* pThis, s32 nCost)
{
    if (pThis->m_nEnergyCurrent1690 < pThis->m_nEnergyMin1698)
        return false;
    if (pThis->IsPlayer4B8())
    {
        CSeqEntity* pPlayer = pThis->IsPlayer4B8() ? pThis : nullptr;
        if (pPlayer->m_pPlayerPerks2240[g_nSeqPerkIndex] != 0)
            return pThis->m_nEnergyCurrent1690 > 0;
    }
    return (pThis->m_nEnergyCurrent1690 - nCost) >= 0;
}
