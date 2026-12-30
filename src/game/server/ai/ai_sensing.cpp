// Server AI sensing, behavior initialization, motor, navigator, and memory routines.

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <string.h>

struct SQObjectAI_S
{
    u32 m_nType;                  // +0x00
    union
    {
        u32 m_nPad;
        f32 m_flVecX;
    };                            // +0x04
    union
    {
        void* pPtr;
        s32 nInt;
        f32 flFloat;
    } m_Val;                      // +0x08
};
static_assert(sizeof(SQObjectAI_S) == 0x10, "SQObjectAI_S size");

struct SQSharedStateAI_S
{
    u8 m_Pad00[0x4428];
    void* m_pErrHandler;          // +0x4428
    u8 m_Pad4430[0x08];
    s32 m_bHasError;              // +0x4438
};

struct SQVMAI_Sensing
{
    u8 m_Pad00[0x58];
    SQObjectAI_S* m_pStackBase;   // +0x58
    SQSharedStateAI_S* m_pShared; // +0x60
};

struct AIScriptEnvHolder
{
    u8 m_Pad00[0x08];
    SQVMAI_Sensing* m_pVM08;      // +0x08
};

struct IMemAllocAI
{
    virtual void V0() = 0;
    virtual void* Alloc(u64 nSize) = 0; // +0x08
};

struct AI_AssaultFloatBlock
{
    u8 m_Pad00[0xA0];
    f32 m_flValA0;                // +0xA0
    f32 m_flValA4;                // +0xA4
    f32 m_flValA8;                // +0xA8
    f32 m_flValAC;                // +0xAC
};

struct AI_AnimEvent
{
    u16 m_wPad00;                 // +0x00
    u16 m_wType02;                // +0x02
    u32 m_nPad04;                 // +0x04
    const char* m_pszOptions08;   // +0x08
    u64 m_nPad10;                 // +0x10
    u32 m_nFlags18;               // +0x18
};

struct AI_CollisionPropObj
{
    u8 m_Pad00[0x28];
    u32 m_nSolidFlags;            // +0x28
};

struct AI_NavRouteHolder
{
    u8 m_Pad00[0x10];
    void* m_pNodes10;             // +0x10
    u8 m_Pad18[0x84];
    s32 m_nCount9C;               // +0x9C
};

struct AI_HullMapEntry
{
    u64 m_nKey00;
    u64 m_nPad08;
    u8* m_pData10;                // +0x10
};
static_assert(sizeof(AI_HullMapEntry) == 0x18, "AI_HullMapEntry size");

struct AI_HullTableObj
{
    u8 m_Pad00[0x18];
    u8 m_Map18[0x08];             // +0x18
    AI_HullMapEntry* m_pEntries20;// +0x20
    u8 m_Pad28[0x24];
    Vector m_vecMins4C;           // +0x4C
    Vector m_vecMaxs58;           // +0x58
};

struct AI_EHandleSlot48
{
    void* m_pEnt00;               // +0x00
    s32 m_nSerial08;              // +0x08
    u8 m_Pad0C[0x24];
};
static_assert(sizeof(AI_EHandleSlot48) == 0x30, "AI_EHandleSlot48 size");

struct AI_SenseListObj
{
    u8 m_Pad00[0xDC];
    u32 m_hPrevDC;                // +0xDC
    u32 m_hCurE0;                 // +0xE0
    u8 m_bPadE4;
    u8 m_bToggleE5;               // +0xE5
};

struct AI_EntHandleHolder
{
    u8 m_Pad00[0x08];
    u32 m_hEnt08;                 // +0x08
};

struct AI_SettingsEntry1E10
{
    u8 m_Pad0000[0x10D8];
    s32 m_nSubIdx10D8;            // +0x10D8
    u8 m_Pad10DC[0x7FC];
    f32 m_flTimeout18D8;          // +0x18D8
    u8 m_Pad18DC[0x170];
    u8 m_bFlag1A4C;               // +0x1A4C
    u8 m_Pad1A4D[0x3C3];
};
static_assert(sizeof(AI_SettingsEntry1E10) == 0x1E10, "AI_SettingsEntry1E10 size");

struct AI_SubConfig488
{
    u8 m_Pad000[0x424];
    s32 m_nVal424;                // +0x424
    s32 m_nVal428;                // +0x428
    u8 m_Pad42C[0x5C];
};
static_assert(sizeof(AI_SubConfig488) == 0x488, "AI_SubConfig488 size");

struct AI_NavMeshTile80
{
    u8 m_Pad00[0x58];
    u8* m_pPolys58;               // +0x58
    u8 m_Pad60[0x20];
};
static_assert(sizeof(AI_NavMeshTile80) == 0x80, "AI_NavMeshTile80 size");

struct AI_NavMeshData
{
    u8 m_Pad00[0x10];
    AI_NavMeshTile80* m_pTiles10; // +0x10
    u8 m_Pad18[0x6C];
    u32 m_nTileBits84;            // +0x84
    u32 m_nPolyBits88;            // +0x88
};

struct AI_PathfinderSimple
{
    u8 m_Pad00[0x30];
    AI_NavMeshData* m_pNavMesh30; // +0x30
};

struct AI_NavSimple
{
    u8 m_Pad00[0x18];
    s32 m_nGoalType18;            // +0x18
    u8 m_Pad1C[0x24];
    u8* m_pRoute40;               // +0x40
};

struct AI_CCommandArgs
{
    s32 m_nPad00;
    s32 m_nArgc04;                // +0x04
    u8 m_Pad08[0x410];
    const char* m_ppArgv[8];      // +0x418
};

struct AI_HintEnt
{
    u8 m_Pad000[0xB94];
    s32 m_nHintNodeB94;           // +0xB94
};

struct AI_WeaponEntity
{
    virtual void W00() = 0; virtual void W01() = 0; virtual void W02() = 0; virtual void W03() = 0;
    virtual void W04() = 0; virtual void W05() = 0; virtual void W06() = 0; virtual void W07() = 0;
    virtual void W08() = 0; virtual void W09() = 0; virtual void W0A() = 0; virtual void W0B() = 0;
    virtual void W0C() = 0; virtual void W0D() = 0; virtual void W0E() = 0; virtual void W0F() = 0;
    virtual void W10() = 0; virtual void W11() = 0; virtual void W12() = 0; virtual void W13() = 0;
    virtual void W14() = 0; virtual void W15() = 0; virtual void W16() = 0; virtual void W17() = 0;
    virtual void W18() = 0; virtual void W19() = 0; virtual void W1A() = 0; virtual void W1B() = 0;
    virtual void W1C() = 0; virtual void W1D() = 0; virtual void W1E() = 0; virtual void W1F() = 0;
    virtual void W20() = 0; virtual void W21() = 0; virtual void W22() = 0; virtual void W23() = 0;
    virtual void W24() = 0; virtual void W25() = 0; virtual void W26() = 0; virtual void W27() = 0;
    virtual void W28() = 0; virtual void W29() = 0; virtual void W2A() = 0; virtual void W2B() = 0;
    virtual void W2C() = 0; virtual void W2D() = 0; virtual void W2E() = 0; virtual void W2F() = 0;
    virtual void W30() = 0; virtual void W31() = 0; virtual void W32() = 0; virtual void W33() = 0;
    virtual void W34() = 0; virtual void W35() = 0; virtual void W36() = 0; virtual void W37() = 0;
    virtual void W38() = 0; virtual void W39() = 0; virtual void W3A() = 0; virtual void W3B() = 0;
    virtual void W3C() = 0; virtual void W3D() = 0; virtual void W3E() = 0; virtual void W3F() = 0;
    virtual void W40() = 0; virtual void W41() = 0; virtual void W42() = 0; virtual void W43() = 0;
    virtual void W44() = 0; virtual void W45() = 0; virtual void W46() = 0; virtual void W47() = 0;
    virtual void W48() = 0; virtual void W49() = 0;
    virtual AI_WeaponEntity* AsWeaponEnt() = 0; // +0x250 (slot 74)

    u8 m_Pad0008[0x15A0];
    void* m_pWeaponInfo15A8;      // +0x15A8
    char m_szWeaponName15B0[64];  // +0x15B0
};

struct AI_BehaviorElem
{
    virtual void B00() = 0; virtual void B01() = 0; virtual void B02() = 0; virtual void B03() = 0;
    virtual void B04() = 0; virtual void B05() = 0; virtual void B06() = 0; virtual void B07() = 0;
    virtual void B08() = 0; virtual void B09() = 0; virtual void B0A() = 0; virtual void B0B() = 0;
    virtual void B0C() = 0; virtual void B0D() = 0; virtual void B0E() = 0; virtual void B0F() = 0;
    virtual void B10() = 0; virtual void B11() = 0; virtual void B12() = 0; virtual void B13() = 0;
    virtual void B14() = 0; virtual void B15() = 0; virtual void B16() = 0;
    virtual bool OnBehaviorEvent(s32 a, void* b, void* c, void* d) = 0; // +0xB8 (slot 23)
};

struct AI_ComponentOwner
{
    void* m_pVTable;              // +0x00
    struct AI_ActorCommon* m_pOuter; // +0x08
    u8 m_Pad10[0x104];
    s32 m_nCachedVal114;          // +0x114
};

struct AI_GlobalVars
{
    u8 m_Pad00[0x10];
    f32 m_flCurTime;              // +0x10
    u8 m_Pad14[0x64];
    u16* m_pNetStateFlags;        // +0x78
};

struct AI_ConVarBlock
{
    u8 m_Pad00[0x58];
    const char* m_pszValue;       // +0x58
    u8 m_Pad60[0x08];
    f32 m_flValue;                // +0x68
    s32 m_nValue;                 // +0x6C
};

struct AI_SubBehaviorSlot
{
    void* m_pVTable;              // +0x00
    void* m_pOuter;               // +0x08
    void* m_pVTable10;            // +0x10
    u64 m_nField18;               // +0x18
    u64 m_nField20;               // +0x20
    u64 m_nField28;               // +0x28
    u32 m_nField30;               // +0x30
    u32 m_nPad34;
    u64 m_nPad38;
    u64 m_nField40;               // +0x40
    u8 m_bFlag48;                 // +0x48
    u8 m_Pad49[3];
    s32 m_nPriority4C;            // +0x4C
};
static_assert(sizeof(AI_SubBehaviorSlot) == 0x50, "AI_SubBehaviorSlot size");

struct CAI_DroneActorObj
{
    void* m_pVTable;              // +0x00
    u8 m_Pad08[0x5958];
    void* m_pVTable5960;          // +0x5960
    void* m_pVTable5968;          // +0x5968
    u8 m_Pad5970[0xE38];
    u8 m_Behavior0[0xE8];         // +0x67A8
    u8 m_Behavior1[0x138];        // +0x6890
    AI_SubBehaviorSlot m_Behav2;  // +0x69C8
    AI_SubBehaviorSlot m_Behav3;  // +0x6A18
};

struct CAI_PathfinderObj
{
    void* m_pVTable;              // +0x00
    void* m_pOuter;               // +0x08
    u64 m_nField10;               // +0x10
    u32 m_nPad18;
    u32 m_nField1C;               // +0x1C
    u64 m_nPad20;
    u64 m_nField28;               // +0x28
    u64 m_nField30;               // +0x30
    u64 m_nBuf38[8];              // +0x38..+0x77
    u64 m_nField78;               // +0x78
    u64 m_nField80;               // +0x80
    u64 m_nField88;               // +0x88
    u8 m_FilterMem[0x80];         // +0x90
    u64 m_nFilterFlags110;        // +0x110
    u8 m_Pad118[0x10];
    u64 m_nField128;              // +0x128
    u64 m_nField130;              // +0x130
    u64 m_nField138;              // +0x138
    u32 m_nField140;              // +0x140
    u32 m_nPad144;
    u64 m_nField148;              // +0x148
    u64 m_nField150;              // +0x150
    u64 m_nField158;              // +0x158
    u32 m_nField160;              // +0x160
};

struct AI_FollowOuterConfig
{
    u8 m_Pad00[0x554];
    Vector m_vecTarget;           // +0x554
};

struct AI_FollowOuterActor
{
    u8 m_Pad00[0x5E88];
    AI_FollowOuterConfig* m_pCfg; // +0x5E88
};

struct CAI_FollowBehaviorObj
{
    void* m_pVTable;              // +0x00
    AI_FollowOuterActor* m_pOuter;// +0x08
    u8 m_Pad10[0x40];
    s32 m_nGoalHandle50;          // +0x50
    u32 m_nPad54;
    Vector m_vecFallback;         // +0x58
    u8 m_Pad64[0xB4];
    u64 m_pSubObj118;             // +0x118
    u8 m_Pad120[0x14];
    s32 m_nRange134;              // +0x134
};

struct AI_SensingHistoryItem24
{
    Vector m_vecPos;              // +0x00
    f32 m_flExpireTime;           // +0x0C
    s32 m_nType;                  // +0x10
    s32 m_nFlags;                 // +0x14
};
static_assert(sizeof(AI_SensingHistoryItem24) == 0x18, "AI_SensingHistoryItem24 size");

struct CAI_SensingActor
{
    u8 m_Pad0000[0x1158];
    AI_SensingHistoryItem24 m_History[32]; // +0x1158 .. +0x1458
    s32 m_nHistoryIdx;                     // +0x1458
};

struct AI_AssaultBehaviorData
{
    u8 m_Pad00[0x60];
    Vector m_vecRally;            // +0x60
    u8 m_Pad6C[0x40];
    s32 m_nStateAC;               // +0xAC
    u8 m_bFlagB0;                 // +0xB0
    u8 m_bFlagB1;                 // +0xB1
};

struct AI_PatrolBehaviorObj
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0;
    virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0;
    virtual void S06() = 0;
    virtual const char* GetName() = 0; // +0x38 (slot 7)

    u8* m_pOuter;                      // +0x08
};

struct AI_CombatStateBlock
{
    u32 m_dw[9];                  // +0x00 .. +0x24
    u16 m_w24;                    // +0x24
    u8 m_b26;                     // +0x26
    u8 m_b27;                     // +0x27
};

#pragma pack(push, 4)
struct AI_ActorCommon
{
    virtual void V000() = 0; virtual void V001() = 0; virtual void V002() = 0; virtual void V003() = 0;
    virtual void V004() = 0; virtual void V005() = 0; virtual void V006() = 0; virtual void V007() = 0;
    virtual void V008() = 0; virtual void V009() = 0; virtual void V00A() = 0; virtual void V00B() = 0;
    virtual void V00C() = 0; virtual void V00D() = 0; virtual void V00E() = 0; virtual void V00F() = 0;
    virtual void V010() = 0; virtual void V011() = 0; virtual void V012() = 0; virtual void V013() = 0;
    virtual void V014() = 0; virtual void V015() = 0; virtual void V016() = 0; virtual void V017() = 0;
    virtual void V018() = 0; virtual void V019() = 0; virtual void V01A() = 0; virtual void V01B() = 0;
    virtual void V01C() = 0; virtual void V01D() = 0; virtual void V01E() = 0; virtual void V01F() = 0;
    virtual void V020() = 0; virtual void V021() = 0; virtual void V022() = 0; virtual void V023() = 0;
    virtual void V024() = 0; virtual void V025() = 0; virtual void V026() = 0; virtual void V027() = 0;
    virtual void V028() = 0; virtual void V029() = 0; virtual void V02A() = 0; virtual void V02B() = 0;
    virtual void V02C() = 0; virtual void V02D() = 0; virtual void V02E() = 0; virtual void V02F() = 0;
    virtual void V030() = 0; virtual void V031() = 0; virtual void V032() = 0; virtual void V033() = 0;
    virtual void V034() = 0; virtual void V035() = 0;
    virtual s32 LookupAttachment(const char* pszName) = 0; // +0x1B0 (slot 54)
    virtual void V037() = 0; virtual void V038() = 0; virtual void V039() = 0; virtual void V03A() = 0;
    virtual void V03B() = 0; virtual void V03C() = 0; virtual void V03D() = 0; virtual void V03E() = 0;
    virtual void V03F() = 0; virtual void V040() = 0; virtual void V041() = 0; virtual void V042() = 0;
    virtual void V043() = 0; virtual void V044() = 0; virtual void V045() = 0; virtual void V046() = 0;
    virtual void V047() = 0; virtual void V048() = 0; virtual void V049() = 0; virtual void V04A() = 0;
    virtual void V04B() = 0; virtual void V04C() = 0; virtual void V04D() = 0; virtual void V04E() = 0;
    virtual void V04F() = 0; virtual void V050() = 0; virtual void V051() = 0; virtual void V052() = 0;
    virtual void V053() = 0; virtual void V054() = 0; virtual void V055() = 0; virtual void V056() = 0;
    virtual void V057() = 0; virtual void V058() = 0; virtual void V059() = 0; virtual void V05A() = 0;
    virtual void V05B() = 0; virtual void V05C() = 0; virtual void V05D() = 0; virtual void V05E() = 0;
    virtual void V05F() = 0; virtual void V060() = 0; virtual void V061() = 0; virtual void V062() = 0;
    virtual void V063() = 0; virtual void V064() = 0; virtual void V065() = 0; virtual void V066() = 0;
    virtual void V067() = 0; virtual void V068() = 0; virtual void V069() = 0; virtual void V06A() = 0;
    virtual void V06B() = 0; virtual void V06C() = 0; virtual void V06D() = 0; virtual void V06E() = 0;
    virtual void V06F() = 0; virtual void V070() = 0; virtual void V071() = 0; virtual void V072() = 0;
    virtual void V073() = 0; virtual void V074() = 0; virtual void V075() = 0; virtual void V076() = 0;
    virtual void V077() = 0; virtual void V078() = 0; virtual void V079() = 0; virtual void V07A() = 0;
    virtual void V07B() = 0; virtual void V07C() = 0; virtual void V07D() = 0; virtual void V07E() = 0;
    virtual void* GetActiveEnemy() = 0;                    // +0x3F8 (slot 127)
    virtual void V080() = 0; virtual void V081() = 0; virtual void V082() = 0;
    virtual void V083() = 0; virtual void V084() = 0; virtual void V085() = 0; virtual void V086() = 0;
    virtual void V087() = 0; virtual void V088() = 0; virtual void V089() = 0; virtual void V08A() = 0;
    virtual void V08B() = 0; virtual void V08C() = 0; virtual void V08D() = 0; virtual void V08E() = 0;
    virtual void V08F() = 0; virtual void V090() = 0; virtual void V091() = 0; virtual void V092() = 0;
    virtual void V093() = 0; virtual void V094() = 0; virtual void V095() = 0; virtual void V096() = 0;
    virtual void V097() = 0; virtual void V098() = 0; virtual void V099() = 0; virtual void V09A() = 0;
    virtual void V09B() = 0; virtual void V09C() = 0; virtual void V09D() = 0; virtual void V09E() = 0;
    virtual void V09F() = 0; virtual void V0A0() = 0; virtual void V0A1() = 0; virtual void V0A2() = 0;
    virtual void V0A3() = 0; virtual void V0A4() = 0; virtual void V0A5() = 0; virtual void V0A6() = 0;
    virtual void V0A7() = 0;
    virtual Vector* GetAlertSoundPos(Vector* pOut) = 0;    // +0x540 (slot 168)
    virtual void V0A9() = 0; virtual void V0AA() = 0; virtual void V0AB() = 0; virtual void V0AC() = 0;
    virtual void V0AD() = 0; virtual void V0AE() = 0; virtual void V0AF() = 0; virtual void V0B0() = 0;
    virtual void V0B1() = 0; virtual void V0B2() = 0; virtual void V0B3() = 0; virtual void V0B4() = 0;
    virtual void V0B5() = 0; virtual void V0B6() = 0; virtual void V0B7() = 0; virtual void V0B8() = 0;
    virtual void V0B9() = 0; virtual void V0BA() = 0; virtual void V0BB() = 0; virtual void V0BC() = 0;
    virtual void V0BD() = 0; virtual void V0BE() = 0; virtual void V0BF() = 0; virtual void V0C0() = 0;
    virtual void V0C1() = 0; virtual void V0C2() = 0; virtual void V0C3() = 0; virtual void V0C4() = 0;
    virtual void V0C5() = 0; virtual void V0C6() = 0; virtual void V0C7() = 0; virtual void V0C8() = 0;
    virtual void V0C9() = 0; virtual void V0CA() = 0; virtual void V0CB() = 0; virtual void V0CC() = 0;
    virtual void V0CD() = 0; virtual void V0CE() = 0; virtual void V0CF() = 0; virtual void V0D0() = 0;
    virtual void V0D1() = 0; virtual void V0D2() = 0; virtual void V0D3() = 0; virtual void V0D4() = 0;
    virtual void V0D5() = 0; virtual void V0D6() = 0; virtual void V0D7() = 0; virtual void V0D8() = 0;
    virtual void V0D9() = 0; virtual void V0DA() = 0; virtual void V0DB() = 0; virtual void V0DC() = 0;
    virtual void V0DD() = 0; virtual void V0DE() = 0;
    virtual void MarkFieldDirty(void* pField) = 0;         // +0x6F8 (slot 223)
    virtual void V0E0() = 0; virtual void V0E1() = 0; virtual void V0E2() = 0; virtual void V0E3() = 0;
    virtual void V0E4() = 0; virtual void V0E5() = 0; virtual void V0E6() = 0; virtual void V0E7() = 0;
    virtual void V0E8() = 0; virtual void V0E9() = 0; virtual void V0EA() = 0; virtual void V0EB() = 0;
    virtual void V0EC() = 0; virtual void V0ED() = 0; virtual void V0EE() = 0; virtual void V0EF() = 0;
    virtual void V0F0() = 0; virtual void V0F1() = 0; virtual void V0F2() = 0; virtual void V0F3() = 0;
    virtual void V0F4() = 0; virtual void V0F5() = 0; virtual void V0F6() = 0;
    virtual void MarkNetVarDirty(void* pField) = 0;        // +0x7B8 (slot 247)
    virtual void V0F8() = 0; virtual void V0F9() = 0; virtual void V0FA() = 0; virtual void V0FB() = 0;
    virtual void V0FC() = 0; virtual void V0FD() = 0; virtual void V0FE() = 0; virtual void V0FF() = 0;
    virtual void V100() = 0; virtual void V101() = 0; virtual void V102() = 0; virtual void V103() = 0;
    virtual void V104() = 0; virtual void V105() = 0; virtual void V106() = 0; virtual void V107() = 0;
    virtual void V108() = 0; virtual void V109() = 0; virtual void V10A() = 0; virtual void V10B() = 0;
    virtual void V10C() = 0; virtual void V10D() = 0; virtual void V10E() = 0; virtual void V10F() = 0;
    virtual void V110() = 0; virtual void V111() = 0; virtual void V112() = 0; virtual void V113() = 0;
    virtual void V114() = 0; virtual void V115() = 0; virtual void V116() = 0; virtual void V117() = 0;
    virtual void V118() = 0; virtual void V119() = 0; virtual void V11A() = 0; virtual void V11B() = 0;
    virtual void V11C() = 0; virtual void V11D() = 0; virtual void V11E() = 0; virtual void V11F() = 0;
    virtual void V120() = 0; virtual void V121() = 0; virtual void V122() = 0; virtual void V123() = 0;
    virtual void V124() = 0; virtual void V125() = 0; virtual void V126() = 0; virtual void V127() = 0;
    virtual void V128() = 0; virtual void V129() = 0; virtual void V12A() = 0; virtual void V12B() = 0;
    virtual void V12C() = 0; virtual void V12D() = 0; virtual void V12E() = 0; virtual void V12F() = 0;
    virtual void V130() = 0; virtual void V131() = 0; virtual void V132() = 0; virtual void V133() = 0;
    virtual void V134() = 0; virtual void V135() = 0;
    virtual void GetFacingAngles(QAngle* pOut) = 0;        // +0x9B0 (slot 310)
    virtual void V137() = 0; virtual void V138() = 0; virtual void V139() = 0; virtual void V13A() = 0;
    virtual void V13B() = 0; virtual void V13C() = 0; virtual void V13D() = 0; virtual void V13E() = 0;
    virtual void V13F() = 0; virtual void V140() = 0; virtual void V141() = 0; virtual void V142() = 0;
    virtual void V143() = 0; virtual void V144() = 0; virtual void V145() = 0; virtual void V146() = 0;
    virtual void V147() = 0; virtual void V148() = 0; virtual void V149() = 0; virtual void V14A() = 0;
    virtual void V14B() = 0; virtual void V14C() = 0; virtual void V14D() = 0; virtual void V14E() = 0;
    virtual void V14F() = 0; virtual void V150() = 0; virtual void V151() = 0; virtual void V152() = 0;
    virtual void V153() = 0; virtual void V154() = 0; virtual void V155() = 0; virtual void V156() = 0;
    virtual void V157() = 0; virtual void V158() = 0; virtual void V159() = 0; virtual void V15A() = 0;
    virtual void V15B() = 0; virtual void V15C() = 0; virtual void V15D() = 0; virtual void V15E() = 0;
    virtual void V15F() = 0; virtual void V160() = 0; virtual void V161() = 0; virtual void V162() = 0;
    virtual void V163() = 0; virtual void V164() = 0; virtual void V165() = 0; virtual void V166() = 0;
    virtual void V167() = 0; virtual void V168() = 0; virtual void V169() = 0; virtual void V16A() = 0;
    virtual void V16B() = 0; virtual void V16C() = 0; virtual void V16D() = 0; virtual void V16E() = 0;
    virtual void V16F() = 0; virtual void V170() = 0; virtual void V171() = 0; virtual void V172() = 0;
    virtual void V173() = 0; virtual void V174() = 0; virtual void V175() = 0; virtual void V176() = 0;
    virtual void V177() = 0; virtual void V178() = 0; virtual void V179() = 0; virtual void V17A() = 0;
    virtual void V17B() = 0; virtual void V17C() = 0; virtual void V17D() = 0; virtual void V17E() = 0;
    virtual void V17F() = 0; virtual void V180() = 0; virtual void V181() = 0; virtual void V182() = 0;
    virtual void V183() = 0; virtual void V184() = 0; virtual void V185() = 0; virtual void V186() = 0;
    virtual void V187() = 0; virtual void V188() = 0; virtual void V189() = 0; virtual void V18A() = 0;
    virtual void V18B() = 0; virtual void V18C() = 0; virtual void V18D() = 0; virtual void V18E() = 0;
    virtual void V18F() = 0;
    virtual s32 GetCurrentActivityIndex() = 0;             // +0xC80 (slot 400)
    virtual void V191() = 0; virtual void V192() = 0; virtual void V193() = 0; virtual void V194() = 0;
    virtual void V195() = 0; virtual void V196() = 0; virtual void V197() = 0; virtual void V198() = 0;
    virtual void V199() = 0; virtual void V19A() = 0;
    virtual s32 GetScheduleTaskCode() = 0;                 // +0xCD8 (slot 411)
    virtual void V19C() = 0; virtual void V19D() = 0; virtual void V19E() = 0; virtual void V19F() = 0;
    virtual void V1A0() = 0; virtual void V1A1() = 0; virtual void V1A2() = 0; virtual void V1A3() = 0;
    virtual void V1A4() = 0; virtual void V1A5() = 0;
    virtual void ClearCondition(s32 nCond) = 0;            // +0xD30 (slot 422)
    virtual void V1A7() = 0; virtual void V1A8() = 0; virtual void V1A9() = 0; virtual void V1AA() = 0;
    virtual void V1AB() = 0; virtual void V1AC() = 0; virtual void V1AD() = 0; virtual void V1AE() = 0;
    virtual void V1AF() = 0; virtual void V1B0() = 0; virtual void V1B1() = 0; virtual void V1B2() = 0;
    virtual void V1B3() = 0; virtual void V1B4() = 0;
    virtual f32 GetMaxYawSpeed() = 0;                      // +0xDA8 (slot 437)
    virtual void V1B6() = 0; virtual void V1B7() = 0;
    virtual bool CanEngageEnemy(void* pEnemy) = 0;         // +0xDC0 (slot 440)
    virtual void V1B9() = 0; virtual void V1BA() = 0; virtual void V1BB() = 0; virtual void V1BC() = 0;
    virtual void V1BD() = 0; virtual void V1BE() = 0; virtual void V1BF() = 0; virtual void V1C0() = 0;
    virtual void V1C1() = 0; virtual void V1C2() = 0; virtual void V1C3() = 0; virtual void V1C4() = 0;
    virtual void V1C5() = 0; virtual void V1C6() = 0; virtual void V1C7() = 0; virtual void V1C8() = 0;
    virtual void V1C9() = 0; virtual void V1CA() = 0; virtual void V1CB() = 0; virtual void V1CC() = 0;
    virtual void V1CD() = 0; virtual void V1CE() = 0; virtual void V1CF() = 0; virtual void V1D0() = 0;
    virtual void V1D1() = 0; virtual void V1D2() = 0; virtual void V1D3() = 0; virtual void V1D4() = 0;
    virtual void V1D5() = 0;
    virtual bool ShouldUpdateGoal() = 0;                   // +0xEB0 (slot 470)

