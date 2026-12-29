// Wave 5 client_entities exact matches: small helpers, state mutators, and virtual methods.
#include "tier0/platform.h"
#include <intrin.h>

// --- Section: ag_s1e_entity_small.cpp (12 functions) ---
namespace W5Sec_0
{
namespace ClientEntitySmallE
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x10];
    float curtime;  // +0x10
    u8 m_pad14[0x14];
    float frametime; // +0x28
};

struct NetworkFlagEntry
{
    u32 m_nFlags; // +0x00
    u8 m_pad04[0x0C];
};

struct NetworkDirtyEntry
{
    u8 m_pad00[0x2C44];
    u32 m_nFlags; // +0x2C44
    u8 m_pad2C48[0x0C];
};

struct NetworkDirtyTable
{
    u8 m_pad00[0x2C44];
    u32 m_nFlags; // +0x2C44
};

struct EntDirtyState
{
    u8 m_pad00[0x441];
    u8 m_nState441; // +0x441
    u8 m_pad442[0x0F];
    u8 m_nState451; // +0x451
    u8 m_pad452[0x2F0];
    u16 m_nEdict;   // +0x742
};

struct ScaledValueEnt
{
    u8 m_pad00[0x3C8];
    float m_flScale;     // +0x3C8
    u8 m_pad3CC[0x1E74];
    u8* m_pDataTable;    // +0x2240
};

struct EngineVtbl
{
    u8 m_pad00[0x220];
    const char* (*GetEntityField)(void* self, void* ent, const char* key);
    u8 m_pad228[0x400];
    bool (*IsServerActive)(void* self);
    u8 m_pad630[0x240];
    void (*ExecuteClientCmd)(void* self, const char* cmd);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct PlayerLocalVtbl
{
    u8 m_pad00[0x548];
    void (*OnLocalAction)(void* self);
};

struct PlayerLocal
{
    PlayerLocalVtbl* vtbl;
};

struct ParticleRenderVtbl
{
    u8 m_pad00[0x180];
    void* (*GetContext)(void* self);
    u8 m_pad188[0x68];
    void (*SetBounds)(void* self, s32* outA, s32* outB, void* ctx);
};

struct ParticleRenderSys
{
    ParticleRenderVtbl* vtbl;
};

struct ParticleData
{
    u8 m_pad00[0x1A0];
    float m_flLifetime; // +0x1A0
};

struct ParticleState
{
    u8 m_pad00[0x70];
    float m_flEndTime;   // +0x70
    float m_flStartTime; // +0x74
    u8 m_pad78[0x20];
    ParticleData* m_pData; // +0x98
};

struct ParticleSysEnt
{
    u8 m_pad00[0xAB8];
    ParticleState* m_pState; // +0xAB8
};

struct ParticleClock
{
    u8 m_pad00[0x250];
    float m_flTime; // +0x250
};

struct PlayerStringSysVtbl
{
    u8 m_pad00[0x20];
    const char* (*Lookup)(void* self, s32 id);
};

struct PlayerStringSys
{
    PlayerStringSysVtbl* vtbl;
};

struct PlayerNameEnt
{
    u8 m_pad00[0x2240];
    u8* m_pData;   // +0x2240
    u8 m_pad2248[0x1F58];
    s32 m_nNameId; // +0x41A0
};

struct PlayerFlagsVtbl
{
    u8 m_pad00[0x68];
    bool (*CheckBlocked)(void* self, void* player);
};

struct PlayerFlagsSys
{
    PlayerFlagsVtbl* vtbl;
};

struct PlayerFlagsEnt
{
    u8 m_pad00[0x741];
    u8 m_bFlag741; // +0x741
    u8 m_pad742[0x02];
    u8 m_bBit744;  // +0x744
};

struct PlayerPostThinkEnt
{
    u8 m_pad00[0xA2C];
    u8 m_bPrev;     // +0xA2C
    u8 m_padA2D;
    u8 m_bCur;      // +0xA2E
    u8 m_padA2F[0x1229];
    u8 m_bActive;   // +0x1C58
    u8 m_pad1C59[0x4AB];
    u8 m_bTarget;   // +0x2104
    u8 m_pad2105[0x198E];
    u8 m_bHasState; // +0x3A93
};

struct MoveLinearEnt
{
    u8 m_pad00[0x440];
    u8 m_sub440[0x2C]; // +0x440
    u8 m_nMode;        // +0x46C
};

struct ScrubReader
{
    u8 m_pad00[0x04];
    s32 m_nArgCount;    // +0x04
    u8 m_pad08[0x410];
    const char* m_pArg; // +0x418
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqVM
{
    u8 m_pad00[0x60];
    SqVMState* m_pShared; // +0x60
};

struct SqObject
{
    u64 value;
    u32 pad;
    u32 type;
};

struct StatData
{
    u8 m_pad00[0x1B58];
    s32 m_nCount;  // +0x1B58
    u8 m_pad1B5C[0x28];
    u8 m_bInvalid; // +0x1B84
};

struct StatFadeData
{
    u8 m_pad00[0x1428];
    float m_flStartTime; // +0x1428
};

struct BucketEnt
{
    u8 m_pad00[0x8D8];
    u16 m_nSlot[1]; // +0x8D8
};

struct BucketTable
{
    volatile long m_nCount; // +0x00
    u8 m_pad04[0x04];
    void* m_pEntries[0x8000]; // +0x08
};

struct Vec4
{
    float x, y, z, w;
};

struct PackedRecord
{
    u64 a;
    u64 b;
    s32 c;
    float d;
};

struct AlignMsg
{
    u8 m_pad00[0x08];
    u64 m_uField08;  // +0x08
    Vec4 m_vec10;    // +0x10
    s32 m_nField20;  // +0x20
    float m_flField24; // +0x24
};

struct ListFreeNode
{
    u8 m_pad00[0x08];
    u8* m_pMem;   // +0x08
    u8 m_pad10[0x12];
    u16 m_nCount; // +0x22
    u16 m_nHead;  // +0x24
};

struct KeyEventCtx
{
    u8 m_pad00[0x10];
    void* m_pData; // +0x10
};

struct KeyValData
{
    u8 m_pad00[0x50];
    u64 m_uKey0;  // +0x50
    u32 m_uKey1;  // +0x58
};

struct SlotTrackerEnt
{
    u8 m_pad00[0x3E8];
    s32 m_nFlag3E8;     // +0x3E8
    u8 m_pad3EC[0x24AC];
    u32 m_hTarget;      // +0x2898
    u8 m_pad289C[0x2C];
    s32 m_nCount28C8;   // +0x28C8
};

struct EntityNodeBase
{
    u8 m_pad00[0x480];
    u32 m_fFlags; // +0x480
};

struct EntityNodeVtbl
{
    u8 m_pad00[0x198];
    bool (*Check)(void* self);
};

struct EntityNode
{
    EntityNodeVtbl* vtbl;
    u8 m_pad08[0x478];
    u32 m_fFlags; // +0x480
};

struct EntityCheckParam
{
    u8 m_pad00[0x5C];
    u8 m_bFlag5C; // +0x5C
};

struct EntityCheckInfo
{
    u8 m_pad00[0x30];
    float m_flValue; // +0x30
    u8 m_pad34[0x04];
    u8 m_bFlag38;    // +0x38
    u8 m_bFlag39;    // +0x39
};

struct MemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
    u8 m_pad10[0x18];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct AnimObj
{
    u8 m_pad00[0x18];
    u16 m_hNode; // +0x18
};

struct CInputObj
{
    void* vtbl;
    u8 m_pad08[0xE50];
    u8 m_subE58[0x28]; // +0xE58
};

struct Handle32Obj
{
    u8 m_pad00[0x94];
    float m_flValue; // +0x94
    u8 m_pad98[0x04];
};
} // namespace ClientEntitySmallE
namespace B4
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqRefObj
{
    void** vtbl;
    s32 m_nRefCount; // +0x08
};

struct SqSlot
{
    u32 m_nType; // +0x00
    u8 m_pad04[0x04];
    union
    {
        s32 m_nVal;
        SqRefObj* m_pRef;
        u8* m_pStr;
    };
};

struct SqArgInt
{
    u8 m_pad00[0x10];
    u32 m_nType; // +0x10
    u8 m_pad14[0x04];
    s32 m_nVal;  // +0x18
};

struct SqArgIntBool
{
    u8 m_pad00[0x10];
    u32 m_nType; // +0x10
    u8 m_pad14[0x04];
    s32 m_nVal;  // +0x18
    u8 m_pad1C[0x0C];
    s32 m_nBool; // +0x28
};

struct SqArgTwoInt
{
    u8 m_pad00[0x10];
    u32 m_nType1; // +0x10
    u8 m_pad14[0x04];
    s32 m_nVal1;  // +0x18
    u32 m_nType2; // +0x20
    u8 m_pad24[0x04];
    s32 m_nVal2;  // +0x28
};

struct SqArgObjTwoInt
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10]; // +0x10
    u32 m_nType1;     // +0x20
    u8 m_pad24[0x04];
    s32 m_nVal1;      // +0x28
    u32 m_nType2;     // +0x30
    u8 m_pad34[0x04];
    s32 m_nVal2;      // +0x38
};