    u8 m_Pad08[0x50];
    u16 m_nEdict58;               // +0x58
    u8 m_Pad5A[0x1D6];
    u32 m_nFlags230;              // +0x230
    u32 m_nFlags234;              // +0x234
    u8 m_Pad238[0xF0];
    AI_CollisionPropObj m_CollisionProp328; // +0x328
    u8 m_Pad354[0xFC];
    Vector m_vecOrigin450;        // +0x450
    u8 m_Pad45C[0x30];
    s32 m_nHealth48C;             // +0x48C
    u8 m_Pad490[0x128];
    f32 m_flYawSpeed5B8;          // +0x5B8
    u8 m_Pad5BC[0x748];
    s32 m_nScheduleD04;           // +0xD04
    u8 m_PadD08[0x2D8];
    s32 m_nSequenceFE0;           // +0xFE0
    u8 m_PadFE4[0x5C4];
    void* m_pRestoreInfo15A8;     // +0x15A8
    u8 m_Pad15B0[0x44];
    s32 m_nHullType15F4;          // +0x15F4
    u8 m_Pad15F8[0x90];
    u8 m_ActivityHint1688[0x104]; // +0x1688
    s32 m_nAttach178C;            // +0x178C
    s32 m_nAttach1790;            // +0x1790
    u64 m_nResetPair1794;         // +0x1794
    u8 m_Pad179C[0x4204];
    s32 m_nBehaviorState59A0;     // +0x59A0
    u8 m_Pad59A4[0x6C];
    AI_BehaviorElem** m_ppBehaviors5A10; // +0x5A10
    u8 m_Pad5A18[0x10];
    s32 m_nBehaviorCount5A28;     // +0x5A28
    u8 m_Pad5A2C[0x08];
    u32 m_afConditions5A34;       // +0x5A34
    u32 m_afConditions5A38;       // +0x5A38
    u8 m_Pad5A3C[0x30];
    s32 m_nNpcState5A6C;          // +0x5A6C
    u8 m_Pad5A70[0xC8];
    const char* m_pszBehaviorSym5B38; // +0x5B38
    s32 m_nSettingsIdx5B40;       // +0x5B40
    u8 m_Pad5B44[0x0C];
    AI_CombatStateBlock m_Combat; // +0x5B50
    u8 m_Pad5B78[0x18];
    s32 m_nMoveState5B90;         // +0x5B90
    u8 m_Pad5B94[0x68];
    u32 m_nFlags5BFC;             // +0x5BFC
    u8 m_Pad5C00[0x28];
    AI_NavSimple* m_pNavigator5C28; // +0x5C28
    u8 m_Pad5C30[0x08];
    AI_PathfinderSimple* m_pPathfinder5C38; // +0x5C38
    u8 m_Pad5C40[0x58];
    f32 m_flYawOffset5C98;        // +0x5C98
    u8 m_Pad5C9C[0x24];
    SQObjectAI_S m_ScriptObj5CC0; // +0x5CC0
    u8 m_Pad5CD0[0x08];
    u32 m_nFlags5CD8;             // +0x5CD8
    u8 m_Pad5CDC[0x14];
    u32 m_nDamageReset5CF0;       // +0x5CF0
    f32 m_flLastGoalTime5CF4;     // +0x5CF4
    u8 m_Pad5CF8[0xFC];
    s32 m_nThreatId5DF4;          // +0x5DF4
    u8 m_Pad5DF8[0x07];
    u8 m_bHasThreat5DFF;          // +0x5DFF
    u8 m_Pad5E00[0x02];
    u8 m_bMoveFlag5E02;           // +0x5E02
    u8 m_Pad5E03[0x1D];
    u8 m_MoveOverlay5E20[0xDC];   // +0x5E20
    u32 m_nEnemyState5EFC;        // +0x5EFC
    u8 m_Pad5F00[0x30];
    void* m_pSquadSlot5F30;       // +0x5F30
    u32 m_nSquadSlot5F38;         // +0x5F38
    u8 m_Pad5F3C[0x10];
    u64 m_nSquadField5F4C;        // +0x5F4C
    u8 m_Pad5F54[0x6C];
    u8 m_bHasLastPos5FC0;         // +0x5FC0
    u8 m_Pad5FC1[0x03];
    Vector m_vecLastPos5FC4;      // +0x5FC4
    u32 m_nLastPosFlag5FD0;       // +0x5FD0
    u32 m_nPad5FD4;
    u32 m_nNavPolyRef5FD8;        // +0x5FD8
    f32 m_flNavNextCheck5FDC;     // +0x5FDC
    u8 m_Pad5FE0[0x410];
    u8 m_bPrecacheFlag63F0;       // +0x63F0
    u8 m_Pad63F1[0x0B];
    u8 m_bFlag63FC;               // +0x63FC
    u8 m_bFlag63FD;               // +0x63FD
    u8 m_Pad63FE[0x32];
    s32 m_nBehaviorSel6430;       // +0x6430
    u8 m_Pad6434[0x12C];
    char m_szBehaviorName6560[32];// +0x6560
    u8 m_Pad6580[0x54];
    f32 m_flFirstDmgTime65D4;     // +0x65D4
    f32 m_flLastDmgTime65D8;      // +0x65D8
    s32 m_nDmgCount65DC;          // +0x65DC
    u8 m_Pad65E0[0x70];
    u8 m_bTestHullActive6650;     // +0x6650
    u8 m_Pad6651[0x7F];
    u8 m_MoveHelper66D0[0x10];    // +0x66D0
};
#pragma pack(pop)

static_assert(offsetof(AI_ActorCommon, m_nResetPair1794) == 0x1794, "m_nResetPair1794");
static_assert(offsetof(AI_ActorCommon, m_afConditions5A34) == 0x5A34, "m_afConditions5A34");
static_assert(offsetof(AI_ActorCommon, m_pPathfinder5C38) == 0x5C38, "m_pPathfinder5C38");
static_assert(offsetof(AI_ActorCommon, m_bMoveFlag5E02) == 0x5E02, "m_bMoveFlag5E02");
static_assert(offsetof(AI_ActorCommon, m_nBehaviorSel6430) == 0x6430, "m_nBehaviorSel6430");
static_assert(offsetof(AI_ActorCommon, m_MoveHelper66D0) == 0x66D0, "m_MoveHelper66D0");

struct AI_MotorObj
{
    void** m_pVTable;             // +0x00
    AI_ActorCommon* m_pOuter;     // +0x08
    void** m_pMoveProbeVTable;    // +0x10
    u8 m_Pad18[0x80];
    u32 m_nField98;               // +0x98
    f32 m_flGoalDist9C;           // +0x9C
};

struct AI_NavigatorObj
{
    void* m_pVTable;              // +0x00
    AI_ActorCommon* m_pOuter;     // +0x08
    u8 m_Pad10[0x08];
    s32 m_nGoalType18;            // +0x18
    u8 m_bFlag1C;                 // +0x1C
    u8 m_bFlag1D;                 // +0x1D
};

struct AI_ActivityDef184
{
    u8 m_Data[0xB8];
};

extern "C"
{
    extern AI_GlobalVars* g_pAIGlobals;
    extern AI_ConVarBlock* g_pAIDebugHistoryCvar;
    extern AI_ConVarBlock* g_pAITestHullCvar;
    extern AI_ConVarBlock* g_pAIAlertSoundCvar;
    extern u32 g_nAITestHullCvarFlags;
    extern AI_ActorCommon* g_pAITestHullActor;
    extern u8 g_AIMemoryTable[8];
    extern AI_ActivityDef184 g_AIActivityTable[1];
    extern u8 g_AIZeroVec[12];
    extern Vector g_AITestHullMins;
    extern Vector g_AITestHullMaxs;

    extern void AI_AddBehavior(void* pActor, void* pBehav);
    extern void* AI_GetNavOrigin(void* pActor, Vector* pTmp);
    extern u32 AI_NavMeshQueryInternal(void* pMesh, void* pFilter, s32 nHull, s32 nFlag, void* pPos, void* pOutVec, u32* pOutPoly);
    extern void AI_BaseTeleport(void* pActor, void* pPos, void* pAng, void* pVel, u8 bA, u8 bB, u8 bC, u8 bD);
    extern void AI_SetSquadFlag(void* pSquad, u8 bA, u8 bB);
    extern void AI_NotifySquad(void* pSquad, void* pArg);
    extern void AI_RestoreHelper0(void* pArg, void* pActor);
    extern u8 AI_RestoreHelper1(void* pActor, void* pInfo);
    extern void AI_RestoreHelper2(void* pActor, void* pHint, u32 bFlag, void* pArg, u8 bOne);
    extern void AI_ComputeAnimOrigin(void* pActor, void* pA, void* pB, Vector* pOutPos, Vector* pOutAng);
    extern void AI_StartAnimInternal(void* pActor, s32 nSeq, Vector* pPos, Vector* pAng, f32 flTime);
    extern void AI_OnAnimStarted(void* pActor);
    extern const char* AI_GetDebugEntityName(void* pActor);
    extern void AI_ScriptErrorFmt(const char* pszFmt, ...);
    extern void AI_FormatBuf(char* pDst, s32 nSize, const char* pszFmt, ...);
    extern void AI_EntityDebugText(void* pOuter, s32 nLine, const char* pszText, f32 flDuration, s32 r, s32 g, s32 b, s32 a);
    extern void AI_OnDamageTakenPost(void* pActor);
    extern void AI_NavigatorClearPath(void* pNav, s32 nMode);
    extern void AI_BaseNPC_OnSpawn(void* pActor);
    extern s32 AI_FindBehaviorSelectorByName(const char* pszName);
    extern void AI_BaseTestHull_PreGetName(void* pThis);
    extern void AI_DispatchHullName(const char* pszName);
    extern void AI_ClearCombatState(void* pActor);
    extern AI_CombatStateBlock* AI_GetNextCombatState(void* pActor);
    extern void AI_SinCos(f32 flRad, f32* pSin, f32* pCos);
    extern void AI_DispatchScheduleTaskImpl(void* pActor, void* pTask, s32 nCode);
    extern void AI_SetCollisionFlags(void* pProp, u32 nFlags);
    extern void AI_SetCollisionBounds(void* pProp, Vector* pMins, Vector* pMaxs);
    extern void AI_DestroyEntity(void* pEnt);
    extern bool AI_IsInterruptable(void* pActor);
    extern const char* AI_GetSequenceName(void* pActor, s32 nSeq);
    extern void AI_SetScheduleState(void* pActor, s32 nA, s32 nB, s32 nC, s32 nD);
    extern void AI_StartSequenceTarget(void* pActor, void* pTarget);
    extern void AI_OuterMotorPreUpdate(void* pOuter);
    extern void AI_OuterMotorReset(void* pOuter, s32 nZero);
    extern f32 AI_CalcMoveDist(void* pTarget);
    extern bool AI_CanEmitAlertSound(void* pActor);
    extern void AI_EmitSoundEvent(u32 nType, void* pPos, s32 nVol, f32 flDur, void* pOwner, u32 nFlags, u64 nZero);
    extern void* AI_MemoryLookup(void* pMap, void* pKey);
    extern void* AI_MemoryInsert(void* pMap, void* pKey);
    extern void AI_MemoryTouch(void* pEntry, void* pVal);
    extern void AI_NavigatorPreClear(void* pNav);
    extern void AI_ActorOnClearGoal(void* pActor);
    extern void AI_StartActivityDef(void* pActor, AI_ActivityDef184* pDef);
    extern void AI_BaseActorPrecache(void* pActor);
    extern void AI_ActorPostPrecache(void* pActor);
    extern void AI_ActorEnablePrecacheFlag(void* pActor, bool bEnable);
    extern void AI_NavigatorStopInternal(void* pNav);
    extern void AI_MoveHelperSetTolerance(void* pHelper, s32 nMode, void* pArg, void* pZeroVec, f32 a, f32 b, f32 c);

    extern IMemAllocAI* g_pAIMemAlloc;
    extern AIScriptEnvHolder* g_pAIScriptEnv;
    extern u8 g_AISymbolTable[8];

    extern bool sq_getentity_ai_s(SQVMAI_Sensing* v, void** ppOut);
    extern void sq_pushstring_ai_s(SQVMAI_Sensing* v, const char* pszStr, s32 nLen);
    extern void SQ_ReportErrorAI_s(void* pErrHandler, SQVMAI_Sensing* v);
    extern const char* AI_RetStrHelper(void* pEnt);
    extern void AI_SetVecBool(void* pEnt, const f32* pVec, bool bFlag);
    extern IMemAllocAI* AI_GetMemAlloc();
    extern void* AI_ConstructComponent(void* pMem, void* pOuter);
    extern bool AI_GetAssaultBehavior(void* pActor, AI_AssaultFloatBlock** ppOut);
    extern s32 AI_SelectActivity(void* pActor, s32 nAct, s32 nZero);
    extern const char* AI_LookupSymbol(void* pTable, const char* pszName);
    extern void AI_ApplyScriptBehavior(void* pActor, const char* pszName, bool bFlag);
    extern bool AI_ChangeScheduleInternal(void* pActor, s32 nSched, s32 nParam1, s32 nParam2, void* pContext);
    extern s32 AI_Stricmp(const char* a, const char* b);
    extern void AI_OnLeftHandEvent(void* pActor, bool bIsLeft);
    extern void AI_BaseHandleAnimEvent(void* pActor, AI_AnimEvent* pEvent);
    extern bool AI_QuerySquadGoal(void* pActor, s32* pOutGoal);
    extern bool AI_CanResetMoveOverlay(void* pActor);
    extern void AI_ResetMoveOverlay(void* pOverlay);
    extern void SQ_ReleaseObjRef(void* pTable, SQObjectAI_S* pObj);
    extern u32* SQ_AddObjRef(void* pTable, SQObjectAI_S* pObj, u64* pA, u64* pB, u8 bOne);

    extern u8 g_SQEntityTypeTag[8];
    extern AI_SettingsEntry1E10* g_pAISettingsTable;
    extern AI_SubConfig488 g_AISubConfigTable[1];
    extern AI_EHandleSlot48 g_AIEntityList[1];
    extern Vector g_vecZeroConst;
    extern void* g_pAIHintManager;
    extern s32 g_nAIDebugArg0;
    extern s32 g_nAIDebugArg1;

    extern void* sq_getinstanceup_ai(SQVMAI_Sensing* v, SQObjectAI_S* pObj, void* pTag);
    extern void AI_MethodEntArg(void* pEnt, void* pOther);
    extern void AI_MethodEntIntArg(void* pEnt, void* pOther, s32 nVal);
    extern void AI_GiveWeaponPost(void* pActor, AI_WeaponEntity* pWep);
    extern u8 AI_HullMapFind(void* pMap, void** pKey);
    extern AI_EntHandleHolder* AI_FindNextSenseEnt(AI_SenseListObj* pList, void* pCur);
    extern const Vector* AI_GetAssaultRallyPoint(void* pBehav);
    extern void AI_BaseHintSpawn(void* pHint);
    extern void AI_HintRegister(void* pHint);
    extern void AI_HintAddToManager(void* pHint, void* pMgr);
    extern void AI_BaseNPCSpawn(void* pActor);
    extern void AI_PrecacheModelByName(const char* pszName);
    extern void AI_SetModelByName(void* pActor, const char* pszName);
    extern void AI_SetHullSizeNormal(void* pActor, s32 nZero);
    extern void AI_SetSolidType(void* pCol, s32 nSolid);
    extern void AI_SetMoveType(void* pActor, s32 nMoveType, s32 nZero);
    extern void AI_AddEffects(void* pActor, s32 nEffects);
    extern void AI_UpdateGoalState(void* pActor, bool bFlag);
    extern s32 AI_Atoi(const char* pszStr);
}

// @decomp va=0x140e80e50 symbol=AI_BlendColor32 status=cleaned name=AI_BlendColor32 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u32 AI_BlendColor32(u32 c0, u32 c1, u32 weight)
{
    u32 invW = 255u - weight;
    u32 b = (((c0 >> 16) & 0xFFu) * invW + ((c1 >> 16) & 0xFFu) * weight) / 255u;
    u32 a = (((c0 >> 24) & 0xFFu) * invW + ((c1 >> 24) & 0xFFu) * weight) / 255u;
    u32 g = (((c0 >> 8) & 0xFFu) * invW + ((c1 >> 8) & 0xFFu) * weight) / 255u;
    u32 r = ((c0 & 0xFFu) * invW + (c1 & 0xFFu) * weight) / 255u;
    return (((((a << 8) | b) << 8) | g) << 8) | r;
}

// @decomp va=0x140ef30e0 symbol=CAI_DroneActor_CreateBehaviors status=cleaned name=CAI_DroneActor_CreateBehaviors subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_DroneActor_CreateBehaviors(CAI_DroneActorObj* pThis)
{
    AI_AddBehavior(pThis, pThis->m_Behavior0);
    AI_AddBehavior(pThis, pThis->m_Behavior1);
    AI_AddBehavior(pThis, &pThis->m_Behav2);
    AI_AddBehavior(pThis, &pThis->m_Behav3);
    return true;
}

// @decomp va=0x140efec80 symbol=CAI_TestHull_GetDebugName status=cleaned name=CAI_TestHull_GetDebugName subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_TestHull_GetDebugName(void* pThis)
{
    AI_BaseTestHull_PreGetName(pThis);
    if (g_nAITestHullCvarFlags & 0x1000u)
    {
        AI_DispatchHullName("FCVAR_NEVER_AS_STRING");
        return;
    }
    const char* pszVal = g_pAITestHullCvar->m_pszValue;
    AI_DispatchHullName(pszVal ? pszVal : "");
}

// @decomp va=0x140e9cbb0 symbol=CAI_ClearEnemyTarget status=cleaned name=CAI_ClearEnemyTarget subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_ClearEnemyTarget(AI_ActorCommon* pActor, void* pSquad, void* pArg)
{
    pActor->m_nFlags5CD8 &= ~0x100u;
    pActor->m_nEnemyState5EFC = 0;
    AI_SetSquadFlag(pSquad, 1, 1);
    AI_NotifySquad(pSquad, pArg);
}

// @decomp va=0x140edeb90 symbol=CAI_PatrolBehavior_DrawDebug status=cleaned name=CAI_PatrolBehavior_DrawDebug subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_PatrolBehavior_DrawDebug(AI_PatrolBehaviorObj* pThis, s32 nLine)
{
    if ((pThis->m_pOuter[0x5E0] & 1) != 0)
    {
        char szBuf[0x200];
        AI_FormatBuf(szBuf, sizeof(szBuf), "Behv: %s, ", pThis->GetName());
        AI_EntityDebugText(pThis->m_pOuter, nLine, szBuf, 0.0f, 255, 255, 255, 255);
        return nLine + 1;
    }
    return nLine;
}

// @decomp va=0x140e8c700 symbol=CAI_MarkDamageTaken status=cleaned name=CAI_MarkDamageTaken subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_MarkDamageTaken(AI_ActorCommon* pActor)
{
    AI_GlobalVars* pGlobals = g_pAIGlobals;
    s32 nCount = pActor->m_nDmgCount65DC;
    pActor->m_nDamageReset5CF0 = 0;
    pActor->m_flLastDmgTime65D8 = pGlobals->m_flCurTime;
    if (nCount == 0)
    {
        pActor->m_flFirstDmgTime65D4 = pGlobals->m_flCurTime;
    }
    pActor->m_nDmgCount65DC = nCount + 1;
    AI_OnDamageTakenPost(pActor);
}

// @decomp va=0x140e89e70 symbol=CAI_GetFacingVector status=cleaned name=CAI_GetFacingVector subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* CAI_GetFacingVector(AI_ActorCommon* pActor, Vector* pOut)
{
    QAngle ang;
    pActor->GetFacingAngles(&ang);
    f32 flRad = (ang.y + pActor->m_flYawOffset5C98) * 0.01745329238474369f;
    pOut->z = 0.0f;
    AI_SinCos(flRad, &pOut->y, &pOut->x);
    return pOut;
}

// @decomp va=0x140efefc0 symbol=CAI_TestHull_Destroy status=cleaned name=CAI_TestHull_Destroy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_TestHull_Destroy()
{
    AI_ActorCommon* pHull = g_pAITestHullActor;
    if (!pHull)
        return;

    pHull->m_bTestHullActive6650 = 0;
    AI_CollisionPropObj* pCol = &pHull->m_CollisionProp328;
    AI_SetCollisionFlags(pCol, pCol->m_nSolidFlags | 4u);
    AI_SetCollisionBounds(&g_pAITestHullActor->m_CollisionProp328, &g_AITestHullMins, &g_AITestHullMaxs);
    AI_DestroyEntity(g_pAITestHullActor);
    g_pAITestHullActor = 0;
}

// @decomp va=0x140ec1100 symbol=CAI_InvalidateLastKnownPos status=cleaned name=CAI_InvalidateLastKnownPos subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_InvalidateLastKnownPos(AI_ActorCommon* pActor)
{
    pActor->m_afConditions5A38 |= 0x10u;
    pActor->m_bHasLastPos5FC0 = 0;
    volatile u32 nNan = 0x7FC00000u;
    f32 flNan = *(f32*)&nNan;
    pActor->m_vecLastPos5FC4.z = flNan;
    pActor->m_vecLastPos5FC4.y = flNan;
    pActor->m_vecLastPos5FC4.x = flNan;
    pActor->m_nLastPosFlag5FD0 = 0;
}

// @decomp va=0x140eb9cb0 symbol=CAI_StartScriptedSequence status=cleaned name=CAI_StartScriptedSequence subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_StartScriptedSequence(AI_ActorCommon* pActor, void* pTarget)
{
    if (!AI_IsInterruptable(pActor))
    {
        const char* pszSeq = AI_GetSequenceName(pActor, pActor->m_nSequenceFE0);
        AI_ScriptErrorFmt("AI %s - %s not interruptable, check IsInterruptable before playing scripted animation", AI_GetDebugEntityName(pActor), pszSeq);
        return;
    }
    AI_SetScheduleState(pActor, 0x1BA, -1, 0x1BA, 0x1BA);
    AI_StartSequenceTarget(pActor, pTarget);
    AI_OnAnimStarted(pActor);
}

// @decomp va=0x140e86a80 symbol=CAI_OnAlertSound status=cleaned name=CAI_OnAlertSound subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_OnAlertSound(AI_ActorCommon* pActor)
{
    if (!AI_CanEmitAlertSound(pActor))
        return false;

    s32 nVol = (s32)g_pAIAlertSoundCvar->m_flValue;
    Vector vecPos;
    Vector* pPos = pActor->GetAlertSoundPos(&vecPos);
    AI_EmitSoundEvent(16, pPos, nVol, 0.5f, pActor, 2, 0);
    return true;
}

// @decomp va=0x140f112e0 symbol=CAI_Navigator_ClearGoal status=cleaned name=CAI_Navigator_ClearGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Navigator_ClearGoal(AI_NavigatorObj* pNav)
{
    AI_NavigatorPreClear(pNav);
    AI_ActorOnClearGoal(pNav->m_pOuter);
    pNav->m_bFlag1C = 1;
    pNav->m_pOuter->m_bMoveFlag5E02 = 0;
    if (pNav->m_nGoalType18 == 5)
    {
        AI_NavigatorClearPath(pNav, 0);
    }
}

// @decomp va=0x140eba520 symbol=CAI_Actor_PrecacheWeapons status=cleaned name=CAI_Actor_PrecacheWeapons subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Actor_PrecacheWeapons(AI_ActorCommon* pActor)
{
    AI_BaseActorPrecache(pActor);
    pActor->m_nAttach178C = pActor->LookupAttachment("PROPGUN");
    pActor->m_nAttach1790 = pActor->LookupAttachment("PROPGUN_ALT");
    AI_ActorPostPrecache(pActor);
    if (!pActor->m_bPrecacheFlag63F0)
    {
        AI_ActorEnablePrecacheFlag(pActor, true);
    }
}

// @decomp va=0x140f11330 symbol=CAI_Navigator_StopPathing status=cleaned name=CAI_Navigator_StopPathing subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Navigator_StopPathing(AI_NavigatorObj* pNav)
{
    AI_NavigatorPreClear(pNav);
    pNav->m_bFlag1C = 1;
    pNav->m_bFlag1D = 1;
    pNav->m_pOuter->m_bMoveFlag5E02 = 0;
    if (pNav->m_nGoalType18 == 5)
    {
        AI_NavigatorClearPath(pNav, 0);
    }
    AI_NavigatorStopInternal(pNav);
}

// @decomp va=0x140e84640 symbol=CAI_SetMoveTolerance status=cleaned name=CAI_SetMoveTolerance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetMoveTolerance(AI_ActorCommon* pActor, void* pArg, f32 a, f32 b, f32 c)
{
    AI_MoveHelperSetTolerance(pActor->m_MoveHelper66D0, 1, pArg, g_AIZeroVec, a, b, c);
}

// ============================================================================
// AI Squirrel Script Entity & Property Bindings
// ============================================================================

// @decomp va=0x140f382f0 symbol=SQBind_AI_SetFlagB8C status=cleaned name=SQBind_AI_SetFlagB8C subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_SetFlagB8C(SQVMAI_Sensing* v)
{
    u8* pEnt;
    if (!sq_getentity_ai_s(v, (void**)&pEnt))
        return -1;
    pEnt[0xB8C] = (v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI_s(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140f3cac0 symbol=SQBind_AI_SetVecBool status=cleaned name=SQBind_AI_SetVecBool subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_SetVecBool(SQVMAI_Sensing* v)
{
    void* pEnt;
    if (!sq_getentity_ai_s(v, &pEnt))
        return -1;
    AI_SetVecBool(pEnt, &v->m_pStackBase[1].m_flVecX, v->m_pStackBase[2].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    SQ_ReportErrorAI_s(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// ============================================================================
// AI Assault Accessors, Navigation, Weapon & Sensing Helpers
// ============================================================================

// @decomp va=0x140ebe010 symbol=CAI_GetAssaultGoalRadius status=cleaned name=CAI_GetAssaultGoalRadius subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetAssaultGoalRadius(void* pActor)
{
    AI_AssaultFloatBlock* pBehav;
    if (!AI_GetAssaultBehavior(pActor, &pBehav))
    {
        AI_ScriptErrorFmt("AI %s does not support assault behavior\n", AI_GetDebugEntityName(pActor));
        return 0.0f;
    }
    return pBehav->m_flValA4;
}

// @decomp va=0x140ebe060 symbol=CAI_GetAssaultMoveTolerance status=cleaned name=CAI_GetAssaultMoveTolerance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetAssaultMoveTolerance(void* pActor)
{
    AI_AssaultFloatBlock* pBehav;
    if (!AI_GetAssaultBehavior(pActor, &pBehav))
    {
        AI_ScriptErrorFmt("AI %s does not support assault behavior\n", AI_GetDebugEntityName(pActor));
        return 0.0f;
    }
    return pBehav->m_flValA8;
}

// @decomp va=0x140ebe0b0 symbol=CAI_GetAssaultTimeout status=cleaned name=CAI_GetAssaultTimeout subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetAssaultTimeout(void* pActor)
{
    AI_AssaultFloatBlock* pBehav;
    if (!AI_GetAssaultBehavior(pActor, &pBehav))
    {
        AI_ScriptErrorFmt("AI %s does not support assault behavior\n", AI_GetDebugEntityName(pActor));
        return 0.0f;
    }
    return pBehav->m_flValAC;
}

// @decomp va=0x140ebe150 symbol=CAI_GetAssaultMinDist status=cleaned name=CAI_GetAssaultMinDist subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetAssaultMinDist(void* pActor)
{
    AI_AssaultFloatBlock* pBehav;
    if (!AI_GetAssaultBehavior(pActor, &pBehav))
    {
        AI_ScriptErrorFmt("AI %s does not support assault behavior\n", AI_GetDebugEntityName(pActor));
        return 0.0f;
    }
    return pBehav->m_flValA0;
}

// @decomp va=0x140e97ca0 symbol=CAI_SetScriptBehavior status=cleaned name=CAI_SetScriptBehavior subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetScriptBehavior(AI_ActorCommon* pActor, const char* pszName)
{
    const char* pszSym = AI_LookupSymbol(g_AISymbolTable, pszName);
    if (!pszSym || !*pszSym)
        pszSym = 0;
    pActor->m_pszBehaviorSym5B38 = pszSym;
    AI_ApplyScriptBehavior(pActor, pszName, true);
}

// @decomp va=0x140e970f0 symbol=CAI_TryChangeSchedule status=cleaned name=CAI_TryChangeSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_TryChangeSchedule(AI_ActorCommon* pActor, s32 nSched, s32 nParam1, s32 nParam2, void* pContext)
{
    s32 nOld = pActor->m_nScheduleD04;
    if (nOld == nSched)
        pActor->m_nScheduleD04 = 0;
    bool bOk = AI_ChangeScheduleInternal(pActor, nSched, nParam1, nParam2, pContext);
    if (!bOk)
        pActor->m_nScheduleD04 = nOld;
    return bOk;
}

// @decomp va=0x140eda750 symbol=CAI_GetSquadGoalIfUnassigned status=cleaned name=CAI_GetSquadGoalIfUnassigned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_GetSquadGoalIfUnassigned(AI_ActorCommon* pActor)
{
    s32 nGoal;
    if ((pActor->m_nFlags5BFC & 0x2000000u) && AI_QuerySquadGoal(pActor, &nGoal))
        return (pActor->m_pSquadSlot5F30 != 0) ? 0 : nGoal;
    return 0;
}

// @decomp va=0x140ed58e0 symbol=CAI_BeginMoveState status=cleaned name=CAI_BeginMoveState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BeginMoveState(AI_ActorCommon* pActor)
{
    pActor->m_nMoveState5B90 = 1;
    if (pActor->m_nNpcState5A6C > 1 && AI_CanResetMoveOverlay(pActor))
    {
        AI_ResetMoveOverlay(pActor->m_MoveOverlay5E20);
    }
}

// @decomp va=0x140ec1140 symbol=CAI_AssignScriptObj status=cleaned name=CAI_AssignScriptObj subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_AssignScriptObj(AI_ActorCommon* pActor, const SQObjectAI_S* pSrc)
{
    SQObjectAI_S* pDst = &pActor->m_ScriptObj5CC0;
    if (pDst->m_nType & 0x8000000u)
    {
        SQ_ReleaseObjRef((u8*)g_pAIScriptEnv->m_pVM08->m_pShared + 0x4050, pDst);
    }
    *pDst = *pSrc;
    if (pDst->m_nType & 0x8000000u)
    {
        u64 tmpA, tmpB;
        u32* pRef = SQ_AddObjRef((u8*)g_pAIScriptEnv->m_pVM08->m_pShared + 0x4050, pDst, &tmpA, &tmpB, 1);
        ++pRef[4];
    }
}

// @decomp va=0x140efe660 symbol=CAI_Hint_OnSpawn status=cleaned name=CAI_Hint_OnSpawn subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Hint_OnSpawn(AI_HintEnt* pHint)
{
    AI_BaseHintSpawn(pHint);
    AI_HintRegister(pHint);
    void* pMgr = g_pAIHintManager;
    if (pMgr && pHint->m_nHintNodeB94 != 0)
    {
        AI_HintAddToManager(pHint, pMgr);
    }
}

// @decomp va=0x140ede760 symbol=CAI_DispatchBehaviorEvent status=cleaned name=CAI_DispatchBehaviorEvent subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_DispatchBehaviorEvent(AI_ActorCommon* pActor, s32 a, void* b, void* c, void* d)
{
    for (s32 i = 0; i < pActor->m_nBehaviorCount5A28; ++i)
    {
        bool bHandled = pActor->m_ppBehaviors5A10[i]->OnBehaviorEvent(a, b, c, d);
        if (bHandled)
            return bHandled;
    }
    return false;
}

// ============================================================================
// Wave 4 Batch 2: AI behavior, sensing, hull, schedule, and weapon routines
// ============================================================================

struct AI_FollowBehaviorBlock
{
    u8 m_Pad00[0x08];
    u8* m_pOuter08;               // +0x08
    u8 m_Pad10[0x40];
    u32 m_hTarget50;              // +0x50
    u32 m_nPad54;
    s32 m_nGoalPos58;             // +0x58
    s32 m_nGoalPos5C;             // +0x5C
    s32 m_nGoalPos60;             // +0x60
    u8 m_Pad64[0x34];
    SQObjectAI_S* m_pScriptObj98; // +0x98
    u8 m_PadA0[0x20];
    u8 m_SubObjC0[0x6C];          // +0xC0
    f32 m_flMaxDist12C;           // +0x12C
    f32 m_flMinDist130;           // +0x130
    f32 m_flSpeed134;             // +0x134
};
static_assert(offsetof(AI_FollowBehaviorBlock, m_flSpeed134) == 0x134, "m_flSpeed134");

struct AI_AssaultPosBlock
{
    u8 m_Pad00[0x60];
    Vector m_vecGoal60;           // +0x60
    u8 m_Pad6C[0x44];
    u8 m_bFlagB0;                 // +0xB0
};

struct AI_MoveProbeVec
{
    s32* m_pData00;               // +0x00
    s64 m_nCap08;                 // +0x08
    u64 m_nPad10;                 // +0x10
    s32 m_nCount18;               // +0x18
};

struct AI_MoveProbeMaskObj
{
    u8 m_Pad00[0x3C];
    s32 m_nTag3C;                 // +0x3C
    AI_MoveProbeVec m_Vec40;      // +0x40
};
static_assert(offsetof(AI_MoveProbeMaskObj, m_Vec40) == 0x40, "m_Vec40");

struct AI_BehaviorDispatchVTable
{
    virtual void B00() = 0; virtual void B01() = 0; virtual void B02() = 0; virtual void B03() = 0;
    virtual void B04() = 0; virtual void B05() = 0; virtual void B06() = 0; virtual void B07() = 0;
    virtual void B08() = 0; virtual void B09() = 0; virtual void B0A() = 0; virtual void B0B() = 0;
    virtual void B0C() = 0; virtual void B0D() = 0;
    virtual f32 GetSpeed70() = 0;                           // +0x70
    virtual f32 GetSpeed78() = 0;                           // +0x78
    virtual void B10() = 0; virtual void B11() = 0; virtual void B12() = 0; virtual void B13() = 0;
    virtual void B14() = 0; virtual void B15() = 0; virtual void B16() = 0; virtual void B17() = 0;
    virtual void B18() = 0; virtual void B19() = 0; virtual void B1A() = 0; virtual void B1B() = 0;
    virtual void B1C() = 0; virtual void B1D() = 0; virtual void B1E() = 0; virtual void B1F() = 0;
    virtual void B20() = 0; virtual void B21() = 0;
    virtual void OnEvent110(void* pArg) = 0;                // +0x110
    virtual void OnEvent118(void* pArg) = 0;                // +0x118

    u8 m_Pad08[0x30];
    u8 m_bChain38;                // +0x38
};

struct AI_WeaponEntityVTable
{
    virtual void W00() = 0; virtual void W01() = 0; virtual void W02() = 0; virtual void W03() = 0;
    virtual void W04() = 0; virtual void W05() = 0; virtual void W06() = 0; virtual void W07() = 0;
    virtual void W08() = 0; virtual void W09() = 0; virtual void W0A() = 0; virtual void W0B() = 0;
    virtual void W0C() = 0; virtual void W0D() = 0; virtual void W0E() = 0; virtual void W0F() = 0;
    virtual void W10() = 0; virtual void W11() = 0; virtual void W12() = 0; virtual void W13() = 0;
    virtual void W14() = 0; virtual void W15() = 0; virtual void W16() = 0; virtual void W17() = 0;
    virtual void W18() = 0; virtual void W19() = 0; virtual void W1A() = 0; virtual void W1B() = 0;
    virtual void W1C() = 0; virtual void W1D() = 0; virtual void W1E() = 0; virtual void W1F() = 0;
    virtual void W20() = 0; virtual void W21() = 0; virtual void W22() = 0; virtual void W23() = 0;
    virtual void W24() = 0; virtual void W25() = 0; virtual void W26() = 0; virtual void W27() = 0;
    virtual void W28() = 0; virtual void W29() = 0; virtual void W2A() = 0; virtual void W2B() = 0;
    virtual void W2C() = 0; virtual void W2D() = 0; virtual void W2E() = 0; virtual void W2F() = 0;
    virtual void W30() = 0; virtual void W31() = 0; virtual void W32() = 0; virtual void W33() = 0;
    virtual void W34() = 0; virtual void W35() = 0; virtual void W36() = 0; virtual void W37() = 0;
    virtual void W38() = 0; virtual void W39() = 0; virtual void W3A() = 0; virtual void W3B() = 0;
    virtual void W3C() = 0; virtual void W3D() = 0; virtual void W3E() = 0; virtual void W3F() = 0;
    virtual void W40() = 0; virtual void W41() = 0; virtual void W42() = 0; virtual void W43() = 0;
    virtual void W44() = 0; virtual void W45() = 0; virtual void W46() = 0; virtual void W47() = 0;
    virtual void W48() = 0; virtual void W49() = 0;
    virtual u8* AsWeapon250() = 0;                          // +0x250
    virtual void W4B() = 0; virtual void W4C() = 0; virtual void W4D() = 0; virtual void W4E() = 0;
    virtual void W4F() = 0; virtual void W50() = 0; virtual void W51() = 0; virtual void W52() = 0;
    virtual void W53() = 0; virtual void W54() = 0; virtual void W55() = 0; virtual void W56() = 0;
    virtual void W57() = 0; virtual void W58() = 0; virtual void W59() = 0; virtual void W5A() = 0;
    virtual void W5B() = 0; virtual void W5C() = 0; virtual void W5D() = 0;
    virtual bool IsEnemyCombatant2F0() = 0;                 // +0x2F0
};

struct AI_ActorRangeVTable
{
    virtual void R00() = 0; virtual void R01() = 0; virtual void R02() = 0; virtual void R03() = 0;
    virtual void R04() = 0; virtual void R05() = 0; virtual void R06() = 0; virtual void R07() = 0;
    virtual void R08() = 0; virtual void R09() = 0; virtual void R0A() = 0; virtual void R0B() = 0;
    virtual void R0C() = 0; virtual void R0D() = 0; virtual void R0E() = 0; virtual void R0F() = 0;
    virtual void R10() = 0; virtual void R11() = 0; virtual void R12() = 0; virtual void R13() = 0;
    virtual void R14() = 0; virtual void R15() = 0; virtual void R16() = 0; virtual void R17() = 0;
    virtual void R18() = 0; virtual void R19() = 0; virtual void R1A() = 0; virtual void R1B() = 0;
    virtual void R1C() = 0; virtual void R1D() = 0; virtual void R1E() = 0; virtual void R1F() = 0;
    virtual void R20() = 0; virtual void R21() = 0; virtual void R22() = 0; virtual void R23() = 0;
    virtual void R24() = 0; virtual void R25() = 0; virtual void R26() = 0; virtual void R27() = 0;
    virtual void R28() = 0; virtual void R29() = 0; virtual void R2A() = 0; virtual void R2B() = 0;
    virtual void R2C() = 0; virtual void R2D() = 0; virtual void R2E() = 0; virtual void R2F() = 0;
    virtual void R30() = 0; virtual void R31() = 0; virtual void R32() = 0; virtual void R33() = 0;
    virtual void R34() = 0; virtual void R35() = 0; virtual void R36() = 0; virtual void R37() = 0;
    virtual void R38() = 0; virtual void R39() = 0; virtual void R3A() = 0; virtual void R3B() = 0;
    virtual void R3C() = 0; virtual void R3D() = 0; virtual void R3E() = 0; virtual void R3F() = 0;
    virtual void R40() = 0; virtual void R41() = 0; virtual void R42() = 0; virtual void R43() = 0;
    virtual void R44() = 0; virtual void R45() = 0; virtual void R46() = 0; virtual void R47() = 0;
    virtual void R48() = 0; virtual void R49() = 0; virtual void R4A() = 0; virtual void R4B() = 0;
    virtual void R4C() = 0; virtual void R4D() = 0; virtual void R4E() = 0; virtual void R4F() = 0;
    virtual void R50() = 0; virtual void R51() = 0; virtual void R52() = 0; virtual void R53() = 0;
    virtual void R54() = 0; virtual void R55() = 0; virtual void R56() = 0; virtual void R57() = 0;
    virtual void R58() = 0; virtual void R59() = 0; virtual void R5A() = 0; virtual void R5B() = 0;
    virtual void R5C() = 0; virtual void R5D() = 0; virtual void R5E() = 0; virtual void R5F() = 0;
    virtual void R60() = 0; virtual void R61() = 0; virtual void R62() = 0; virtual void R63() = 0;
    virtual void R64() = 0; virtual void R65() = 0; virtual void R66() = 0; virtual void R67() = 0;
    virtual void R68() = 0; virtual void R69() = 0; virtual void R6A() = 0; virtual void R6B() = 0;
    virtual void R6C() = 0; virtual void R6D() = 0; virtual void R6E() = 0; virtual void R6F() = 0;
    virtual void R70() = 0; virtual void R71() = 0; virtual void R72() = 0; virtual void R73() = 0;
    virtual void R74() = 0; virtual void R75() = 0; virtual void R76() = 0; virtual void R77() = 0;
    virtual void R78() = 0; virtual void R79() = 0; virtual void R7A() = 0; virtual void R7B() = 0;
    virtual void R7C() = 0; virtual void R7D() = 0;
    virtual void* GetActiveWeapon3F0() = 0;                 // +0x3F0 (slot 126)
    virtual AI_WeaponEntityVTable* GetEnemy3F8() = 0;       // +0x3F8 (slot 127)
};

struct AI_ActorBehaviorListVTable
{
    virtual void L00() = 0; virtual void L01() = 0; virtual void L02() = 0; virtual void L03() = 0;
    virtual void L04() = 0; virtual void L05() = 0; virtual void L06() = 0; virtual void L07() = 0;
    virtual void L08() = 0; virtual void L09() = 0; virtual void L0A() = 0; virtual void L0B() = 0;
    virtual void L0C() = 0; virtual void L0D() = 0; virtual void L0E() = 0; virtual void L0F() = 0;
    virtual void L10() = 0; virtual void L11() = 0; virtual void L12() = 0; virtual void L13() = 0;
    virtual void L14() = 0; virtual void L15() = 0; virtual void L16() = 0; virtual void L17() = 0;
    virtual void L18() = 0; virtual void L19() = 0; virtual void L1A() = 0; virtual void L1B() = 0;
    virtual void L1C() = 0; virtual void L1D() = 0; virtual void L1E() = 0; virtual void L1F() = 0;
    virtual void L20() = 0; virtual void L21() = 0; virtual void L22() = 0; virtual void L23() = 0;
    virtual void L24() = 0; virtual void L25() = 0; virtual void L26() = 0; virtual void L27() = 0;
    virtual void L28() = 0; virtual void L29() = 0; virtual void L2A() = 0; virtual void L2B() = 0;
    virtual void L2C() = 0; virtual void L2D() = 0; virtual void L2E() = 0; virtual void L2F() = 0;
    virtual void L30() = 0; virtual void L31() = 0; virtual void L32() = 0; virtual void L33() = 0;
    virtual void L34() = 0; virtual void L35() = 0; virtual void L36() = 0; virtual void L37() = 0;
    virtual void L38() = 0; virtual void L39() = 0; virtual void L3A() = 0; virtual void L3B() = 0;
    virtual void L3C() = 0; virtual void L3D() = 0; virtual void L3E() = 0; virtual void L3F() = 0;
    virtual void L40() = 0; virtual void L41() = 0; virtual void L42() = 0; virtual void L43() = 0;
    virtual void L44() = 0; virtual void L45() = 0; virtual void L46() = 0; virtual void L47() = 0;
    virtual void L48() = 0; virtual void L49() = 0; virtual void L4A() = 0; virtual void L4B() = 0;
    virtual void L4C() = 0; virtual void L4D() = 0; virtual void L4E() = 0; virtual void L4F() = 0;
    virtual void L50() = 0; virtual void L51() = 0; virtual void L52() = 0; virtual void L53() = 0;
    virtual void L54() = 0; virtual void L55() = 0; virtual void L56() = 0; virtual void L57() = 0;
    virtual void L58() = 0; virtual void L59() = 0; virtual void L5A() = 0; virtual void L5B() = 0;
    virtual void L5C() = 0; virtual void L5D() = 0; virtual void L5E() = 0; virtual void L5F() = 0;
    virtual void L60() = 0; virtual void L61() = 0; virtual void L62() = 0; virtual void L63() = 0;
    virtual void L64() = 0; virtual void L65() = 0; virtual void L66() = 0; virtual void L67() = 0;
    virtual void L68() = 0; virtual void L69() = 0; virtual void L6A() = 0; virtual void L6B() = 0;
    virtual void L6C() = 0; virtual void L6D() = 0; virtual void L6E() = 0; virtual void L6F() = 0;
    virtual void L70() = 0; virtual void L71() = 0; virtual void L72() = 0; virtual void L73() = 0;
    virtual void L74() = 0; virtual void L75() = 0; virtual void L76() = 0; virtual void L77() = 0;
    virtual void L78() = 0; virtual void L79() = 0; virtual void L7A() = 0; virtual void L7B() = 0;
    virtual void L7C() = 0; virtual void L7D() = 0; virtual void L7E() = 0; virtual void L7F() = 0;
    virtual void L80() = 0; virtual void L81() = 0; virtual void L82() = 0; virtual void L83() = 0;
    virtual void L84() = 0; virtual void L85() = 0; virtual void L86() = 0; virtual void L87() = 0;
    virtual void L88() = 0; virtual void L89() = 0; virtual void L8A() = 0; virtual void L8B() = 0;
    virtual void L8C() = 0; virtual void L8D() = 0; virtual void L8E() = 0; virtual void L8F() = 0;
    virtual void L90() = 0; virtual void L91() = 0; virtual void L92() = 0; virtual void L93() = 0;
    virtual void L94() = 0; virtual void L95() = 0; virtual void L96() = 0; virtual void L97() = 0;
    virtual void L98() = 0; virtual void L99() = 0; virtual void L9A() = 0; virtual void L9B() = 0;
    virtual void L9C() = 0; virtual void L9D() = 0; virtual void L9E() = 0; virtual void L9F() = 0;
    virtual void LA0() = 0; virtual void LA1() = 0; virtual void LA2() = 0; virtual void LA3() = 0;
    virtual void LA4() = 0; virtual void LA5() = 0; virtual void LA6() = 0; virtual void LA7() = 0;
    virtual void LA8() = 0; virtual void LA9() = 0; virtual void LAA() = 0; virtual void LAB() = 0;
    virtual void LAC() = 0; virtual void LAD() = 0; virtual void LAE() = 0; virtual void LAF() = 0;
    virtual void LB0() = 0; virtual void LB1() = 0; virtual void LB2() = 0; virtual void LB3() = 0;
    virtual void LB4() = 0; virtual void LB5() = 0; virtual void LB6() = 0; virtual void LB7() = 0;
    virtual void LB8() = 0; virtual void LB9() = 0; virtual void LBA() = 0; virtual void LBB() = 0;
    virtual void LBC() = 0; virtual void LBD() = 0; virtual void LBE() = 0; virtual void LBF() = 0;
    virtual void LC0() = 0; virtual void LC1() = 0; virtual void LC2() = 0; virtual void LC3() = 0;
    virtual void LC4() = 0; virtual void LC5() = 0; virtual void LC6() = 0; virtual void LC7() = 0;
    virtual void LC8() = 0; virtual void LC9() = 0; virtual void LCA() = 0; virtual void LCB() = 0;
    virtual void LCC() = 0; virtual void LCD() = 0; virtual void LCE() = 0; virtual void LCF() = 0;
    virtual void LD0() = 0; virtual void LD1() = 0; virtual void LD2() = 0; virtual void LD3() = 0;
    virtual void LD4() = 0; virtual void LD5() = 0; virtual void LD6() = 0; virtual void LD7() = 0;
    virtual void LD8() = 0; virtual void LD9() = 0; virtual void LDA() = 0; virtual void LDB() = 0;
    virtual void LDC() = 0; virtual void LDD() = 0; virtual void LDE() = 0; virtual void LDF() = 0;
    virtual void LE0() = 0; virtual void LE1() = 0; virtual void LE2() = 0; virtual void LE3() = 0;
    virtual void LE4() = 0; virtual void LE5() = 0; virtual void LE6() = 0; virtual void LE7() = 0;
    virtual void LE8() = 0; virtual void LE9() = 0; virtual void LEA() = 0; virtual void LEB() = 0;
    virtual void LEC() = 0; virtual void LED() = 0; virtual void LEE() = 0; virtual void LEF() = 0;
    virtual void LF0() = 0; virtual void LF1() = 0; virtual void LF2() = 0; virtual void LF3() = 0;
    virtual void LF4() = 0; virtual void LF5() = 0; virtual void LF6() = 0; virtual void LF7() = 0;
    virtual void LF8() = 0; virtual void LF9() = 0; virtual void LFA() = 0; virtual void LFB() = 0;
    virtual void LFC() = 0; virtual void LFD() = 0; virtual void LFE() = 0; virtual void LFF() = 0;
    virtual void L100() = 0; virtual void L101() = 0; virtual void L102() = 0; virtual void L103() = 0;
    virtual void L104() = 0; virtual void L105() = 0; virtual void L106() = 0; virtual void L107() = 0;
    virtual void L108() = 0; virtual void L109() = 0; virtual void L10A() = 0; virtual void L10B() = 0;
    virtual void L10C() = 0; virtual void L10D() = 0; virtual void L10E() = 0; virtual void L10F() = 0;
    virtual void L110() = 0; virtual void L111() = 0; virtual void L112() = 0; virtual void L113() = 0;
    virtual void L114() = 0; virtual void L115() = 0; virtual void L116() = 0; virtual void L117() = 0;
    virtual void L118() = 0; virtual void L119() = 0; virtual void L11A() = 0; virtual void L11B() = 0;
    virtual void L11C() = 0; virtual void L11D() = 0; virtual void L11E() = 0; virtual void L11F() = 0;
    virtual void L120() = 0; virtual void L121() = 0; virtual void L122() = 0; virtual void L123() = 0;
    virtual void L124() = 0; virtual void L125() = 0; virtual void L126() = 0; virtual void L127() = 0;
    virtual void L128() = 0; virtual void L129() = 0; virtual void L12A() = 0; virtual void L12B() = 0;
    virtual void L12C() = 0; virtual void L12D() = 0; virtual void L12E() = 0; virtual void L12F() = 0;
    virtual void L130() = 0; virtual void L131() = 0; virtual void L132() = 0; virtual void L133() = 0;
    virtual void L134() = 0; virtual void L135() = 0; virtual void L136() = 0; virtual void L137() = 0;
    virtual void L138() = 0; virtual void L139() = 0; virtual void L13A() = 0; virtual void L13B() = 0;
    virtual void L13C() = 0; virtual void L13D() = 0; virtual void L13E() = 0; virtual void L13F() = 0;
    virtual void L140() = 0; virtual void L141() = 0; virtual void L142() = 0; virtual void L143() = 0;
    virtual void L144() = 0; virtual void L145() = 0; virtual void L146() = 0; virtual void L147() = 0;
    virtual void L148() = 0; virtual void L149() = 0; virtual void L14A() = 0; virtual void L14B() = 0;
    virtual void L14C() = 0; virtual void L14D() = 0; virtual void L14E() = 0; virtual void L14F() = 0;
    virtual void L150() = 0; virtual void L151() = 0; virtual void L152() = 0; virtual void L153() = 0;
    virtual void L154() = 0; virtual void L155() = 0; virtual void L156() = 0; virtual void L157() = 0;
    virtual void L158() = 0; virtual void L159() = 0; virtual void L15A() = 0; virtual void L15B() = 0;
    virtual void L15C() = 0; virtual void L15D() = 0; virtual void L15E() = 0; virtual void L15F() = 0;
    virtual void L160() = 0; virtual void L161() = 0; virtual void L162() = 0; virtual void L163() = 0;
    virtual void L164() = 0; virtual void L165() = 0; virtual void L166() = 0; virtual void L167() = 0;
    virtual void L168() = 0; virtual void L169() = 0; virtual void L16A() = 0; virtual void L16B() = 0;
    virtual void L16C() = 0; virtual void L16D() = 0; virtual void L16E() = 0; virtual void L16F() = 0;
    virtual void L170() = 0; virtual void L171() = 0; virtual void L172() = 0; virtual void L173() = 0;
    virtual void L174() = 0; virtual void L175() = 0; virtual void L176() = 0; virtual void L177() = 0;
    virtual void L178() = 0; virtual void L179() = 0; virtual void L17A() = 0; virtual void L17B() = 0;
    virtual void L17C() = 0; virtual void L17D() = 0; virtual void L17E() = 0; virtual void L17F() = 0;
    virtual void L180() = 0; virtual void L181() = 0; virtual void L182() = 0; virtual void L183() = 0;
    virtual void L184() = 0; virtual void L185() = 0; virtual void L186() = 0; virtual void L187() = 0;
    virtual void L188() = 0; virtual void L189() = 0; virtual void L18A() = 0; virtual void L18B() = 0;
    virtual void L18C() = 0; virtual void L18D() = 0; virtual void L18E() = 0; virtual void L18F() = 0;
    virtual void L190() = 0; virtual void L191() = 0; virtual void L192() = 0; virtual void L193() = 0;
    virtual void L194() = 0; virtual void L195() = 0; virtual void L196() = 0; virtual void L197() = 0;
    virtual void L198() = 0; virtual void L199() = 0; virtual void L19A() = 0; virtual void L19B() = 0;
    virtual void L19C() = 0; virtual void L19D() = 0; virtual void L19E() = 0;
    virtual void** GetBehaviorsCF8() = 0;                   // +0xCF8
    virtual s32 GetBehaviorCountD00() = 0;                  // +0xD00
};

struct AI_GlobalEdictMgr
{
    u8 m_Pad00[0x78];
    u8* m_pEdictBits78;           // +0x78
};

struct AI_SquadPreloadVTable
{
    virtual void P00() = 0; virtual void P01() = 0; virtual void P02() = 0; virtual void P03() = 0;
    virtual void P04() = 0; virtual void P05() = 0; virtual void P06() = 0; virtual void P07() = 0;
    virtual void PreloadModel40(u8 bFlag, const char* pszModel, s32 nNeg1, u64 nZero) = 0; // +0x40
};

struct AI_ActivityLookupPair
{
    void* m_pData00;              // +0x00
    s32 m_nAct08;                 // +0x08
};

struct AI_ScheduleHolder
{
    s32 m_nSchedId00;             // +0x00
};

struct AI_TargetPairObj
{
    u8 m_Pad00[0x14];
    u32 m_hEnt14;                 // +0x14
    u32 m_hEnt18;                 // +0x18
};

struct AI_FollowTargetBlock
{
    u8 m_Pad00[0x554];
    s32 m_nPos554;                // +0x554
    s32 m_nPos558;                // +0x558
    s32 m_nPos55C;                // +0x55C
};

struct AI_FollowParamsOut
{
    u8 m_Pad00[0x18];
    s32 m_nX18;                   // +0x18
    s32 m_nY1C;                   // +0x1C
    s32 m_nZ20;                   // +0x20
    s32 m_nSpeed24;               // +0x24
};

struct AI_TraceFilterTmp
{
    u8 m_Data[0x80];
};

struct AI_BitFlags230
{
    u32 m_nLow : 11;
    u32 m_bDirtyOrigin : 1;
    u32 m_nHigh : 20;
};

struct AI_ErrBuf272
{
    u8 m_Pad00[9];
    char m_szMsg[263];
};

struct AI_CombatCopyBlock
{
    s32 f00; s32 f04; s32 f08; s32 f0C; s32 f10;
    s32 f14; s32 f18; s32 f1C; s32 f20;
    u16 f24; u8 f26; u8 f27;
};

struct AI_ScriptCtxHolder
{
    u8 m_Pad00[0x08];
    void* m_pVM08;
};

extern "C"
{
    extern bool AI_GetFollowBehavior(void* pActor, AI_FollowBehaviorBlock** ppOut);
    extern u8 AI_HullMapFind(void* pMap, void** ppKey);
    extern void AI_VecReserve(AI_MoveProbeVec* pVec, s32 nCap);
    extern void AI_VecGrow(AI_MoveProbeVec* pVec, s64 nDelta);
    extern void AI_DefaultEvent110(void* pActor, void* pArg);
    extern void AI_DefaultEvent118(void* pActor, void* pArg);
    extern AI_GlobalEdictMgr* g_pAIEdictMgr;
    extern const char* g_pszAIScheduleNames[1];
    extern void AI_SetModelByName(void* pActor, const char* pszModel);
    extern void AI_SetHullType(void* pActor, s32 nHull);
    extern void AI_SetSolidType(void* pCol, s32 nType);
    extern void AI_SetMoveType(void* pActor, s32 nType, s32 nZero);
    extern void AI_AddEffects(void* pActor, s32 nFlag);
    extern void AI_TraceFilterInit(AI_TraceFilterTmp* pFilter);
    extern void* g_pAIDefaultTraceTarget;
    extern void* AI_TraceSetup(void* pActor, s32 nMask, void* pTarget, void* pArg4, void* pArg5, AI_TraceFilterTmp* pFilter);
    extern s32 AI_TraceFinish(void* pRes, AI_TraceFilterTmp* pFilter, void* pArg3, void* pArg4);
    extern s32 AI_GetWeaponSlot(void* pActor, void* pWeaponData);
    extern void AI_AttachWeaponSlot(void* pActor, void* pInv, u8 nSlot, void* pWeapon, u8 bFlag);
    extern void AI_EquipWeapon(void* pActor, void* pWeapon);
    extern void AI_ComputeAbsOrigin(void* pEnt);
    extern void AI_UpdateEnemyMemory(void* pActor, void* pEnemy, Vector* pOrigin, s32 nPriority, void* pZero);
    extern void AI_FreeSized(void* pMem, u64 nSize);
    extern void AI_DestroySubObjC0(void* pSub);
    extern void AI_DestroyBehaviorBase(void* pThis);
    extern void* g_pAIFollowVTable0;
    extern void* g_pAIFollowVTable1;
    extern s32 AI_SelectDefaultActivity(void* pActor);
    extern void** g_ppAIBehaviorSelTable;
    extern void AI_ResolveActivitySelector(void* pActor, AI_ActivityLookupPair* pOut, void* pSel);
    extern void AI_NavigatorClearGoal(void* pNav);
    extern void AI_NavigatorResetState(void* pNav);
    extern s32 AI_SelectIdleCondition(void* pActor, s32 nCond, s32 nZero);
    extern void AI_ActorOnNavigatorStop(void* pActor, void* pArg);
    extern s32 AI_BaseBehaviorDrawDebug(void* pBehav);
    extern void* AI_DynamicCast(void* pSrc, u32 nOff, void* pSrcType, void* pDstType, u32 bRef);
    extern u8 g_AIBaseBehaviorRTTI[8];
    extern u8 g_AIFollowBehaviorRTTI[8];
    extern void AI_RegisterSquadName(void* pTable, const char* pszName);
    extern u8 g_AISquadNameTable[8];
    extern s32 AI_LookupSettingsIndex(const char* pszClass);
    extern AI_SquadPreloadVTable* g_pAISquadPreload;
    extern void* AI_CreateInventoryWeapon(void* pActor, void* pInv, u8 nSlot, const char* pszName, u8 bA, u8 bB, u8 bC, s32 nZero);
    extern void AI_SetWeaponOwner(void* pWeapon, void* pActor);
    extern void AI_SetWeaponSlotInternal(void* pActor, void* pArg2, s32 nSlot);
    extern void AI_ScriptErrorStr(const char* pszFmt, const char* pszArg);
    extern void AI_ScriptErrorMsg(const char* pszMsg);
    extern AI_ErrBuf272* AI_FormatErrBuf(AI_ErrBuf272* pBuf, const char* pszFmt, ...);
    extern void AI_RaiseScriptError(void* pVM, const char* pszMsg);
    extern void* g_pAIScriptVM;
    extern void AI_BaseNPC_SpawnInternal(void* pActor);
    extern bool AI_GetAssaultPosBehavior(void* pActor, AI_AssaultPosBlock** ppOut);
    extern AI_CombatCopyBlock* AI_GetNextCombatCopy(void* pActor);
}

struct AI_ActorActVTable
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0;
    virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0;
    virtual void VCC() = 0; virtual void VCD() = 0; virtual void VCE() = 0; virtual void VCF() = 0;
    virtual void VD0() = 0; virtual void VD1() = 0; virtual void VD2() = 0; virtual void VD3() = 0;
    virtual void VD4() = 0; virtual void VD5() = 0; virtual void VD6() = 0; virtual void VD7() = 0;
    virtual void VD8() = 0; virtual void VD9() = 0; virtual void VDA() = 0; virtual void VDB() = 0;
    virtual void VDC() = 0; virtual void VDD() = 0; virtual void VDE() = 0; virtual void VDF() = 0;
    virtual void VE0() = 0; virtual void VE1() = 0; virtual void VE2() = 0; virtual void VE3() = 0;
    virtual void VE4() = 0; virtual void VE5() = 0; virtual void VE6() = 0; virtual void VE7() = 0;
    virtual void VE8() = 0; virtual void VE9() = 0; virtual void VEA() = 0; virtual void VEB() = 0;
    virtual void VEC() = 0; virtual void VED() = 0; virtual void VEE() = 0; virtual void VEF() = 0;
    virtual void VF0() = 0; virtual void VF1() = 0; virtual void VF2() = 0; virtual void VF3() = 0;
    virtual void VF4() = 0; virtual void VF5() = 0; virtual void VF6() = 0; virtual void VF7() = 0;
    virtual void VF8() = 0; virtual void VF9() = 0; virtual void VFA() = 0; virtual void VFB() = 0;
    virtual void VFC() = 0; virtual void VFD() = 0; virtual void VFE() = 0; virtual void VFF() = 0;
    virtual void V100() = 0; virtual void V101() = 0; virtual void V102() = 0; virtual void V103() = 0;
    virtual void V104() = 0; virtual void V105() = 0; virtual void V106() = 0; virtual void V107() = 0;
    virtual void V108() = 0; virtual void V109() = 0; virtual void V10A() = 0; virtual void V10B() = 0;
    virtual void V10C() = 0; virtual void V10D() = 0; virtual void V10E() = 0; virtual void V10F() = 0;
    virtual void V110() = 0; virtual void V111() = 0; virtual void V112() = 0; virtual void V113() = 0;
    virtual void V114() = 0; virtual void V115() = 0; virtual void V116() = 0; virtual void V117() = 0;
    virtual void V118() = 0; virtual void V119() = 0; virtual void V11A() = 0; virtual void V11B() = 0;
    virtual void V11C() = 0; virtual void V11D() = 0; virtual void V11E() = 0; virtual void V11F() = 0;
    virtual void V120() = 0; virtual void V121() = 0; virtual void V122() = 0; virtual void V123() = 0;
    virtual void V124() = 0; virtual void V125() = 0; virtual void V126() = 0; virtual void V127() = 0;
    virtual void V128() = 0; virtual void V129() = 0; virtual void V12A() = 0; virtual void V12B() = 0;
    virtual void V12C() = 0; virtual void V12D() = 0; virtual void V12E() = 0; virtual void V12F() = 0;
    virtual void V130() = 0; virtual void V131() = 0; virtual void V132() = 0; virtual void V133() = 0;
    virtual void V134() = 0; virtual void V135() = 0; virtual void V136() = 0; virtual void V137() = 0;
    virtual void V138() = 0; virtual void V139() = 0; virtual void V13A() = 0; virtual void V13B() = 0;
    virtual void V13C() = 0; virtual void V13D() = 0; virtual void V13E() = 0; virtual void V13F() = 0;
    virtual void V140() = 0; virtual void V141() = 0; virtual void V142() = 0; virtual void V143() = 0;
    virtual void V144() = 0; virtual void V145() = 0; virtual void V146() = 0; virtual void V147() = 0;
    virtual void V148() = 0; virtual void V149() = 0; virtual void V14A() = 0; virtual void V14B() = 0;
    virtual void V14C() = 0; virtual void V14D() = 0; virtual void V14E() = 0; virtual void V14F() = 0;
    virtual void V150() = 0; virtual void V151() = 0; virtual void V152() = 0; virtual void V153() = 0;
    virtual void V154() = 0; virtual void V155() = 0; virtual void V156() = 0; virtual void V157() = 0;
    virtual void V158() = 0; virtual void V159() = 0; virtual void V15A() = 0; virtual void V15B() = 0;
    virtual void V15C() = 0; virtual void V15D() = 0; virtual void V15E() = 0; virtual void V15F() = 0;
    virtual void V160() = 0; virtual void V161() = 0; virtual void V162() = 0; virtual void V163() = 0;
    virtual void V164() = 0; virtual void V165() = 0; virtual void V166() = 0; virtual void V167() = 0;
    virtual void V168() = 0; virtual void V169() = 0; virtual void V16A() = 0; virtual void V16B() = 0;
    virtual void V16C() = 0; virtual void V16D() = 0; virtual void V16E() = 0; virtual void V16F() = 0;
    virtual void V170() = 0; virtual void V171() = 0; virtual void V172() = 0; virtual void V173() = 0;
    virtual void V174() = 0; virtual void V175() = 0; virtual void V176() = 0; virtual void V177() = 0;
    virtual void V178() = 0; virtual void V179() = 0; virtual void V17A() = 0; virtual void V17B() = 0;
    virtual void V17C() = 0; virtual void V17D() = 0; virtual void V17E() = 0; virtual void V17F() = 0;
    virtual void V180() = 0; virtual void V181() = 0; virtual void V182() = 0; virtual void V183() = 0;
    virtual void V184() = 0; virtual void V185() = 0; virtual void V186() = 0; virtual void V187() = 0;
    virtual void V188() = 0; virtual void V189() = 0; virtual void V18A() = 0; virtual void V18B() = 0;
    virtual void V18C() = 0; virtual void V18D() = 0; virtual void V18E() = 0; virtual void V18F() = 0;
    virtual s32 TranslateActivityC80(s32 nAct) = 0; // +0xC80
};

// @decomp va=0x140ea47b0 symbol=CAI_BaseNPC_GetWeaponRange2C status=cleaned name=CAI_BaseNPC_GetWeaponRange2C subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_BaseNPC_GetWeaponRange2C(AI_ActorRangeVTable* pActor)
{
    AI_HullTableObj* pTable = *(AI_HullTableObj**)((u8*)pActor + 0x5CD0);
    void* pKey = pActor->GetActiveWeapon3F0();
    if (!pKey)
        return 0.0f;
    void* pLookup = (pKey == (void*)1) ? 0 : pKey;
    u8 nIdx = AI_HullMapFind(pTable->m_Map18, &pLookup);
    if (nIdx == 0xFFu)
    {
        pLookup = 0;
        nIdx = AI_HullMapFind(pTable->m_Map18, &pLookup);
        if (nIdx == 0xFFu)
            return -3.4028234663852886e+38f;
    }
    u8* pData = pTable->m_pEntries20[nIdx].m_pData10;
    if (pData)
        return *(f32*)(pData + 0x2C);
    return -3.4028234663852886e+38f;
}

// @decomp va=0x140ea4860 symbol=CAI_BaseNPC_GetWeaponRange28 status=cleaned name=CAI_BaseNPC_GetWeaponRange28 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_BaseNPC_GetWeaponRange28(AI_ActorRangeVTable* pActor)
{
    AI_HullTableObj* pTable = *(AI_HullTableObj**)((u8*)pActor + 0x5CD0);
    void* pKey = pActor->GetActiveWeapon3F0();
    if (!pKey)
        return 0.0f;
    void* pLookup = (pKey == (void*)1) ? 0 : pKey;
    u8 nIdx = AI_HullMapFind(pTable->m_Map18, &pLookup);
    if (nIdx == 0xFFu)
    {
        pLookup = 0;
        nIdx = AI_HullMapFind(pTable->m_Map18, &pLookup);
        if (nIdx == 0xFFu)
            return -3.4028234663852886e+38f;
    }
    u8* pData = pTable->m_pEntries20[nIdx].m_pData10;
    if (pData)
        return *(f32*)(pData + 0x28);
    return -3.4028234663852886e+38f;
}

static __forceinline void AI_MoveProbeVec_Push(AI_MoveProbeVec* pVec, s32 nVal)
{
    s64 nIdx = (s64)pVec->m_nCount18;
    s64 nGrow = (s64)(s32)(nIdx + 1) - pVec->m_nCap08;
    if (nGrow > 0)
        AI_VecGrow(pVec, nGrow);
    pVec->m_nCount18 = pVec->m_nCount18 + 1;
    pVec->m_pData00[nIdx] = nVal;
}

// @decomp va=0x140ede400 symbol=CAI_BehaviorHost_Forward110 status=cleaned name=CAI_BehaviorHost_Forward110 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BehaviorHost_Forward110(u8* pActor, void* pArg)
{
    AI_BehaviorDispatchVTable* pBehav = *(AI_BehaviorDispatchVTable**)(pActor + 0x5A08);
    if (pBehav)
    {
        u8 bPrev = pBehav->m_bChain38;
        pBehav->m_bChain38 = 1;
        pBehav->OnEvent110(pArg);
        u8 bHandled = pBehav->m_bChain38;
        pBehav->m_bChain38 = bPrev;
        if (bHandled)
            return;
    }
    AI_DefaultEvent110(pActor, pArg);
}

// @decomp va=0x140ede470 symbol=CAI_BehaviorHost_Forward118 status=cleaned name=CAI_BehaviorHost_Forward118 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BehaviorHost_Forward118(u8* pActor, void* pArg)
{
    AI_BehaviorDispatchVTable* pBehav = *(AI_BehaviorDispatchVTable**)(pActor + 0x5A08);
    if (pBehav)
    {
        u8 bPrev = pBehav->m_bChain38;
        pBehav->m_bChain38 = 1;
        pBehav->OnEvent118(pArg);
        u8 bHandled = pBehav->m_bChain38;
        pBehav->m_bChain38 = bPrev;
        if (bHandled)
            return;
    }
    AI_DefaultEvent118(pActor, pArg);
}

// @decomp va=0x140e89ab0 symbol=CAI_BaseNPC_RefreshCombatState status=cleaned name=CAI_BaseNPC_RefreshCombatState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_RefreshCombatState(AI_ActorCommon* pActor)
{
    u8* pBase = (u8*)pActor;
    if (*(s32*)(pBase + 0x5B64) != 0)
    {
        *(s32*)(pBase + 0x5B64) = 0;
        AI_ClearCombatState(pActor);
    }
    AI_CombatCopyBlock* pNext = AI_GetNextCombatCopy(pActor);
    if (pNext)
    {
        AI_CombatCopyBlock* pDst = (AI_CombatCopyBlock*)(pBase + 0x5B50);
        pDst->f00 = pNext->f00;
        pDst->f04 = pNext->f04;
        pDst->f08 = pNext->f08;
        pDst->f0C = pNext->f0C;
        pDst->f10 = pNext->f10;
        pDst->f14 = pNext->f14;
        pDst->f18 = pNext->f18;
        pDst->f1C = pNext->f1C;
        pDst->f20 = pNext->f20;
        pDst->f24 = pNext->f24;
        pDst->f26 = pNext->f26;
        pDst->f27 = pNext->f27;
    }
}

// @decomp va=0x140e939c0 symbol=CAI_BaseNPC_GiveExistingWeapon status=cleaned name=CAI_BaseNPC_GiveExistingWeapon subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_GiveExistingWeapon(AI_ActorCommon* pActor, AI_WeaponEntityVTable* pEnt)
{
    if (!pEnt)
    {
        AI_ScriptErrorFmt("GiveExistingWeapon: invalid ent");
        return;
    }
    u8* pWeapon = pEnt->AsWeapon250();
    if (!pWeapon)
    {
        AI_ScriptErrorFmt("GiveExistingWeapon: invalid weapon ent");
        return;
    }
    s32 nSlot = AI_GetWeaponSlot(pActor, *(void**)(pWeapon + 0x15A8));
    if ((u8)nSlot == 0xFFu)
    {
        AI_ScriptErrorFmt("GiveExistingWeapon: npc does not have room in inventory for weapon '%s'", (const char*)(pWeapon + 0x15B0));
        return;
    }
    AI_AttachWeaponSlot(pActor, pActor->m_ActivityHint1688, (u8)nSlot, pWeapon, 0);
    AI_EquipWeapon(pActor, pWeapon);
}

// @decomp va=0x140edfd70 symbol=CAI_FollowBehavior_Destroy status=cleaned name=CAI_FollowBehavior_Destroy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_FollowBehavior_Destroy(u8* pThis)
{
    SQObjectAI_S* pObj = *(SQObjectAI_S**)(pThis + 0x98);
    *(void**)(pThis + 0x00) = &g_pAIFollowVTable0;
    *(void**)(pThis + 0x10) = &g_pAIFollowVTable1;
    if (pObj)
    {
        if (pObj->m_nType & 0x8000000u)
        {
            SQ_ReleaseObjRef((u8*)g_pAIScriptEnv->m_pVM08->m_pShared + 0x4050, pObj);
        }
        AI_FreeSized(pObj, 0x10);
        *(SQObjectAI_S**)(pThis + 0x98) = 0;
    }
    AI_DestroySubObjC0(pThis + 0xC0);
    AI_DestroyBehaviorBase(pThis);
}

// @decomp va=0x140ea5000 symbol=CAI_BaseNPC_PickupWeapon status=cleaned name=CAI_BaseNPC_PickupWeapon subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_PickupWeapon(AI_ActorCommon* pActor, u8* pWeapon)
{
    AI_SetWeaponOwner(pWeapon, pActor);
    s32 nSlot = AI_GetWeaponSlot(pActor, *(void**)(pWeapon + 0x15A8));
    AI_AttachWeaponSlot(pActor, pActor->m_ActivityHint1688, (u8)nSlot, pWeapon, 1);
}



// ============================================================================
// Wave 4 Batch 3: Sweet-spot AI sensing, navigation, behavior & schedule routines
// ============================================================================

struct AI_BitsetRow24_B3
{
    u64 m_nPad00;
    u32* m_pWords08;              // +0x08
    u64 m_nPad10;
};
static_assert(sizeof(AI_BitsetRow24_B3) == 0x18, "AI_BitsetRow24_B3");

struct AI_NodeListEntry_B3
{
    u8 m_Pad00[0x30];
    s32 m_nVal30;                 // +0x30
    s32 m_nVal34;                 // +0x34
    s32 m_nVal38;                 // +0x38
    s32 m_nVal3C;                 // +0x3C
    s32 m_nVal40;                 // +0x40
};

struct AI_NodeTable_B3
{
    u8 m_Pad0000[0x1068];
    s32 m_nCount1068;             // +0x1068
    u32 m_nPad106C;
    AI_NodeListEntry_B3** m_ppNodes1070; // +0x1070
};

struct AI_NavWrap_B3
{
    u8 m_Pad00[0x08];
    u8* m_pOuter08;               // +0x08
    u8 m_Pad10[0x28];
    AI_NodeTable_B3* m_pTable38;  // +0x38
};

struct AI_CondCheckVTable_B3
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0;
    virtual bool IsOnGround2A8() = 0;                       // +0x2A8
    virtual void V56() = 0; virtual void V57() = 0; virtual void V58() = 0; virtual void V59() = 0;
    virtual void V5A() = 0; virtual void V5B() = 0; virtual void V5C() = 0; virtual void V5D() = 0;
    virtual void V5E() = 0; virtual void V5F() = 0; virtual void V60() = 0; virtual void V61() = 0;
    virtual void V62() = 0; virtual void V63() = 0; virtual void V64() = 0; virtual void V65() = 0;
    virtual void V66() = 0; virtual void V67() = 0; virtual void V68() = 0; virtual void V69() = 0;
    virtual void V6A() = 0; virtual void V6B() = 0; virtual void V6C() = 0; virtual void V6D() = 0;
    virtual void V6E() = 0; virtual void V6F() = 0; virtual void V70() = 0; virtual void V71() = 0;
    virtual void V72() = 0; virtual void V73() = 0; virtual void V74() = 0; virtual void V75() = 0;
    virtual void V76() = 0; virtual void V77() = 0; virtual void V78() = 0; virtual void V79() = 0;
    virtual void V7A() = 0; virtual void V7B() = 0; virtual void V7C() = 0; virtual void V7D() = 0;
    virtual void V7E() = 0;
    virtual void* GetEnemy3F8_B3() = 0;                     // +0x3F8
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0;
    virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0;
    virtual void VCC() = 0; virtual void VCD() = 0; virtual void VCE() = 0; virtual void VCF() = 0;
    virtual void VD0() = 0; virtual void VD1() = 0; virtual void VD2() = 0; virtual void VD3() = 0;
    virtual void VD4() = 0; virtual void VD5() = 0; virtual void VD6() = 0; virtual void VD7() = 0;
    virtual void VD8() = 0; virtual void VD9() = 0;
    virtual bool CheckFlag6D0(s32 nZero) = 0;               // +0x6D0
    virtual void VDB() = 0; virtual void VDC() = 0; virtual void VDD() = 0; virtual void VDE() = 0;
    virtual void VDF() = 0; virtual void VE0() = 0; virtual void VE1() = 0; virtual void VE2() = 0;
    virtual void VE3() = 0; virtual void VE4() = 0; virtual void VE5() = 0; virtual void VE6() = 0;
    virtual void VE7() = 0; virtual void VE8() = 0; virtual void VE9() = 0; virtual void VEA() = 0;
    virtual void VEB() = 0; virtual void VEC() = 0; virtual void VED() = 0; virtual void VEE() = 0;
    virtual void VEF() = 0; virtual void VF0() = 0; virtual void VF1() = 0; virtual void VF2() = 0;
    virtual void VF3() = 0; virtual void VF4() = 0; virtual void VF5() = 0; virtual void VF6() = 0;
    virtual void VF7() = 0; virtual void VF8() = 0; virtual void VF9() = 0; virtual void VFA() = 0;
    virtual void VFB() = 0; virtual void VFC() = 0; virtual void VFD() = 0; virtual void VFE() = 0;
    virtual void VFF() = 0; virtual void V100() = 0; virtual void V101() = 0; virtual void V102() = 0;
    virtual void V103() = 0; virtual void V104() = 0; virtual void V105() = 0; virtual void V106() = 0;
    virtual void V107() = 0; virtual void V108() = 0; virtual void V109() = 0; virtual void V10A() = 0;
    virtual void V10B() = 0; virtual void V10C() = 0; virtual void V10D() = 0; virtual void V10E() = 0;
    virtual void V10F() = 0; virtual void V110() = 0; virtual void V111() = 0; virtual void V112() = 0;
    virtual void V113() = 0; virtual void V114() = 0; virtual void V115() = 0;
    virtual bool CanForceSched8B0() = 0;                    // +0x8B0
    virtual void V117() = 0; virtual void V118() = 0; virtual void V119() = 0; virtual void V11A() = 0;
    virtual void V11B() = 0; virtual void V11C() = 0; virtual void V11D() = 0; virtual void V11E() = 0;
    virtual void V11F() = 0; virtual void V120() = 0; virtual void V121() = 0; virtual void V122() = 0;
    virtual void V123() = 0; virtual void V124() = 0; virtual void V125() = 0; virtual void V126() = 0;
    virtual void V127() = 0; virtual void V128() = 0; virtual void V129() = 0; virtual void V12A() = 0;
    virtual void V12B() = 0; virtual void V12C() = 0; virtual void V12D() = 0; virtual void V12E() = 0;
    virtual void V12F() = 0; virtual void V130() = 0; virtual void V131() = 0; virtual void V132() = 0;
    virtual void V133() = 0; virtual void V134() = 0; virtual void V135() = 0; virtual void V136() = 0;
    virtual void V137() = 0; virtual void V138() = 0; virtual void V139() = 0; virtual void V13A() = 0;
    virtual void V13B() = 0; virtual void V13C() = 0; virtual void V13D() = 0; virtual void V13E() = 0;
    virtual void V13F() = 0; virtual void V140() = 0; virtual void V141() = 0; virtual void V142() = 0;
    virtual void V143() = 0; virtual void V144() = 0; virtual void V145() = 0; virtual void V146() = 0;
    virtual void V147() = 0; virtual void V148() = 0; virtual void V149() = 0; virtual void V14A() = 0;
    virtual void V14B() = 0; virtual void V14C() = 0; virtual void V14D() = 0; virtual void V14E() = 0;
    virtual void V14F() = 0; virtual void V150() = 0; virtual void V151() = 0; virtual void V152() = 0;
    virtual void V153() = 0; virtual void V154() = 0; virtual void V155() = 0; virtual void V156() = 0;
    virtual void V157() = 0; virtual void V158() = 0; virtual void V159() = 0; virtual void V15A() = 0;
    virtual void V15B() = 0; virtual void V15C() = 0; virtual void V15D() = 0; virtual void V15E() = 0;
    virtual void V15F() = 0; virtual void V160() = 0; virtual void V161() = 0; virtual void V162() = 0;
    virtual void V163() = 0; virtual void V164() = 0; virtual void V165() = 0; virtual void V166() = 0;
    virtual void V167() = 0; virtual void V168() = 0; virtual void V169() = 0; virtual void V16A() = 0;
    virtual void V16B() = 0; virtual void V16C() = 0; virtual void V16D() = 0; virtual void V16E() = 0;
    virtual void V16F() = 0; virtual void V170() = 0; virtual void V171() = 0; virtual void V172() = 0;
    virtual void V173() = 0; virtual void V174() = 0; virtual void V175() = 0; virtual void V176() = 0;
    virtual void V177() = 0; virtual void V178() = 0; virtual void V179() = 0; virtual void V17A() = 0;
    virtual void V17B() = 0; virtual void V17C() = 0; virtual void V17D() = 0; virtual void V17E() = 0;
    virtual void V17F() = 0; virtual void V180() = 0; virtual void V181() = 0;
    virtual void OnStateResetC10() = 0;                     // +0xC10
    virtual void V183() = 0; virtual void V184() = 0; virtual void V185() = 0; virtual void V186() = 0;
    virtual void V187() = 0; virtual void V188() = 0; virtual void V189() = 0; virtual void V18A() = 0;
    virtual void V18B() = 0; virtual void V18C() = 0; virtual void V18D() = 0; virtual void V18E() = 0;
    virtual void V18F() = 0;
    virtual s32 TranslateActC80(s32 nAct) = 0;              // +0xC80
    virtual void RunTaskC88(void* pTask) = 0;               // +0xC88
};

struct AI_FollowBehav128_B3
{
    virtual void F00() = 0; virtual void F01() = 0; virtual void F02() = 0; virtual void F03() = 0;
    virtual void F04() = 0; virtual void F05() = 0; virtual void F06() = 0; virtual void F07() = 0;
    virtual void F08() = 0; virtual void F09() = 0; virtual void F0A() = 0; virtual void F0B() = 0;
    virtual void F0C() = 0; virtual void F0D() = 0; virtual void F0E() = 0; virtual void F0F() = 0;
    virtual void F10() = 0; virtual void F11() = 0; virtual void F12() = 0; virtual void F13() = 0;
    virtual void F14() = 0; virtual void F15() = 0; virtual void F16() = 0; virtual void F17() = 0;
    virtual void F18() = 0; virtual void F19() = 0; virtual void F1A() = 0; virtual void F1B() = 0;
    virtual void F1C() = 0; virtual void F1D() = 0; virtual void F1E() = 0; virtual void F1F() = 0;
    virtual void F20() = 0; virtual void F21() = 0; virtual void F22() = 0; virtual void F23() = 0;
    virtual void F24() = 0;
    virtual bool CanFollowNow128() = 0;                     // +0x128

    u8* m_pOuter08;               // +0x08
    u8 m_Pad10[0x28];
    u8 m_bChain38;                // +0x38
    u8 m_Pad39[0x10];
    u8 m_bEnabled49;              // +0x49
};

struct AI_TaskPair8_B3
{
    s32 m_nTask;
    f32 m_flParam;
};

struct AI_BitFlags5A34_B3
{
    u32 m_nLow : 13;
    u32 m_bFlag13 : 1;
    u32 m_nHigh : 18;
};

#pragma pack(push, 4)
struct AI_Vec20Item_B3
{
    u8 m_Pad00[0x0C];
    u64 m_nVal0C;                 // +0x0C
};
#pragma pack(pop)
static_assert(sizeof(AI_Vec20Item_B3) == 0x14, "AI_Vec20Item_B3");

struct AI_Vec20Holder_B3
{
    AI_Vec20Item_B3* m_pItems00;  // +0x00
    u32 m_nCount08;               // +0x08
};

struct AI_StateWrap10_B3
{
    u8 m_Pad00[0x10];
    s32 m_nVal10;
};

extern "C"
{
    extern AI_BitsetRow24_B3* g_pAIBitsetKnown_B3;
    extern AI_BitsetRow24_B3* g_pAIBitsetVal_B3;
    extern void* AI_GetNavBlocker_B3(void* pActor);
    extern void AI_ScheduleStart_B3(void* pActor, s32 nType, void* pData, s32 nVal);
    extern bool AI_FollowCanGather_B3(void* pOuter);
    extern void AI_NodeGetPos_B3(void* pNode, Vector* pOut, s32 nHull);
    extern u8 g_AIDefaultNode_B3[8];
    extern void AI_ReleaseTargetSlot_B3(void* pObj);
    extern void AI_UpdateEntOriginTail_B3(void* pActor, void* pEnt, Vector* pOrigin);
    extern s32 AI_CheckSpecialMove_B3(void* pActor);
    extern bool AI_CheckMoveCond_B3(void* pActor);
    extern f32 AI_GetMaxMoveSpeed_B3(void* pActor);
    extern void AI_SetActivityId_B3(void* pActor, s32 nAct);
    extern void AI_Vec20Reset_B3(void* pHolder, s32 nZero);
    extern s32 AI_Atoi_B3(const char* pszStr);
    extern s32 g_nAIDebugArg1_B3;
    extern s32 g_nAIDebugArg2_B3;
    extern s32 AI_LookupSequence_B3(void* pActor, const char* pszName);
    extern void AI_ClearPendingMove_B3(void* pActor, s32 nZero);
    extern void AI_StartPendingAction_B3(void* pActor);
    extern void AI_UpdateGoalPos_B3(void* pActor);
    extern bool AI_BaseInitEntity_B3(void* pActor);
    extern void AI_PostInitEntity_B3(void* pActor);
}

// @decomp va=0x140e817b0 symbol=CAI_Behavior_ChainTask status=cleaned name=CAI_Behavior_ChainTask subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Behavior_ChainTask(AI_FollowBehav128_B3* pBehav, s32 nTask, f32 flParam)
{
    u8 bSaved = pBehav->m_bChain38;
    AI_TaskPair8_B3 pair;
    pair.m_nTask = nTask;
    pair.m_flParam = flParam;
    ((AI_CondCheckVTable_B3*)pBehav->m_pOuter08)->RunTaskC88(&pair);
    pBehav->m_bChain38 = bSaved;
}

// @decomp va=0x140f04060 symbol=CAI_Motor_OnNewGoal status=cleaned name=CAI_Motor_OnNewGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Motor_OnNewGoal(AI_MotorObj* pMotor, void* pTarget)
{
    AI_OuterMotorPreUpdate(pMotor->m_pOuter);
    f32 flYaw = pMotor->m_pOuter->GetMaxYawSpeed();
    pMotor->m_pOuter->m_flYawSpeed5B8 = flYaw;
    AI_OuterMotorReset(pMotor->m_pOuter, 0);
    pMotor->m_pOuter->ClearCondition(0x3C);
    pMotor->m_flGoalDist9C = AI_CalcMoveDist(pTarget);
}

// @decomp va=0x140ed5f00 symbol=CAI_BaseNPC_ForceSchedule2 status=cleaned name=CAI_BaseNPC_ForceSchedule2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ForceSchedule2(AI_CondCheckVTable_B3* pActor)
{
    u8* pRaw = (u8*)pActor;
    if (*(u8*)(pRaw + 0xCF6))
        return;
    if (!pActor->CanForceSched8B0())
        return;
    if (*(s32*)(pRaw + 0xD04) == 2)
        *(s32*)(pRaw + 0xD04) = 0;
    AI_SetActivityId_B3(pActor, 2);
}

// @decomp va=0x140e86b00 symbol=CAI_BaseNPC_InitEntity status=cleaned name=CAI_BaseNPC_InitEntity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_InitEntity(u8* pActor)
{
    if (!AI_BaseInitEntity_B3(pActor))
        return false;
    if (!*(u8*)(pActor + 0x499) && *(u8*)(pActor + 0xDC0))
    {
        AI_PostInitEntity_B3(pActor);
    }
    return true;
}


// ============================================================================
// Wave 4 Batch 4: Zero-callee-saved AI & Navigation helpers
// ============================================================================

struct AI_NodeCoord14_B4
{
    u8 m_Pad00[0x08];
    Vector m_vecPos08;            // +0x08
};

struct AI_MotorState_B4
{
    u8 m_Pad00[0x08];
    f32 m_flPos08;                // +0x08
    f32 m_flPos0C;                // +0x0C
    f32 m_flPos10;                // +0x10
    u8 m_bFlag14;                 // +0x14
    u8 m_Pad15[3];
    s32 m_nVal18;                 // +0x18
    u8 m_Pad1C[0x0C];
    f32 m_flVal28;                // +0x28
    f32 m_flVal2C;                // +0x2C
    u8 m_bFlag30;                 // +0x30
    u8 m_Pad31[3];
    f32 m_flVal34;                // +0x34
};

struct AI_MotorSub_B4
{
    u8 m_Pad00[0x100];
    f32 m_flTime100;              // +0x100
    u32 m_nPad104;
    AI_MotorState_B4* m_pState108;// +0x108
};

struct AI_MotorObj_B4
{
    u64 m_nVTable00;
    u8* m_pOuter08;               // +0x08
    u8 m_Pad10[0x94];
    Vector m_vecGoalA4;           // +0xA4
    u8 m_PadB0[0x0C];
    u8 m_bFlagBC;                 // +0xBC
};

struct AI_HullEntry64_B4
{
    Vector m_vecMins00;           // +0x00
    f32 m_flPad0C;
    f32 m_flMinZ10;               // +0x10
    u8 m_Pad14[0x08];
    f32 m_flMaxZ1C;               // +0x1C
    u8 m_Pad20[0x0C];
    f32 m_flParam2C;              // +0x2C
    f32 m_flParam30;              // +0x30
    f32 m_flParam34;              // +0x34
    u8 m_Pad38[0x08];
};
static_assert(sizeof(AI_HullEntry64_B4) == 0x40, "AI_HullEntry64_B4");

struct AI_FollowBehav_B4
{
    u64 m_nVTable00;
    u8* m_pOuter08;               // +0x08
    u8 m_Pad10[0x30];
    void* m_pSub40;               // +0x40
    u8 m_Pad48[0x10];
    Vector m_vecFallback58;       // +0x58
    u8 m_Pad64[0xD0];
    f32 m_flRadius134;            // +0x134
};

struct AI_FollowOut_B4
{
    u8 m_Pad00[0x18];
    Vector m_vecPos18;            // +0x18
    f32 m_flRadius24;             // +0x24
};

struct AI_BlendedMotor_B4
{
    u8 m_Pad00[0x20];
    Vector m_vecPos20;            // +0x20
    s32 m_nVal2C;                 // +0x2C
    u8 m_Pad30[0x5A];
    u8 m_bFlag8A;                 // +0x8A
    u8 m_Pad8B[0x8D];
    s32 m_nVal118;                // +0x118
    u8 m_Pad11C[0x1C];
    s32 m_nVal138;                // +0x138
};

struct AI_NodeFilterObj_B4
{
    u64 m_nVTable00;
    u8* m_pOuter08;               // +0x08
    Vector m_vecRef10;            // +0x10
};

struct AI_NetEntSlot_B4
{
    u8 m_Pad00[0x78];
    u16* m_pDirtyFlags78;         // +0x78
};

struct AI_BitFlags5A34_B4
{
    u32 m_nPad00 : 10;
    u32 m_bBit10 : 1;
    u32 m_nPad11 : 21;
};

struct AI_BitFlags5A38_B4
{
    u32 m_nPad00 : 21;
    u32 m_bBit21 : 1;
    u32 m_nPad22 : 10;
};

struct AI_BitFlags5A3C_B4
{
    u32 m_nPad00 : 7;
    u32 m_bBit07 : 1;
    u32 m_nPad08 : 24;
};

struct AI_VTableFollowSub_B4
{
    virtual void F00() = 0;
    virtual bool Check08(const Vector* pPos) = 0; // +0x08
};

struct AI_VTableJumpCheck_B4
{
    virtual void J00() = 0;
    // padding to +0xD90 (slot 434 = 0x1B2)
};

struct AI_VTableEnemy240_B4
{
    virtual void E00() = 0; virtual void E01() = 0; virtual void E02() = 0; virtual void E03() = 0;
    virtual void E04() = 0; virtual void E05() = 0; virtual void E06() = 0; virtual void E07() = 0;
    virtual void E08() = 0; virtual void E09() = 0; virtual void E0A() = 0; virtual void E0B() = 0;
    virtual void E0C() = 0; virtual void E0D() = 0; virtual void E0E() = 0; virtual void E0F() = 0;
    virtual void E10() = 0; virtual void E11() = 0; virtual void E12() = 0; virtual void E13() = 0;
    virtual void E14() = 0; virtual void E15() = 0; virtual void E16() = 0; virtual void E17() = 0;
    virtual void E18() = 0; virtual void E19() = 0; virtual void E1A() = 0; virtual void E1B() = 0;
    virtual void E1C() = 0; virtual void E1D() = 0; virtual void E1E() = 0; virtual void E1F() = 0;
    virtual void E20() = 0; virtual void E21() = 0; virtual void E22() = 0; virtual void E23() = 0;
    virtual void E24() = 0; virtual void E25() = 0; virtual void E26() = 0; virtual void E27() = 0;
    virtual void E28() = 0; virtual void E29() = 0; virtual void E2A() = 0; virtual void E2B() = 0;
    virtual void E2C() = 0; virtual void E2D() = 0; virtual void E2E() = 0; virtual void E2F() = 0;
    virtual void E30() = 0; virtual void E31() = 0; virtual void E32() = 0; virtual void E33() = 0;
    virtual void E34() = 0; virtual void E35() = 0; virtual void E36() = 0; virtual void E37() = 0;
    virtual void E38() = 0; virtual void E39() = 0; virtual void E3A() = 0; virtual void E3B() = 0;
    virtual void E3C() = 0; virtual void E3D() = 0; virtual void E3E() = 0; virtual void E3F() = 0;
    virtual void E40() = 0; virtual void E41() = 0; virtual void E42() = 0; virtual void E43() = 0;
    virtual void E44() = 0; virtual void E45() = 0; virtual void E46() = 0; virtual void E47() = 0;
    virtual u8* GetCombatMod240() = 0; // +0x240
};

extern "C"
{
    extern AI_NodeCoord14_B4** g_ppAINodeSortList_B4;
    extern Vector g_vecAINodeSortRef_B4;
    extern Vector g_vecAIEntSortRef_B4;
    extern Vector g_vecZeroOrigin_B4;
    extern Vector g_vecInvalidMax_B4;
    extern AI_HullEntry64_B4 g_AIHullExtents_B4[];
    extern AI_NodeTable_B3* g_pAIGlobalNodeTable_B4;
    extern AI_NetEntSlot_B4* g_pAINetEntSlots_B4;
    extern const char* g_apszAIScheduleNames_B4[];
    extern void* g_AICritSec_B4;
    extern void (*g_pfnEnterCritSec_B4)(void*);
    extern void (*g_pfnLeaveCritSec_B4)(void*);
    extern void AI_CriticalSectionBody_B4();
    extern void AI_HullExtentCallback_B4(void* pActor, void* pArg, const Vector* pExt, void* pOut);
    extern f32 AI_CalcNavStepDist_B4(s32 nHull, const Vector* pFrom, const Vector* pTo, Vector* pOut);
    extern s32 AI_ApplyNavStep_B4(void* pNav, const Vector* pPos, f32 flDist, f32 flSpeed);
    extern void AI_BeginActionRecord_B4(void* pActor, void* pRec);
    extern void AI_MoveTarget66D0_B4(void* pSub, s32 nMode, void* pA, void* pB, f32 flC, f32 flD, f32 flE);
    extern s32 AI_FindBestTarget93A70_B4(void* pActor, void* pA, void* pB, void* pZero, u8 bFlag, void* pOutBuf);
    extern void AI_NodeGetPos_B4(void* pNode, Vector* pOut, s32 nHull);
    extern void AI_FlyerPreCleanup_B4(void* pMember);
    extern void AI_FlyerBaseCleanup_B4(void* pActor);
    extern bool AI_CheckCondition1_B4(void* pActor, s32 a, s32 b);
    extern void AI_ResetStateTail_B4(void* pActor);
    extern u8* AI_CreateFactoryEntity_B4();
    extern void AI_OnAttackBurstTail_B4(void* pActor);
}

// @decomp va=0x140ec1310 symbol=AI_InitMoveBounds_B4 status=cleaned name=AI_InitMoveBounds_B4 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* AI_InitMoveBounds_B4(f32* pOut)
{
    pOut[0] = g_vecZeroOrigin_B4.x;
    pOut[1] = g_vecZeroOrigin_B4.y;
    pOut[2] = g_vecZeroOrigin_B4.z;
    pOut[3] = g_vecInvalidMax_B4.x;
    pOut[4] = g_vecInvalidMax_B4.y;
    pOut[5] = g_vecInvalidMax_B4.z;
    *(s32*)(pOut + 6) = 0;
    return pOut;
}

// @decomp va=0x140eeee40 symbol=CAI_BlendedMotor_Reset10_B4 status=cleaned name=CAI_BlendedMotor_Reset10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BlendedMotor_Reset10_B4(AI_BlendedMotor_B4* pMotor)
{
    pMotor->m_vecPos20.x = g_vecInvalidMax_B4.x;
    pMotor->m_vecPos20.y = g_vecInvalidMax_B4.y;
    pMotor->m_vecPos20.z = g_vecInvalidMax_B4.z;
    pMotor->m_nVal2C = 0;
    pMotor->m_bFlag8A = 0;
    pMotor->m_nVal118 = 0;
    pMotor->m_nVal138 = 0;
}

// @decomp va=0x140e84680 symbol=CAI_BaseNPC_SetMoveTarget2_B4 status=cleaned name=CAI_BaseNPC_SetMoveTarget2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetMoveTarget2_B4(u8* pActor, void* pA, void* pB, f32 flC, f32 flD, f32 flE)
{
    AI_MoveTarget66D0_B4(pActor + 0x66D0, 2, pA, pB, flC, flD, flE);
}

// @decomp va=0x140edd360 symbol=CAI_BaseNPC_SelectBestTarget_B4 status=cleaned name=CAI_BaseNPC_SelectBestTarget subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_BaseNPC_SelectBestTarget_B4(void* pActor, void* pA, void* pB, u8* pOutFlag)
{
    u8 buf[0x180];
    *pOutFlag = 0;
    return AI_FindBestTarget93A70_B4(pActor, pA, pB, 0, 0, buf);
}

// @decomp va=0x140ec0190 symbol=CAI_BaseNPC_SetFlag5BFC_Bit7_B4 status=cleaned name=CAI_BaseNPC_SetFlag5BFC_Bit7_B4 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetFlag5BFC_Bit7_B4(u8* pActor, bool bEnable)
{
    u32 nFlags = *(u32*)(pActor + 0x5BFC);
    *(u32*)(pActor + 0x5BFC) = bEnable ? (nFlags | 0x80u) : (nFlags & ~0x80u);
}

// @decomp va=0x140eda7f0 symbol=CAI_BaseNPC_GetCondSchedule17_B4 status=cleaned name=CAI_BaseNPC_GetCondSchedule17_B4 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_BaseNPC_GetCondSchedule17_B4(void* pActor)
{
    return AI_CheckCondition1_B4(pActor, 1, 1) ? 0x17 : 0;
}

// @decomp va=0x140ef8f10 symbol=CAI_SystemHook_RunLocked6_B4 status=cleaned name=CAI_SystemHook_RunLocked6 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SystemHook_RunLocked6_B4()
{
    g_pfnEnterCritSec_B4(&g_AICritSec_B4);
    AI_CriticalSectionBody_B4();
    g_pfnLeaveCritSec_B4(&g_AICritSec_B4);
}

// @decomp va=0x140ed6510 symbol=CAI_BaseNPC_AddGoalOffset_B4 status=cleaned name=CAI_BaseNPC_AddGoalOffset subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_AddGoalOffset_B4(u8* pActor, u8* pEnt, Vector* pOut)
{
    AI_NavSimple* pNav = *(AI_NavSimple**)(pActor + 0x5C28);
    if (pNav->m_nGoalType18 == 2)
    {
        pOut->x += *(f32*)(pEnt + 0x56C);
        pOut->y += *(f32*)(pEnt + 0x570);
        pOut->z += *(f32*)(pEnt + 0x574);
    }
}

// @decomp va=0x140e8fc20 symbol=CAI_BaseNPC_IsNavMeshGoalType_B4 status=cleaned name=CAI_BaseNPC_IsNavMeshGoalType_B4 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_IsNavMeshGoalType_B4(u8* pActor, s32 nGoalType)
{
    AI_PathfinderSimple* pPf = *(AI_PathfinderSimple**)(pActor + 0x5C38);
    if (!pPf->m_pNavMesh30)
        return false;
    return ((1 << nGoalType) & 0xE1) != 0;
}

// @decomp va=0x140f34460 symbol=CAI_ClampHullHeight_B4 status=cleaned name=CAI_ClampHullHeight_B4 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_ClampHullHeight_B4(u8** ppActor, f32 flHeight)
{
    u8* pSub = *(u8**)(*ppActor + 0x5C40);
    s32 nHull = *(s32*)(*(u8**)(pSub + 8) + 0x15F4);
    f32 flMin = g_AIHullExtents_B4[nHull].m_flMaxZ1C - g_AIHullExtents_B4[nHull].m_flMinZ10;
    if (flMin > flHeight)
        return flMin;
    if (flHeight > 512.0f)
        return 512.0f;
    return flHeight;
}



// ============================================================================
// Wave 4 Batch 5: Prong A (compact helpers) & Prong B (call-chain routines)
// ============================================================================

struct AI_NetRandStream_B5
{
    virtual void R00() = 0; virtual void R01() = 0;
    virtual void V02() = 0; // +0x10
    virtual void V03() = 0; // +0x18
    virtual void V04() = 0; // +0x20
    virtual void V05() = 0; // +0x28
};

struct AI_NavFirstVTable_B5
{
    virtual void Call00() = 0; // +0x00
};

struct AI_SubHookA0_B5
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void CallA0() = 0; // +0xA0
};

struct AI_Cvar6C_B5
{
    u8 m_Pad00[0x6C];
    s32 m_nInt6C;                 // +0x6C
};

struct AI_IntVec20_B5
{
    s32* m_pData00;               // +0x00
    s64 m_nCap08;                 // +0x08
    s64 m_nGrow10;                // +0x10
    s32 m_nCount18;               // +0x18
};

struct AI_SchedTaskEntry8_B5
{
    s32 m_nTask00;
    f32 m_flParam04;
};

struct AI_ScheduleObj_B5
{
    s32 m_nSchedId00;             // +0x00
    u8 m_Pad04[0x10];
    s32 m_nNumTasks14;            // +0x14
    AI_SchedTaskEntry8_B5 m_Tasks18[1]; // +0x18
};

struct AI_AnimSeqRec_B5
{
    u8 m_Pad00[0x24];
    s32 m_nKind24;                // +0x24
};

struct AI_AnimSeqData_B5
{
    u8 m_Pad00[0x10];
    void* m_pPayload10;           // +0x10
    u8 m_Pad18[0x0C];
    s32 m_nKind24;                // +0x24
};

extern "C"
{
    extern s32 g_nAISysHookCount_B5;
    extern f64 g_flAISysHookTime_B5;
    extern AI_Cvar6C_B5* g_pAITraverseCvar_B5;
    extern void* g_pAIEntFactoryReg_B5;
    extern void AI_BulkCopy8_B5(void* pA, void* pB, s64 nCount, u8 bFlag);
    extern bool AI_CheckMoveFlag_B5(void* pActor);
    extern void AI_StepSubA_B5(void* pActor);
    extern void AI_StepSubB_B5(void* pActor);
    extern void AI_SetFlagBitHelper_B5(void* pActor, s32 nMask, bool bVal);
    extern void AI_ClearMove66D0_B5(void* pSub);
    extern void AI_UpdateSquad5CD0_B5(void* pSub);
    extern void AI_ResetWeapon5B48_B5(void* pSub);
    extern void AI_OnStateClear_B5(void* pActor);
    extern bool AI_CanStartSpecialSched_B5(void* pActor);
    extern void AI_TraverseFallback_B5(void* pThis);
    extern void AI_SetAnimFloatZero_B5(void* pActor, f32 flZero);
    extern void AI_InitTargetOut_B5(void* pActor, void* pOut);
    extern bool AI_CheckPreSpawn_B5(void* pActor);
    extern void AI_FinishSpawnTail_B5(void* pActor);
    extern Vector* AI_GetHintPos_B5(void* pHint);
    extern const char* AI_GetEntDebugName_B5(void* pActor);
    extern void AI_ReleaseHintSlot_B5(void* pHint, void* pActor, s32 nZero);
    extern void AI_ReleaseHintSlot2_B5(void* pHint, void* pActor);
    extern void* AI_AcquireHintSlot_B5(void* pUnused, void* pActor, void* pTarget);
    extern void AI_AssaultResetInner_B5(void* pBehav);
    extern bool AI_NavCheckAbort_B5(void* pNav);
    extern void AI_NavClearRoute_B5(void* pNav);
    extern void AI_NavNotifyStop_B5(void* pActor);
    extern void AI_NavClearGoal5_B5(void* pNav, s32 nZero);
    extern void AI_NavResetPath_B5(void* pNav);
    extern void AI_NavStopCurrent_B5(void* pNav);
    extern void AI_RegisterDebugTag_B5(void* pReg, const char* pszTag);
    extern void AI_BasePrecacheA_B5(void* pActor);
    extern void AI_BasePrecacheB_B5(void* pActor);
    extern void AI_PathfinderInit_B5(void* pPf);
    extern void AI_FollowUnlinkOld_B5(void* pOldTarget, f32 flZero, void* pOuter);
    extern bool AI_FollowLinkNew_B5(void* pNewTarget, void* pOuter);
    extern void AI_FollowResetTimer_B5(void* pTimer);
    extern void AI_ClearCooldown5D28_B5(void* pTimer, s32 a, s32 b);
    extern void AI_NotifyCooldownDone_B5(void* pActor);
    extern void AI_IntVecReserve_B5(AI_IntVec20_B5* pVec, s32 nCount);
    extern void AI_IntVecGrow_B5(AI_IntVec20_B5* pVec, s64 nDelta);
}

// --- Prong A: Compact AI helpers (12..37B) ---

// @decomp va=0x140ec3690 symbol=CAI_BaseNPC_HasActiveRoute_B5 status=cleaned name=CAI_BaseNPC_HasActiveRoute subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_HasActiveRoute_B5(u8* pActor)
{
    u8* pRoute = *(u8**)(*(u8**)(pActor + 0x5C28) + 0x40);
    return *(s32*)(pRoute + 0xF8) != 0;
}

// @decomp va=0x140ef8ef0 symbol=CAI_SystemHook_ResetStats4_B5 status=cleaned name=CAI_SystemHook_ResetStats4 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SystemHook_ResetStats4_B5()
{
    g_nAISysHookCount_B5 = 0;
    g_flAISysHookTime_B5 = 0.0;
}

// @decomp va=0x140edc230 symbol=CAI_BaseNPC_CheckSched4A_B5 status=cleaned name=CAI_BaseNPC_CheckSched4A_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_BaseNPC_CheckSched4A_B5(void* pActor)
{
    return AI_CheckMoveFlag_B5(pActor) ? 0x4A : 0;
}

// @decomp va=0x140ec01d0 symbol=CAI_BaseNPC_ClearNavFlags_B5 status=cleaned name=CAI_BaseNPC_ClearNavFlags_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ClearNavFlags_B5(u8* pActor, u32 nMask)
{
    *(u32*)(*(u8**)(pActor + 0x5C28) + 0x158) &= ~(nMask & 0x7FFFFFFFu);
}

// @decomp va=0x140ec0200 symbol=CAI_BaseNPC_SetNavFlags_B5 status=cleaned name=CAI_BaseNPC_SetNavFlags_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetNavFlags_B5(u8* pActor, u32 nMask)
{
    *(u32*)(*(u8**)(pActor + 0x5C28) + 0x158) |= (nMask & 0x7FFFFFFFu);
}

struct AI_BitFlags5A38_10_B5 { u32 lo : 10; u32 b : 1; u32 hi : 21; };
struct AI_BitFlags5A38_13_B5 { u32 lo : 13; u32 b : 1; u32 hi : 18; };

// @decomp va=0x140eded50 symbol=CAI_Behavior_RunStepA_B5 status=cleaned name=CAI_Behavior_RunStepA subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_Behavior_RunStepA_B5(void* pActor)
{
    AI_StepSubA_B5(pActor);
    return 1;
}

// @decomp va=0x140eded70 symbol=CAI_Behavior_RunStepB_B5 status=cleaned name=CAI_Behavior_RunStepB subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_Behavior_RunStepB_B5(void* pActor)
{
    AI_StepSubB_B5(pActor);
    return 1;
}

// @decomp va=0x140e813a0 symbol=CAI_BaseNPC_SetActiveCounter_B5 status=cleaned name=CAI_BaseNPC_SetActiveCounter_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetActiveCounter_B5(u8* pActor, s32 nVal)
{
    *(s32*)(pActor + 0x5B30) = nVal;
    *(u8*)(pActor + 0x5B2C) = (nVal > 0);
}

// @decomp va=0x140e8e290 symbol=CAI_BaseNPC_SetFlagBit0Inv_B5 status=cleaned name=CAI_BaseNPC_SetFlagBit0Inv_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetFlagBit0Inv_B5(void* pActor, bool bVal)
{
    AI_SetFlagBitHelper_B5(pActor, 1, !bVal);
}

// @decomp va=0x140e8e2b0 symbol=CAI_BaseNPC_SetFlagBit800_B5 status=cleaned name=CAI_BaseNPC_SetFlagBit800_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetFlagBit800_B5(void* pActor, bool bVal)
{
    AI_SetFlagBitHelper_B5(pActor, 0x800, bVal);
}

// @decomp va=0x140e8e2c0 symbol=CAI_BaseNPC_SetFlagBit2_B5 status=cleaned name=CAI_BaseNPC_SetFlagBit2_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetFlagBit2_B5(void* pActor, bool bVal)
{
    AI_SetFlagBitHelper_B5(pActor, 2, bVal);
}

// @decomp va=0x140ec0390 symbol=CAI_BaseNPC_SetFlagBit200_B5 status=cleaned name=CAI_BaseNPC_SetFlagBit200_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetFlagBit200_B5(void* pActor, bool bVal)
{
    AI_SetFlagBitHelper_B5(pActor, 0x200, bVal);
}

// @decomp va=0x140ec03a0 symbol=CAI_BaseNPC_SetFlagBit400_B5 status=cleaned name=CAI_BaseNPC_SetFlagBit400_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetFlagBit400_B5(void* pActor, bool bVal)
{
    AI_SetFlagBitHelper_B5(pActor, 0x400, bVal);
}

// @decomp va=0x140ed5f50 symbol=CAI_BaseNPC_SetRangePairA_B5 status=cleaned name=CAI_BaseNPC_SetRangePairA_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetRangePairA_B5(u8* pActor, f32 flA, f32 flB)
{
    *(f32*)(pActor + 0x5EA0) = flA;
    *(f32*)(pActor + 0x5EA4) = flB;
}

// @decomp va=0x140ed5f70 symbol=CAI_BaseNPC_SetRangePairB_B5 status=cleaned name=CAI_BaseNPC_SetRangePairB_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetRangePairB_B5(u8* pActor, f32 flA, f32 flB)
{
    *(f32*)(pActor + 0x5EA8) = flA;
    *(f32*)(pActor + 0x5EAC) = flB;
}

// @decomp va=0x140f13a70 symbol=CAI_Navigator_ForwardOuter0_B5 status=cleaned name=CAI_Navigator_ForwardOuter0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Navigator_ForwardOuter0_B5(u8* pNav)
{
    ((AI_NavFirstVTable_B5*)(*(u8**)(pNav - 8) + 0x5960))->Call00();
}

// @decomp va=0x140eb9360 symbol=CAI_BaseNPC_SetMotorFloatC4_B5 status=cleaned name=CAI_BaseNPC_SetMotorFloatC4_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetMotorFloatC4_B5(u8* pActor, f32 flVal)
{
    *(f32*)(*(u8**)(pActor + 0x5C48) + 0xC4) = flVal;
}

// @decomp va=0x140e81910 symbol=CAI_BaseNPC_IsState1Or2_B5 status=cleaned name=CAI_BaseNPC_IsState1Or2_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_IsState1Or2_B5(u8* pActor)
{
    return (u32)(*(s32*)(pActor + 0xB90) - 1) <= 1u;
}

// @decomp va=0x140ebfdb0 symbol=CAI_BaseNPC_ResetSubTimer1C_B5 status=cleaned name=CAI_BaseNPC_ResetSubTimer1C_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ResetSubTimer1C_B5(u8* pActor)
{
    *(f32*)(*(u8**)(pActor + 0x5B48) + 0x1C) = -1.0f;
}

// @decomp va=0x140f0f8d0 symbol=CAI_Navigator_SetMode7C_B5 status=cleaned name=CAI_Navigator_SetMode7C_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Navigator_SetMode7C_B5(u8* pNav, s32 nMode)
{
    *(u8*)(*(u8**)(pNav + 8) + 0x59B7) = 0;
    *(s32*)(pNav + 0x7C) = nMode;
}

// @decomp va=0x140ebfde0 symbol=CAI_BaseNPC_HasFlag6000_B5 status=cleaned name=CAI_BaseNPC_HasFlag6000_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_HasFlag6000_B5(u8* pActor)
{
    return (*(u32*)(pActor + 0x5BF8) & 0x6000u) != 0;
}

// @decomp va=0x140e812f0 symbol=COneThreadRandomStream_Fwd2_B5 status=cleaned name=COneThreadRandomStream_Fwd2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void COneThreadRandomStream_Fwd2_B5(u8* pThis)
{
    ((AI_NetRandStream_B5*)(pThis + 8))->V02();
}

// @decomp va=0x140e81300 symbol=COneThreadRandomStream_Fwd3_B5 status=cleaned name=COneThreadRandomStream_Fwd3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void COneThreadRandomStream_Fwd3_B5(u8* pThis)
{
    ((AI_NetRandStream_B5*)(pThis + 8))->V03();
}

// @decomp va=0x140e81310 symbol=COneThreadRandomStream_Fwd4_B5 status=cleaned name=COneThreadRandomStream_Fwd4 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void COneThreadRandomStream_Fwd4_B5(u8* pThis)
{
    ((AI_NetRandStream_B5*)(pThis + 8))->V04();
}

// @decomp va=0x140e81320 symbol=COneThreadRandomStream_Fwd5_B5 status=cleaned name=COneThreadRandomStream_Fwd5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void COneThreadRandomStream_Fwd5_B5(u8* pThis)
{
    ((AI_NetRandStream_B5*)(pThis + 8))->V05();
}

// @decomp va=0x140e84630 symbol=CAI_BaseNPC_ClearMove66D0_B5 status=cleaned name=CAI_BaseNPC_ClearMove66D0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ClearMove66D0_B5(u8* pActor)
{
    AI_ClearMove66D0_B5(pActor + 0x66D0);
}

// @decomp va=0x140ea4a10 symbol=CAI_BaseNPC_UpdateSquad5CD0_B5 status=cleaned name=CAI_BaseNPC_UpdateSquad5CD0_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_UpdateSquad5CD0_B5(u8* pActor)
{
    AI_UpdateSquad5CD0_B5(*(void**)(pActor + 0x5CD0));
}

// @decomp va=0x140eba510 symbol=CAI_BaseNPC_HasFlag5B4Bit11_B5 status=cleaned name=CAI_BaseNPC_HasFlag5B4Bit11 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_HasFlag5B4Bit11_B5(u8* pActor)
{
    return (*(u32*)(pActor + 0x5B4) >> 11) & 1u;
}

// @decomp va=0x140ebfd60 symbol=CAI_BaseNPC_ResetWeapon5B48_B5 status=cleaned name=CAI_BaseNPC_ResetWeapon5B48_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ResetWeapon5B48_B5(u8* pActor)
{
    AI_ResetWeapon5B48_B5(*(void**)(pActor + 0x5B48));
}

// @decomp va=0x140f0de80 symbol=CAI_Navigator_GetPathfinder_B5 status=cleaned name=CAI_Navigator_GetPathfinder_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_Navigator_GetPathfinder_B5(u8* pNav)
{
    return *(void**)(*(u8**)(pNav + 8) + 0x5C38);
}

// @decomp va=0x140ebfc20 symbol=CAI_BaseNPC_GetHintEnemy_B5 status=cleaned name=CAI_BaseNPC_GetHintEnemy_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_BaseNPC_GetHintEnemy_B5(AI_CondCheckVTable_B3* pActor)
{
    if (!*(void**)((u8*)pActor + 0x5DD0))
        return 0;
    return pActor->GetEnemy3F8_B3();
}

// @decomp va=0x140ed5ee0 symbol=CAI_BaseNPC_ClearIfStateMatches_B5 status=cleaned name=CAI_BaseNPC_ClearIfStateMatches_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ClearIfStateMatches_B5(u8* pActor, s32 nState)
{
    if (*(s32*)(pActor + 0xD04) == nState)
        *(s32*)(pActor + 0xD04) = 0;
    AI_OnStateClear_B5(pActor);
}

// @decomp va=0x140ede4e0 symbol=CAI_BehaviorHost_ForwardA0_B5 status=cleaned name=CAI_BehaviorHost_ForwardA0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BehaviorHost_ForwardA0_B5(u8* pActor)
{
    AI_SubHookA0_B5* pSub = *(AI_SubHookA0_B5**)(pActor + 0x5A08);
    if (pSub)
    {
        pSub->CallA0();
    }
}

// @decomp va=0x140e93fa0 symbol=CAI_BaseNPC_IsPrevSched15_B5 status=cleaned name=CAI_BaseNPC_IsPrevSched15 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_IsPrevSched15_B5(u8* pActor)
{
    s32* pSched = *(s32**)(pActor + 0x5980);
    if (!pSched)
        return false;
    return *pSched == 0x15;
}

// @decomp va=0x140ef4f90 symbol=CAI_BaseNPC_IsPrevSched14_B5 status=cleaned name=CAI_BaseNPC_IsPrevSched14 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_IsPrevSched14_B5(u8* pActor)
{
    s32* pSched = *(s32**)(pActor + 0x5980);
    if (!pSched)
        return false;
    return *pSched == 0x14;
}

// @decomp va=0x140ed6750 symbol=CAI_BaseNPC_CanRunSpecialSched_B5 status=cleaned name=CAI_BaseNPC_CanRunSpecialSched_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_CanRunSpecialSched_B5(u8* pActor)
{
    if (*(u32*)(pActor + 0x5BFC) & 0xC00u)
        return false;
    return AI_CanStartSpecialSched_B5(pActor);
}

// @decomp va=0x140eff5d0 symbol=CTraverseRef_CheckFallback23_B5 status=cleaned name=CTraverseRef_CheckFallback23 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CTraverseRef_CheckFallback23_B5(void* pThis)
{
    if (g_pAITraverseCvar_B5->m_nInt6C == 0)
    {
        AI_TraverseFallback_B5(pThis);
    }
}

// @decomp va=0x140eebac0 symbol=CAI_PatrolBehavior_ConsumeFlag28_B5 status=cleaned name=CAI_PatrolBehavior_ConsumeFlag28 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_PatrolBehavior_ConsumeFlag28_B5(u8* pBehav)
{
    if (*(u8*)(pBehav + 0x49))
    {
        *(u8*)(pBehav + 0x49) = 0;
    }
    return 0x49;
}

// @decomp va=0x140e859b0 symbol=CAI_BaseNPC_ResetAnimIfNot3_B5 status=cleaned name=CAI_BaseNPC_ResetAnimIfNot3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ResetAnimIfNot3_B5(void* pActor, void* pUnused, s32 nMode)
{
    (void)pUnused;
    if (nMode != 3)
    {
        AI_SetAnimFloatZero_B5(pActor, 0.0f);
    }
}

// @decomp va=0x140e9bb70 symbol=CAI_BaseNPC_GetInitTargetOut_B5 status=cleaned name=CAI_BaseNPC_GetInitTargetOut subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_BaseNPC_GetInitTargetOut_B5(void* pActor, void* pOut)
{
    AI_InitTargetOut_B5(pActor, pOut);
    return pOut;
}

// --- Prong B: Call-chain AI routines (102..335B) ---

// @decomp va=0x140f0f730 symbol=CAI_Navigator_AbortRoute_B5 status=cleaned name=CAI_Navigator_AbortRoute_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Navigator_AbortRoute_B5(u8* pNav, bool bForce)
{
    u8* pRoute = *(u8**)(pNav + 0x40);
    if (*(s32*)(pRoute + 0xF8) != 0)
    {
        if (!bForce && AI_NavCheckAbort_B5(pNav))
            return;
        AI_NavClearRoute_B5(pNav);
        AI_NavNotifyStop_B5(*(void**)(pNav + 8));
        u8* pOuter = *(u8**)(pNav + 8);
        *(u8*)(pNav + 0x1C) = 1;
        *(u8*)(pOuter + 0x5E02) = 0;
        if (*(s32*)(pNav + 0x18) == 5)
        {
            AI_NavClearGoal5_B5(pNav, 0);
        }
        return;
    }
    AI_NavResetPath_B5(pNav);
    AI_NavClearRoute_B5(pNav);
    u8* pOuter = *(u8**)(pNav + 8);
    *(u8*)(pNav + 0x1C) = 1;
    if (*(u8*)(pOuter + 0x5E02) == 2)
    {
        *(u8*)(pOuter + 0x5E02) = 0;
    }
}

// @decomp va=0x140eb6870 symbol=CAI_BaseNPC_OnPostSpawn_B5 status=cleaned name=CAI_BaseNPC_OnPostSpawn subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_OnPostSpawn_B5(u8* pActor)
{
    AI_RegisterDebugTag_B5(&g_pAIEntFactoryReg_B5, "player_squad");
    AI_BasePrecacheA_B5(pActor);
    AI_BasePrecacheB_B5(pActor);
    *(u8*)(pActor + 0x63F2) = 1;
    AI_PathfinderInit_B5(*(void**)(pActor + 0x5C38));
    AI_ScheduleObj_B5* pSched = *(AI_ScheduleObj_B5**)(pActor + 0x5980);
    if (!pSched)
        return;
    s32 nTaskIdx = *(s32*)(pActor + 0x5990);
    if (nTaskIdx < 0 || nTaskIdx >= pSched->m_nNumTasks14)
        return;
    AI_SchedTaskEntry8_B5* pTask = &pSched->m_Tasks18[nTaskIdx];
    if (pTask && pTask->m_nTask00 == 0x0C)
    {
        *(s32*)(pActor + 0x59B0) = 0;
    }
}

// @decomp va=0x140e9a050 symbol=CAI_BaseNPC_StopNavigation_B5 status=cleaned name=CAI_BaseNPC_StopNavigation_B5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_StopNavigation_B5(u8* pActor)
{
    if ((u32)*(s32*)(pActor + 0x5994) <= 1u)
    {
        *(s32*)(pActor + 0x5994) = 2;
    }
    u8* pNav = *(u8**)(pActor + 0x5C28);
    if (*(void**)(*(u8**)(pNav + 0x40) + 0x10))
    {
        AI_NavStopCurrent_B5(pNav);
        pNav = *(u8**)(pActor + 0x5C28);
    }
    AI_NavResetPath_B5(pNav);
    AI_NavClearRoute_B5(pNav);
    u8* pOuter = *(u8**)(pNav + 8);
    *(u8*)(pNav + 0x1C) = 1;
    if (*(u8*)(pOuter + 0x5E02) == 2)
    {
        *(u8*)(pOuter + 0x5E02) = 0;
    }
}

// @decomp va=0x140eeb9f0 symbol=CAI_PatrolBehavior_Stop9_B5 status=cleaned name=CAI_PatrolBehavior_Stop9 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_PatrolBehavior_Stop9_B5(u8* pBehav)
{
    u8* pNav = *(u8**)(*(u8**)(pBehav + 8) + 0x5C28);
    if (*(s32*)(*(u8**)(pNav + 0x40) + 0xF8) != 0)
    {
        if (!AI_NavCheckAbort_B5(pNav))
        {
            AI_NavClearRoute_B5(pNav);
            AI_NavNotifyStop_B5(*(void**)(pNav + 8));
            u8* pOuter = *(u8**)(pNav + 8);
            *(u8*)(pNav + 0x1C) = 1;
            *(u8*)(pOuter + 0x5E02) = 0;
            if (*(s32*)(pNav + 0x18) == 5)
            {
                AI_NavClearGoal5_B5(pNav, 0);
            }
        }
    }
    else
    {
        AI_NavResetPath_B5(pNav);
        AI_NavClearRoute_B5(pNav);
        u8* pOuter = *(u8**)(pNav + 8);
        *(u8*)(pNav + 0x1C) = 1;
        if (*(u8*)(pOuter + 0x5E02) == 2)
        {
            *(u8*)(pOuter + 0x5E02) = 0;
        }
    }
    *(u8*)(pBehav + 0x49) = 0;
    return true;
}



// ============================================================================
// Wave 4 Batch 6: Large call-chain AI & Behavior routines (113..253B)
// ============================================================================

struct AI_MemEntry24_B6
{
    u64 m_nKey00;
    u64 m_nVal08;
    u8* m_pInfo10;                // +0x10
};
static_assert(sizeof(AI_MemEntry24_B6) == 0x18, "AI_MemEntry24_B6");

struct AI_MemoryTable_B6
{
    u8 m_Pad00[0x18];
    u8 m_Hash18[0x08];            // +0x18
    AI_MemEntry24_B6* m_pEntries20; // +0x20
};

struct AI_ModelInfo08_B6
{
    virtual void M00() = 0;
    virtual void* GetModel08(s32 nIdx) = 0; // +0x08
};

struct AI_BehaviorOuterCF0_B6
{
    virtual void B00() = 0; virtual void B01() = 0; virtual void B02() = 0; virtual void B03() = 0;
    virtual void B04() = 0; virtual void B05() = 0; virtual void B06() = 0; virtual void B07() = 0;
    virtual void B08() = 0; virtual void B09() = 0; virtual void B0A() = 0; virtual void B0B() = 0;
    virtual void B0C() = 0; virtual void B0D() = 0; virtual void B0E() = 0; virtual void B0F() = 0;
    virtual void B10() = 0; virtual void B11() = 0; virtual void B12() = 0; virtual void B13() = 0;
    virtual void B14() = 0; virtual void B15() = 0; virtual void B16() = 0; virtual void B17() = 0;
    virtual void B18() = 0; virtual void B19() = 0; virtual void B1A() = 0; virtual void B1B() = 0;
    virtual void B1C() = 0; virtual void B1D() = 0; virtual void B1E() = 0; virtual void B1F() = 0;
    virtual void B20() = 0; virtual void B21() = 0; virtual void B22() = 0; virtual void B23() = 0;
    virtual void B24() = 0; virtual void B25() = 0; virtual void B26() = 0; virtual void B27() = 0;
    virtual void B28() = 0; virtual void B29() = 0; virtual void B2A() = 0; virtual void B2B() = 0;
    virtual void B2C() = 0; virtual void B2D() = 0; virtual void B2E() = 0; virtual void B2F() = 0;
    virtual void B30() = 0; virtual void B31() = 0; virtual void B32() = 0; virtual void B33() = 0;
    virtual void B34() = 0; virtual void B35() = 0; virtual void B36() = 0; virtual void B37() = 0;
    virtual void B38() = 0; virtual void B39() = 0; virtual void B3A() = 0; virtual void B3B() = 0;
    virtual void B3C() = 0; virtual void B3D() = 0; virtual void B3E() = 0; virtual void B3F() = 0;
    virtual void B40() = 0; virtual void B41() = 0; virtual void B42() = 0; virtual void B43() = 0;
    virtual void B44() = 0; virtual void B45() = 0; virtual void B46() = 0; virtual void B47() = 0;
    virtual void B48() = 0; virtual void B49() = 0; virtual void B4A() = 0; virtual void B4B() = 0;
    virtual void B4C() = 0; virtual void B4D() = 0; virtual void B4E() = 0; virtual void B4F() = 0;
    virtual void B50() = 0; virtual void B51() = 0; virtual void B52() = 0; virtual void B53() = 0;
    virtual void B54() = 0; virtual void B55() = 0; virtual void B56() = 0; virtual void B57() = 0;
    virtual void B58() = 0; virtual void B59() = 0; virtual void B5A() = 0; virtual void B5B() = 0;
    virtual void B5C() = 0; virtual void B5D() = 0; virtual void B5E() = 0; virtual void B5F() = 0;
    virtual void B60() = 0; virtual void B61() = 0; virtual void B62() = 0; virtual void B63() = 0;
    virtual void B64() = 0; virtual void B65() = 0; virtual void B66() = 0; virtual void B67() = 0;
    virtual void B68() = 0; virtual void B69() = 0; virtual void B6A() = 0; virtual void B6B() = 0;
    virtual void B6C() = 0; virtual void B6D() = 0; virtual void B6E() = 0; virtual void B6F() = 0;
    virtual void B70() = 0; virtual void B71() = 0; virtual void B72() = 0; virtual void B73() = 0;
    virtual void B74() = 0; virtual void B75() = 0; virtual void B76() = 0; virtual void B77() = 0;
    virtual void B78() = 0; virtual void B79() = 0; virtual void B7A() = 0; virtual void B7B() = 0;
    virtual void B7C() = 0; virtual void B7D() = 0; virtual void B7E() = 0; virtual void B7F() = 0;
    virtual void B80() = 0; virtual void B81() = 0; virtual void B82() = 0; virtual void B83() = 0;
    virtual void B84() = 0; virtual void B85() = 0; virtual void B86() = 0; virtual void B87() = 0;
    virtual void B88() = 0; virtual void B89() = 0; virtual void B8A() = 0; virtual void B8B() = 0;
    virtual void B8C() = 0; virtual void B8D() = 0; virtual void B8E() = 0; virtual void B8F() = 0;
    virtual void B90() = 0; virtual void B91() = 0; virtual void B92() = 0; virtual void B93() = 0;
    virtual void B94() = 0; virtual void B95() = 0; virtual void B96() = 0; virtual void B97() = 0;
    virtual void B98() = 0; virtual void B99() = 0; virtual void B9A() = 0; virtual void B9B() = 0;
    virtual void B9C() = 0; virtual void B9D() = 0; virtual void B9E() = 0; virtual void B9F() = 0;
    virtual void BA0() = 0; virtual void BA1() = 0; virtual void BA2() = 0; virtual void BA3() = 0;
    virtual void BA4() = 0; virtual void BA5() = 0; virtual void BA6() = 0; virtual void BA7() = 0;
    virtual void BA8() = 0; virtual void BA9() = 0; virtual void BAA() = 0; virtual void BAB() = 0;
    virtual void BAC() = 0; virtual void BAD() = 0; virtual void BAE() = 0; virtual void BAF() = 0;
    virtual void BB0() = 0; virtual void BB1() = 0; virtual void BB2() = 0; virtual void BB3() = 0;
    virtual void BB4() = 0; virtual void BB5() = 0; virtual void BB6() = 0; virtual void BB7() = 0;
    virtual void BB8() = 0; virtual void BB9() = 0; virtual void BBA() = 0; virtual void BBB() = 0;
    virtual void BBC() = 0; virtual void BBD() = 0; virtual void BBE() = 0; virtual void BBF() = 0;
    virtual void BC0() = 0; virtual void BC1() = 0; virtual void BC2() = 0; virtual void BC3() = 0;
    virtual void BC4() = 0; virtual void BC5() = 0; virtual void BC6() = 0; virtual void BC7() = 0;
    virtual void BC8() = 0; virtual void BC9() = 0; virtual void BCA() = 0; virtual void BCB() = 0;
    virtual void BCC() = 0; virtual void BCD() = 0; virtual void BCE() = 0; virtual void BCF() = 0;
    virtual void BD0() = 0; virtual void BD1() = 0; virtual void BD2() = 0; virtual void BD3() = 0;
    virtual void BD4() = 0; virtual void BD5() = 0; virtual void BD6() = 0; virtual void BD7() = 0;
    virtual void BD8() = 0; virtual void BD9() = 0; virtual void BDA() = 0; virtual void BDB() = 0;
    virtual void BDC() = 0; virtual void BDD() = 0; virtual void BDE() = 0; virtual void BDF() = 0;
    virtual void BE0() = 0; virtual void BE1() = 0; virtual void BE2() = 0; virtual void BE3() = 0;
    virtual void BE4() = 0; virtual void BE5() = 0; virtual void BE6() = 0; virtual void BE7() = 0;
    virtual void BE8() = 0; virtual void BE9() = 0; virtual void BEA() = 0; virtual void BEB() = 0;
    virtual void BEC() = 0; virtual void BED() = 0; virtual void BEE() = 0; virtual void BEF() = 0;
    virtual void BF0() = 0; virtual void BF1() = 0; virtual void BF2() = 0; virtual void BF3() = 0;
    virtual void BF4() = 0; virtual void BF5() = 0; virtual void BF6() = 0; virtual void BF7() = 0;
    virtual void BF8() = 0; virtual void BF9() = 0; virtual void BFA() = 0; virtual void BFB() = 0;
    virtual void BFC() = 0; virtual void BFD() = 0; virtual void BFE() = 0; virtual void BFF() = 0;
    virtual void C00() = 0; virtual void C01() = 0; virtual void C02() = 0; virtual void C03() = 0;
    virtual void C04() = 0; virtual void C05() = 0; virtual void C06() = 0; virtual void C07() = 0;
    virtual void C08() = 0; virtual void C09() = 0; virtual void C0A() = 0; virtual void C0B() = 0;
    virtual void C0C() = 0; virtual void C0D() = 0; virtual void C0E() = 0; virtual void C0F() = 0;
    virtual void C10() = 0; virtual void C11() = 0; virtual void C12() = 0; virtual void C13() = 0;
    virtual void C14() = 0; virtual void C15() = 0; virtual void C16() = 0; virtual void C17() = 0;
    virtual void C18() = 0; virtual void C19() = 0; virtual void C1A() = 0; virtual void C1B() = 0;
    virtual void C1C() = 0; virtual void C1D() = 0; virtual void C1E() = 0; virtual void C1F() = 0;
    virtual void C20() = 0; virtual void C21() = 0; virtual void C22() = 0; virtual void C23() = 0;
    virtual void C24() = 0; virtual void C25() = 0; virtual void C26() = 0; virtual void C27() = 0;
    virtual void C28() = 0; virtual void C29() = 0; virtual void C2A() = 0; virtual void C2B() = 0;
    virtual void C2C() = 0; virtual void C2D() = 0; virtual void C2E() = 0; virtual void C2F() = 0;
    virtual void C30() = 0; virtual void C31() = 0; virtual void C32() = 0; virtual void C33() = 0;
    virtual void C34() = 0; virtual void C35() = 0; virtual void C36() = 0; virtual void C37() = 0;
    virtual void C38() = 0; virtual void C39() = 0; virtual void C3A() = 0; virtual void C3B() = 0;
    virtual void C3C() = 0; virtual void C3D() = 0; virtual void C3E() = 0; virtual void C3F() = 0;
    virtual void C40() = 0; virtual void C41() = 0; virtual void C42() = 0; virtual void C43() = 0;
    virtual void C44() = 0; virtual void C45() = 0; virtual void C46() = 0; virtual void C47() = 0;
    virtual void C48() = 0; virtual void C49() = 0; virtual void C4A() = 0; virtual void C4B() = 0;
    virtual void C4C() = 0; virtual void C4D() = 0; virtual void C4E() = 0; virtual void C4F() = 0;
    virtual void C50() = 0; virtual void C51() = 0; virtual void C52() = 0; virtual void C53() = 0;
    virtual void C54() = 0; virtual void C55() = 0; virtual void C56() = 0; virtual void C57() = 0;
    virtual void C58() = 0; virtual void C59() = 0; virtual void C5A() = 0; virtual void C5B() = 0;
    virtual void C5C() = 0; virtual void C5D() = 0; virtual void C5E() = 0; virtual void C5F() = 0;
    virtual void C60() = 0; virtual void C61() = 0; virtual void C62() = 0; virtual void C63() = 0;
    virtual void C64() = 0; virtual void C65() = 0; virtual void C66() = 0; virtual void C67() = 0;
    virtual void C68() = 0; virtual void C69() = 0; virtual void C6A() = 0; virtual void C6B() = 0;
    virtual void C6C() = 0; virtual void C6D() = 0; virtual void C6E() = 0; virtual void C6F() = 0;
    virtual void C70() = 0; virtual void C71() = 0; virtual void C72() = 0; virtual void C73() = 0;
    virtual void C74() = 0; virtual void C75() = 0; virtual void C76() = 0; virtual void C77() = 0;
    virtual void C78() = 0; virtual void C79() = 0; virtual void C7A() = 0; virtual void C7B() = 0;
    virtual void C7C() = 0; virtual void C7D() = 0; virtual void C7E() = 0; virtual void C7F() = 0;
    virtual void C80() = 0; virtual void C81() = 0; virtual void C82() = 0; virtual void C83() = 0;
    virtual void C84() = 0; virtual void C85() = 0; virtual void C86() = 0; virtual void C87() = 0;
    virtual void C88() = 0; virtual void C89() = 0; virtual void C8A() = 0; virtual void C8B() = 0;
    virtual void C8C() = 0; virtual void C8D() = 0; virtual void C8E() = 0; virtual void C8F() = 0;
    virtual void C90() = 0; virtual void C91() = 0; virtual void C92() = 0; virtual void C93() = 0;
    virtual void C94() = 0; virtual void C95() = 0; virtual void C96() = 0; virtual void C97() = 0;
    virtual void C98() = 0; virtual void C99() = 0; virtual void C9A() = 0; virtual void C9B() = 0;
    virtual void C9C() = 0; virtual void C9D() = 0; virtual void C9E() = 0; virtual void C9F() = 0;
    virtual void CA0() = 0; virtual void CA1() = 0; virtual void CA2() = 0; virtual void CA3() = 0;
    virtual void CA4() = 0; virtual void CA5() = 0; virtual void CA6() = 0; virtual void CA7() = 0;
    virtual void CA8() = 0; virtual void CA9() = 0; virtual void CAA() = 0; virtual void CAB() = 0;
    virtual void CAC() = 0; virtual void CAD() = 0; virtual void CAE() = 0; virtual void CAF() = 0;
    virtual void CB0() = 0; virtual void CB1() = 0; virtual void CB2() = 0; virtual void CB3() = 0;
    virtual void CB4() = 0; virtual void CB5() = 0; virtual void CB6() = 0; virtual void CB7() = 0;
    virtual void CB8() = 0; virtual void CB9() = 0; virtual void CBA() = 0; virtual void CBB() = 0;
    virtual void CBC() = 0; virtual void CBD() = 0; virtual void CBE() = 0; virtual void CBF() = 0;
    virtual void CC0() = 0; virtual void CC1() = 0; virtual void CC2() = 0; virtual void CC3() = 0;
    virtual void CC4() = 0; virtual void CC5() = 0; virtual void CC6() = 0; virtual void CC7() = 0;
    virtual void CC8() = 0; virtual void CC9() = 0; virtual void CCA() = 0; virtual void CCB() = 0;
    virtual void CCC() = 0; virtual void CCD() = 0; virtual void CCE() = 0; virtual void CCF() = 0;
    virtual void CD0() = 0; virtual void CD1() = 0; virtual void CD2() = 0; virtual void CD3() = 0;
    virtual void CD4() = 0; virtual void CD5() = 0; virtual void CD6() = 0; virtual void CD7() = 0;
    virtual void CD8() = 0; virtual void CD9() = 0; virtual void CDA() = 0; virtual void CDB() = 0;
    virtual void CDC() = 0; virtual void CDD() = 0; virtual void CDE() = 0; virtual void CDF() = 0;
    virtual void CE0() = 0; virtual void CE1() = 0; virtual void CE2() = 0; virtual void CE3() = 0;
    virtual void CE4() = 0; virtual void CE5() = 0; virtual void CE6() = 0; virtual void CE7() = 0;
    virtual void CE8() = 0; virtual void CE9() = 0; virtual void CEA() = 0; virtual void CEB() = 0;
    virtual void CEC() = 0; virtual void CED() = 0; virtual void CEE() = 0; virtual void CEF() = 0;
    virtual void CF0() = 0; virtual void CF1() = 0; virtual void CF2() = 0; virtual void CF3() = 0;
    virtual void CF4() = 0; virtual void CF5() = 0; virtual void CF6() = 0; virtual void CF7() = 0;
    virtual void CF8() = 0; virtual void CF9() = 0; virtual void CFA() = 0; virtual void CFB() = 0;
    virtual void CFC() = 0; virtual void CFD() = 0;
    virtual bool NotifyBehaviorCF0(void* pBehav, bool bFlag) = 0; // +0xCF0 (slot 0x19E)
};

extern "C"
{
    extern void AI_ScriptError1_B6(const char* pszMsg);
    extern AI_ModelInfo08_B6* g_pAIModelInfo_B6;
    extern u8 AI_HashFindEntry_B6(void* pHash, void** ppKey);
    extern void* AI_GetModelHdrB38A40_B6(void* pActor);
    extern void AI_TranslateActTriple_B6(void* pActor, s32 nAct, s32* pA, s32* pB, s32* pC);
    extern void AI_ApplyActivityQuad_B6(void* pActor, s32 nAct, s32 a, s32 b, s32 c);
    extern void AI_SetAnimFlag8F860_B6(void* pActor, s32 nMode);
    extern void AI_LoadStudioHdrB4F170_B6(void* pActor);
    extern bool AI_CheckThreatRange_B6(void* pActor, void* pUnused, f32 flDist);
    extern const char* AI_VariantGetStr_B6(void* pVariant);
    extern void* AI_FindEntByName_B6(void* pUnused1, void* pZero1, const char* pszName, void* pZero2, void* pZero3, void* pZero4);
    extern void AI_SetEnemyRaw_B6(void* pActor, void* pNull, bool bFlag);
    extern void AI_MemoryForgetEnt_B6(void* pMem, void* pEnt);
    extern void* AI_CreateWeaponByName_B6(void* pActor, const char* pszName, void* pSlot);
    extern void AI_EquipCreatedWeapon_B6(void* pActor, void* pWpn);
    extern bool AI_AssaultCheckCondA_B6(void* pBehav);
    extern bool AI_AssaultCheckCondB_B6(void* pBehav);
}

// @decomp va=0x140ebfe40 symbol=CAI_BaseNPC_EnsureIdleActivity_B6 status=cleaned name=CAI_BaseNPC_EnsureIdleActivity_B6 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_EnsureIdleActivity_B6(u8* pActor)
{
    AI_SetAnimFlag8F860_B6(pActor, 2);
    if (*(s32*)(pActor + 0xD04) != 1)
        return;
    if (!*(void**)(pActor + 0xFD8))
    {
        if (g_pAIModelInfo_B6->GetModel08((s32)*(s16*)(pActor + 0xDE)))
            AI_LoadStudioHdrB4F170_B6(pActor);
    }
    u8* pHdr = *(u8**)(pActor + 0xFD8);
    if (!pHdr || !*(void**)(pHdr + 8))
        return;
    *(s32*)(pActor + 0x5AB0) = 2;
    AI_TranslateActTriple_B6(pActor, 2, (s32*)(pActor + 0x5AB4), (s32*)(pActor + 0x5AB8), (s32*)(pActor + 0x5ABC));
}

// @decomp va=0x140e93910 symbol=CAI_BaseNPC_GiveWeaponByName_B6 status=cleaned name=CAI_BaseNPC_GiveWeaponByName subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_BaseNPC_GiveWeaponByName_B6(u8* pActor, const char* pszName)
{
    if (!*(void**)(pActor + 0xFD8))
    {
        const s32 modelIndex = *(s16*)(pActor + 0xDE);
        if (g_pAIModelInfo_B6->GetModel08(modelIndex))
            AI_LoadStudioHdrB4F170_B6(pActor);
    }
    u8* pHdr = *(u8**)(pActor + 0xFD8);
    if (!pHdr || !*(void**)(pHdr + 8))
    {
        const char* pszClass = *(const char**)(pActor + 0x78);
        AI_ScriptErrorStr("Can't give weapon to AI %s with no model", pszClass ? pszClass : "");
        return 0;
    }
    void* pWpn = AI_CreateWeaponByName_B6(pActor, pszName, pActor + 0x1688);
    AI_EquipCreatedWeapon_B6(pActor, pWpn);
    return 1;
}

// ============================================================================
// Wave 4 Batch 7: Cat1 & Big-Barrier AI routines (100..253B)
// ============================================================================

struct AI_BitFlags5A34_B7
{
    u32 pad0 : 6;
    u32 bit06 : 1;
    u32 pad1 : 18;
    u32 bit25 : 1;
    u32 pad2 : 1;
    u32 bit27 : 1;
    u32 pad3 : 4;
};

struct AI_BitFlags5A38_B7
{
    u32 pad0 : 1;
    u32 bit01 : 1;
    u32 pad1 : 30;
};

struct AI_GlobalTime_B7
{
    u8 m_Pad00[0x10];
    f32 m_flCurTime10;            // +0x10
};

struct AI_NetNode_B7
{
    u8 m_Pad00[0x28];
    s32 m_nType28;                // +0x28
    u8 m_nFlags2C;                // +0x2C
    u8 m_Pad2D[0x03];
    s32 m_anHullCaps30[5];        // +0x30
};

struct AI_NetTable_B7
{
    u8 m_Pad00[0x1068];
    s32 m_nNodeCount1068;         // +0x1068
    u32 m_nPad106C;
    AI_NetNode_B7** m_ppNodes1070;// +0x1070
};

struct AI_SettingsRow_B7
{
    u8 m_Pad00[0x7B0];
    f32 m_flRange7B0;             // +0x7B0
    u8 m_Pad7B4[0x11DC];
    f32 m_flThresh1990;           // +0x1990
    u8 m_Pad1994[0xB8];
    u8 m_bFlag1A4C;               // +0x1A4C
    u8 m_Pad1A4D[0x03];
    u8 m_bFlag1A50;               // +0x1A50
    u8 m_Pad1A51[0x3BF];
};
static_assert(sizeof(AI_SettingsRow_B7) == 0x1E10, "AI_SettingsRow_B7");

struct AI_TreeEntry24_B7
{
    u64 m_nPad00;
    u64 m_nPad08;
    u8* m_pObj10;                 // +0x10
};
static_assert(sizeof(AI_TreeEntry24_B7) == 0x18, "AI_TreeEntry24_B7");

struct AI_SymEntry24_B7
{
    u64 m_nPad00;
    u64 m_nPad08;
    const char* m_pszStr10;       // +0x10
};
static_assert(sizeof(AI_SymEntry24_B7) == 0x18, "AI_SymEntry24_B7");

struct AI_MotorOwnerVTable_B7
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0;
    virtual void* GetEnemy3F8() = 0; // +0x3F8
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0;
    virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0;
    virtual void VCC() = 0; virtual void VCD() = 0; virtual void VCE() = 0; virtual void VCF() = 0;
    virtual void VD0() = 0; virtual void VD1() = 0; virtual void VD2() = 0; virtual void VD3() = 0;
    virtual void VD4() = 0; virtual void VD5() = 0; virtual void VD6() = 0; virtual void VD7() = 0;
    virtual void VD8() = 0; virtual void VD9() = 0; virtual void VDA() = 0; virtual void VDB() = 0;
    virtual void VDC() = 0; virtual void VDD() = 0; virtual void VDE() = 0; virtual void VDF() = 0;
    virtual void VE0() = 0; virtual void VE1() = 0; virtual void VE2() = 0; virtual void VE3() = 0;
    virtual void VE4() = 0; virtual void VE5() = 0; virtual void VE6() = 0; virtual void VE7() = 0;
    virtual void VE8() = 0; virtual void VE9() = 0; virtual void VEA() = 0; virtual void VEB() = 0;
    virtual void VEC() = 0; virtual void VED() = 0; virtual void VEE() = 0; virtual void VEF() = 0;
    virtual void VF0() = 0; virtual void VF1() = 0; virtual void VF2() = 0; virtual void VF3() = 0;
    virtual void VF4() = 0; virtual void VF5() = 0; virtual void VF6() = 0; virtual void VF7() = 0;
    virtual void VF8() = 0; virtual void VF9() = 0; virtual void VFA() = 0; virtual void VFB() = 0;
    virtual void VFC() = 0; virtual void VFD() = 0; virtual void VFE() = 0; virtual void VFF() = 0;
    virtual void V100() = 0; virtual void V101() = 0; virtual void V102() = 0; virtual void V103() = 0;
    virtual void V104() = 0; virtual void V105() = 0; virtual void V106() = 0; virtual void V107() = 0;
    virtual void V108() = 0; virtual void V109() = 0; virtual void V10A() = 0; virtual void V10B() = 0;
    virtual void V10C() = 0; virtual void V10D() = 0; virtual void V10E() = 0; virtual void V10F() = 0;
    virtual void V110() = 0; virtual void V111() = 0; virtual void V112() = 0;
    virtual f32 GetMaxSpeed898() = 0; // +0x898
    virtual void V114() = 0; virtual void V115() = 0;
    virtual bool CheckMoveDone8B0() = 0; // +0x8B0
    virtual void GetSeqMove8B8(void* pHdr, s32 nSeq) = 0; // +0x8B8
    virtual void V118() = 0; virtual void V119() = 0; virtual void V11A() = 0; virtual void V11B() = 0;
    virtual void V11C() = 0; virtual void V11D() = 0; virtual void V11E() = 0; virtual void V11F() = 0;
    virtual void V120() = 0; virtual void V121() = 0; virtual void V122() = 0; virtual void V123() = 0;
    virtual void V124() = 0; virtual void V125() = 0; virtual void V126() = 0; virtual void V127() = 0;
    virtual void V128() = 0; virtual void V129() = 0; virtual void V12A() = 0; virtual void V12B() = 0;
    virtual void V12C() = 0; virtual void V12D() = 0; virtual void V12E() = 0; virtual void V12F() = 0;
    virtual void V130() = 0; virtual void V131() = 0; virtual void V132() = 0; virtual void V133() = 0;
    virtual void V134() = 0; virtual void V135() = 0; virtual void V136() = 0; virtual void V137() = 0;
    virtual void V138() = 0; virtual void V139() = 0; virtual void V13A() = 0; virtual void V13B() = 0;
    virtual void V13C() = 0; virtual void V13D() = 0; virtual void V13E() = 0; virtual void V13F() = 0;
    virtual void V140() = 0; virtual void V141() = 0; virtual void V142() = 0; virtual void V143() = 0;
    virtual void V144() = 0; virtual void V145() = 0; virtual void V146() = 0; virtual void V147() = 0;
    virtual void V148() = 0; virtual void V149() = 0; virtual void V14A() = 0; virtual void V14B() = 0;
    virtual void V14C() = 0; virtual void V14D() = 0; virtual void V14E() = 0; virtual void V14F() = 0;
    virtual void V150() = 0; virtual void V151() = 0; virtual void V152() = 0; virtual void V153() = 0;
    virtual void V154() = 0; virtual void V155() = 0; virtual void V156() = 0; virtual void V157() = 0;
    virtual void V158() = 0; virtual void V159() = 0; virtual void V15A() = 0; virtual void V15B() = 0;
    virtual void V15C() = 0; virtual void V15D() = 0; virtual void V15E() = 0; virtual void V15F() = 0;
    virtual void V160() = 0; virtual void V161() = 0; virtual void V162() = 0; virtual void V163() = 0;
    virtual void V164() = 0; virtual void V165() = 0; virtual void V166() = 0; virtual void V167() = 0;
    virtual void V168() = 0; virtual void V169() = 0; virtual void V16A() = 0; virtual void V16B() = 0;
    virtual void V16C() = 0; virtual void V16D() = 0; virtual void V16E() = 0; virtual void V16F() = 0;
    virtual void V170() = 0; virtual void V171() = 0; virtual void V172() = 0; virtual void V173() = 0;
    virtual void V174() = 0; virtual void V175() = 0; virtual void V176() = 0; virtual void V177() = 0;
    virtual void V178() = 0; virtual void V179() = 0; virtual void V17A() = 0; virtual void V17B() = 0;
    virtual void V17C() = 0; virtual void V17D() = 0; virtual void V17E() = 0; virtual void V17F() = 0;
    virtual void V180() = 0; virtual void V181() = 0; virtual void V182() = 0; virtual void V183() = 0;
    virtual void V184() = 0; virtual void V185() = 0; virtual void V186() = 0; virtual void V187() = 0;
    virtual void V188() = 0; virtual void V189() = 0; virtual void V18A() = 0; virtual void V18B() = 0;
    virtual void V18C() = 0; virtual void V18D() = 0; virtual void V18E() = 0;
    virtual s32 TranslateSchedC78(s32 a, s32 b, void* c) = 0; // +0xC78
    virtual s32 GetSchedIdxC80(s32 nId) = 0; // +0xC80
    virtual void V191() = 0;
    virtual void RunTaskC90(void* pTask) = 0; // +0xC90
    virtual void V193() = 0; virtual void V194() = 0; virtual void V195() = 0; virtual void V196() = 0;
    virtual void V197() = 0; virtual void V198() = 0; virtual void V199() = 0; virtual void V19A() = 0;
    virtual void V19B() = 0; virtual void V19C() = 0; virtual void V19D() = 0;
    virtual bool OnBehavEventCF0(void* pBehav, u8 bFlag) = 0; // +0xCF0
    virtual void V19F() = 0; virtual void V1A0() = 0; virtual void V1A1() = 0; virtual void V1A2() = 0;
    virtual void V1A3() = 0; virtual void V1A4() = 0; virtual void V1A5() = 0; virtual void V1A6() = 0;
    virtual void V1A7() = 0; virtual void V1A8() = 0; virtual void V1A9() = 0;
    virtual void* GetTargetPosD50() = 0; // +0xD50
};

struct AI_SchedEntryB8_B7
{
    u8 m_Data[0xB8];
};
static_assert(sizeof(AI_SchedEntryB8_B7) == 0xB8, "AI_SchedEntryB8_B7");

struct AI_SQHolder_B7
{
    u64 m_nPad00;
    u8* m_pVM08;                  // +0x08
};

struct AI_BoneMat48_B7
{
    f32 m[3][4];
};

extern "C"
{
    extern AI_NetNode_B7 g_AINullNode_B7;
    extern AI_GlobalTime_B7* g_pAIGlobalTime_B7;
    extern AI_SettingsRow_B7* g_pAISettingsTable_B7;
    extern AI_SymEntry24_B7* g_pAISymTable_B7;
    extern AI_SchedEntryB8_B7 g_aAISchedTable_B7[];
    extern AI_SQHolder_B7* g_pAISQHolder_B7;
    extern f32 g_flAIHintDelay_B7;
    extern f32 g_flAIUnityOne_B7;
    extern f32 g_aflAIHullHeightStep64_B7[];
    extern bool AI_CheckCanAttack_B7(u8* pActor);
    extern u8 AI_TreeLookup_B7(void* pTree, u64* pKey);
    extern u16 AI_GetInvalidSym_B7();
    extern bool AI_HasActiveScript_B7(u8* pActor);
    extern u8* AI_GetSquadSlotMask_B7(void* pSquad, void* pEnemy);
    extern void AI_NavCheckStepA_B7(u8* pActor);
    extern bool AI_NavCheckStepB_B7(u8* pActor);
    extern bool AI_CheckEnemyInCone_B7(u8* pActor);
    extern bool AI_CheckEnemyVisible_B7(u8* pActor, void* pTarget);
    extern void AI_MotorStepA_B7(u8* pMotor, void* pArg1, void* pArg2);
    extern f32 AI_MotorGetTurnRate_B7(u8* pMotor);
    extern s32 AI_MotorStepMove_B7(u8* pMotor, void* pArg1, f32 flSpeed, f32 flTurn, void* pArg2);
    extern f32 AI_GetSeqDurByName_B7(const char* pszName);
    extern f32 AI_GetSeqDuration_B7(u8* pActor, void* pHdr, s32 nSeq);
    extern void AI_GetNodeOriginHull_B7(AI_NetNode_B7* pNode, Vector* pOut, s32 nHull);
    extern bool AI_NavCheckClearance_B7(void* pProbe, Vector* pPos, s32 nMask);
    extern bool AI_NavCheckReachable_B7(u8* pNav, Vector* pPos, s32 nMask);
    extern bool AI_GetAssaultBehav_B7(u8* pActor, u8** ppOut);
    extern void AI_SQReleaseObj_B7(void* pShared4050, void* pObj);
    extern void AI_SQFreeMem_B7(void* pObj, u64 nBytes);
    extern void* AI_SQBindCallback_B7(AI_SQHolder_B7* pHolder, const char* pszName, const char* pszSig, s32 nZero);
    extern s32 AI_LookupHeadBone_B7(u8* pActor);
    extern void AI_GetBoneTransform_B7(u8* pActor, s32 nBone, AI_BoneMat48_B7* pMat);
}

// @decomp va=0x140f054f0 symbol=CAI_Motor_ApplySeqMove_B7 status=cleaned name=CAI_Motor_ApplySeqMove_B7 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Motor_ApplySeqMove_B7(u8* pMotor, s32 nSeq)
{
    u8* pOwner = *(u8**)(pMotor + 8);
    if (!*(void**)(pOwner + 0xFD8))
    {
        if (g_pAIModelInfo_B6->GetModel08((s32)*(s16*)(pOwner + 0xDE)))
            AI_LoadStudioHdrB4F170_B6(pOwner);
    }
    u8* pHdr = *(u8**)(pOwner + 0xFD8);
    if (!pHdr || !*(void**)(pHdr + 8))
        pHdr = 0;
    ((AI_MotorOwnerVTable_B7*)pOwner)->GetSeqMove8B8(pHdr, nSeq);
}

// @decomp va=0x140f04890 symbol=CAI_Motor_MoveStep16_B7 status=cleaned name=CAI_Motor_MoveStep16 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_Motor_MoveStep16_B7(u8* pMotor, void* pArg1, void* pArg2)
{
    AI_MotorStepA_B7(pMotor, pArg1, pArg2);
    f32 flSpeed = (*(AI_MotorOwnerVTable_B7**)(pMotor + 8))->GetMaxSpeed898();
    f32 flTurn = AI_MotorGetTurnRate_B7(pMotor);
    return AI_MotorStepMove_B7(pMotor, pArg1, flSpeed, flTurn, pArg2);
}

// @decomp va=0x140e9cea0 symbol=CAI_BaseNPC_GetRemainingSeqTime_B7 status=cleaned name=CAI_BaseNPC_GetRemainingSeqTime_B7 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_BaseNPC_GetRemainingSeqTime_B7(u8* pActor, const char* pszSeqName)
{
    if (*pszSeqName)
        return AI_GetSeqDurByName_B7(pszSeqName);
    s32 nSeq = *(s32*)(pActor + 0xFE0);
    f32 flRem = g_flAIUnityOne_B7 - *(f32*)(pActor + 0xFE4);
    if (!*(void**)(pActor + 0xFD8))
    {
        const s32 modelIndex = *(s16*)(pActor + 0xDE);
        if (g_pAIModelInfo_B6->GetModel08(modelIndex))
            AI_LoadStudioHdrB4F170_B6(pActor);
    }
    u8* pHdr = *(u8**)(pActor + 0xFD8);
    if (!pHdr || !*(void**)(pHdr + 8))
        pHdr = 0;
    return AI_GetSeqDuration_B7(pActor, pHdr, nSeq) * flRem;
}

// ============================================================================
// Wave 4 Batch 8: AI Squirrel Bindings, Straight-Line Ctors & Compact Helpers
// ============================================================================

struct AI_SQShared_B8
{
    u8 m_Pad0000[0x4428];
    void* m_pErrHandler4428;      // +0x4428
    u8 m_Pad4430[0x08];
    s32 m_nErrorCount4438;        // +0x4438
};

struct AI_SQSlot16_B8
{
    u32 m_nType00;
    u32 m_nPad04;
    union { s32 m_nInt08; f32 m_flFloat08; u8* m_pObj08; u64 m_nRaw08; };
};
static_assert(sizeof(AI_SQSlot16_B8) == 0x10, "AI_SQSlot16_B8");

struct AI_SQVM_B8
{
    u8 m_Pad00[0x58];
    AI_SQSlot16_B8* m_pStack58;   // +0x58
    AI_SQShared_B8* m_pShared60;  // +0x60
};

struct AI_VTableCompact_B8
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual bool IsActive60() = 0; // +0x60
    virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void* Call240() = 0; // +0x240
    virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0; virtual void V4C() = 0;
    virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0; virtual void V50() = 0;
    virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0; virtual void V54() = 0;
    virtual bool IsMoving2A8() = 0; // +0x2A8
    virtual void V56() = 0; virtual void V57() = 0; virtual void V58() = 0; virtual void V59() = 0;
    virtual void V5A() = 0; virtual void V5B() = 0; virtual void V5C() = 0;
    virtual bool IsAlive2E8() = 0; // +0x2E8
};

struct AI_BitFlags5A34_10_B8 { u32 lo : 10; u32 b : 1; u32 hi : 21; };
struct AI_BitFlags5A38_15_B8 { u32 lo : 15; u32 b : 1; u32 hi : 16; };
struct AI_BitFlags5A38_21_B8 { u32 lo : 21; u32 b : 1; u32 hi : 10; };

struct AI_VTableDirty6F8_B8
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0;
    virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0;
    virtual void VCC() = 0; virtual void VCD() = 0; virtual void VCE() = 0; virtual void VCF() = 0;
    virtual void VD0() = 0; virtual void VD1() = 0; virtual void VD2() = 0; virtual void VD3() = 0;
    virtual void VD4() = 0; virtual void VD5() = 0; virtual void VD6() = 0; virtual void VD7() = 0;
    virtual void VD8() = 0; virtual void VD9() = 0; virtual void VDA() = 0; virtual void VDB() = 0;
    virtual void VDC() = 0; virtual void VDD() = 0; virtual void VDE() = 0;
    virtual void NotifyFieldDirty6F8(void* pField) = 0; // +0x6F8
};