struct SqArgStr
{
    u8 m_pad00[0x18];
    u8* m_pStr; // +0x18
};

struct SqArgFloat2
{
    u8 m_pad00[0x24];
    float x; // +0x24
    float y; // +0x28
};

struct SqVM
{
    u8 m_pad00[0x58];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
    u8 m_pad68[0x10];
    s32 m_nTop;           // +0x78
    u8 m_pad7C[0x0C];
    SqSlot* m_pStack;     // +0x88
};

struct SlotItem
{
    s32 m_nType;   // +0x00
    s32 m_nKey;    // +0x04
    u32 m_uHandle; // +0x08
    s32 m_nVal;    // +0x0C
    s32 m_v[3];    // +0x10
};

struct Entry11FD0
{
    u8 m_pad00[0x08];
    u8 m_pad08[0x0C];
    u8 m_bVal;   // +0x14
    u8 m_bValid; // +0x15
    u8 m_pad16[0x02];
};

struct Vec3
{
    float x, y, z;
};

struct MemAllocVtbl
{
    u8 m_pad00[0x28];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct StepEnt
{
    u8 m_pad00[0x1300];
    s32 m_nStep; // +0x1300
};

struct EntA0C_Vtbl
{
    u8 m_pad00[0x4E0];
    bool (*Check4E0)(void* self);
};

struct EntA0C
{
    EntA0C_Vtbl* vtbl;
    u8 m_pad08[0xA04];
    s32 m_nState; // +0xA0C
};

struct Ent2998
{
    u8 m_pad00[0x2998];
    u32 m_hTarget; // +0x2998
};

struct Shared5EE_Vtbl
{
    u8 m_pad00[0x800];
    bool (*IsReady)(void* self);
};

struct Shared5EE
{
    Shared5EE_Vtbl* vtbl;
    u8 m_pad08[0x10B0];
    u8* m_pData;   // +0x10B8
    u8 m_pad10C0[0x10];
    s32 m_nCount;  // +0x10D0
    u8 m_pad10D4[0x04];
    u8 m_bInit;    // +0x10D8
};

struct FadeItem
{
    u8 m_pad00[0x2D4];
    u16 m_hHandle; // +0x2D4
    u8 m_pad2D6[0x136];
    char m_szName[0x6F]; // +0x40C
    u8 m_bFlag47B;       // +0x47B
};

struct FadeMgrVtbl
{
    u8 m_pad00[0x1D0];
    void (*OnStop)(void* self, u16 handle);
};

struct FadeMgr
{
    FadeMgrVtbl* vtbl;
};

struct NestedItemVtbl
{
    u8 m_pad00[0x70];
    void (*Process)(void* self, void* data);
};

struct NestedItem
{
    NestedItemVtbl* vtbl;
};

struct NestedGroup
{
    u8 m_pad00[0x28];
    s32 m_nCount; // +0x28
    u8 m_pad2C[0x04];
    u8* m_pItems; // +0x30
    u8 m_pad38[0x08];
};

struct ViewRenderPair
{
    u8 m_pad00[0x48];
    u8* m_pInner; // +0x48
};

struct ViewRenderObjVtbl
{
    u8 m_pad00[0x08];
    void (*Func08)(void* self);
    u8 m_pad10[0x08];
    void (*Func18)(void* self, void* arg);
    u8 m_pad20[0x50];
    void (*Func70)(void* self, void* arg);
};

struct ViewRenderObj
{
    ViewRenderObjVtbl* vtbl;
    u8 m_pad08[0x48];
    void* m_pParam; // +0x50
};

struct EngineVtbl
{
    u8 m_pad00[0x6A8];
    void (*Func6A8)(void* self, s32 arg);
    u8 m_pad6B0[0x18];
    void (*Func6C8)(void* self);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct InputVtbl
{
    u8 m_pad00[0x240];
    void (*NotifyKey)(void* self, bool down, s32 code);
};

struct InputObj
{
    InputVtbl* vtbl;
    u8 m_pad08[0x84];
    u8 m_bFlag8C; // +0x8C
};

struct InputSysVtbl
{
    u8 m_pad00[0x70];
    s32 (*HandleKey)(void* self, bool down, s32 code);
};

struct InputSys
{
    InputSysVtbl* vtbl;
};

struct CollEntVtbl
{
    u8 m_pad00[0x08];
    bool (*IsIgnored)(void* self);
    u8 m_pad10[0x60];
    void* (*GetData)(void* self);
};

struct CollEnt
{
    CollEntVtbl* vtbl;
};

struct CollData
{
    CollEnt* m_pEnts[2]; // +0x00
    s32 m_nSlots[2];     // +0x10
    u8 m_pad18[0x08];
    float m_flEnergy;    // +0x20
};

struct ResetTargetVtbl
{
    u8 m_pad00[0x328];
    void (*Update)(void* self);
};

struct ResetTarget
{
    ResetTargetVtbl* vtbl;
    u8 m_pad08[0x3E0];
    s32 m_n3E8;     // +0x3E8
    u8 m_pad3EC[0x54];
    u8 m_b440;      // +0x440
    u8 m_pad441[0x300];
    u8 m_b741;      // +0x741
    u16 m_nEdict;   // +0x742
    u8 m_pad744[0x47C];
    u8 m_subBC0[0x10]; // +0xBC0
};

struct ResetOwner
{
    u8 m_pad00[0x452];
    u8 m_n452;        // +0x452
    u8 m_pad453[0x2319];
    u8 m_b276C;       // +0x276C
    u8 m_pad276D[0x9CF];
    u32 m_hTarget;    // +0x313C
};

struct MultiVtblObj
{
    void* vtbl00;
    u8 m_pad08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 m_pad30[0x12D0];
    u8 m_b1300; // +0x1300
};

struct Ent709
{
    u8 m_pad00[0x118];
    u32 m_h118;     // +0x118
    u8 m_pad11C[0x912];
    u8 m_bA2E;      // +0xA2E
    u8 m_padA2F[0x201D];
    s32 m_n2A4C;    // +0x2A4C
    u8 m_pad2A50[0x6E8];
    u32 m_h3138;    // +0x3138
};

struct DissolveOuterVtbl
{
    u8 m_pad00[0x40];
    const Vec3* (*GetOrigin)(void* self);
};

struct DissolveOuter
{
    DissolveOuterVtbl* vtbl;
};

struct DissolveSubVtbl
{
    u8 m_pad00[0x98];
    void (*GetBounds)(void* self, Vec3* outMins, Vec3* outMaxs);
};

struct DissolveSub
{
    DissolveSubVtbl* vtbl;
};

struct DissolveEnt
{
    u8 m_pad00[0x108];
    u32 m_hTarget; // +0x108
};

struct SlotMatchVtbl
{
    u8 m_pad00[0x518];
    bool (*IsValid)(void* self);
};

struct SlotMatchEnt
{
    SlotMatchVtbl* vtbl;
    u8 m_pad08[0xA00];
    u32 m_hSlots[8]; // +0xA08
};

struct NetVarDef
{
    u8 m_pad00[0x0C];
    s32 m_nType;   // +0x0C
    s32 m_nOffset; // +0x10
    u8 m_pad14[0x24];
};

struct NetVarSysVtbl
{
    u8 m_pad00[0x768];
    u32* (*GetHandle)(void* self, u32* out, s32 offset);
};

struct NetVarSys
{
    NetVarSysVtbl* vtbl;
};

struct ResObjVtbl
{
    u8 m_pad00[0x18];
    s32 (*GetId)(void* self);
    u8 m_pad20[0x58];
    void (*Unbind)(void* self, s32 id);
    u8 m_pad80[0x70];
    void (*Release)(void* self);
};

struct ResObj
{
    ResObjVtbl* vtbl;
};

struct Res3Obj
{
    void* vtbl;
    u8 m_pad08[0x1A93E0];
    ResObj* m_pResA; // +0x1A93E8
    u8 m_bOwnA;      // +0x1A93F0
    u8 m_pad1A93F1[0x07];
    ResObj* m_pResB; // +0x1A93F8
    u8 m_bOwnB;      // +0x1A9400
    u8 m_pad1A9401[0x9F];
    ResObj* m_pResC; // +0x1A94A0
    u8 m_bOwnC;      // +0x1A94A8
};

struct WeaponCloneVtbl
{
    u8 m_pad00[0x328];
    void (*Update)(void* self);
};

struct WeaponCloneEnt
{
    WeaponCloneVtbl* vtbl;
    u8 m_pad08[0x3E4];
    u32 m_nMode;     // +0x3EC
    u8 m_pad3F0[0x354];
    s32 m_n744;      // +0x744
    u8 m_pad748[0xBF0];
    u8* m_pOwner;    // +0x1338
};

struct NameEntryInner
{
    u8 m_pad00[0x1E8];
    const char* m_pszName; // +0x1E8
    u8 m_pad1F0[0x10];
    u64 m_uLen;            // +0x200
};

struct NameEntryItem
{
    u8 m_pad00[0x98];
    NameEntryInner* m_pInner; // +0x98
};

struct NameEntryWrap
{
    u8 m_pad00[0x20];
    NameEntryItem* m_pItem; // +0x20
};

struct NameEntryList
{
    u8 m_pad00[0x10];
    NameEntryWrap* m_pEntries; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;              // +0x28
};

struct NamedRec80
{
    u8 m_pad00[0x08];
    const char* m_pszName; // +0x08
    u8 m_pad10[0x70];
};

struct NamedVec80
{
    NamedRec80* m_pData; // +0x00
    u8 m_pad08[0x10];
    s32 m_nCount;        // +0x18
};

struct NodeLink
{
    void* m_pKey;     // +0x00
    u8 m_pad08[0x08];
    NodeLink* m_pNext; // +0x10
    NodeLink* m_pPrev; // +0x18
};

struct NodeOwnerVtbl
{
    u8 m_pad00[0x08];
    NodeLink* (*GetList)(void* self);
};

struct NodeOwner
{
    NodeOwnerVtbl* vtbl;
};

struct UnlinkTarget
{
    u8 m_pad00[0x8BC];
    u32 m_bPad0 : 1; // +0x8BC
    u32 m_bActive : 1;
};

struct PropDef
{
    u16 m_nType; // +0x00
    u8 m_pad02[0x02];
    u32 m_nOff;  // +0x04
};

struct SqObj16
{
    u64 value;
    u32 pad;
    u32 type;
};

struct SettingTableVtbl
{
    u8 m_pad00[0x10];
    void (*Notify)(void* self, const char* str);
};

struct SettingTable
{
    SettingTableVtbl* vtbl;
};
} // namespace B4
using namespace ClientEntitySmallE;

extern "C" EngineClient* g_pEngineClient_14D415040;
extern "C" u32 g_nNameOffset_142385CC8;
extern "C" PlayerStringSys* g_pStringSys_14D413E20;
extern "C" u8 g_bScrubLoaded_142348AA1;
extern "C" u8 g_ScrubCtx_142348AC0[];
extern "C" const char g_szEmpty_141324120[];
extern "C" MemAlloc* g_pMemAlloc_14D40B538;
extern "C" void* g_pInputVtbl1_1413FFCE8;
extern "C" void* g_pInputVtbl2_1413F9BB0;
extern "C" void (*g_pSubDtor_1412969A0)(void*);
extern "C" void* g_pAllocObjVtbl_1413E3878;
extern "C" void Sq_RaiseError2_141055B50(void* ctx, SqVM* vm);
extern "C" void Player_ReparseSub_1407ECA50();
extern "C" s32 Sq_PushInt_1408B7B30(SqVM* vm, s32 a, s32 b);
extern "C" s32 Scrub_Validate_140645320(const char* path);
extern "C" void Scrub_Reset_140697C30(u8* ctx);
extern "C" void MoveLinear_Base_14061DE50(MoveLinearEnt* self, s32 state);
extern "C" void MoveLinear_Reset_1407F12F0(u8* sub);
extern "C" void CInput_Delete_14117FCF0(void* ptr, size_t size);
extern "C" MemAlloc* MemAlloc_Get_140462930();
extern "C" B4::ConVar* b4_WeaponCv_141F299A8;
extern "C" B4::FadeMgr* b4_pFadeMgr_14C119A68;
extern "C" s32 b4_nFadeCount_1647B4FD0;
extern "C" B4::FadeItem** b4_ppFadeItems_1647B4FB8;
extern "C" void* b4_pRenderSys_14D40B378;
extern "C" s32 b4_nCollFlag_1655B9644;
extern "C" void b4_Step_Base_1407D7E40(B4::StepEnt* self, s32 mode);
extern "C" void b4_Step_Apply_1407C0AF0(B4::StepEnt* self, s32 idx, B4::StepEnt* other);
extern "C" void b4_Fade_StopA_14095B480(const char* name);
extern "C" void b4_Fade_StopB_140956660(s32 code);
extern "C" void b4_Res_Create_14032C590(B4::ResObj** dst, void* a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern "C" bool b4_Weapon_CheckA_140A3AF50(u8* owner);
extern "C" bool b4_Weapon_CheckB_140A3ACA0(u8* owner);
extern "C" void b4_Weapon_Base_140617DC0(B4::WeaponCloneEnt* self);
extern "C" void b4_Weapon_AltA_1407D7290(B4::WeaponCloneEnt* self, float v, s32 zero);
extern "C" void b4_Weapon_AltB_1405FB4C0(B4::WeaponCloneEnt* self);

// @decomp va=0x1407896c0 symbol=Ent_GetName_1407896C0 status=cleaned name=sub_1407896c0 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Ent_GetName_1407896C0(void* ent)
{
    const char* name = g_pEngineClient_14D415040->vtbl->GetEntityField(g_pEngineClient_14D415040, ent, "name");
    const char* result = g_szEmpty_141324120;
    if (name)
        result = name;
    return result;
}

// @decomp va=0x14086b980 symbol=PlayerSettings_ReparseServer_14086B980 status=cleaned name=sub_14086b980 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerSettings_ReparseServer_14086B980()
{
    if (g_pEngineClient_14D415040->vtbl->IsServerActive(g_pEngineClient_14D415040))
    {
        Player_ReparseSub_1407ECA50();
        g_pEngineClient_14D415040->vtbl->ExecuteClientCmd(g_pEngineClient_14D415040, "_playerSettings_reparse_Server");
    }
}

// @decomp va=0x1408edad0 symbol=Sq_PushPairAndCheck_1408EDAD0 status=cleaned name=sub_1408edad0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Sq_PushPairAndCheck_1408EDAD0(SqVM* vm)
{
    s32 ret = Sq_PushInt_1408B7B30(vm, 0x16, 2);
    if (vm->m_pShared->m_nHasError)
    {
        Sq_RaiseError2_141055B50(vm->m_pShared->m_pErrorCtx, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140645430 symbol=Scrub_ResetIfValid_140645430 status=cleaned name=sub_140645430 subsys=client_entities
extern "C" DECOMP_NOINLINE void Scrub_ResetIfValid_140645430(ScrubReader* reader)
{
    if (reader->m_nArgCount < 2)
        return;
    const char* arg = reader->m_pArg;
    if (!arg || !arg[0])
        return;
    if (Scrub_Validate_140645320(arg) != 0)
        return;
    g_bScrubLoaded_142348AA1 = 0;
    Scrub_Reset_140697C30(g_ScrubCtx_142348AC0);
}

// @decomp va=0x14063bfa0 symbol=C_FuncMoveLinear_vfunc6_14063BFA0 status=cleaned name=C_FuncMoveLinear::vfunc_6 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_FuncMoveLinear_vfunc6_14063BFA0(MoveLinearEnt* self, s32 state)
{
    MoveLinear_Base_14061DE50(self, state);
    if (state == 1 && self->m_nMode != 6)
    {
        MoveLinear_Reset_1407F12F0(self->m_sub440);
        self->m_nMode = 6;
    }
}

// @decomp va=0x140866550 symbol=Player_GetDisplayName_140866550 status=cleaned name=sub_140866550 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Player_GetDisplayName_140866550(PlayerNameEnt* self)
{
    if (self->m_nNameId > 0)
    {
        const char* str = g_pStringSys_14D413E20->vtbl->Lookup(g_pStringSys_14D413E20, self->m_nNameId);
        if (str && str[0])
            return str;
    }
    return *reinterpret_cast<const char**>(self->m_pData + g_nNameOffset_142385CC8);
}

// @decomp va=0x1406fe560 symbol=CInput_VectorDtor_1406FE560 status=cleaned name=CInput::vector_dtor subsys=client_entities
extern "C" DECOMP_NOINLINE CInputObj* CInput_VectorDtor_1406FE560(CInputObj* self, u32 flags)
{
    self->vtbl = &g_pInputVtbl1_1413FFCE8;
    g_pSubDtor_1412969A0(self->m_subE58);
    self->vtbl = &g_pInputVtbl2_1413F9BB0;
    if (flags & 1)
        CInput_Delete_14117FCF0(self, 0xE80);
    return self;
}

// @decomp va=0x1405da400 symbol=AllocObj_Create_1405DA400 status=cleaned name=sub_1405da400 subsys=client_entities
extern "C" DECOMP_NOINLINE void* AllocObj_Create_1405DA400()
{
    MemAlloc* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = MemAlloc_Get_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }
    u8* obj = static_cast<u8*>(alloc->vtbl->Alloc(alloc, 0x20));
    if (obj)
    {
        *reinterpret_cast<void**>(obj) = &g_pAllocObjVtbl_1413E3878;
        *reinterpret_cast<u64*>(obj + 0x08) = 0;
        *reinterpret_cast<u32*>(obj + 0x10) = 9;
        *reinterpret_cast<u64*>(obj + 0x14) = 0xFFFF;
        *reinterpret_cast<float*>(obj + 0x1C) = 1.0f;
        return obj;
    }
    return nullptr;
}

// @decomp va=0x140600780 symbol=StepEnt_SetStep_140600780 status=cleaned name=sub_140600780 subsys=client_entities
extern "C" DECOMP_NOINLINE void StepEnt_SetStep_140600780(B4::StepEnt* self, s32 target)
{
    s32 cur = self->m_nStep;
    if (target < cur)
    {
        b4_Step_Base_1407D7E40(self, 0x10);
        cur = self->m_nStep;
        while (cur >= target)
        {
            b4_Step_Apply_1407C0AF0(self, cur, self);
            --cur;
        }
    }
    else if (target > cur)
    {
        do
        {
            b4_Step_Apply_1407C0AF0(self, cur, self);
            ++cur;
        } while (cur < target);
    }
    self->m_nStep = target;
}

// @decomp va=0x140753c40 symbol=Fade_StopAllFlagged_140753C40 status=cleaned name=sub_140753c40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Fade_StopAllFlagged_140753C40()
{
    for (s32 i = b4_nFadeCount_1647B4FD0 - 1; i >= 0; --i)
    {
        B4::FadeItem* item = b4_ppFadeItems_1647B4FB8[i];
        if (item && item->m_hHandle != 0xFFFF && item->m_bFlag47B)
        {
            b4_pFadeMgr_14C119A68->vtbl->OnStop(b4_pFadeMgr_14C119A68, item->m_hHandle);
            if (item->m_szName[0])
            {
                b4_nCollFlag_1655B9644 = 2;
                b4_Fade_StopA_14095B480(item->m_szName);
                b4_Fade_StopB_140956660(3);
            }
        }
    }
}

// @decomp va=0x1405cf2b0 symbol=Res_Recreate_1405CF2B0 status=cleaned name=sub_1405cf2b0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Res_Recreate_1405CF2B0(B4::ResObj** slot, s32 id, void* param)
{
    if (*slot && (*slot)->vtbl->GetId(*slot) == id)
        return false;
    if (*slot && b4_pRenderSys_14D40B378)
    {
        (*slot)->vtbl->Unbind(*slot, -1);
        (*slot)->vtbl->Release(*slot);
        *slot = nullptr;
    }
    b4_Res_Create_14032C590(slot, param, 0x0A, id, id, 0x1B, 0x104030C);
    return true;
}

// @decomp va=0x14062d620 symbol=C_CombatWeaponClone_vfunc101_14062D620 status=cleaned name=C_CombatWeaponClone::vfunc_101 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_CombatWeaponClone_vfunc101_14062D620(B4::WeaponCloneEnt* self)
{
    u32 mode = *reinterpret_cast<u32*>(self->m_pOwner + 0x3EC);
    if (b4_Weapon_CheckA_140A3AF50(self->m_pOwner))
    {
        mode &= ~0x20u;
        if (b4_Weapon_CheckB_140A3ACA0(self->m_pOwner))
            mode &= ~1u;
    }
    else
    {
        mode |= 0x20u;
    }
    if (mode != self->m_nMode)
    {
        self->m_nMode = mode;
        self->vtbl->Update(self);
    }
    b4_Weapon_Base_140617DC0(self);
    if (!self->m_n744 && !b4_WeaponCv_141F299A8->m_nValue)
        b4_Weapon_AltA_1407D7290(self, -1.0f, 0);
    else
        b4_Weapon_AltB_1405FB4C0(self);
}
} // namespace W5Sec_0

// --- Section: ag_s1e_entity_helpers.cpp (14 functions) ---
namespace W5Sec_1
{
namespace ClientEntityHelpersE
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x10];
    float curtime;   // +0x10
    u8 m_pad14[0x14];
    float frametime; // +0x28
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct ConVarVtbl
{
    u8 m_pad00[0x80];
    void (*SetBool)(void* self, bool value);
};

struct ConVarEx
{
    ConVarVtbl* vtbl;
    u8 m_pad08[0x64];
    s32 m_nValue; // +0x6C
};

struct Vec3
{
    float x, y, z;
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqString
{
    u8 m_pad00[0x40];
    char m_szText[1]; // +0x40
};

struct SqSlot
{
    u32 m_nType;     // +0x00
    u8 m_pad04[0x04];
    SqString* m_pStr; // +0x08
};

struct SqParam
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10]; // +0x10
    u32 m_nType;      // +0x20
    u8 m_pad24[0x04];
    s32 m_nVal;       // +0x28
};

struct SqParam1
{
    u8 m_pad00[0x10];
    u32 m_nType; // +0x10
    u8 m_pad14[0x04];
    s32 m_nVal;  // +0x18
};

struct SqParamStr
{
    u8 m_pad00[0x18];
    SqString* m_pStr; // +0x18
};

struct SqVM
{
    u8 m_pad00[0x58];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
    u8 m_pad68[0x10];
    s32 m_nTop;           // +0x78
    u8 m_pad7C[0x0C];
    SqSlot* m_pStack;     // +0x88
};

struct EngineVtbl
{
    u8 m_pad00[0xB8];
    void (*ExecuteClientCmd)(void* self, const char* cmd);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct StringTableVtbl
{
    u8 m_pad00[0x50];
    const char* (*GetString)(void* self, s32 index);
};

struct StringTable
{
    StringTableVtbl* vtbl;
};

struct MemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
    u8 m_pad10[0x18];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct URLButtonVtbl
{
    u8 m_pad00[0x240];
    void (*Repaint)(void* self, s32 a2, s32 a3);
    u8 m_pad248[0x6A0];
    void (*InvalidateLayout)(void* self);
};

struct URLButton
{
    URLButtonVtbl* vtbl;
    u8 m_pad08[0x316];
    u16 m_nFlags; // +0x31E
};

struct LoopEnt
{
    u8 m_pad00[0x520];
    u8 m_bFlag520; // +0x520
    u8 m_pad521[0x2DB];
    u8 m_bFlag7FC; // +0x7FC
};

struct StatFadeData
{
    u8 m_pad00[0x1428];
    float m_flStartTime; // +0x1428
};

struct SubRecord1A0
{
    u32 m_nVal;        // +0x00
    u8 m_bFlag;        // +0x04
    u8 m_pad05[0x03];
    u8 m_data[0x188];  // +0x08
    u8 m_pad190[0x10];
};

struct MultiVtblBase
{
    void* vtbl00;
    u8 m_pad08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 m_pad30[0x12D2];
    u16 m_w1302;  // +0x1302
    s32 m_n1304;  // +0x1304
    u8 m_pad1308[0x18];
    s32 m_n1320;  // +0x1320
    u8 m_pad1324[0xA4];
    u64 m_u13C8;  // +0x13C8
    s32 m_n13D0;  // +0x13D0
    u8 m_pad13D4[0x38];
    u8 m_b140C;   // +0x140C
    u8 m_pad140D[0x13];
    u8 m_b1420;   // +0x1420
};

struct KeyFieldResult
{
    void* m_pValue; // +0x00
    u8 m_pad08[0x06];
    u16 m_nType;    // +0x0E
};

struct KeyFieldOut
{
    void* m_pValue;
};

struct SimpleEmitter
{
    void* vtbl;
    const char* m_pszName; // +0x08
    u8 m_sub10[0x130];     // +0x10
    u64 m_u140;            // +0x140
    u32 m_u148;            // +0x148
    u32 m_u14C;            // +0x14C
    u32 m_u150;            // +0x150
};

struct SimpleColorSrc
{
    u8 m_pad00[0x40];
    u8 r, g, b; // +0x40
};

struct EntParentVtbl
{
    u8 m_pad00[0x558];
    void* (*GetChild)(void* self);
    u8 m_pad560[0x30];
    void* (*GetOwner)(void* self);
};

struct EntParent
{
    EntParentVtbl* vtbl;
    u8 m_pad08[0x38C];
    u32 m_fFlags; // +0x394
};

struct Player135Vtbl
{
    u8 m_pad00[0x4B8];
    bool (*CheckAllowed)(void* self);
};

struct Player135
{
    Player135Vtbl* vtbl;
    u8 m_pad08[0x38C];
    u32 m_fFlags;    // +0x394
    u8 m_pad398[0x690];
    u32 m_nMaskA28;  // +0xA28
    u8 m_bFlagA2C;   // +0xA2C
    u8 m_padA2D;
    u8 m_bFlagA2E;   // +0xA2E
    u8 m_padA2F[0x3063];
    u8 m_bFlag3A92;  // +0x3A92
};

struct VehicleEnt
{
    u8 m_pad00[0x1304];
    u32 m_hDriver;   // +0x1304
    u8 m_pad1308[0x18];
    u8 m_bFlag1320;  // +0x1320
};

struct StatusOwnerEnt
{
    u8 m_pad00[0x9D0];
    void* m_pPlugin; // +0x9D0
};

struct StatusPluginEnt
{
    u8 m_pad00[0x43C];
    u32 m_hOwner; // +0x43C
};

struct CascadeLightVtbl
{
    u8 m_pad00[0x328];
    void (*UpdateState)(void* self);
};

struct CascadeLight
{
    CascadeLightVtbl* vtbl;
    u8 m_pad08[0x3E4];
    u32 m_nMode;      // +0x3EC
    u8 m_pad3F0[0xE8];
    s32 m_nIndex;     // +0x4D8
    u8 m_pad4DC[0x2D0];
    float m_flTime;   // +0x7AC
    u8 m_pad7B0[0x27D];
    u8 m_bFlagA2D;    // +0xA2D
};

struct ShadowSysVtbl
{
    u8 m_pad00[0x1E8];
    void (*SetActive)(void* self, bool active);
};

struct ShadowSys
{
    ShadowSysVtbl* vtbl;
};

struct CollisionEventData
{
    u8 m_pad00[0x1C];
    float m_flSpeed;  // +0x1C
    float m_flEnergy; // +0x20
};

struct CollisionEventSys
{
    u8 m_pad00[0xA8];
    s32 m_nDepth; // +0xA8
};

struct SaveScopeVtbl
{
    void (*Restore)(void* self, s32 state);
    s32 (*Save)(void* self);
    u8 m_pad10[0x08];
    void (*Finish)(void* self, s32 a2, s32 a3);
};

struct SaveScope
{
    SaveScopeVtbl* vtbl;
};

struct PosHolder
{
    u8 m_pad00[0x124];
    Vec3 m_vecPos; // +0x124
};

struct PosOwner
{
    u8 m_pad00[0x2800];
    u8 m_bTransform; // +0x2800
};

struct PosCtx
{
    u8 m_pad00[0x08];
    PosOwner* m_pOwner;  // +0x08
    PosHolder* m_pHolder; // +0x10
};

struct BroadcastNode
{
    u8 m_pad00[0x31C];
    s32 m_nParam;         // +0x31C
    u8 m_pad320[0x10];
    BroadcastNode* m_pNext; // +0x330
};

struct SmoothEnt
{
    u8 m_pad00[0x4050];
    float m_flStartTime; // +0x4050
    float m_flDuration;  // +0x4054
    float m_flStartVal;  // +0x4058
    float m_flTargetVal; // +0x405C
};

struct ModelCheckVtbl
{
    u8 m_pad00[0x58];
    void* (*GetParent)(void* self);
};

struct ModelCheckSub
{
    ModelCheckVtbl* vtbl;
};

struct ModelCheckEntVtbl
{
    u8 m_pad00[0x2E0];
    void (*Func2E0)(void* self);
    u8 m_pad2E8[0x40];
    void (*Func328)(void* self);
};

struct ModelCheckEnt
{
    ModelCheckEntVtbl* vtbl;
    u8 m_pad08[0x08];
    ModelCheckSub m_sub10; // +0x10
    u8 m_pad18[0x90];
    s16 m_nIndex;          // +0xA8
    u8 m_padAA[0x3AE];
    u8 m_sub458[0x3C8];    // +0x458
    u8 m_sub820[0x10];     // +0x820
};

struct FlagTreeNode
{
    u8 m_pad00[0xE4];
    u32 m_fFlags;                // +0xE4
    u8 m_padE8[0x80];
    FlagTreeNode* m_pNext;       // +0x168
    u8 m_pad170[0x30];
    FlagTreeNode* m_pFirstChild; // +0x1A0
    u8 m_pad1A8[0x738];
    u8 m_bFlag8E0;               // +0x8E0
};

struct FlagTreeEntry
{
    u8 m_pad00[0x20];
    FlagTreeNode* m_pNode; // +0x20
};

struct FlagTreeList
{
    u8 m_pad00[0x10];
    FlagTreeEntry* m_pEntries; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;              // +0x28
};

struct ViewModelEnt
{
    u8 m_pad00[0x16D8];
    u32 m_hOwner; // +0x16D8
};

struct VramObjVtbl
{
    u8 m_pad00[0x130];
    void (*SetLowVram)(void* self, bool low);
};

struct VramObj
{
    VramObjVtbl* vtbl;
};

struct VramCfg
{
    u8 m_pad00[0x4A8];
    u32 m_nVramMB; // +0x4A8
};

struct VramInfo
{
    u8 m_pad00[0x410];
    VramCfg* m_pCfg; // +0x410
    u8 m_pad418[0x98];
    VramObj* m_pObj; // +0x4B0
};

struct Shared693OuterVtbl
{
    u8 m_pad00[0x3A0];
    void (*SetVal)(void* self, float value);
};

struct Shared693Outer
{
    Shared693OuterVtbl* vtbl;
};

struct Shared693Ent
{
    u8 m_pad00[0x37C];
    u32 m_fFlags;  // +0x37C
    u8 m_pad380[0x696];
    u8 m_bFlagA16; // +0xA16
};

struct TitanEnt
{
    u8 m_pad00[0x1A40];
    u32 m_hTarget;       // +0x1A40
    u8 m_pad1A44[0x4C];
    u16 m_w1A90;         // +0x1A90
    u8 m_b1A92;          // +0x1A92
    u16 m_w1A93;         // +0x1A93
    u8 m_pad1A95[0x13];
    float m_flStartTime; // +0x1AA8
    u8 m_pad1AAC[0x10];
    s32 m_n1ABC;         // +0x1ABC
    float m_fl1AC0;      // +0x1AC0
};

struct ModelPropVtbl
{
    u8 m_pad00[0x58];
    void* (*GetExtra)(void* self);
};

struct ModelPropEnt
{
    ModelPropVtbl* vtbl;
    u8 m_pad08[0x10C8];
    void* m_pCached; // +0x10D0
};

struct NameEntry
{
    u8 m_pad00[0x38];
    s32 m_nIndex; // +0x38
};

struct CompareInner
{
    u8 m_pad00[0x1E8];
    const char* m_pszName; // +0x1E8
    u8 m_pad1F0[0x10];
    u64 m_uLen;            // +0x200
};

struct CompareOuter
{
    u8 m_pad00[0x98];
    CompareInner* m_pInner; // +0x98
};

struct RopeNode
{
    u8 m_pad00[0xE9C];
    s32 m_nData; // +0xE9C
};

struct RopeRegVtbl
{
    u8 m_pad00[0x10];
    bool (*Register)(void* self, void* ent);
};

struct RopeReg
{
    RopeRegVtbl* vtbl;
};

struct DispatchItemVtbl
{
    u8 m_pad00[0x198];
    void (*Notify)(void* self, void* ent, void* ctx);
};

struct DispatchItem
{
    DispatchItemVtbl* vtbl;
};

struct DispatchData
{
    u8 m_pad00[0x228];
    DispatchItem** m_ppItems; // +0x228
};

struct DispatchHolder
{
    u8 m_pad00[0x98];
    DispatchData* m_pData; // +0x98
};

struct DispatchNode
{
    DispatchHolder* m_pHolder; // +0x00
    u8 m_pad08[0x08];
    u16 m_nIndex;              // +0x10
    s16 m_nMode;               // +0x12
};

struct NotifyPanelVtbl
{
    u8 m_pad00[0x210];
    void (*SetInfo)(void* self, void* info);
};

struct NotifyPanel
{
    NotifyPanelVtbl* vtbl;
};

struct NotifyGlobal
{
    u8 m_pad00[0xA19];
    u8 m_bEnabled; // +0xA19
};

struct TriggerObj
{
    u8 m_pad00[0xA80];
    char m_szFlag[1]; // +0xA80
};

struct SqTriggerCfg
{
    u8 m_pad00[0x2B8];
    bool (*IsEnabled)(void* self);
};

struct SqTriggerSys
{
    SqTriggerCfg* vtbl;
};
} // namespace ClientEntityHelpersE
namespace ClientEntityBatch3E
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct EngineVtbl
{
    u8 m_pad00[0x28];
    void (*Func28)(void* self, const char* arg, void* out);
    u8 m_pad30[0x7C8];
    bool (*IsActive7F8)(void* self);
    u8 m_pad800[0x08];
    bool (*IsActive808)(void* self);
    u8 m_pad810[0x188];
    bool (*IsActive998)(void* self);
    u8 m_pad9A0[0xD0];
    s32 (*GetIntA70)(void* self);
    u8 m_padA78[0x2E0];
    void* (*GetSpecInfo)(void* self);
    u8 m_padD60[0x18];
    bool (*QueryD78)(void* self, void* a, void* b, void* c, u8* out);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct RenderSysVtbl
{
    u8 m_pad00[0x180];
    u8* (*GetMode)(void* self);
    u8 m_pad188[0x2B8];
    const char* (*Resolve440)(void* self, const char* arg);
};

struct RenderSys
{
    RenderSysVtbl* vtbl;
};

struct DisplaySysVtbl
{
    u8 m_pad00[0x18];
    void (*GetDims)(void* self, s32* outW, s32* outH);
};

struct DisplaySys
{
    DisplaySysVtbl* vtbl;
};

struct HudCheckSysVtbl
{
    u8 m_pad00[0x58];
    u8* (*GetState)(void* self);
    u8 m_pad60[0xA8];
    bool (*IsEnabled108)(void* self);
};

struct HudCheckSys
{
    HudCheckSysVtbl* vtbl;
};

struct GameUiSysVtbl
{
    u8 m_pad00[0xA0];
    s32 (*GetStateA0)(void* self);
};

struct GameUiSys
{
    GameUiSysVtbl* vtbl;
};

struct InputMapSysVtbl
{
    u8 m_pad00[0x78];
    bool (*Check78)(void* self, void* ptr);
};

struct InputMapSys
{
    InputMapSysVtbl* vtbl;
};

struct SqVMState
{
    u8 m_pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nHasError;   // +0x4438
};

struct SqString
{
    u8 m_pad00[0x40];
    char m_szText[1]; // +0x40
};

struct SqParam2Int
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10]; // +0x10
    u32 m_nType;      // +0x20
    u8 m_pad24[0x04];
    s32 m_nVal;       // +0x28
};

struct SqParam3IntBool
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10]; // +0x10
    u32 m_nType;      // +0x20
    u8 m_pad24[0x04];
    s32 m_nVal;       // +0x28
    u8 m_pad2C[0x0C];
    s32 m_nBool;      // +0x38
};