struct AI_SettingsRowExt_B8
{
    u8 m_Pad00[0x10DC];
    s32 m_nFlagIdx10DC;           // +0x10DC
    u8 m_Pad10E0[0xD30];
};
static_assert(sizeof(AI_SettingsRowExt_B8) == 0x1E10, "AI_SettingsRowExt_B8");

extern "C"
{
    extern bool AI_SQGetEntity_B8(AI_SQVM_B8* pVM, u8** ppEnt);
    extern void AI_SQPushString_B8(AI_SQVM_B8* pVM, const char* pszStr, s32 nLen);
    extern void AI_SQPushStringAlt_B8(AI_SQVM_B8* pVM, const char* pszStr, s32 nLen);
    extern void AI_SQReportError_B8(void* pHandler, AI_SQVM_B8* pVM);
    extern u8 g_AISQEntTag_B8[];
    extern void* AI_SQResolveEntArg_B8(AI_SQVM_B8* pVM, AI_SQSlot16_B8* pSlot, void* pTag);

    extern const char* AI_SQStrGet_01(u8* pEnt);
    extern const char* AI_SQStrGet_02(u8* pEnt);
    extern const char* AI_SQStrGet_03(u8* pEnt);
    extern const char* AI_SQStrGet_04(u8* pEnt);
    extern const char* AI_SQStrGet_05(u8* pEnt);
    extern const char* AI_SQStrGet_06(u8* pEnt);
    extern const char* AI_SQStrGet_07(u8* pEnt);
    extern const char* AI_SQStrGet_08(u8* pEnt);
    extern const char* AI_SQStrGet_09(u8* pEnt);
    extern const char* AI_SQStrGet_10(u8* pEnt);
    extern const char* AI_SQStrGet_11(u8* pEnt);
    extern const char* AI_SQStrGet_12(u8* pEnt);
    extern const char* AI_SQStrGet_13(u8* pEnt);
    extern const char* AI_SQStrGet_14(u8* pEnt);
    extern const char* AI_SQStrGet_15(u8* pEnt);
    extern const char* AI_SQStrGet_16(u8* pEnt);
    extern const char* AI_SQStrGetById_B8(s32 nId);
    extern const char** AI_SQStrGetRefA_B8(u8* pEnt, const char** pOut);
    extern const char** AI_SQStrGetRefB_B8(u8* pEnt, const char** pOut, const char* pszKey);
    extern void AI_SQSetEnt_01(u8* pEnt, void* pArg);
    extern void AI_SQSetEnt_02(u8* pEnt, void* pArg);
    extern void AI_SQSetEnt_03(u8* pEnt, void* pArg);
    extern void AI_SQSetEnt_04(u8* pEnt, void* pArg);
    extern void AI_SQSetEntInt_01(u8* pEnt, void* pArg, s32 nVal);
    extern void AI_SQSetEntInt_02(u8* pEnt, void* pArg, s32 nVal);

    extern bool AI_GetFollowBehav_B8(u8* pActor, u8** ppOut);
    extern const Vector* AI_GetAssaultGoalPos_B8(u8* pBehav);
    extern const Vector* AI_GetSquadCenter_B8(u8* pSquad);
    extern void AI_NavSetGoal5_B8(u8* pNav, s32 nType);
    extern void AI_PostFlyerSetup_B8(u8* pActor);
    extern void AI_ComputeMoveGoal_B8(u8* pActor, void* pA, void* pB, void* pOut1, void* pOut2);
    extern void AI_StartScriptedMove_B8(u8* pActor, s32 nAct, void* pOut1, void* pOut2, f32 flTime);
    extern void AI_PostScriptedMove_B8(u8* pActor);
    extern u8* AI_FindSquad_B8(void* pMgr, const char* pszName);
    extern u8* AI_CreateSquad_B8(void* pGlobalMgr, const char* pszName);
    extern void AI_SquadAddMember_B8(u8* pSquad, void* pMember);
    extern u8 g_AISquadGlobalMgr_B8[];
    extern void AI_BaseSpawnAnim_B8(u8* pActor, void* a, void* b, void* c, u8 d, u8 e, u8 f, u8 g);
    extern void* AI_CreateWeaponEx_B8(u8* pActor, void* pSlot, u8 nFlag, const char* pszName, u8 bA, u8 bB, u8 bC, s32 nD);
    extern void AI_EquipWeaponTail_B8(u8* pActor, void* pWpn);
    extern void AI_BaseCombatantCtor_B8(u8* pThis);
    extern void AI_AssaultBehavCtor_B8(u8* pThis);
    extern void AI_FollowBehavCtor_B8(u8* pThis);
    extern void* g_AICombatantVt0_B8[];
    extern void* g_AICombatantVt1_B8[];
    extern void* g_AICombatantVt2_B8[];
    extern void* g_AIBehavVtA0_B8[];
    extern void* g_AIBehavVtA1_B8[];
    extern void* g_AIBehavVtB0_B8[];
    extern void* g_AIBehavVtB1_B8[];
    extern AI_NetTable_B7* g_pAINetGlobal_B8;
    extern void** g_ppAINodeZones_B8;
    extern s32 AI_GetEntTeam_B8(void* pEnt);
    extern AI_SettingsRowExt_B8* g_pAISettingsExt_B8;
    extern bool AI_CheckMoveReady_B8(u8* pActor);
    extern void AI_RunMoveUpdate_B8(u8* pActor);
    extern u8* AI_FactoryCreateInner_B8(void* pFactory);
    extern void AI_ClearLookTargetTail_B8(u8* pActor);
}

#define DEFINE_AI_SQBIND_GETSTR(VA, SYM, HELPER) \
    /* @decomp va=VA symbol=SYM status=cleaned subsys=ai_and_nav */ \
    extern "C" DECOMP_NOINLINE s32 SYM(AI_SQVM_B8* pVM) \
    { \
        u8* pEnt; \
        if (!AI_SQGetEntity_B8(pVM, &pEnt)) \
            return -1; \
        const char* psz = HELPER(pEnt); \
        s32 nRet = -1; \
        AI_SQPushString_B8(pVM, psz, -1); \
        AI_SQShared_B8* pShared = pVM->m_pShared60; \
        if (pShared->m_nErrorCount4438 != 0) \
        { \
            AI_SQReportError_B8(pShared->m_pErrHandler4428, pVM); \
            return nRet; \
        } \
        nRet = 1; \
        return nRet; \
    }

// --- Assault / Follow Behavior Setter/Getter Family ---

extern "C" void AI_ScriptError2_B8(const char* pszFmt, const char* pszArg);

// --- Straight-line AI constructors, motors & helpers ---

// --- Cat2 & Arch4 Compact AI Helpers ---

// @decomp va=0x140f2a8a0 symbol=CAI_Network_GetNodeZone_B8 status=cleaned name=CAI_Network_GetNodeZone_B8 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_Network_GetNodeZone_B8(s32 nNodeIdx)
{
    u8* pNode;
    if (nNodeIdx >= 0 && nNodeIdx < g_pAINetGlobal_B8->m_nNodeCount1068)
        pNode = (u8*)g_pAINetGlobal_B8->m_ppNodes1070[nNodeIdx];
    else if (g_pAINetGlobal_B8->m_nNodeCount1068 == 0)
        pNode = (u8*)&g_AINullNode_B7;
    else
        pNode = (u8*)g_pAINetGlobal_B8->m_ppNodes1070[0];
    s32 nZone = *(s32*)(pNode + 0x80);
    if (nZone == -1)
        return 0;
    return g_ppAINodeZones_B8[nZone];
}