struct SqParam2StrOpt
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10]; // +0x10
    u8 m_pad20[0x08];
    SqString* m_pStr; // +0x28
    u32 m_nOptType;   // +0x30
};

struct SqParam3StrOpt
{
    u8 m_pad00[0x10];
    u8 m_obj10[0x10];  // +0x10
    u8 m_pad20[0x08];
    SqString* m_pStr1; // +0x28
    u8 m_pad30[0x08];
    SqString* m_pStr2; // +0x38
};

struct SqParam4Res
{
    u8 m_pad00[0x10];
    u32 m_nType1;      // +0x10
    u8 m_pad14[0x04];
    s32 m_nVal1;       // +0x18
    u8 m_pad1C[0x08];
    u8 m_pos24[0x0C];  // +0x24
    u8 m_obj30[0x10];  // +0x30
    u32 m_nType2;      // +0x40
    u8 m_pad44[0x04];
    s32 m_nVal2;       // +0x48
};

struct SqVM
{
    u8 m_pad00[0x58];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
};

struct SqObj16
{
    u64 a;
    u64 b;
};

struct TeamCheckEnt
{
    u8 m_pad00[0xA8];
    s16 m_nTeam;       // +0xA8
    u8 m_padAA[0x776];
    u8 m_sub820[0x10]; // +0x820
    u8 m_pad830[0x1294];
    u32 m_hParent;     // +0x1AC4
    u8 m_pad1AC8[0x38];
    s32 m_nLastTeam;   // +0x1B00
};