// @decomp va=0x140ebffe0 symbol=CAI_BaseNPC_ResetRouteGoal_B8 status=cleaned name=CAI_BaseNPC_ResetRouteGoal_B8 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ResetRouteGoal_B8(u8* pActor)
{
    *(s32*)(*(u8**)(*(u8**)(pActor + 0x5C28) + 0x40) + 0x64) = -1;
}

// @decomp va=0x140e830d0 symbol=CAI_BaseNPC_ClearMoveBits_B8 status=cleaned name=CAI_BaseNPC_ClearMoveBits subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ClearMoveBits_B8(u8* pActor)
{
    *(u32*)(pActor + 0x6658) &= ~3u;
    *(u32*)(pActor + 0x230) |= 0x10000000u;
}




// ============================================================================
// Wave 4 Batch 9: AI Constructors, RBTree Rotations & Clones
// ============================================================================

struct AI_RBNode12_B9
{
    u16 m_wLeft00;
    u16 m_wRight02;
    u16 m_wParent04;
    u16 m_wTag06;
    u32 m_nVal08;
};
static_assert(sizeof(AI_RBNode12_B9) == 0x0C, "AI_RBNode12_B9");

struct AI_RBTree_B9
{
    u64 m_nPad00;
    AI_RBNode12_B9* m_pNodes08;
    u8 m_Pad10[0x10];
    u16 m_wRoot20;
};

struct AI_SortedNameEntry16_B9
{
    s32 m_nKey00;
    u32 m_nPad04;
    const char* m_pszName08;
};
static_assert(sizeof(AI_SortedNameEntry16_B9) == 0x10, "AI_SortedNameEntry16_B9");

struct AI_BehavFloatVTable_B9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0;
    virtual f32 GetFloat70() = 0; // +0x70
};

struct AI_EnemyFlag2F0_B9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0;
    virtual bool IsFlag2F0() = 0; // +0x2F0
};

struct AI_Vec9E0VTable_B9
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0;
    virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0;
    virtual void VCC() = 0; virtual void VCD() = 0; virtual void VCE() = 0; virtual void VCF() = 0;
    virtual void VD0() = 0; virtual void VD1() = 0; virtual void VD2() = 0; virtual void VD3() = 0;
    virtual void VD4() = 0; virtual void VD5() = 0; virtual void VD6() = 0; virtual void VD7() = 0;
    virtual void VD8() = 0; virtual void VD9() = 0; virtual void VDA() = 0; virtual void VDB() = 0;
    virtual void VDC() = 0; virtual void VDD() = 0; virtual void VDE() = 0; virtual void VDF() = 0;
    virtual void VE0() = 0; virtual void VE1() = 0; virtual void VE2() = 0; virtual void VE3() = 0;
    virtual void VE4() = 0; virtual void VE5() = 0; virtual void VE6() = 0; virtual void VE7() = 0;
    virtual void VE8() = 0; virtual void VE9() = 0; virtual void VEA() = 0; virtual void VEB() = 0;
    virtual void VEC() = 0; virtual void VED() = 0; virtual void VEE() = 0; virtual void VEF() = 0;
    virtual void VF0() = 0; virtual void VF1() = 0; virtual void VF2() = 0; virtual void VF3() = 0;
    virtual void VF4() = 0; virtual void VF5() = 0; virtual void VF6() = 0; virtual void VF7() = 0;
    virtual void VF8() = 0; virtual void VF9() = 0; virtual void VFA() = 0; virtual void VFB() = 0;
    virtual void VFC() = 0; virtual void VFD() = 0; virtual void VFE() = 0; virtual void VFF() = 0;
    virtual void V100() = 0; virtual void V101() = 0; virtual void V102() = 0; virtual void V103() = 0;
    virtual void V104() = 0; virtual void V105() = 0; virtual void V106() = 0; virtual void V107() = 0;
    virtual void V108() = 0; virtual void V109() = 0; virtual void V10A() = 0; virtual void V10B() = 0;
    virtual void V10C() = 0; virtual void V10D() = 0; virtual void V10E() = 0; virtual void V10F() = 0;
    virtual void V110() = 0; virtual void V111() = 0; virtual void V112() = 0; virtual void V113() = 0;
    virtual void V114() = 0; virtual void V115() = 0; virtual void V116() = 0; virtual void V117() = 0;
    virtual void V118() = 0; virtual void V119() = 0; virtual void V11A() = 0; virtual void V11B() = 0;
    virtual void V11C() = 0; virtual void V11D() = 0; virtual void V11E() = 0; virtual void V11F() = 0;
    virtual void V120() = 0; virtual void V121() = 0; virtual void V122() = 0; virtual void V123() = 0;
    virtual void V124() = 0; virtual void V125() = 0; virtual void V126() = 0; virtual void V127() = 0;
    virtual void V128() = 0; virtual void V129() = 0; virtual void V12A() = 0; virtual void V12B() = 0;
    virtual void V12C() = 0; virtual void V12D() = 0; virtual void V12E() = 0; virtual void V12F() = 0;
    virtual void V130() = 0; virtual void V131() = 0; virtual void V132() = 0; virtual void V133() = 0;
    virtual void V134() = 0; virtual void V135() = 0; virtual void V136() = 0; virtual void V137() = 0;
    virtual void V138() = 0; virtual void V139() = 0; virtual void V13A() = 0; virtual void V13B() = 0;
    virtual Vector* GetDir9E0(Vector* pOut) = 0; // +0x9E0 (slot 0x13C)
};

extern "C"
{
    extern AI_RBNode12_B9* AI_RBGetNode12_B9(AI_RBTree_B9* pTree, u16 wIdx);
    extern AI_SortedNameEntry16_B9 g_aAISortedNames_B9[16];
    extern void* g_AIAssaultVt0_B9[];
    extern void* g_AIAssaultVt1_B9[];
    extern void* g_AIAssaultVt2_B9[];
    extern void* g_AIFollowVt0_B9[];
    extern void* g_AIFollowVt1_B9[];
    extern Vector g_vecAIZero_B9;
    extern f32 g_flAIOne_B9;
    extern f32 g_flAIEps_B9;
}

// @decomp va=0x140edfc40 symbol=CAI_AssaultBehavior_Ctor_B9 status=cleaned name=CAI_AssaultBehavior_Ctor_B9 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8* CAI_AssaultBehavior_Ctor_B9(u8* pThis)
{
    *(volatile u64*)(pThis + 0x08) = 0;
    *(volatile u64*)(pThis + 0x18) = 0;
    *(volatile u64*)(pThis + 0x20) = 0;
    *(volatile u64*)(pThis + 0x28) = 0;
    *(volatile u32*)(pThis + 0x30) = 0;
    *(void* volatile*)(pThis) = g_AIAssaultVt0_B9;
    *(void* volatile*)(pThis + 0x10) = g_AIAssaultVt1_B9;
    *(volatile u32*)(pThis + 0x4C) = 0;
    *(volatile u64*)(pThis + 0x40) = 0;
    *(volatile u8*)(pThis + 0x48) = 0;
    *(volatile u32*)(pThis + 0x5C) = 0xFFFFFFFFu;
    *(volatile u32*)(pThis + 0xC8) = 0;
    *(volatile u32*)(pThis + 0xD8) = 0xFFFFFFFFu;
    *(volatile u32*)(pThis + 0xDC) = 0;
    *(void* volatile*)(pThis + 0xC0) = g_AIAssaultVt2_B9;
    *(volatile f32*)(pThis + 0x50) = g_vecAIZero_B9.x;
    *(volatile f32*)(pThis + 0x54) = g_vecAIZero_B9.y;
    *(volatile f32*)(pThis + 0x58) = g_vecAIZero_B9.z;
    *(volatile u32*)(pThis + 0x5C) = 0xFFFFFFFFu;
    *(volatile u32*)(pThis + 0x4C) = 1;
    *(volatile f32*)(pThis + 0xA4) = 1024.0f;
    *(volatile u64*)(pThis + 0xA8) = 0x44800000ULL;
    *(volatile f32*)(pThis + 0xA0) = 400.0f;
    *(volatile u64*)(pThis + 0x98) = 0;
    return pThis;
}


// ============================================================================
// Wave 4 Batch 10: Straight-Line br=0 AI Constructors & Compact Helpers
// ============================================================================

struct AI_SubNavReset_B10
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0;
    virtual void Reset50() = 0; // +0x50
};

struct AI_BitFlags5A38_10_B10 { u32 lo : 10; u32 b : 1; u32 hi : 21; };
struct AI_BitFlags5A38_13_B10 { u32 lo : 13; u32 b : 1; u32 hi : 18; };

struct AI_VTableShift10_B10
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0;
    virtual void Call18() = 0;
    virtual void Call20() = 0;
    virtual void Call28() = 0;
    virtual void Call30() = 0;
};

extern "C"
{
    extern void AI_BaseNPCCtor_B10(u8* pThis);
    extern void AI_FlyerSubCtor_B10(u8* pSub);
    extern void AI_FollowBehavCtor_B10(u8* pSub);
    extern __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void* pCs, u32 nSpin);
    extern void* g_AIFlyerVt0_B10[];
    extern void* g_AIFlyerVt1_B10[];
    extern void* g_AIFlyerVt2_B10[];
    extern void* g_AIFlyerBehavA0_B10[];
    extern void* g_AIFlyerBehavA1_B10[];
    extern void* g_AIFlyerBehavA2_B10[];
    extern void* g_AIFlyerBehavB0_B10[];
    extern void* g_AIFlyerBehavB1_B10[];
    extern void* g_AIFlyerBehavC0_B10[];
    extern void* g_AIFlyerBehavC1_B10[];
    extern void* g_AICombatVt0_B10[];
    extern void* g_AICombatVt1_B10[];
    extern void* g_AICombatVt2_B10[];
    extern void* g_AICombatSubVt_B10[];
    extern Vector g_vecAIZero2_B10;
    extern Vector g_vecAIZero3_B10;
    extern Vector g_vecAIMax_B10;
    extern Vector g_vecAIMin_B10;

    extern void AI_NodeGetPos_B10(void* pNode, Vector* pOut, s32 nHull);
    extern void AI_FlyerSubDtor_B10(u8* pSub);
    extern void AI_BaseNPCDtor_B10(u8* pThis);
    extern void AI_RangeOp_B10(u8* pStart, u8* pEnd, s64 nCount, u8 bFlag);
    extern void AI_PostClearBits_B10(u8* pThis);
    extern void AI_ThunkTarget1_B10(u8* pThis);
    extern void AI_ThunkTarget2_B10(u8* pThis);
    extern void AI_ThunkTarget3_B10(u8* pThis);
}

// @decomp va=0x140e82410 symbol=CAI_BaseCombatant_Ctor_B10 status=cleaned name=CAI_BaseCombatant_Ctor_B10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8* CAI_BaseCombatant_Ctor_B10(u8* pThis)
{
    AI_BaseNPCCtor_B10(pThis);
    *(void* volatile*)(pThis) = g_AICombatVt0_B10;
    *(void* volatile*)(pThis + 0x5960) = g_AICombatVt1_B10;
    *(void* volatile*)(pThis + 0x5968) = g_AICombatVt2_B10;
    InitializeCriticalSectionAndSpinCount(pThis + 0x6680, 0xFA0u);
    *(volatile u32*)(pThis + 0x66CC) = 0xFFFFFFFFu;
    *(volatile u64*)(pThis + 0x66D0) = 0;
    *(volatile u64*)(pThis + 0x66D8) = 0;
    *(volatile u64*)(pThis + 0x66E0) = 0;
    *(volatile u32*)(pThis + 0x66E8) = 0;
    *(volatile u64*)(pThis + 0x66F0) = 0;
    *(volatile u64*)(pThis + 0x66F8) = 0;
    *(volatile u64*)(pThis + 0x6700) = 0;
    *(volatile u32*)(pThis + 0x6708) = 0;
    *(volatile u32*)(pThis + 0x6720) = 0;
    *(volatile u32*)(pThis + 0x6730) = 0xFFFFFFFFu;
    *(volatile u32*)(pThis + 0x6734) = 0;
    *(void* volatile*)(pThis + 0x6718) = g_AICombatSubVt_B10;
    *(volatile u64*)(pThis + 0x6740) = 0xFFFFFFFFFFFFFFFFULL;
    *(volatile u32*)(pThis + 0x6658) = 0;
    *(volatile f32*)(pThis + 0x665C) = g_vecAIZero_B9.x;
    *(volatile f32*)(pThis + 0x6660) = g_vecAIZero_B9.y;
    *(volatile f32*)(pThis + 0x6664) = g_vecAIZero_B9.z;
    *(volatile f32*)(pThis + 0x6668) = g_vecAIZero2_B10.x;
    *(volatile f32*)(pThis + 0x666C) = g_vecAIZero2_B10.y;
    *(volatile f32*)(pThis + 0x6670) = g_vecAIZero2_B10.z;
    *(volatile f32*)(pThis + 0x6674) = g_vecAIZero3_B10.x;
    *(volatile f32*)(pThis + 0x6678) = g_vecAIZero3_B10.y;
    *(volatile f32*)(pThis + 0x667C) = g_vecAIZero3_B10.z;
    *(volatile u32*)(pThis + 0x66CC) = 0xFFFFFFFFu;
    *(volatile u8*)(pThis + 0x6754) = 0;
    return pThis;
}

// @decomp va=0x140e81620 symbol=AI_AdjThunk10_18_B10 status=cleaned name=AI_AdjThunk10_18 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_AdjThunk10_18_B10(u8* pThis)
{
    ((AI_VTableShift10_B10*)(pThis - 0x10))->Call18();
}

// @decomp va=0x140e81630 symbol=AI_AdjThunk10_20_B10 status=cleaned name=AI_AdjThunk10_20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_AdjThunk10_20_B10(u8* pThis)
{
    ((AI_VTableShift10_B10*)(pThis - 0x10))->Call20();
}

// @decomp va=0x140e81640 symbol=AI_AdjThunk10_28_B10 status=cleaned name=AI_AdjThunk10_28 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_AdjThunk10_28_B10(u8* pThis)
{
    ((AI_VTableShift10_B10*)(pThis - 0x10))->Call28();
}

// @decomp va=0x140e81650 symbol=AI_AdjThunk10_30_B10 status=cleaned name=AI_AdjThunk10_30 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_AdjThunk10_30_B10(u8* pThis)
{
    ((AI_VTableShift10_B10*)(pThis - 0x10))->Call30();
}