struct ParentFlagEnt
{
    u8 m_pad00[0x26B2];
    u8 m_bActive; // +0x26B2
};

struct SlotItem
{
    s32 m_nType;   // +0x00
    s32 m_nKey;    // +0x04
    u32 m_uHandle; // +0x08
    s32 m_nVal;    // +0x0C
    s32 m_v[3];    // +0x10
};

struct SlotHandleSrc
{
    u8 m_pad00[0x08];
    u32 m_hEnt; // +0x08
};

struct LinkedNodeA
{
    u8 m_pad00[0x130];
    u16 m_nPrev; // +0x130
    u16 m_nNext; // +0x132
    u8 m_pad134[0x0C];
};

struct LinkedListA
{
    u8* m_pMem;   // +0x00
    u8 m_pad08[0x10];
    u16 m_nHead;  // +0x18
    u16 m_nTail;  // +0x1A
    u16 m_nFree;  // +0x1C
    u16 m_nCount; // +0x1E
    u8 m_pad20[0x02];
    u16 m_nPeak;  // +0x22
};

struct LinkedNodeB
{
    u8 m_pad00[0x04];
    u16 m_nPrev; // +0x04
    u16 m_nNext; // +0x06
};

struct LinkedListB
{
    LinkedNodeB* m_pMem; // +0x00
    u32 m_nAlloc;        // +0x08
    u8 m_pad0C[0x0C];
    u32 m_nHead;         // +0x18
    u32 m_nTail;         // +0x1C
    u32 m_nFree;         // +0x20
    u32 m_nCount;        // +0x24
    u8 m_pad28[0x04];
    u32 m_nPeak;         // +0x2C
};

struct LinkedNodeC
{
    u8 m_pad00[0x08];
    u16 m_nPrev; // +0x08
    u16 m_nNext; // +0x0A
};

struct LinkedListC
{
    LinkedNodeC* m_pMem; // +0x00
    u32 m_nAlloc;        // +0x08
    u8 m_pad0C[0x0C];
    u32 m_nHead;         // +0x18
    u32 m_nTail;         // +0x1C
    u32 m_nFree;         // +0x20
    u32 m_nCount;        // +0x24
    u8 m_pad28[0x04];
    u32 m_nPeak;         // +0x2C
};

struct LinkedNodeD
{
    u8 m_pad00[0x10];
    u16 m_nPrev; // +0x10
    u16 m_nNext; // +0x12
};

struct LinkedListD
{
    LinkedNodeD* m_pMem; // +0x00
    u16 m_nAlloc;        // +0x08
    u8 m_pad0A[0x0E];
    u16 m_nHead;         // +0x18
    u16 m_nTail;         // +0x1A
    u16 m_nFree;         // +0x1C
    u16 m_nCount;        // +0x1E
    u8 m_pad20[0x02];
    u16 m_nPeak;         // +0x22
};

struct NetVarDef
{
    u8 m_pad00[0x0C];
    s32 m_nType;   // +0x0C
    s32 m_nOffset; // +0x10
    u8 m_pad14[0x24];
};