// @decomp va=0x140e825f0 symbol=AI_ClearBitsAndTail_B10 status=cleaned name=AI_ClearBitsAndTail subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ClearBitsAndTail_B10(u8* pThis)
{
    *(u32*)(pThis + 0x6658) &= ~3u;
    AI_PostClearBits_B10(pThis);
}

// @decomp va=0x140ede070 symbol=AI_AdjThunk5968_1_B10 status=cleaned name=AI_AdjThunk5968_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_AdjThunk5968_1_B10(u8* pThis)
{
    AI_ThunkTarget1_B10(pThis - 0x5968);
}

// @decomp va=0x140ede080 symbol=AI_AdjThunk5968_2_B10 status=cleaned name=AI_AdjThunk5968_2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_AdjThunk5968_2_B10(u8* pThis)
{
    AI_ThunkTarget2_B10(pThis - 0x5968);
}

// @decomp va=0x140ede500 symbol=AI_AdjThunk5968_3_B10 status=cleaned name=AI_AdjThunk5968_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_AdjThunk5968_3_B10(u8* pThis)
{
    AI_ThunkTarget3_B10(pThis - 0x5968);
}


// ============================================================================
// Wave 4 Batch 12: Clean br=0 AI Constructors & Navigation Wrappers
// ============================================================================

extern "C"
{
    extern void AI_CombatantBaseCtor_B12(u8* pThis);
    extern void AI_AssaultSubCtor_B12(u8* pSub);
    extern void AI_FollowSubCtor_B12(u8* pSub);
    extern void* g_AICombatantVt0_B12[];
    extern void* g_AICombatantVt1_B12[];
    extern void* g_AICombatantVt2_B12[];
    extern void* g_AICombatantBehavA0_B12[];
    extern void* g_AICombatantBehavA1_B12[];
    extern void* g_AICombatantBehavB0_B12[];
    extern void* g_AICombatantBehavB1_B12[];

    extern Vector g_vecAIHintA_B12;
    extern Vector g_vecAIHintB_B12;
    extern Vector g_vecAIHintC_B12;
    extern Vector g_vecAIMotorMax_B12;
    extern u64 g_nAINavGoalDef28_B12;
    extern Vector g_vecAINavGoalDef_B12;

    extern void* AI_LookupAssaultTarget_B12(s32 nSlot, u32 nFlags, void* pArg);
    extern void AI_CommitAssaultMove_B12(u8* pActor, void* pArg, void* pTarget, f32 flA, s32 nB, f32 flC, f32 flD, s32 bFlag, u64 nZero);

    extern void AI_InitProbeState_B12(void* pState);
    extern void* g_pAIDefaultBounds_B12;
    extern void* AI_TraceTargetBounds_B12(u8* pActor, s32 nType, void* pBounds, void* pArg, void* pArg5, void* pState);
    extern s32 AI_FinalizeTargetBounds_B12(void* pRes, void* pState, void* pArg6, void* pArg7);

    extern void* AI_GetNavOrigin_B12(u8* pActor, void* pOut);
    extern u32 AI_QueryNavPointCore_B12(u8* pNavA, u8* pNavB, s32 nSlot, s32 nType, void* pOrigin, void* pArg3, s32* pOutIdx);

    extern void* g_AISensingVt_B12[];
}

// @decomp va=0x140f01be0 symbol=CAI_HintCriteria_Ctor_B12 status=cleaned name=CAI_HintCriteria_Ctor_B12 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8* CAI_HintCriteria_Ctor_B12(u8* pThis)
{
    *(volatile u32*)(pThis + 0x00) = 0xFFFFFFFFu;
    *(volatile f32*)(pThis + 0x04) = g_vecAIHintA_B12.x;
    *(volatile f32*)(pThis + 0x08) = g_vecAIHintA_B12.y;
    *(volatile f32*)(pThis + 0x0C) = g_vecAIHintA_B12.z;
    *(volatile f32*)(pThis + 0x10) = g_vecAIHintB_B12.x;
    *(volatile f32*)(pThis + 0x14) = g_vecAIHintB_B12.y;
    *(volatile f32*)(pThis + 0x18) = g_vecAIHintB_B12.z;
    *(volatile f32*)(pThis + 0x1C) = g_vecAIHintC_B12.x;
    *(volatile f32*)(pThis + 0x20) = g_vecAIHintC_B12.y;
    *(volatile f32*)(pThis + 0x24) = g_vecAIHintC_B12.z;
    *(volatile u64*)(pThis + 0x28) = 0;
    *(volatile u64*)(pThis + 0x38) = 0;
    *(volatile u32*)(pThis + 0x40) = 0;
    *(volatile u64*)(pThis + 0x48) = 0;
    *(volatile u32*)(pThis + 0x50) = 0;
    *(volatile u8*)(pThis + 0x54) = 0;
    *(volatile u32*)(pThis + 0x58) = 0;
    *(volatile u8*)(pThis + 0x64) = 0;
    *(volatile u32*)(pThis + 0x68) = 0;
    *(volatile u32*)(pThis + 0x30) = 0xFF7FFFFFu;
    *(volatile u32*)(pThis + 0x34) = 0xFF7FFFFFu;
    *(volatile u64*)(pThis + 0x5C) = 0x7F7FFFFFULL;
    return pThis;
}

// @decomp va=0x140f041d0 symbol=CAI_Motor_ResetMoveState12_B12 status=cleaned name=CAI_Motor_ResetMoveState12 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Motor_ResetMoveState12_B12(u8* pMotor)
{
    *(volatile u8*)(pMotor + 0xBC) = 0;
    *(volatile f32*)(pMotor + 0xA4) = g_vecAIMotorMax_B12.x;
    *(volatile f32*)(pMotor + 0xA8) = g_vecAIMotorMax_B12.y;
    *(volatile f32*)(pMotor + 0xAC) = g_vecAIMotorMax_B12.z;
    u8* pOwner = *(u8* volatile*)(pMotor + 0x08);
    u8* pNav = *(u8**)(pOwner + 0x5C30);
    u8* pInner = *(u8**)(pNav + 0x108);
    *(volatile f32*)(pNav + 0x100) = -1.0f;
    *(volatile f32*)(pInner + 0x34) = -1.0f;
    *(volatile u8*)(pInner + 0x14) = 0;
    *(volatile u32*)(pInner + 0x08) = 0x7F7FFFFFu;
    *(volatile u32*)(pInner + 0x0C) = 0x7F7FFFFFu;
    *(volatile u32*)(pInner + 0x10) = 0x7F7FFFFFu;
    *(volatile u32*)(pInner + 0x18) = 0;
    *(volatile u32*)(pInner + 0x28) = 0x7F7FFFFFu;
    *(volatile u32*)(pInner + 0x2C) = 0x7F7FFFFFu;
    *(volatile u8*)(pInner + 0x30) = 0;
}

// @decomp va=0x140e81200 symbol=CAI_NavGoal_Ctor_B12 status=cleaned name=CAI_NavGoal_Ctor_B12 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8* CAI_NavGoal_Ctor_B12(u8* pGoal, s32 nType, const u32* pPos, s32 nFlags, f32 flTol, s32 nExtra)
{
    u64 nDef28 = g_nAINavGoalDef28_B12;
    *(volatile u32*)(pGoal + 0x00) = 7;
    *(volatile f32*)(pGoal + 0x04) = g_vecAINavGoalDef_B12.x;
    *(volatile f32*)(pGoal + 0x08) = g_vecAINavGoalDef_B12.y;
    *(volatile f32*)(pGoal + 0x0C) = g_vecAINavGoalDef_B12.z;
    *(volatile u64*)(pGoal + 0x28) = nDef28;
    *(volatile u64*)(pGoal + 0x10) = 0xFFFFFFFFFFFFFFFFULL;
    *(volatile f32*)(pGoal + 0x1C) = -1.0f;
    *(volatile u32*)(pGoal + 0x24) = 0;
    *(volatile u32*)(pGoal + 0x18) = 0xFFFFFFFFu;
    *(volatile f32*)(pGoal + 0x20) = -1.0f;
    *(volatile s32*)(pGoal + 0x00) = nType;
    *(volatile u32*)(pGoal + 0x04) = pPos[0];
    *(volatile u32*)(pGoal + 0x08) = pPos[1];
    *(volatile u32*)(pGoal + 0x0C) = pPos[2];
    *(volatile s32*)(pGoal + 0x24) = nExtra;
    *(volatile f32*)(pGoal + 0x1C) = flTol;
    *(volatile s32*)(pGoal + 0x14) = nFlags;
    return pGoal;
}

// @decomp va=0x140ebf0c0 symbol=CAI_BaseNPC_StartAssaultMove_B12 status=cleaned name=CAI_BaseNPC_StartAssaultMove_B12 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_StartAssaultMove_B12(u8* pActor, void* pArg, f32 flA, s32 nB, f32 flC, f32 flD, u8 bFlag)
{
    void* pTarget = AI_LookupAssaultTarget_B12(*(s32*)(pActor + 0x15F4), *(u32*)(pActor + 0x65C4) & ~(1u << 25), pArg);
    AI_CommitAssaultMove_B12(pActor, pArg, pTarget, flA, nB, flC, flD, (s32)bFlag, 0);
}



// ============================================================================
// Wave 4 Batch 13: Clean AI Navigation, Goal, Motor & Behavior Helpers
// ============================================================================

struct AI_EntNetVarNotify_B13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0; virtual void V97() = 0;
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0;
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0;
    virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0;
    virtual void VCC() = 0; virtual void VCD() = 0; virtual void VCE() = 0; virtual void VCF() = 0;
    virtual void VD0() = 0; virtual void VD1() = 0; virtual void VD2() = 0; virtual void VD3() = 0;
    virtual void VD4() = 0; virtual void VD5() = 0; virtual void VD6() = 0; virtual void VD7() = 0;
    virtual void VD8() = 0; virtual void VD9() = 0; virtual void VDA() = 0; virtual void VDB() = 0;
    virtual void VDC() = 0; virtual void VDD() = 0; virtual void VDE() = 0;
    virtual void OnStateChanged6F8(void* pField) = 0;         // +0x6F8
};

struct AI_MapNode24_B13
{
    u8 m_nIdx00;
    u8 m_nNext01;
    u8 m_Pad02[0x0E];
    void* m_pObj10;
};
static_assert(sizeof(AI_MapNode24_B13) == 0x18, "AI_MapNode24_B13");

struct AI_SettingsRow1E10_B13
{
    u8 m_Pad00[0x10DC];
    s32 m_nClassBit10DC;
    u8 m_Pad10E0[0xD30];
};
static_assert(sizeof(AI_SettingsRow1E10_B13) == 0x1E10, "AI_SettingsRow1E10_B13");

extern "C"
{
    extern Vector g_vecAINavClear_B13;
    extern u8 AI_MapFindByte_B13(u8* pMap, const void* pKey);
    extern void AI_FreeMapObj_B13(void* pObj, u64 nSize);
    extern void AI_MapUnlinkByte_B13(u8* pMap, u8 nIdx);

    extern void AI_ComputeSeqPose_B13(u8* pActor, void* pArg1, void* pArg2, Vector* pPosOut, Vector* pAngOut);
    extern void AI_ApplySeqPose_B13(u8* pActor, s32 nSeq, Vector* pPos, Vector* pAng, f32 flTime);
    extern void AI_PostSeqStart_B13(u8* pActor);

    extern f32 AI_CalcNavStepDist_B13(s32 nHull, u8* pOwnerPos, const Vector* pGoal, Vector* pOutStep);
    extern void AI_ApplyNavStep_B13(u8* pNav, Vector* pStep, f32 flDist, f32 flArg);

    extern void* AI_LookupWeaponByName_B13(u8* pActor, u8* pSlot, u8 nMask, const char* pszName, u8 b1, u8 b2, u8 b3, s32 nZero);
    extern void AI_EquipWeaponPtr_B13(u8* pActor, void* pWeapon);
    extern void AI_SpawnSubWeapon_B13(u8* pActor, void* pParam2, void* pParam3, void* pParam4, u8 b5, u8 b6, u8 b7, u8 b8);
    extern void AI_ReleaseTargetHint_B13(void* pHint, f32 flZero);
    extern void AI_RefreshEyeOffset_B13(u8* pActor);
    extern AI_SettingsRow1E10_B13* g_pAISettings1E10_B13;
    extern Vector g_vecAIMoveDef_B13;
}

// @decomp va=0x140eba000 symbol=CAI_BaseNPC_PlayScriptedAnim_B13 status=cleaned name=CAI_BaseNPC_PlayScriptedAnim_B13 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_PlayScriptedAnim_B13(u8* pActor, s32 nSeq, void* pArg1, void* pArg2, f32 flTime)
{
    {
        Vector vecPos;
        Vector vecAng;
        AI_ComputeSeqPose_B13(pActor, pArg1, pArg2, &vecPos, &vecAng);
        AI_ApplySeqPose_B13(pActor, nSeq, &vecPos, &vecAng, flTime);
    }
    AI_PostSeqStart_B13(pActor);
}

// @decomp va=0x140e81290 symbol=CAI_NavGoal_DefaultCtor_B13 status=cleaned name=CAI_NavGoal_DefaultCtor_B13 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_NavGoal_DefaultCtor_B13(u8* pGoal)
{
    u64 nDef28 = g_nAINavGoalDef28_B12;
    *(volatile u32*)(pGoal + 0x00) = 7;
    *(volatile f32*)(pGoal + 0x04) = g_vecAINavGoalDef_B12.x;
    *(volatile f32*)(pGoal + 0x08) = g_vecAINavGoalDef_B12.y;
    *(volatile f32*)(pGoal + 0x0C) = g_vecAINavGoalDef_B12.z;
    *(volatile u64*)(pGoal + 0x10) = 0xFFFFFFFFFFFFFFFFULL;
    *(volatile u32*)(pGoal + 0x18) = 0xFFFFFFFFu;
    *(volatile f32*)(pGoal + 0x1C) = -1.0f;
    *(volatile f32*)(pGoal + 0x20) = -1.0f;
    *(volatile u32*)(pGoal + 0x24) = 0;
    *(volatile u64*)(pGoal + 0x28) = nDef28;
}



// ============================================================================
// Wave 4 Batch 15: Tight-Block AI Navigation, Entity & Behavior Routines
// ============================================================================

struct AI_EntSlot48_B15
{
    void* m_pEnt00;
    u32 m_nSerial08;
    u8 m_Pad0C[0x24];
};
static_assert(sizeof(AI_EntSlot48_B15) == 0x30, "AI_EntSlot48_B15");

struct AI_NpcVTable_B15
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0;
    virtual bool IsValid230() = 0;                            // +0x230
    virtual void V47() = 0; virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0;
    virtual void V4B() = 0; virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0;
    virtual void V4F() = 0; virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0;
    virtual void V53() = 0; virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0;
    virtual void V57() = 0; virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0;
    virtual void V5B() = 0; virtual void V5C() = 0;
    virtual bool IsSpecial2E8() = 0;                          // +0x2E8
    virtual void V5E() = 0; virtual void V5F() = 0; virtual void V60() = 0; virtual void V61() = 0;
    virtual void V62() = 0; virtual void V63() = 0; virtual void V64() = 0; virtual void V65() = 0;
    virtual void V66() = 0; virtual void V67() = 0; virtual void V68() = 0; virtual void V69() = 0;
    virtual void V6A() = 0; virtual void V6B() = 0; virtual void V6C() = 0; virtual void V6D() = 0;
    virtual void V6E() = 0; virtual void V6F() = 0; virtual void V70() = 0; virtual void V71() = 0;
    virtual void V72() = 0; virtual void V73() = 0; virtual void V74() = 0; virtual void V75() = 0;
    virtual void V76() = 0; virtual void V77() = 0; virtual void V78() = 0; virtual void V79() = 0;
    virtual void V7A() = 0; virtual void V7B() = 0; virtual void V7C() = 0; virtual void V7D() = 0;
    virtual AI_NpcVTable_B15* GetTarget3F0() = 0;             // +0x3F0
    virtual void* GetEnemy3F8() = 0;                          // +0x3F8
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0;
    virtual s32 GetClassify470() = 0;                         // +0x470
    virtual void V8F() = 0; virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0;
    virtual void V93() = 0; virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0;
    virtual void V97() = 0; virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0;
    virtual void V9B() = 0; virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0;
    virtual void V9F() = 0; virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0;
    virtual void VA3() = 0; virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0;
    virtual void VA7() = 0; virtual void VA8() = 0; virtual void VA9() = 0; virtual void VAA() = 0;
    virtual void VAB() = 0; virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0;
    virtual void VAF() = 0; virtual void VB0() = 0; virtual void VB1() = 0; virtual void VB2() = 0;
    virtual void VB3() = 0; virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0;
    virtual void VB7() = 0; virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0;
    virtual void VBB() = 0; virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0;
    virtual void VBF() = 0; virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0;
    virtual void VC3() = 0; virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0;
    virtual void VC7() = 0; virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0;
    virtual void VCB() = 0; virtual void VCC() = 0; virtual void VCD() = 0; virtual void VCE() = 0;
    virtual void VCF() = 0; virtual void VD0() = 0; virtual void VD1() = 0; virtual void VD2() = 0;
    virtual void VD3() = 0; virtual void VD4() = 0; virtual void VD5() = 0; virtual void VD6() = 0;
    virtual void VD7() = 0; virtual void VD8() = 0; virtual void VD9() = 0; virtual void VDA() = 0;
    virtual void VDB() = 0; virtual void VDC() = 0; virtual void VDD() = 0; virtual void VDE() = 0;
    virtual void VDF() = 0; virtual void VE0() = 0; virtual void VE1() = 0; virtual void VE2() = 0;
    virtual void VE3() = 0; virtual void VE4() = 0; virtual void VE5() = 0; virtual void VE6() = 0;
    virtual void VE7() = 0; virtual void VE8() = 0; virtual void VE9() = 0; virtual void VEA() = 0;
    virtual void VEB() = 0; virtual void VEC() = 0; virtual void VED() = 0; virtual void VEE() = 0;
    virtual void VEF() = 0; virtual void VF0() = 0; virtual void VF1() = 0; virtual void VF2() = 0;
    virtual void OnField7A0(void* pField) = 0;                // +0x7A0
    virtual void VF4() = 0; virtual void VF5() = 0;
    virtual void OnField7B8(void* pField) = 0;                // +0x7B8
    virtual void VF7() = 0; virtual void VF8() = 0; virtual void VF9() = 0; virtual void VFA() = 0; virtual void VFB() = 0;
    virtual void VFC() = 0; virtual void VFD() = 0; virtual void VFE() = 0; virtual void VFF() = 0;
    virtual void V100() = 0; virtual void V101() = 0; virtual void V102() = 0; virtual void V103() = 0;
    virtual void V104() = 0; virtual void V105() = 0; virtual void V106() = 0; virtual void V107() = 0;
    virtual void V108() = 0; virtual void V109() = 0; virtual void V10A() = 0; virtual void V10B() = 0;
    virtual void V10C() = 0; virtual void V10D() = 0; virtual void V10E() = 0; virtual void V10F() = 0;
    virtual void V110() = 0; virtual void V111() = 0; virtual void V112() = 0; virtual void V113() = 0;
    virtual void V114() = 0; virtual void V115() = 0; virtual void V116() = 0; virtual void V117() = 0;
    virtual void V118() = 0; virtual void V119() = 0; virtual void V11A() = 0; virtual void V11B() = 0;
    virtual void V11C() = 0; virtual void V11D() = 0; virtual void V11E() = 0; virtual void V11F() = 0;
    virtual void V120() = 0; virtual void V121() = 0; virtual void V122() = 0; virtual void V123() = 0;
    virtual void V124() = 0; virtual void V125() = 0; virtual void V126() = 0; virtual void V127() = 0;
    virtual void V128() = 0; virtual void V129() = 0; virtual void V12A() = 0; virtual void V12B() = 0;
    virtual void V12C() = 0; virtual void V12D() = 0; virtual void V12E() = 0; virtual void V12F() = 0;
    virtual void V130() = 0; virtual void V131() = 0; virtual void V132() = 0; virtual void V133() = 0;
    virtual void V134() = 0; virtual void V135() = 0; virtual void V136() = 0; virtual void V137() = 0;
    virtual void V138() = 0; virtual void V139() = 0; virtual void V13A() = 0; virtual void V13B() = 0;
    virtual void V13C() = 0; virtual void V13D() = 0; virtual void V13E() = 0; virtual void V13F() = 0;
    virtual void V140() = 0; virtual void V141() = 0; virtual void V142() = 0; virtual void V143() = 0;
    virtual void V144() = 0; virtual void V145() = 0; virtual void V146() = 0; virtual void V147() = 0;
    virtual void V148() = 0; virtual void V149() = 0; virtual void V14A() = 0;
    virtual u8* GetMoveInfoA58() = 0;                         // +0xA58
    virtual u8* GetMoveInfoA60() = 0;                         // +0xA60
    virtual void V14D() = 0; virtual void V14E() = 0; virtual void V14F() = 0; virtual void V150() = 0;
    virtual void V151() = 0; virtual void V152() = 0; virtual void V153() = 0; virtual void V154() = 0;
    virtual void V155() = 0; virtual void V156() = 0; virtual void V157() = 0; virtual void V158() = 0;
    virtual void V159() = 0; virtual void V15A() = 0; virtual void V15B() = 0; virtual void V15C() = 0;
    virtual void V15D() = 0; virtual void V15E() = 0; virtual void V15F() = 0; virtual void V160() = 0;
    virtual void V161() = 0; virtual void V162() = 0; virtual void V163() = 0; virtual void V164() = 0;
    virtual void V165() = 0; virtual void V166() = 0; virtual void V167() = 0; virtual void V168() = 0;
    virtual void V169() = 0; virtual void V16A() = 0; virtual void V16B() = 0; virtual void V16C() = 0;
    virtual void V16D() = 0; virtual void V16E() = 0; virtual void V16F() = 0; virtual void V170() = 0;
    virtual void V171() = 0; virtual void V172() = 0; virtual void V173() = 0; virtual void V174() = 0;
    virtual void V175() = 0; virtual void V176() = 0; virtual void V177() = 0; virtual void V178() = 0;
    virtual void V179() = 0; virtual void V17A() = 0; virtual void V17B() = 0; virtual void V17C() = 0;
    virtual void V17D() = 0; virtual void V17E() = 0; virtual void V17F() = 0; virtual void V180() = 0;
    virtual void V181() = 0;
    virtual void OnPreThinkC10() = 0;                         // +0xC10
    virtual void OnSquadSyncC18(s32 nZero) = 0;               // +0xC18
    virtual void V184() = 0; virtual void V185() = 0; virtual void V186() = 0; virtual void V187() = 0;
    virtual void V188() = 0; virtual void V189() = 0; virtual void V18A() = 0; virtual void V18B() = 0;
    virtual void V18C() = 0; virtual void V18D() = 0; virtual void V18E() = 0; virtual void V18F() = 0;
    virtual void V190() = 0; virtual void V191() = 0; virtual void V192() = 0; virtual void V193() = 0;
    virtual void V194() = 0; virtual void V195() = 0; virtual void V196() = 0; virtual void V197() = 0;
    virtual void V198() = 0; virtual void V199() = 0; virtual void V19A() = 0; virtual void V19B() = 0;
    virtual void V19C() = 0; virtual void V19D() = 0; virtual void V19E() = 0; virtual void V19F() = 0;
    virtual void V1A0() = 0; virtual void V1A1() = 0; virtual void V1A2() = 0; virtual void V1A3() = 0;
    virtual void V1A4() = 0; virtual void V1A5() = 0; virtual void V1A6() = 0; virtual void V1A7() = 0;
    virtual void V1A8() = 0; virtual void V1A9() = 0;
    virtual void* GetEnemyPosD50() = 0;                       // +0xD50
};

struct AI_BehavItem_B15
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0;
    virtual const char* GetName38() = 0;                      // +0x38
    virtual void V08() = 0;
    virtual bool Enable48() = 0;                              // +0x48
};

struct AI_GlobalTime_B15
{
    u8 m_Pad00[0x10];
    u32 m_nCurTime10;
};

extern "C"
{
    __declspec(dllimport) void __stdcall AI_EnterCritSec_B15(void* pCs);
    __declspec(dllimport) void __stdcall AI_LeaveCritSec_B15(void* pCs);

    extern void AI_TriggerAnimEvent_B15(u8* pActor, u8 bFlag, s32 nMode);
    extern void AI_SquadRemoveMember_B15(void* pSquad, u8* pActor, void* pArg);
    extern void* AI_SquadAddMember_B15(u8* pActor, u8* pActor2, const char* pszName);
    extern void AI_SquadBaseDestroy_B15(u8* pActor);
    extern const char* AI_GetEntityDebugName_B15(u8* pActor);
    extern void AI_WarnPrint_B15(const char* pszFmt, ...);
    extern bool AI_CheckCanAttackEnemy_B15(u8* pActor);
    extern bool AI_CheckPosReachable_B15(u8* pActor, void* pPos);
    extern void AI_ClearPhysicsState_B15(u8* pActor, s32 nZero);
    extern void AI_ResetIdleSchedule_B15(u8* pActor);
    extern AI_GlobalTime_B15* g_pAIGlobalTime_B15;
    extern AI_EntSlot48_B15 g_aAIEntSlots_B15[];
    extern void AI_ReleaseHintNode_B15(u8* pHint);
    extern bool AI_SquadHasCapacity_B15(void* pSquad);
    extern bool AI_SquadAssignA_B15(void* pSquad, void* pEnt);
    extern bool AI_SquadAssignB_B15(void* pSquad, void* pEnt);
    extern s32 AI_LookupAttachmentIdx_B15(u8* pActor, const char* pszName);
    extern void AI_SetEnemyNull_B15(u8* pActor, void* pNull1, void* pNull2);
    extern s32 AI_LookupSeqByName_B15(u8* pHdr, const char* pszName);
    extern void AI_StartAnimSeq_B15(u8* pActor, s32 nSeq, u8 bFlag);
    extern s32 AI_StrICmp_B15(const char* a, const char* b);
    extern u8* AI_FormatErrBuf_B15(u8* pBuf, const char* pszFmt, const char* pszArg);
    extern void* g_pAISQErrVM_B15;
    extern void AI_ThrowSQError_B15(void* pVM, const char* pszMsg);
}

// @decomp va=0x140e8aef0 symbol=CAI_BaseNPC_RefreshModelAnim_B15 status=cleaned name=CAI_BaseNPC_RefreshModelAnim_B15 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_RefreshModelAnim_B15(u8* pActor)
{
    if (!*(void**)(pActor + 0xFD8))
    {
        const s32 modelIndex = *(s16*)(pActor + 0xDE);
        if (g_pAIModelInfo_B6->GetModel08(modelIndex))
            AI_LoadStudioHdrB4F170_B6(pActor);
    }
    u8* pHdr = *(u8**)(pActor + 0xFD8);
    if (pHdr && *(void**)(pHdr + 8))
    {
        AI_TriggerAnimEvent_B15(pActor, 1, 3);
    }
}

// @decomp va=0x140ebf730 symbol=CAI_BaseNPC_TryAddSquadTarget_B15 status=cleaned name=CAI_BaseNPC_TryAddSquadTarget_B15 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_TryAddSquadTarget_B15(u8* pActor, AI_NpcVTable_B15* pTarget)
{
    void* pSquad = *(void**)(pActor + 0x5B48);
    if (!pTarget)
    {
        AI_WarnPrint_B15("ScriptCanSee: argument is not a valid entity");
        return false;
    }
    if (!AI_SquadHasCapacity_B15(pSquad))
        return false;
    if (pTarget->IsValid230() || pTarget->IsSpecial2E8())
        return AI_SquadAssignB_B15(pSquad, pTarget);
    return AI_SquadAssignA_B15(pSquad, pTarget);
}

// @decomp va=0x140ec0000 symbol=CAI_BaseNPC_SetEyeAttachment_B15 status=cleaned name=CAI_BaseNPC_SetEyeAttachment_B15 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetEyeAttachment_B15(u8* pActor, const char* pszAttach)
{
    if (!pszAttach)
    {
        AI_WarnPrint_B15("Bad sequence name");
        return;
    }
    s32 nIdx = AI_LookupAttachmentIdx_B15(pActor, pszAttach);
    if (nIdx == -1)
    {
        AI_WarnPrint_B15("invalid sequence %s", pszAttach);
        return;
    }
    *(s32*)(pActor + 0x5B20) = nIdx;
    if (*(s32*)(pActor + 0xD04) == 2)
        *(s32*)(pActor + 0xD04) = 0;
}

// @decomp va=0x140eb9ab0 symbol=CAI_BaseNPC_PlayNamedSeq_B15 status=cleaned name=CAI_BaseNPC_PlayNamedSeq_B15 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_PlayNamedSeq_B15(u8* pActor, const char* pszSeq, u8 bFlag)
{
    if (!*(void**)(pActor + 0xFD8))
    {
        const s32 modelIndex = *(s16*)(pActor + 0xDE);
        if (g_pAIModelInfo_B6->GetModel08(modelIndex))
            AI_LoadStudioHdrB4F170_B6(pActor);
    }
    u8* pHdr = *(u8**)(pActor + 0xFD8);
    s32 nSeq;
    if (!pHdr || !*(void**)(pHdr + 8))
    {
        nSeq = 0;
    }
    else
    {
        nSeq = AI_LookupSeqByName_B15(pHdr, pszSeq);
        if (nSeq == -1)
        {
            AI_WarnPrint_B15("Invalid activity: %s", pszSeq);
            return;
        }
    }
    AI_StartAnimSeq_B15(pActor, nSeq, bFlag);
}

// @decomp va=0x140ebcfc0 symbol=CAI_BaseNPC_ActivateBehaviorByName_B15 status=cleaned name=CAI_BaseNPC_ActivateBehaviorByName_B15 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_ActivateBehaviorByName_B15(u8* pActor, const char* pszName)
{
    s32 i = 0;
    if (*(s32*)(pActor + 0x5A28) > 0)
    {
        for (; i < *(s32*)(pActor + 0x5A28); ++i)
        {
            AI_BehavItem_B15* pBehav = (*(AI_BehavItem_B15***)(pActor + 0x5A10))[i];
            if (AI_StrICmp_B15(pBehav->GetName38(), pszName) == 0)
            {
                if ((*(AI_BehavItem_B15***)(pActor + 0x5A10))[i]->Enable48())
                    return;
                break;
            }
        }
    }
    u8 buf[0x120];
    u8* pFormatted = AI_FormatErrBuf_B15(buf, "Behavior %s can't be disabled\n", pszName);
    AI_ThrowSQError_B15(g_pAISQErrVM_B15, (const char*)(pFormatted + 9));
}