struct NetVarSysVtbl
{
    u8 m_pad00[0x748];
    bool (*GetBool)(void* self, s32 offset);
};

struct NetVarSys
{
    NetVarSysVtbl* vtbl;
};

struct SpecInfo
{
    u8 m_pad00[0x178];
    s32 m_nCount; // +0x178
    u8 m_pad17C[0x83];
    u8 m_bActive; // +0x1FF
    u8 m_pad200[0x118];
    u8 m_entries[1]; // +0x318
};

struct PlayerCheckVtbl
{
    u8 m_pad00[0x550];
    u8* (*AsPlayer)(void* self);
};

struct PlayerCheckEnt
{
    PlayerCheckVtbl* vtbl;
};

struct Player2220
{
    u8 m_pad00[0x2220];
    void* m_pKey; // +0x2220
};

struct Player135Veh
{
    u8 m_pad00[0x1304];
    u32 m_hDriver; // +0x1304
};

struct Player135Loc
{
    u8 m_pad00[0x2628];
    u32 m_hVehicle; // +0x2628
};

struct ChildFlagEnt
{
    u8 m_pad00[0x58];
    u32 m_fFlags;    // +0x58
    u8 m_pad5C[0x7B0];
    u32 m_hChild;    // +0x80C
    u32 m_hSibling;  // +0x810
};

struct Node68C
{
    u8 m_pad00[0x08];
    u32 m_nId;    // +0x08
    u8 m_pad0C[0xCD0];
    u8 m_bAdded;  // +0xCDC
};

struct VecGrow
{
    s32* m_pMem;   // +0x00
    s64 m_nCap;    // +0x08
    u8 m_pad10[0x08];
    s32 m_nCount;  // +0x18
};

struct RingEntry
{
    u8 m_bValid; // +0x00
    u8 m_pad01[0x03];
    s32 m_nTick; // +0x04
    u8 m_pad08[0x08];
};

struct RingBuf
{
    RingEntry m_entries[0x2EE]; // +0x0000
    u8 m_bEnabled;              // +0x2EE0
    u8 m_pad2EE1[0x0F];
    s32 m_nHead;                // +0x2EF0
    s32 m_nCount;               // +0x2EF4
};

struct RingOwner
{
    u8 m_pad00[0x8A8];
    RingBuf* m_pBuf; // +0x8A8
};

struct SaveItem
{
    u8 m_pad00[0x20];
    s32 m_nValue; // +0x20
};

struct ModelPropSubVtbl
{
    u8 m_pad00[0x58];
    void* (*GetExtra)(void* self);
};

struct ModelPropSub
{
    ModelPropSubVtbl* vtbl;
};

struct ModelPropEnt
{
    u8 m_pad00[0x10];
    ModelPropSub m_sub10; // +0x10
    u8 m_pad18[0x10A0];
    u8 m_sub10B8[0x20];   // +0x10B8
    u8 m_bInit;           // +0x10D8
    u8 m_pad10D9[0x07];
    void* m_pData;        // +0x10E0
};

struct StateCopySrc
{
    u8 m_pad00[0x08];
    s32 m_nId;       // +0x08
    u8 m_pad0C[0x3A5C];
    u8 m_b3A68;      // +0x3A68
    u8 m_pad3A69[0x03];
    u32 m_hRef;      // +0x3A6C
    s32 m_v3A70[3];  // +0x3A70
    s32 m_v3A7C[3];  // +0x3A7C
    s32 m_n3A88;     // +0x3A88
};

struct StateCopyDst
{
    s32 m_v00[3];   // +0x00
    u8 m_pad0C[0x0C];
    s32 m_v18[3];   // +0x18
    u8 m_pad24[0x2C];
    s32 m_n50;      // +0x50
    u8 m_pad54[0x18];
    u8 m_b6C;       // +0x6C
    u8 m_pad6D[0x07];
    s32 m_n74;      // +0x74
    u8 m_pad78[0x04];
    s32 m_n7C;      // +0x7C
};

struct ItemState
{
    u8 m_pad00[0x08];
    u8 m_bFlag08; // +0x08
};

struct ItemCheckEnt
{
    u8 m_pad00[0x3E8];
    u8 m_pad3E8[0x00];
};

struct Ent3E8Vtbl
{
    u8 m_pad00[0x138];
    bool (*Check138)(void* self);
};

struct Ent3E8
{
    Ent3E8Vtbl* vtbl;
};

struct Ent3E8Holder
{
    u8 m_pad00[0x3E8];
    Ent3E8* m_pObj; // +0x3E8
};

struct DbgItemVtbl
{
    u8 m_pad00[0x30];
    void (*Reset)(void* self);
};

struct DbgItem
{
    DbgItemVtbl* vtbl;
};

struct DbgList
{
    u8 m_pad00[0x10];
    DbgItem** m_ppItems; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;        // +0x28
};

struct DbgState
{
    u8 m_pad00[0x2B8];
    s32 m_n2B8; // +0x2B8
    u8 m_pad2BC[0x1C];
    s32 m_n2D8; // +0x2D8
};

struct PanelCanDraw
{
    u8 m_pad00[0xE48];
    void* m_pCtx; // +0xE48
};

struct GroupListEntry
{
    u8 m_pad00[0x18];
    s32 m_nCount;   // +0x18
    u8 m_pad1C[0x04];
    u8* m_pItem;    // +0x20
};

struct GroupList
{
    u8 m_pad00[0x10];
    GroupListEntry* m_pEntries; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;               // +0x28
};

struct ChildEntAA
{
    u8 m_pad00[0x98];
    void* m_pModel; // +0x98
    u8 m_padA0[0x0A];
    u8 m_bAA;       // +0xAA
};

struct SubPtr40
{
    u8 m_pad00[0x10];
    void* m_pPtr; // +0x10
};

struct LinkNode4
{
    u8 m_pad00[0x08];
    s32 m_nPrev; // +0x08
    s32 m_nNext; // +0x0C
};

struct Vec2Int
{
    u8 m_pad00[0x2130];
    u64 m_uKey; // +0x2130
};
} // namespace ClientEntityBatch3E
using namespace ClientEntityHelpersE;

extern "C" EntInfo g_EntInfo_141F33F58[];
extern "C" const char W5S1_g_szEmpty_141324120[];
extern "C" NotifyGlobal* g_pNotifyGlobal_168160A78;
extern "C" SaveScope* g_pSaveScope_14D415020;
extern "C" u8 g_bSkipSaveA_1423312E8;
extern "C" u8 g_bSkipSaveB_1423312F8;
extern "C" void LoopEnt_Base_1405EC360(LoopEnt* self);
extern "C" void LoopEnt_StepA_1407C0BE0(LoopEnt* self, s32 i);
extern "C" void LoopEnt_StepB_1407C1360(LoopEnt* self, s32 i);
extern "C" void Notify_Build_14075E530(void* buf, const char* msg, float a3, float a4);
extern "C" void Weapon_GetKeyField_1408B3D10(KeyFieldResult* out, const char* weapon, const char* mods, const char* field);
extern "C" void Sq_Error_1408DDB70(const char* fmt, const char* fn, const char* field, const char* weapon);
extern "C" void Save_Run_1409A7570(void* self, void* arg);
extern "C" void ModelCheck_Base_1407D7E40(ModelCheckEnt* self, s32 mode);
extern "C" bool ModelCheck_Query_1407DBE00(ModelCheckEnt* self, s32 idx);
extern "C" void ModelCheck_Post_1409048D0(u8* sub, s32 arg);
extern "C" void ModelCheck_Reset_1407F17D0(u8* sub);
extern "C" void StatusPlugin_Base_140621D70(StatusPluginEnt* self);
extern "C" void Ent_SetState_14089E300(void* ent, bool a2, bool a3);
extern "C" ClientEntityBatch3E::EntInfo g_EntInfo3_141F33F58[];
extern "C" ClientEntityBatch3E::EngineClient* g_pEngineClient3_14D415040;
extern "C" ClientEntityBatch3E::HudCheckSys* g_pHudCheckSys_167F508D8;
extern "C" u8 g_bSkipSaveA3_1423312E8;
extern "C" u8 g_bSkipSaveB3_1423312F8;
extern "C" u8 g_bSaveCacheValid_167F507EC;
extern "C" u8 g_bSaveCacheReady_14D47521F;
extern "C" u8* g_pSaveSrc_14D414740;
extern "C" u8 g_SaveDst_1641FEDE0[];
extern "C" void TeamEnt_Post_1409048D0(u8* sub, s32 arg);
extern "C" void Memmove_14119E100(void* dst, const void* src, size_t size);
extern "C" void ModelProp_Init_1407CA870(ClientEntityBatch3E::ModelPropEnt* self);
extern "C" void ModelProp_Pre_1405EEA00(ClientEntityBatch3E::ModelPropEnt* self, void* data);
extern "C" void ModelProp_Eval_1405EEBC0(ClientEntityBatch3E::ModelPropEnt* self, u8* sub, s32 idx, void* a4, void* a5);
extern "C" void Dbg_FinishA_140486BD0(ClientEntityBatch3E::DbgState* state, bool flag);
extern "C" void Dbg_FinishB_140487110(ClientEntityBatch3E::DbgState* state, bool flag);

// @decomp va=0x140602100 symbol=shared_vfunc_602100_140602100 status=cleaned name=shared_vfunc_602100 subsys=client_entities
extern "C" DECOMP_NOINLINE void shared_vfunc_602100_140602100(LoopEnt* self)
{
    LoopEnt_Base_1405EC360(self);
    if (self->m_bFlag7FC || self->m_bFlag520)
    {
        for (s32 i = 0; i < 9; ++i)
            LoopEnt_StepA_1407C0BE0(self, i);
    }
    for (s32 i = 0; i < 4; ++i)
        LoopEnt_StepB_1407C1360(self, i);
}

// @decomp va=0x14075e600 symbol=NotifyPanel_Show_14075E600 status=cleaned name=sub_14075e600 subsys=client_entities
extern "C" DECOMP_NOINLINE void NotifyPanel_Show_14075E600(NotifyPanel* self, const char* msg)
{
    if (g_pNotifyGlobal_168160A78->m_bEnabled && msg && msg[0])
    {
        u8 buf[80];
        *reinterpret_cast<s32*>(buf) = 1;
        Notify_Build_14075E530(buf, msg, 0.0f, 1.0f);
        self->vtbl->SetInfo(self, buf);
    }
    else
    {
        self->vtbl->SetInfo(self, nullptr);
    }
}

// @decomp va=0x1408b4150 symbol=Weapon_GetKeyFieldAsset_WithMods_1408B4150 status=cleaned name=sub_1408b4150 subsys=client_entities
extern "C" DECOMP_NOINLINE KeyFieldOut* Weapon_GetKeyFieldAsset_WithMods_1408B4150(KeyFieldOut* out, const char* weapon, const char* mods, const char* field)
{
    KeyFieldResult res;
    Weapon_GetKeyField_1408B3D10(&res, weapon, mods, field);
    if (res.m_nType == 0)
    {
        out->m_pValue = const_cast<char*>(W5S1_g_szEmpty_141324120);
        return out;
    }
    if (res.m_nType != 0x22)
    {
        Sq_Error_1408DDB70("%s: Field %s for weapon %s is not an asset.", "Client_GetWeaponInfoFileKeyFieldAsset_WithMods_Global", field, weapon);
        out->m_pValue = const_cast<char*>(W5S1_g_szEmpty_141324120);
        return out;
    }
    out->m_pValue = res.m_pValue;
    return out;
}

// @decomp va=0x1408b40d0 symbol=Weapon_GetKeyFieldAsset_1408B40D0 status=cleaned name=sub_1408b40d0 subsys=client_entities
extern "C" DECOMP_NOINLINE KeyFieldOut* Weapon_GetKeyFieldAsset_1408B40D0(KeyFieldOut* out, const char* weapon, const char* field)
{
    KeyFieldResult res;
    Weapon_GetKeyField_1408B3D10(&res, weapon, nullptr, field);
    if (res.m_nType == 0)
    {
        out->m_pValue = const_cast<char*>(W5S1_g_szEmpty_141324120);
        return out;
    }
    if (res.m_nType != 0x22)
    {
        Sq_Error_1408DDB70("%s: Field %s for weapon %s is not an asset.", "Client_GetWeaponInfoFileKeyFieldAsset_Global", field, weapon);
        out->m_pValue = const_cast<char*>(W5S1_g_szEmpty_141324120);
        return out;
    }
    out->m_pValue = res.m_pValue;
    return out;
}

// @decomp va=0x140804b90 symbol=SaveScope_Execute_140804B90 status=cleaned name=sub_140804b90 subsys=client_entities
extern "C" DECOMP_NOINLINE void SaveScope_Execute_140804B90(void* self, void* arg)
{
    s32 saved = g_pSaveScope_14D415020->vtbl->Save(g_pSaveScope_14D415020);
    if (!g_bSkipSaveA_1423312E8 || g_bSkipSaveB_1423312F8)
        Save_Run_1409A7570(self, arg);
    g_pSaveScope_14D415020->vtbl->Restore(g_pSaveScope_14D415020, saved);
    g_pSaveScope_14D415020->vtbl->Finish(g_pSaveScope_14D415020, 0, 1);
}

// @decomp va=0x140623780 symbol=shared_vfunc_623780_140623780 status=cleaned name=shared_vfunc_623780 subsys=client_entities
extern "C" DECOMP_NOINLINE void shared_vfunc_623780_140623780(ModelCheckEnt* self)
{
    ModelCheck_Base_1407D7E40(self, 7);
    self->vtbl->Func2E0(self);
    ModelCheck_Reset_1407F17D0(self->m_sub458);
    self->vtbl->Func328(self);
    if (ModelCheck_Query_1407DBE00(self, self->m_nIndex) && !self->m_sub10.vtbl->GetParent(&self->m_sub10))
        ModelCheck_Post_1409048D0(self->m_sub820, 0);
}

// @decomp va=0x14089bd90 symbol=C_StatusEffectPlugin_vfunc122_14089BD90 status=cleaned name=C_StatusEffectPlugin::vfunc_122 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_StatusEffectPlugin_vfunc122_14089BD90(StatusPluginEnt* self)
{
    u32 h = self->m_hOwner;
    if (h != 0xFFFFFFFF)
    {
        EntInfo& info = g_EntInfo_141F33F58[static_cast<u16>(h)];
        if (info.m_nSerial == (h >> 16))
        {
            StatusOwnerEnt* owner = static_cast<StatusOwnerEnt*>(info.m_pEntity);
            if (owner && owner->m_pPlugin == self && owner->m_pPlugin)
            {
                Ent_SetState_14089E300(owner, false, true);
                owner->m_pPlugin = nullptr;
            }
        }
    }
    StatusPlugin_Base_140621D70(self);
}

// @decomp va=0x140629b70 symbol=TeamCheck_Update_140629B70 status=cleaned name=sub_140629b70 subsys=client_entities
extern "C" DECOMP_NOINLINE void TeamCheck_Update_140629B70(ClientEntityBatch3E::TeamCheckEnt* self)
{
    s32 team = self->m_nTeam;
    if (team == self->m_nLastTeam)
        return;
    if (g_bSkipSaveA3_1423312E8 && !g_bSkipSaveB3_1423312F8)
        return;
    u32 h = self->m_hParent;
    if (h != 0xFFFFFFFF)
    {
        ClientEntityBatch3E::EntInfo& info = g_EntInfo3_141F33F58[static_cast<u16>(h)];
        if (info.m_nSerial == (h >> 16))
        {
            ClientEntityBatch3E::ParentFlagEnt* parent = static_cast<ClientEntityBatch3E::ParentFlagEnt*>(info.m_pEntity);
            if (parent && parent->m_bActive)
                TeamEnt_Post_1409048D0(self->m_sub820, 0);
        }
    }
    self->m_nLastTeam = team;
}

// @decomp va=0x14068c300 symbol=SaveCache_Copy_14068C300 status=cleaned name=sub_14068c300 subsys=client_entities
extern "C" DECOMP_NOINLINE void SaveCache_Copy_14068C300(ClientEntityBatch3E::SaveItem* self, void*, s32* outVal)
{
    if (g_bSaveCacheReady_14D47521F && !g_pEngineClient3_14D415040->vtbl->IsActive7F8(g_pEngineClient3_14D415040))
    {
        if (!g_bSaveCacheValid_167F507EC && g_pSaveSrc_14D414740)
        {
            Memmove_14119E100(g_SaveDst_1641FEDE0, g_pSaveSrc_14D414740 + 0xA00, 0x2648);
            *outVal = self->m_nValue;
            g_bSaveCacheValid_167F507EC = 1;
            return;
        }
    }
    else
    {
        g_bSaveCacheValid_167F507EC = 0;
    }
    *outVal = self->m_nValue;
}

// @decomp va=0x1406b5c80 symbol=LinkedListB_Unlink_1406B5C80 status=cleaned name=sub_1406b5c80 subsys=client_entities
extern "C" DECOMP_NOINLINE void LinkedListB_Unlink_1406B5C80(ClientEntityBatch3E::LinkedListB* list, u32 idx)
{
    if (idx >= list->m_nAlloc || idx > list->m_nPeak)
        return;
    ClientEntityBatch3E::LinkedNodeB* mem = list->m_pMem;
    ClientEntityBatch3E::LinkedNodeB& node = mem[idx];
    if (node.m_nPrev == idx)
        return;
    u16 prev = node.m_nPrev;
    u16 next = node.m_nNext;
    if (prev != 0xFFFF)
        mem[prev].m_nNext = next;
    else
        list->m_nHead = next;
    prev = node.m_nPrev;
    next = node.m_nNext;
    if (next != 0xFFFF)
        list->m_pMem[next].m_nPrev = prev;
    else
        list->m_nTail = prev;
    node.m_nNext = static_cast<u16>(idx);
    node.m_nPrev = static_cast<u16>(idx);
    --list->m_nCount;
}

// @decomp va=0x1406b5f10 symbol=LinkedListC_Unlink_1406B5F10 status=cleaned name=sub_1406b5f10 subsys=client_entities
extern "C" DECOMP_NOINLINE void LinkedListC_Unlink_1406B5F10(ClientEntityBatch3E::LinkedListC* list, u32 idx)
{
    if (idx >= list->m_nAlloc || idx > list->m_nPeak)
        return;
    ClientEntityBatch3E::LinkedNodeC& node = list->m_pMem[idx];
    if (node.m_nPrev == idx)
        return;
    if (node.m_nPrev != 0xFFFF)
        list->m_pMem[node.m_nPrev].m_nNext = node.m_nNext;
    else
        list->m_nHead = node.m_nNext;
    if (node.m_nNext != 0xFFFF)
        list->m_pMem[node.m_nNext].m_nPrev = node.m_nPrev;
    else
        list->m_nTail = node.m_nPrev;
    node.m_nNext = static_cast<u16>(idx);
    node.m_nPrev = static_cast<u16>(idx);
    --list->m_nCount;
}

// @decomp va=0x1405eef10 symbol=shared_vfunc_5eef10_1405EEF10 status=cleaned name=shared_vfunc_5eef10 subsys=client_entities
extern "C" DECOMP_NOINLINE void shared_vfunc_5eef10_1405EEF10(ClientEntityBatch3E::ModelPropEnt* self, s32 idx, void* a3, void* a4)
{
    if (!self->m_bInit)
    {
        if (!self->m_pData && self->m_sub10.vtbl->GetExtra(&self->m_sub10))
            ModelProp_Init_1407CA870(self);
        ModelProp_Pre_1405EEA00(self, self->m_pData);
    }
    ModelProp_Eval_1405EEBC0(self, self->m_sub10B8, idx + 1, a3, a4);
}

// @decomp va=0x1406fa3d0 symbol=DbgList_ResetAll_1406FA3D0 status=cleaned name=sub_1406fa3d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void DbgList_ResetAll_1406FA3D0(ClientEntityBatch3E::DbgList* list)
{
    ClientEntityBatch3E::DbgState* state = reinterpret_cast<ClientEntityBatch3E::DbgState*>(g_pHudCheckSys_167F508D8->vtbl->GetState(g_pHudCheckSys_167F508D8));
    state->m_n2B8 = 0;
    state->m_n2D8 = 0;
    for (s32 i = 0; i < list->m_nCount; ++i)
        list->m_ppItems[i]->vtbl->Reset(list->m_ppItems[i]);
    state = reinterpret_cast<ClientEntityBatch3E::DbgState*>(g_pHudCheckSys_167F508D8->vtbl->GetState(g_pHudCheckSys_167F508D8));
    Dbg_FinishA_140486BD0(state, true);
    Dbg_FinishB_140487110(state, true);
}

// @decomp va=0x140804ca0 symbol=StateCopy_Fill_140804CA0 status=cleaned name=sub_140804ca0 subsys=client_entities
extern "C" DECOMP_NOINLINE void StateCopy_Fill_140804CA0(ClientEntityBatch3E::StateCopySrc* src, ClientEntityBatch3E::StateCopyDst* dst)
{
    dst->m_n50 = src ? src->m_nId : -1;
    dst->m_n7C = src->m_n3A88;
    dst->m_b6C = src->m_b3A68;
    u32 h = src->m_hRef;
    if (h != 0xFFFFFFFF)
    {
        ClientEntityBatch3E::EntInfo& info = g_EntInfo3_141F33F58[static_cast<u16>(h)];
        u8* ref = (info.m_nSerial == (h >> 16)) ? static_cast<u8*>(info.m_pEntity) : nullptr;
        dst->m_n74 = *reinterpret_cast<s32*>(ref + 0x38);
    }
    dst->m_v00[0] = src->m_v3A7C[0];
    dst->m_v00[1] = src->m_v3A7C[1];
    dst->m_v00[2] = src->m_v3A7C[2];
    dst->m_v18[0] = src->m_v3A70[0];
    dst->m_v18[1] = src->m_v3A70[1];
    dst->m_v18[2] = src->m_v3A70[2];
}
} // namespace W5Sec_1
