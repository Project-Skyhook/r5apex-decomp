// Wave 5 client_entities exact matches: entity lifecycle, script bridges, lists, and utilities.
#include "tier0/platform.h"
#include <intrin.h>

// --- Section: ag_s1e_entity_batch5.cpp (4 functions) ---
namespace W5Sec_0
{
namespace ClientEntityBatch5E
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct GlobalVarsBase
{
    u8 m_pad00[0x08];
    s32 tickcount;   // +0x08
    u8 m_pad0C[0x04];
    float curtime;   // +0x10
    u8 m_pad14[0x14];
    float frametime; // +0x28
    u8 m_pad2C[0x04];
    float absframe;  // +0x30
};

struct ConVar
{
    u8 m_pad00[0x68];
    float m_fValue; // +0x68
    s32 m_nValue;   // +0x6C
};

struct Vec3
{
    float x, y, z;
};

struct Mat3x4
{
    float m[3][4];
};

struct PoseEntry
{
    u8 m_data[0x30];     // +0x00
    u8 m_pad30[0x0C];
    Vec3 m_vecVel;       // +0x3C
    s32 m_nTick;         // +0x48
    u8 m_nFlags;         // +0x4C
    u8 m_pad4D[0x03];
};

struct PoseList
{
    PoseEntry* m_pData; // +0x00
    u8 m_pad08[0x10];
    s32 m_nCount;       // +0x18
};

struct PlayerSlotEntVtbl
{
    u8 m_pad00[0x550];
    void* (*AsPlayer)(void* self);
};

struct PlayerSlotEnt
{
    PlayerSlotEntVtbl* vtbl;
    u8 m_pad08[0x16A8];
    u8 m_sub16B0[0x10]; // +0x16B0
    u8 m_pad16C0[0x1188];
    u32 m_hSlots[3];    // +0x2848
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
        float m_flVal;
        SqRefObj* m_pRef;
    };
};

struct SqSlotVec
{
    u32 m_nType;
    float x, y, z;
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

struct SqArgsAsset
{
    u8 m_pad00[0x18];
    SqString* m_pWeapon; // +0x18
    u32 m_nModsType;     // +0x20
    u8 m_pad24[0x14];
    SqString* m_pField;  // +0x38
};

struct KeyFieldResult
{
    void* m_pValue; // +0x00
    u8 m_pad08[0x06];
    u16 m_nType;    // +0x0E
};

struct SqArgs7B2
{
    u8 m_pad00[0x18];
    SqString* m_pStr; // +0x18
    u32 m_nTypeInt;   // +0x20
    u8 m_pad24[0x04];
    s32 m_nValInt;    // +0x28
    u8 m_pad2C[0x08];
    Vec3 m_v1;        // +0x34
    u8 m_pad40[0x04];
    Vec3 m_v2;        // +0x44
    u32 m_nTypeF1;    // +0x50
    u8 m_pad54[0x04];
    float m_fl1;      // +0x58
    u32 m_nTypeF2;    // +0x60
    u8 m_pad64[0x04];
    float m_fl2;      // +0x68
};

struct SqArgsStr1
{
    u8 m_pad00[0x18];
    SqString* m_pStr; // +0x18
};

struct SqArgsStr2
{
    u8 m_pad00[0x18];
    SqString* m_pStr1; // +0x18
    u8 m_pad20[0x08];
    SqString* m_pStr2; // +0x28
};

struct SqArgsNum1
{
    u8 m_pad00[0x10];
    u32 m_nType; // +0x10
    u8 m_pad14[0x04];
    float m_flVal; // +0x18
};

struct PassengerEntVtbl
{
    u8 m_pad00[0x4B8];
    bool (*IsPlayer)(void* self);
    u8 m_pad4C0[0x90];
    void* (*AsPlayer)(void* self);
};

struct PassengerEnt
{
    PassengerEntVtbl* vtbl;
};

struct VehiclePassEnt
{
    u8 m_pad00[0x1304];
    u32 m_hDriver;      // +0x1304
    u8 m_pad1308[0x04];
    u32 m_hPassengers[4]; // +0x130C
    u32 m_nPassCount;   // +0x131C
};

struct ChildCheckVtbl
{
    u8 m_pad00[0x628];
    bool (*Check628)(void* self);
};

struct ChildCheckEnt
{
    ChildCheckVtbl* vtbl;
    u8 m_pad08[0x434];
    u32 m_hOwner;   // +0x43C
    u8 m_pad440[0x3CC];
    u32 m_hChild;   // +0x80C
    u32 m_hSibling; // +0x810
};

struct ChildCheckWrap
{
    u8 m_pad00[0x08];
    ChildCheckEnt* m_pEnt; // +0x08
};

struct FlagEntVtbl
{
    u8 m_pad00[0x110];
    void* (*Func110)(void* self);
    void* (*Func118)(void* self);
    void* (*Func120)(void* self);
    u8 m_pad128[0x28];
    bool (*Func150)(void* self);
    u8 m_pad158[0x388];
    bool (*Func4E0)(void* self);
    u8 m_pad4E8[0x60];
    void* (*Func548)(void* self);
    void* (*Func550)(void* self);
    u8 m_pad558[0xB0];
    void* (*Func608)(void* self);
};

struct FlagEnt
{
    FlagEntVtbl* vtbl;
};

struct EngineVtbl
{
    u8 m_pad00[0x628];
    bool (*IsActive628)(void* self);
    u8 m_pad630[0x60];
    const char* (*GetStr690)(void* self);
    u8 m_pad698[0x100];
    bool (*IsActive798)(void* self);
    bool (*IsActive7A0)(void* self);
    bool (*IsActive7A8)(void* self);
    u8 m_pad7B0[0x38];
    bool (*IsActive7E8)(void* self);
    u8 m_pad7F0[0x08];
    bool (*IsActive7F8)(void* self);
    u8 m_pad800[0x18];
    bool (*IsActive818)(void* self);
    u8 m_pad820[0x408];
    bool (*IsActiveC28)(void* self, u64 key);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct Player150Vtbl
{
    u8 m_pad00[0x4B8];
    bool (*IsPlayer)(void* self);
    u8 m_pad4C0[0xD8];
    bool (*Check598)(void* self);
};

struct Player150
{
    Player150Vtbl* vtbl;
    u8 m_pad08[0x3A8A];
    u8 m_b3A92; // +0x3A92
};

struct MatVtbl
{
    u8 m_pad00[0x328];
    s16 (*FindVar)(void* self, const char* name, s32* out, void* token);
    u8 m_pad330[0x80];
    void (*SetInt)(void* self, u16 idx, s32 val);
};

struct MatObj
{
    MatVtbl* vtbl;
};

struct MatSysAVtbl
{
    u8 m_pad00[0xA8];
    void (*SetFrame)(void* self, u16 idx, float frame);
};

struct MatSysA
{
    MatSysAVtbl* vtbl;
};

struct MatSysBVtbl
{
    u8 m_pad00[0x1B0];
    void (*SetFrame)(void* self, u16 idx, float frame);
};

struct MatSysB
{
    MatSysBVtbl* vtbl;
};

struct MatHolder
{
    u16 m_nA;        // +0x00
    u16 m_nB;        // +0x02
    u8 m_pad04[0x0C];
    MatObj* m_pMats[8]; // +0x10
};

struct ModelObjVtbl
{
    u8 m_pad00[0x58];
    void* (*GetExtra)(void* self);
};

struct ModelObj
{
    ModelObjVtbl* vtbl;
};

struct ModelBase
{
    u8 m_pad00[0xB0];
    s32 m_nCount; // +0xB0
};

struct ModelData
{
    u8 m_pad00[0x08];
    ModelBase* m_pBase; // +0x08
};

struct Ent61E_SubVtbl
{
    u8 m_pad00[0x110];
    u8* (*GetOwner)(void* self);
};

struct Ent61E_Owner
{
    u8 m_pad00[0x10];
    ModelObj m_sub10; // +0x10
    u8 m_pad18[0x10C8];
    ModelData* m_pData; // +0x10E0
};

struct Ent61E
{
    Ent61E_SubVtbl* vtbl;
    u8 m_pad08[0x40];
    void* m_pModel;  // +0x48
    u8 m_pad50[0x58];
    u16 m_wA8;       // +0xA8
    u8 m_padAA[0x3D6];
    u8 m_b480;       // +0x480
    u8 m_pad481[0x03];
    u8 m_b484;       // +0x484
    u8 m_pad485[0x17];
    float m_fl49C;   // +0x49C
};

struct ModelSysVtbl
{
    u8 m_pad00[0x60];
    s32 (*GetType)(void* self, void* model);
};

struct ModelSys
{
    ModelSysVtbl* vtbl;
};

struct TeamCountVtbl
{
    u8 m_pad00[0x2C0];
    s32 (*GetTeam)(void* self);
};

struct TeamCountEnt
{
    TeamCountVtbl* vtbl;
    u8 m_pad08[0x50];
    u8 m_bFlags58;   // +0x58
    u8 m_pad59[0x6D7];
    u8 m_b730;       // +0x730
    u8 m_b731;       // +0x731
    u8 m_pad732[0x2CE];
    u32 m_hParent;   // +0xA00
};

struct Player78D_Info
{
    u8 m_pad00[0x91];
    u8 m_b91;       // +0x91
    u8 m_b92;       // +0x92
    u8 m_b93;       // +0x93
    u8 m_b94;       // +0x94
    u8 m_pad95[0x03];
    u32 m_n98;      // +0x98
    u8 m_pad9C[0x04];
    u64 m_uA0;      // +0xA0
    u64 m_uA8;      // +0xA8
    u8 m_padB0[0x30];
};

struct MemAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};

struct Ent66C
{
    u8 m_pad00[0x2FF5];
    u8 m_b2FF5;    // +0x2FF5
    u8 m_pad2FF6[0x02];
    float m_fl2FF8; // +0x2FF8
};

struct Ent66C_Other
{
    u8 m_pad00[0x730];
    u8 m_b730; // +0x730
};

struct UiLookupSysVtbl
{
    u8 m_pad00[0x98];
    void* (*FindByKey)(void* self, s64 key);
};

struct UiLookupSys
{
    UiLookupSysVtbl* vtbl;
};

struct UiMapSysVtbl
{
    u8 m_pad00[0x270];
    u8* (*Resolve)(void* self, void* obj, void* ctx);
};

struct UiMapSys
{
    UiMapSysVtbl* vtbl;
};

struct State92BVtbl
{
    u8 m_pad00[0x138];
    bool (*IsReady)(void* self);
};

struct State92B
{
    State92BVtbl* vtbl;
    u8 m_pad08[0x2CD];
    u8 m_b2D5;   // +0x2D5
    u8 m_pad2D6[0x82];
    s32 m_n358;  // +0x358
    u8 m_pad35C[0x04];
    u8 m_b360;   // +0x360
    u8 m_pad361[0x03];
    s32 m_n364;  // +0x364
    s32 m_n368;  // +0x368
    s32 m_n36C;  // +0x36C
    u8 m_pad370[0x08];
    u8 m_b378;   // +0x378
    u8 m_pad379[0x5F];
    s32 m_n3D8;  // +0x3D8
};

struct Ent5F0
{
    u8 m_pad00[0x118];
    u32 m_hTarget; // +0x118
    u8 m_pad11C[0x2D0];
    u32 m_fFlags;  // +0x3EC
    u8 m_pad3F0[0x62];
    u8 m_b452;     // +0x452
};

struct Ent5F0_Target
{
    u8 m_pad00[0x10];
    ModelObj m_sub10; // +0x10
};

struct ModelB4_Vtbl
{
    u8 m_pad00[0x110];
    u8* (*GetOwner)(void* self);
};

struct ModelB4_Ent
{
    ModelB4_Vtbl* vtbl;
};

struct ModelB4_Sub
{
    u8 m_pad00[0xB4];
    s32 m_nOffset; // +0xB4
};

struct ModelB4_Base
{
    u8 m_pad00[0x08];
    ModelB4_Sub* m_pSub; // +0x08
};

struct ModelB4_Table
{
    u8 m_pad00[0x04];
    s32 m_nCount; // +0x04
    s32 m_nData;  // +0x08
};

struct Ent619
{
    u8 m_pad00[0x2EC];
    float m_flTime; // +0x2EC
    u8 m_pad2F0[0x30];
    s32 m_nState;   // +0x320
    u8 m_pad324[0x1C];
    u8 m_cs340[0x40]; // +0x340
    u8 m_b380;      // +0x380
    u8 m_pad381[0x3C1];
    u16 m_nEdict;   // +0x742
};
} // namespace ClientEntityBatch5E
using namespace ClientEntityBatch5E;

extern "C" EngineClient* g_pEngineClient_14D415040;
extern "C" MemAlloc* g_pMemAlloc_14D40B538;
extern "C" MatSysA* g_pMatSysA_14C119A60;
extern "C" MatSysB* g_pMatSysB_14C119A68;
extern "C" u8 g_MatToken_14D46BBC0[];
extern "C" u8 g_bState92B_1427D7D71;
extern "C" void* g_p738Vtbl00_1414255A0;
extern "C" void* g_p738Vtbl10_14142AE18;
extern "C" void* g_p738Vtbl18_14142AF90;
extern "C" void* g_p738Vtbl20_141425568;
extern "C" void* g_p738Vtbl28_14142B1D8;
extern "C" void* g_p738Vtbl1300_141426A40;
extern "C" void* g_p738Vtbl1308_1414261A8;
extern "C" void Memset_14119FFD0(void* dst, s32 val, size_t size);
extern "C" void Ent738_BaseCtor_14062B7E0(u8* self);
extern "C" MemAlloc* MemAlloc_Get_140462930();

// @decomp va=0x140745ef0 symbol=MatHolder_SetFrame_140745EF0 status=cleaned name=sub_140745ef0 subsys=client_entities
extern "C" DECOMP_NOINLINE MatObj* MatHolder_SetFrame_140745EF0(MatHolder* self, s32 slot, s32 frame)
{
    if (slot == 6 || slot == 10)
        return nullptr;
    if (self->m_nA != 0xFFFF)
    {
        g_pMatSysA_14C119A60->vtbl->SetFrame(g_pMatSysA_14C119A60, self->m_nA, static_cast<float>(frame));
        return self->m_pMats[0];
    }
    if (self->m_nB != 0xFFFF)
    {
        g_pMatSysB_14C119A68->vtbl->SetFrame(g_pMatSysB_14C119A68, self->m_nB, static_cast<float>(frame));
        return self->m_pMats[0];
    }
    MatObj* mat = self->m_pMats[slot];
    if (!mat)
        return nullptr;
    s16 idx = mat->vtbl->FindVar(mat, "$frame", nullptr, g_MatToken_14D46BBC0);
    if (idx != -1)
        mat->vtbl->SetInt(mat, static_cast<u16>(idx), frame);
    return mat;
}

// @decomp va=0x140716240 symbol=ScriptType_GetName_140716240 status=cleaned name=sub_140716240 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* ScriptType_GetName_140716240(s16 type)
{
    switch (type)
    {
    case 0: return "void";
    case 1: return "float";
    case 34: return "cstring";
    case 3: return "vector";
    case 5: return "integer";
    case 6: return "boolean";
    case 8: return "character";
    case 35: return "hscript";
    case 36: return "variant";
    case 13: return "entity";
    case 41: return "asset";
    case 42: return "string ornull";
    default: return "unknown_script_type";
    }
}

// @decomp va=0x14092b8c0 symbol=State92B_Update_14092B8C0 status=cleaned name=sub_14092b8c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void State92B_Update_14092B8C0(State92B* self)
{
    if (g_bState92B_1427D7D71)
    {
        if (!self->m_b2D5)
            return;
        self->m_n36C = self->m_n364;
        g_bState92B_1427D7D71 = 0;
        self->m_n358 = 0;
        self->m_b360 = 1;
    }
    if (self->m_b378)
        return;
    if (g_pEngineClient_14D415040->vtbl->IsActive628(g_pEngineClient_14D415040))
        return;
    if (!self->vtbl->IsReady(self))
        return;
    if (!self->m_n3D8 || self->m_b360)
        return;
    const char* s = g_pEngineClient_14D415040->vtbl->GetStr690(g_pEngineClient_14D415040);
    if (s && s[0] && !g_pEngineClient_14D415040->vtbl->IsActive818(g_pEngineClient_14D415040))
    {
        self->m_n36C = -1;
        return;
    }
    self->m_n36C = self->m_n368;
    self->m_n358 = 0;
    self->m_b360 = 1;
}

// @decomp va=0x1407388a0 symbol=Ent738_Create_1407388A0 status=cleaned name=sub_1407388a0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Ent738_Create_1407388A0()
{
    MemAlloc* alloc = g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = MemAlloc_Get_140462930();
        g_pMemAlloc_14D40B538 = alloc;
    }
    u8* obj = static_cast<u8*>(alloc->vtbl->Alloc(alloc, 0x13C0));
    Memset_14119FFD0(obj, 0, 0x13C0);
    if (obj)
    {
        Ent738_BaseCtor_14062B7E0(obj);
        *reinterpret_cast<void**>(obj) = &g_p738Vtbl00_1414255A0;
        *reinterpret_cast<void**>(obj + 0x10) = &g_p738Vtbl10_14142AE18;
        *reinterpret_cast<void**>(obj + 0x18) = &g_p738Vtbl18_14142AF90;
        *reinterpret_cast<void**>(obj + 0x20) = &g_p738Vtbl20_141425568;
        *reinterpret_cast<void**>(obj + 0x28) = &g_p738Vtbl28_14142B1D8;
        *reinterpret_cast<void**>(obj + 0x1300) = &g_p738Vtbl1300_141426A40;
        *reinterpret_cast<void**>(obj + 0x1308) = &g_p738Vtbl1308_1414261A8;
        *reinterpret_cast<u32*>(obj + 0x3E0) = 0;
        *reinterpret_cast<u64*>(obj + 0x1310) = 0;
        *reinterpret_cast<u32*>(obj + 0x1330) = 0;
        *reinterpret_cast<float*>(obj + 0x1318) = -1.0f;
        *reinterpret_cast<float*>(obj + 0x131C) = 1.0f;
        *reinterpret_cast<u64*>(obj + 0x1328) = 0x3F800000ull;
        return obj;
    }
    return nullptr;
}
} // namespace W5Sec_0

// --- Section: ag_s1e_entity_batch7.cpp (7 functions) ---
namespace W5Sec_1
{
namespace ClientEntityBatch7E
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
    float curtime; // +0x10
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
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

struct SqObj16
{
    u64 value;
    u32 pad;
    u32 type;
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

struct SqArgs2Str
{
    u8 m_pad00[0x18];
    SqString* m_pStr1; // +0x18
    u8 m_pad20[0x08];
    SqString* m_pStr2; // +0x28
};

struct SqVM
{
    u8 m_pad00[0x58];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
};

struct LocalPlayer1D18
{
    u8 m_pad00[0x1D18];
    float m_fl1D18; // +0x1D18
};

struct FreeNode16
{
    u16 m_nIdx;  // +0x00
    u16 m_nNext; // +0x02
    u8 m_pad04[0x0C];
};

struct FreeList841
{
    u8 m_pad00[0x08];
    FreeNode16* m_pMem; // +0x08
    u8 m_pad10[0x12];
    u16 m_nCount;       // +0x22
    u16 m_nHead;        // +0x24
};

struct CallSysVtbl
{
    u8 m_pad00[0x40];
    void (*SetFlag)(void* self, bool flag);
};

struct CallSys
{
    CallSysVtbl* vtbl;
};

struct CallItemVtbl
{
    u8 m_pad00[0x70];
    void (*Run)(void* self);
};

struct CallItem
{
    CallItemVtbl* vtbl;
};

struct Ent674
{
    u8 m_pad00[0x3E8];
    s32 m_n3E8;     // +0x3E8
    u8 m_pad3EC[0x24AC];
    u32 m_h2898;    // +0x2898
    u8 m_pad289C[0x2C];
    s32 m_n28C8;    // +0x28C8
};

struct Ent5F9Vtbl
{
    u8 m_pad00[0x198];
    bool (*Check)(void* self);
};

struct Ent5F9
{
    Ent5F9Vtbl* vtbl;
    u8 m_pad08[0x478];
    u32 m_fFlags; // +0x480
};

struct Ent5F9Param
{
    u8 m_pad00[0x5C];
    u8 m_b5C; // +0x5C
};

struct Ent5F9Info
{
    u8 m_pad00[0x30];
    float m_fl30; // +0x30
    u8 m_pad34[0x04];
    u8 m_b38;     // +0x38
    u8 m_b39;     // +0x39
};

struct Ent8CEVtbl
{
    u8 m_pad00[0x558];
    void* (*Get558)(void* self);
    u8 m_pad560[0x30];
    void* (*Get590)(void* self);
};

struct Ent8CE
{
    Ent8CEVtbl* vtbl;
    u8 m_pad08[0x38C];
    u32 m_f394; // +0x394
};

struct Vtbl74E
{
    u8 m_pad00[0x18];
    void (*Draw)(void* self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, const char* fmt, void* va);
    u8 m_pad20[0x08];
    void (*Draw2)(void* self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j, const char* fmt, void* va);
};

struct Obj74E
{
    Vtbl74E* vtbl;
};

struct StrObj8F7Vtbl
{
    u8 m_pad00[0x30];
    void (*Apply)(void* self, const char* s1, const char* s2);
};

struct StrObj8F7
{
    StrObj8F7Vtbl* vtbl;
};

struct PanelNode
{
    u8 m_pad00[0x18];
    PanelNode* m_pParent; // +0x18
};

struct PanelMeta
{
    u8 m_pad00[0xA8];
    PanelNode* m_pNode; // +0xA8
};

struct PanelInner
{
    u8 m_pad00[0x28];
    void* m_pResult; // +0x28
};

struct PanelLink
{
    u8 m_pad00[0x48];
    PanelMeta* m_pMeta;   // +0x48
    PanelInner* m_pInner; // +0x50
};

struct PanelRoot
{
    u32 m_nFlags;      // +0x00
    u8 m_pad04[0x04];
    PanelLink* m_pLink; // +0x08
};

struct StrTblVtbl
{
    u8 m_pad00[0x50];
    const char* (*GetString)(void* self, s32 idx);
};

struct StrTbl
{
    StrTblVtbl* vtbl;
};

struct Res789Cfg
{
    u8 m_pad00[0x4A8];
    s32 m_nIdx; // +0x4A8
};

struct Res789Mode
{
    u8 m_pad00[0x460];
    u32 m_fFlags; // +0x460
};

struct Res789
{
    u8 m_pad00[0x3F0];
    Res789Cfg* m_pCfg;   // +0x3F0
    u8 m_pad3F8[0x50];
    Res789Mode* m_pMode; // +0x448
    u8 m_pad450[0xD4];
    s32 m_nDims[1][5];   // +0x524
    u8 m_pad538[0x270];
    u8 m_b7A8;           // +0x7A8
};

struct ParentEnt
{
    u8 m_pad00[0x118];
    u32 m_hParent; // +0x118
    u8 m_pad11C[0x434];
};

struct PlayerAsVtbl
{
    u8 m_pad00[0x550];
    u8* (*AsPlayer)(void* self);
};

struct PlayerAs
{
    PlayerAsVtbl* vtbl;
};

struct LightEnt
{
    u8 m_pad00[0xA80];
    void* m_pObj; // +0xA80
    u8 m_padA88[0x38];
    s32 m_nVal;   // +0xAC0
};

struct TraceLookupVtbl
{
    u8 m_pad00[0x18];
    void* (*Lookup)(void* self, s32* key);
};

struct TraceLookup
{
    TraceLookupVtbl* vtbl;
};

struct TraceObjVtbl
{
    u8 m_pad00[0x30];
    void* (*GetEnt)(void* self);
};

struct TraceObj
{
    TraceObjVtbl* vtbl;
};

struct TeamEntVtbl
{
    u8 m_pad00[0x2C0];
    s32 (*GetTeam)(void* self);
};

struct TeamEnt
{
    TeamEntVtbl* vtbl;
};

struct SplashEnt
{
    u8 m_pad00[0x54];
    s32 m_nKey;     // +0x54
    float m_flSpeed; // +0x58
};

struct Prop5E2Vtbl
{
    u8 m_pad00[0x48];
    const Vec3* (*GetAngles)(void* self);
    u8 m_pad50[0x1D8];
    bool (*GetVel)(void* self, void* out);
    u8 m_pad230[0x90];
    s32 (*GetTeam)(void* self);
};

struct Prop5E2
{
    Prop5E2Vtbl* vtbl;
};

struct Prop5E2Out
{
    u8 m_pad00[0x0C];
    Vec3 m_vecDir;  // +0x0C
    u32 m_n18;      // +0x18
    u32 m_n1C;      // +0x1C
    u32 m_n20;      // +0x20
    u8 m_b24;       // +0x24
};

struct Pack87AVtbl
{
    u8 m_pad00[0x520];
    bool (*IsValid)(void* self);
};

struct Pack87A
{
    Pack87AVtbl* vtbl;
    u8 m_pad08[0xA00];
    u32 m_a0[13]; // +0xA08
    u32 m_a1[13]; // +0xA3C
    u32 m_a2[13]; // +0xA70
    u32 m_a3[13]; // +0xAA4
    u32 m_a4[13]; // +0xAD8
};

struct Arr841
{
    void** m_pData; // +0x00
    u8 m_pad08[0x98];
    s64 m_nCount;   // +0xA0
};

struct PropDef
{
    u16 m_nType; // +0x00
    u8 m_pad02[0x02];
    u32 m_nOff;  // +0x04
};

struct Copy826
{
    u8 m_pad00[0x98];
    u32 m_f98;     // +0x98
    u8 m_pad9C[0x259C];
    Vec3 m_v2638;  // +0x2638
    Vec3 m_v2644;  // +0x2644
    Vec3 m_v2650;  // +0x2650
    Vec3 m_v265C;  // +0x265C
};

struct Node90BVtbl
{
    u8 m_pad00[0x48];
    void (*SetFlag)(void* self, bool f);
    u8 m_pad50[0x38];
    void (*SetBits)(void* self, u16 bits);
    u16 (*GetBits)(void* self);
    u8 m_pad98[0x20];
    void (*Update)(void* self);
};

struct Node90B
{
    Node90BVtbl* vtbl;
};

struct Entry90B
{
    u8 m_pad00[0x18];
    Node90B* m_pObj; // +0x18
    u8 m_pad20[0x08];
};

struct List90B
{
    s32 m_nCount; // +0x00
};

struct AiSettingEntry
{
    u8 m_pad00[0x1AC0];
    void* m_pKv; // +0x1AC0
    u8 m_pad1AC8[0x00];
};

struct LinkNode16
{
    u64 m_uKey;  // +0x00
    u16 m_nPrev; // +0x08
    u16 m_nNext; // +0x0A
    u8 m_pad0C[0x04];
};

struct LinkList16
{
    LinkNode16* m_pMem; // +0x00
    u8 m_pad08[0x10];
    u16 m_nHead;        // +0x18
    u16 m_nTail;        // +0x1A
    u16 m_nFree;        // +0x1C
};

struct LinkNode24
{
    u8 m_pad00[0x10];
    u16 m_nPrev; // +0x10
    u16 m_nNext; // +0x12
    u8 m_pad14[0x04];
};

struct SoundNameSrc
{
    u8 m_pad00[0x20];
    const char* m_pszName; // +0x20
};

struct SoundNameDst
{
    u8 m_pad00[0x38];
    s32 m_nEnt;         // +0x38
    u8 m_pad3C[0xAC7];
    char m_szName[1];   // +0xB03
};
} // namespace ClientEntityBatch7E
using namespace ClientEntityBatch7E;

extern "C" EntInfo g_EntInfo_141F33F58[];
extern "C" CallSys* g_pCallSys_167F508D8;
extern "C" s32 g_nCallCount_1422CAE38;
extern "C" CallItem** g_ppCallItems_1422CAE20;
extern "C" ConVar* g_pCvA_141F30238;
extern "C" ConVar* g_pCvB_141F1AAE8;
extern "C" void FreeList_Grow_14084A4A0(FreeList841* self, u16 idx);
extern "C" void Pre74C_A_14074C220();
extern "C" void Pre74C_B_14074CDD0();
extern "C" s32 Ent674_GetState_140672250(Ent674* self, s32 zero);
extern "C" void Memmove_14119E100(void* dst, const void* src, size_t size);
extern "C" bool Check5F1_1407D9DC0(u8* outer);
extern "C" void* Check5F1_B_1405F0A60(u8* outer);
extern "C" void Prop5E2_Base_1405E1CC0(Prop5E2* self, Prop5E2Out* out);
extern "C" void Vec3_Transform_14042C150(const Vec3* in, Vec3* out);
extern "C" u32 Team_ToColor_1409A7410(s32 team);

// @decomp va=0x140841c50 symbol=FreeList841_Push_140841C50 status=cleaned name=sub_140841c50 subsys=client_entities
extern "C" DECOMP_NOINLINE void FreeList841_Push_140841C50(FreeList841* self, u16 idx)
{
    if (idx == 0xFFFF)
        return;
    FreeList_Grow_14084A4A0(self, idx);
    self->m_pMem[idx].m_nIdx = idx;
    self->m_pMem[idx].m_nNext = self->m_nHead;
    --self->m_nCount;
    self->m_nHead = idx;
}

// @decomp va=0x14074c7f0 symbol=CallItems_RunAll_14074C7F0 status=cleaned name=sub_14074c7f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CallItems_RunAll_14074C7F0()
{
    Pre74C_A_14074C220();
    Pre74C_B_14074CDD0();
    g_pCallSys_167F508D8->vtbl->SetFlag(g_pCallSys_167F508D8, false);
    for (s32 i = 0; i < g_nCallCount_1422CAE38; ++i)
        g_ppCallItems_1422CAE20[i]->vtbl->Run(g_ppCallItems_1422CAE20[i]);
}

// @decomp va=0x140674a50 symbol=Ent674_IsReady_140674A50 status=cleaned name=sub_140674a50 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Ent674_IsReady_140674A50(Ent674* self)
{
    if (Ent674_GetState_140672250(self, 0) == 2 && self->m_n3E8 != 0)
        return true;
    u32 h = self->m_h2898;
    if (h != 0xFFFFFFFF)
    {
        EntInfo& info = g_EntInfo_141F33F58[static_cast<u16>(h)];
        if (info.m_nSerial == (h >> 16) && info.m_pEntity && self->m_n28C8 > 0)
            return true;
    }
    return false;
}

// @decomp va=0x140759690 symbol=Flags_Remap_140759690 status=cleaned name=sub_140759690 subsys=client_entities
extern "C" DECOMP_NOINLINE u32 Flags_Remap_140759690(u32 in)
{
    u32 out = ((~(in >> 5)) & 0x400);
    if (in & 0x800)
        out |= 0x10;
    if (in & 0x40)
        out |= 1;
    if (in & 0x20)
        out |= 2;
    if (in & 0x40000)
        out |= 0x20;
    if (in & 0x300000)
    {
        out &= ~0x400u;
        if (in & 0x200000)
            out |= 0x1000;
    }
    if (in & 0x800000)
    {
        out &= ~0x400u;
        out |= 0x800;
    }
    return out;
}

// @decomp va=0x1405f1470 symbol=Ent5F1_GetSub18_1405F1470 status=cleaned name=sub_1405f1470 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ent5F1_GetSub18_1405F1470(u8* self)
{
    if (!self[0xEE8])
        return nullptr;
    if (g_pCvA_141F30238->m_nValue != 1 || g_pCvB_141F1AAE8->m_nValue != 0)
        return nullptr;
    u8* outer = self - 0x10;
    if (Check5F1_1407D9DC0(outer) && !Check5F1_B_1405F0A60(outer))
        return nullptr;
    return outer ? (self + 0x18) : nullptr;
}

// @decomp va=0x1405e23b0 symbol=Prop5E2_Fill_1405E23B0 status=cleaned name=sub_1405e23b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Prop5E2_Fill_1405E23B0(Prop5E2* self, Prop5E2Out* out)
{
    Prop5E2_Base_1405E1CC0(self, out);
    Vec3_Transform_14042C150(self->vtbl->GetAngles(self), &out->m_vecDir);
    out->m_n18 = 0;
    if (!self->vtbl->GetVel(self, &out->m_n1C))
        out->m_n1C = 0;
    out->m_n20 = Team_ToColor_1409A7410(self->vtbl->GetTeam(self));
    out->m_b24 = 0x32;
}

// @decomp va=0x140841cb0 symbol=Arr841_Remove_140841CB0 status=cleaned name=sub_140841cb0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Arr841_Remove_140841CB0(Arr841* self, void* const* item)
{
    s64 found = -1;
    for (s64 i = 0; i < self->m_nCount; ++i)
    {
        if (self->m_pData[i] == *item)
        {
            found = i;
            break;
        }
    }
    if (found == -1)
        return false;
    s64 move = self->m_nCount - found - 1;
    if (move > 0)
        Memmove_14119E100(&self->m_pData[found], &self->m_pData[found + 1], static_cast<size_t>(move) * sizeof(void*));
    --self->m_nCount;
    return true;
}
} // namespace W5Sec_1

// --- Section: ag_s1e_entity_batch8.cpp (5 functions) ---
namespace W5Sec_2
{
namespace ClientEntityBatch8E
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
    float curtime; // +0x10
};

struct ConVar
{
    u8 m_pad00[0x68];
    float m_flValue; // +0x68
    s32 m_nValue;    // +0x6C
};

struct ConVarRef
{
    u8 m_pad00[0x2C];
    s32 m_nValue; // +0x2C
    u8 m_pad30[0x10];
    u8 m_sub40[1]; // +0x40
};

struct Vec3
{
    float x, y, z;
};

struct Vec4
{
    float x, y, z, w;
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

struct SqObj16
{
    u64 value;
    u32 pad;
    u32 type;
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
    u8 m_pad00[0x38];
    s32 m_nIdx38;         // +0x38
    u8 m_pad3C[0x1C];
    void* m_pArgs;        // +0x58
    SqVMState* m_pShared; // +0x60
};

struct FadeItemB
{
    u8 m_pad00[0x2D4];
    u16 m_hHandle; // +0x2D4
    u8 m_pad2D6[0x136];
    char m_szName[1]; // +0x40C
};

struct FadeMgrVtbl
{
    u8 m_pad00[0x1D8];
    void (*OnStop)(void* self, u16 handle);
};

struct FadeMgr
{
    FadeMgrVtbl* vtbl;
};

struct CVarSysVtbl
{
    u8 m_pad00[0x80];
    u8* (*FindVar)(void* self, const char* name);
};

struct CVarSys
{
    CVarSysVtbl* vtbl;
};

struct MatSysVtbl
{
    u8 m_pad00[0x280];
    void (*RemoveRelease)(void* self, void* fn);
    u8 m_pad288[0xF0];
    void* (*FindTexture)(void* self, const char* name, bool flag);
};

struct MatSys
{
    MatSysVtbl* vtbl;
};

struct EngineVtbl
{
    u8 m_pad00[0x808];
    bool (*Check808)(void* self);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct InputSysVtbl
{
    u8 m_pad00[0x108];
    bool (*Check108)(void* self);
};

struct InputSys
{
    InputSysVtbl* vtbl;
};

struct Ent61CVtbl
{
    u8 m_pad00[0x3C0];
    bool (*Check3C0)(void* self);
    u8 m_pad3C8[0x20];
    void* (*Get3E8)(void* self);
    void (*Call3F0)(void* self, void* a, void* b);
    u8 m_pad3F8[0x40];
    bool (*Check438)(void* self);
};

struct Ent61C
{
    Ent61CVtbl* vtbl;
    u8 m_pad08[0x778];
    u8 m_b780; // +0x780
    u8 m_pad781[0x11F];
    u8 m_b8A0; // +0x8A0
};

struct Sub86C
{
    u8 m_pad00[0x691];
    u8 m_b691; // +0x691
};

struct Ent86C
{
    u8 m_pad00[0x16B8];
    Sub86C* m_pSub;   // +0x16B8
    u8 m_pad16C0[0x1C];
    u32 m_hList[6];   // +0x16DC
    u32 m_hPrimary;   // +0x16F4
};

struct Ent719Vtbl
{
    u8 m_pad00[0x418];
    void (*Update)(void* self);
};

struct Ent719
{
    Ent719Vtbl* vtbl;
    u8 m_pad08[0x7F4];
    u8 m_b7FC; // +0x7FC
};

struct Group719
{
    u8 m_pad00[0x08];
    Ent719** m_ppItems; // +0x08
    u8 m_pad10[0x10];
    s32 m_nCount;       // +0x20
    u8 m_pad24[0x14];
};

struct StrBuf86F
{
    u8 m_pad00[0xE2];
    u16 m_buf[0x25]; // +0xE2
    s32 m_nLen;      // +0x12C
};

struct Slice86F
{
    s64 m_nStart;
    void* m_pBuf;
};

struct Node6B2
{
    u8 m_pad00[0x08];
    u16 m_nPrev; // +0x08
    u16 m_nNext; // +0x0A
};

struct List6B2
{
    Node6B2* m_pMem;   // +0x00
    s32 m_nNumAlloc;   // +0x08
    u8 m_pad0C[0x0C];
    u32 m_nHead;       // +0x18
    u32 m_nTail;       // +0x1C
    u32 m_nFree;       // +0x20
    u32 m_nCount;      // +0x24
    u8 m_pad28[0x04];
    s32 m_nMaxAlloc;   // +0x2C
};

struct Node6D5Vtbl
{
    u8 m_pad00[0x08];
    void (*Release)(void* self, s32 zero);
};

struct Node6D5
{
    Node6D5Vtbl* vtbl;
};

struct Elem6D5
{
    Node6D5* m_pObj; // +0x00
    u8 m_pad08[0x02];
    u16 m_nNext;     // +0x0A
    u8 m_pad0C[0x04];
};

struct List6D5
{
    u8 m_pad00[0x14];
    s32 m_nCount;     // +0x14
    u8 m_pad18[0x10];
    void* m_pFree;    // +0x28
    u8 m_pad30[0x08];
    Elem6D5* m_pMem;  // +0x38
    u8 m_pad40[0x10];
    u16 m_nHead;      // +0x50
};

struct Link647
{
    Link647* m_pNext; // +0x00
    Link647* m_pPrev; // +0x08
};

struct Owner647
{
    u8 m_pad00[0x778];
    Link647* m_pHead; // +0x778
    u8 m_pad780[0x20];
    u8 m_bFlags7A0;   // +0x7A0
};

struct Sys74DVtbl
{
    u8 m_pad00[0x1A8];
    void (*Fallback)(void* self, s32* c, s32* d);
};

struct Sys74D
{
    Sys74DVtbl* vtbl;
};

struct Sys702Vtbl
{
    u8 m_pad00[0x220];
    void (*Link)(void* self, s32 a, s32 b, s32 c);
};

struct Sys702
{
    Sys702Vtbl* vtbl;
};

struct Sys83CVtbl
{
    u8 m_pad00[0x50];
    void (*Find)(void* self, void* a, u16* outIdx, void* b);
    u8 m_pad58[0x40];
    void* (*GetBase)(void* self);
};

struct Sys83C
{
    Sys83CVtbl* vtbl;
};

struct Item83C
{
    u8 m_pad00[0x08];
    void* m_pBase; // +0x08
    u16 m_nIdx;    // +0x0E
    u8 m_pad10[0x40];
    void* m_pKey;  // +0x50
    u8 m_pad58[0x28];
    void* m_pArg;  // +0x80
    u8 m_pad88[0x08];
};

struct Item744Inner
{
    s32* m_pRef;    // +0x00
    u8 m_pad08[0x38];
    u8 m_bFlags40;  // +0x40
};

struct Item744ObjVtbl
{
    u8 m_pad00[0x140];
    void (*Accum)(void* self, Vec3* a, Vec3* b);
};

struct Item744Obj
{
    Item744ObjVtbl* vtbl;
    Item744Inner* m_pInner; // +0x08
};

struct Entry744
{
    u8 m_pad00[0x18];
    Item744Obj* m_pObj; // +0x18
    u8 m_pad20[0x08];
};

struct List744
{
    s32 m_nCount; // +0x00
};

struct Ent874Vtbl
{
    u8 m_pad00[0x550];
    u8* (*AsPlayer)(void* self);
};

struct Ent874
{
    Ent874Vtbl* vtbl;
};

struct Ent677SysVtbl
{
    u8 m_pad00[0x38];
    void (*Begin)(void* self, void* a, void* b);
    void (*End)(void* self, void* a, void* b, float f1, float f2);
};

struct Ent677Sys
{
    Ent677SysVtbl* vtbl;
};

struct Ent693Vtbl
{
    u8 m_pad00[0x118];
    bool (*Check)(void* self);
};

struct Ent693
{
    Ent693Vtbl* vtbl;
};
} // namespace ClientEntityBatch8E
using namespace ClientEntityBatch8E;

extern "C" u8 g_TypeTbl_164C68DB0[];
extern "C" s32 g_nFadeCount_1647B4FD0;
extern "C" FadeItemB** g_ppFadeItems_1647B4FB8;
extern "C" FadeMgr* g_pFadeMgr_14C119A68;
extern "C" s32 g_nSoundMode_1655B9644;
extern "C" u32 g_Bit74D_16447F760[];
extern "C" u8 g_b74DFlag_14D415264;
extern "C" void* g_p74DPtrs_14D474DF0[];
extern "C" s32 g_n74DMode_14171FDAC;
extern "C" s32 g_n74DData_16859ABF0[];
extern "C" Sys74D* g_pSys74D_14D40B3B0;
extern "C" void* g_pRtFullFrame_16447F8F8[];
extern "C" MatSys* g_pMatSys_14D40B378;
extern "C" Owner647* g_pOwner647_16434D958;
extern "C" Link647* g_pPrev647_16434D950;
extern "C" Link647* g_pNext647_16434D948;
extern "C" void Fade_StopA_14095B480(const char* name);
extern "C" void Fade_StopB_140956660(s32 code);
extern "C" void Snprintf_14047CBE0(char* dst, size_t size, const char* fmt, ...);
extern "C" void AssignTex_14032C520(void** dst, void* tex);

// @decomp va=0x1408e7610 symbol=TypeTbl_MapKind_1408E7610 status=cleaned name=sub_1408e7610 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 TypeTbl_MapKind_1408E7610(u16 idx)
{
    switch (g_TypeTbl_164C68DB0[static_cast<size_t>(idx) * 32])
    {
    case 1:
    case 8:
        return 4;
    case 2:
        return 5;
    case 3:
        return 3;
    case 6:
        return 7;
    case 4:
    case 5:
        return 1;
    default:
        return 0;
    }
}

// @decomp va=0x140753ce0 symbol=Fade_StopAllB_140753CE0 status=cleaned name=sub_140753ce0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Fade_StopAllB_140753CE0()
{
    for (s32 i = g_nFadeCount_1647B4FD0 - 1; i >= 0; --i)
    {
        FadeItemB* item = g_ppFadeItems_1647B4FB8[i];
        if (item && item->m_hHandle != 0xFFFF)
        {
            g_pFadeMgr_14C119A68->vtbl->OnStop(g_pFadeMgr_14C119A68, item->m_hHandle);
            if (item->m_szName[0])
            {
                g_nSoundMode_1655B9644 = 2;
                Fade_StopA_14095B480(item->m_szName);
                Fade_StopB_140956660(4);
            }
        }
    }
}

// @decomp va=0x14074d3f0 symbol=Data74D_Read_14074D3F0 status=cleaned name=sub_14074d3f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Data74D_Read_14074D3F0(s32 idx, s32* a, s32* b, s32* c, s32* d)
{
    bool bitSet = (g_Bit74D_16447F760[idx >> 5] & (1u << (idx & 0x1F))) != 0;
    if ((bitSet || (g_b74DFlag_14D415264 && g_p74DPtrs_14D474DF0[idx])) && g_n74DMode_14171FDAC != 1)
    {
        s32* src = g_n74DData_16859ABF0 + static_cast<s64>(idx) * 6;
        *a = src[0];
        *b = src[1];
        *c = src[2];
        *d = src[3];
    }
    else
    {
        Sys74D* sys = g_pSys74D_14D40B3B0;
        *b = 0;
        *a = 0;
        sys->vtbl->Fallback(sys, c, d);
    }
}

// @decomp va=0x140744940 symbol=RenderTarget_GetFullFrame_140744940 status=cleaned name=sub_140744940 subsys=client_entities
extern "C" DECOMP_NOINLINE void* RenderTarget_GetFullFrame_140744940(s32 idx)
{
    void** slot = &g_pRtFullFrame_16447F8F8[idx];
    if (!*slot)
    {
        char buf[0x100];
        if (idx != 0)
            Snprintf_14047CBE0(buf, sizeof(buf), "_rt_FullFrameFB%d", idx);
        else
        {
            const char* src = "_rt_FullFrameFB";
            size_t i = 0;
            char c;
            do
            {
                c = src[i];
                buf[i++] = c;
            } while (c);
        }
        AssignTex_14032C520(slot, g_pMatSys_14D40B378->vtbl->FindTexture(g_pMatSys_14D40B378, buf, true));
    }
    return *slot;
}

// @decomp va=0x140647af0 symbol=Owner647_Unlink_140647AF0 status=cleaned name=sub_140647af0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Owner647_Unlink_140647AF0()
{
    if (!g_pOwner647_16434D958)
        return;
    g_pOwner647_16434D958->m_bFlags7A0 |= 0x20;
    if (!g_pOwner647_16434D958)
        return;
    if (g_pPrev647_16434D950)
    {
        g_pPrev647_16434D950->m_pNext = g_pNext647_16434D948;
        if (g_pNext647_16434D948)
            g_pNext647_16434D948->m_pPrev = g_pPrev647_16434D950;
    }
    else if (g_pOwner647_16434D958->m_pHead == reinterpret_cast<Link647*>(&g_pNext647_16434D948))
    {
        Link647* next = g_pNext647_16434D948;
        g_pOwner647_16434D958->m_pHead = next;
        if (next)
            g_pNext647_16434D948->m_pPrev = nullptr;
    }
    g_pPrev647_16434D950 = nullptr;
    g_pNext647_16434D948 = nullptr;
    g_pOwner647_16434D958 = nullptr;
}
} // namespace W5Sec_2

// --- Section: ag_s1e_entity_batch9.cpp (4 functions) ---
namespace W5Sec_3
{
namespace ClientEntityBatch9E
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

struct MemAllocVtbl
{
    u8 m_pad00[0x28];
    void (*Free)(void* self, void* ptr);
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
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

struct NetVarDef
{
    u8 m_pad00[0x0C];
    s32 m_nType;   // +0x0C
    s32 m_nOffset; // +0x10
    u8 m_pad14[0x24];
};

struct NetVarEntVtbl
{
    u8 m_pad00[0x768];
    u32* (*GetHandle)(void* self, u32* out, s32 offset);
};

struct NetVarEnt
{
    NetVarEntVtbl* vtbl;
};

struct ListNode8
{
    u8 m_pad00[0x04];
    u16 m_nPrev; // +0x04
    u16 m_nNext; // +0x06
};

struct List8
{
    ListNode8* m_pMem; // +0x00
    s32 m_nNumAlloc;   // +0x08
    u8 m_pad0C[0x0C];
    u32 m_nHead;       // +0x18
    u32 m_nTail;       // +0x1C
    u32 m_nFree;       // +0x20
    u32 m_nCount;      // +0x24
    u8 m_pad28[0x04];
    s32 m_nMaxAlloc;   // +0x2C
};

struct ListNode24
{
    u8 m_pad00[0x14];
    u16 m_nPrev; // +0x14
    u16 m_nNext; // +0x16
};

struct ListBucket10
{
    u16 m_nPrev; // +0x00
    u16 m_nNext; // +0x02
    u16 m_nHead; // +0x04
    u8 m_pad06[0x02];
    u16 m_nNextBucket; // +0x08
};

struct List24
{
    ListNode24* m_pMem;    // +0x00
    u8 m_pad08[0x10];
    ListBucket10* m_pBuckets; // +0x18
    u8 m_pad20[0x10];
    u16 m_nBucketHead;     // +0x30
    u8 m_pad32[0x1E];
    u16 m_nCountA;         // +0x50
    u16 m_nCountB;         // +0x52
    s32 m_nNumAlloc;       // +0x54
};

struct LinkNode32
{
    u8 m_pad00[0x18];
    u16 m_nPrev; // +0x18
    u16 m_nNext; // +0x1A
    u8 m_pad1C[0x04];
};

struct LinkNode24
{
    u8 m_pad00[0x10];
    u16 m_nPrev; // +0x10
    u16 m_nNext; // +0x12
    u8 m_pad14[0x04];
};

struct QueueNode
{
    QueueNode* m_pNext; // +0x00
    u8 m_pad08[0x04];
    u32 m_nEnd;         // +0x0C
};

struct QueueFreeVtbl
{
    u8 m_pad00[0x08];
    void (*Free)(void* self, void* ptr);
};

struct QueueFree
{
    QueueFreeVtbl* vtbl;
};

struct CmdQueue
{
    QueueFree* m_pAlloc; // +0x00
    u8 m_pad08[0x04];
    u32 m_nPos;          // +0x0C
    QueueNode* m_pHead;  // +0x10
};

struct CmdItem
{
    u32 (*m_pFn)(void* self);
};

struct RingBuf
{
    u8 m_pad00[0x2EF0];
    s32 m_nHead;  // +0x2EF0
    s32 m_nCount; // +0x2EF4
    u8 m_pad2EF8[0x08];
    u64 m_uActive; // +0x2F00
};

struct SoundSysVtbl
{
    u8 m_pad00[0x20];
    void (*Play)(void* self, void* info, s32 a3, void* a4);
};

struct SoundSys
{
    SoundSysVtbl* vtbl;
};

struct Ent84FVtbl
{
    u8 m_pad00[0x488];
    s32 (*GetMask)(void* self);
};

struct Ent84F
{
    Ent84FVtbl* vtbl;
};

struct Ent5D6Vtbl
{
    u8 m_pad00[0x40];
    void (*Finish)(void* self, void* data);
};

struct Ent5D6
{
    Ent5D6Vtbl* vtbl;
};

struct Ent89BSubVtbl
{
    u8 m_pad00[0xD8];
    void (*CallD8)(void* self, s32 arg, void* out, void* buf);
};

struct Ent89BSub
{
    Ent89BSubVtbl* vtbl;
};

struct Ent89BVtbl
{
    u8 m_pad00[0x30];
    u8* (*Get30)(void* self);
};

struct Ent89B
{
    Ent89BVtbl* vtbl;
};

struct StrBuf86F
{
    u8 m_pad00[0xE2];
    u16 m_buf[0x25]; // +0xE2
    s32 m_nLen;      // +0x12C
};

struct Slice86F
{
    s64 m_nStart;
    void* m_pBuf;
};

struct ModelObjVtbl
{
    u8 m_pad00[0x58];
    void* (*GetExtra)(void* self);
    u8 m_pad60[0x08];
    s32 (*Get68)(void* self);
    u8 m_pad70[0x78];
    s32 (*GetE8)(void* self);
    u16 (*GetF0)(void* self);
};

struct ModelObj
{
    ModelObjVtbl* vtbl;
};

struct ModelSysVtbl
{
    u8 m_pad00[0x98];
    s32 (*Call98)(void* self, void* model, s32 e8, u16 f0, s32 g68, s32 arg);
    u8 m_padA0[0x58];
    u8* (*GetData)(void* self, void* extra);
};

struct ModelSys
{
    ModelSysVtbl* vtbl;
};

struct Ent61A4
{
    void* vtbl;
    u8 m_pad08[0x08];
    ModelObj m_sub10; // +0x10
    u8 m_pad18[0x30];
    void* m_pModel;   // +0x48
    u8 m_pad50[0x919];
    u8 m_b969;        // +0x969
};

struct Sys702Vtbl
{
    u8 m_pad00[0x230];
    void (*Notify)(void* self, s32 id);
};

struct Sys702
{
    Sys702Vtbl* vtbl;
};

struct HashSlot32
{
    u64 m_uKey;     // +0x00
    u8 m_pad08[0x08];
    u8* m_pVal;     // +0x10
    u8 m_pad18[0x08];
};

struct StrHashSlot32
{
    u8 m_pad00[0x08];
    const char* m_pszKey; // +0x08
    u8 m_pad10[0x10];
};

struct Vec6CD
{
    s32* m_pMem;   // +0x00
    s64 m_nCap;    // +0x08
    u8 m_pad10[0x08];
    s32 m_nCount;  // +0x18
};

struct Vec680Item
{
    u8 m_pad00[0x20];
    u8* m_pEnt; // +0x20
};

struct Vec680
{
    Vec680Item* m_pMem; // +0x00
    u8 m_pad08[0x10];
    s32 m_nCount;       // +0x18
};

struct Stream746
{
    u8 m_pad00[0x08];
    s64 m_nAvail;  // +0x08
    u8 m_pad10[0x08];
    s64 m_nPos;    // +0x18
    u8 m_pad20[0x08];
    u8 m_bFlags;   // +0x28
    u8 m_pad29[0x07];
    s64 m_nErr;    // +0x30
    s64 m_nRem;    // +0x38
    s32 (*m_pFlush)(void* self, s64 arg); // +0x40
};

struct RuiSlot
{
    u32 m_nHandle; // +0x00
    u8 m_pad04[0x02];
    u8 m_nState;   // +0x06
    u8 m_pad07[0x99];
};

struct RuiArg
{
    u8 m_pad00[0x08];
    u64 m_uVal; // +0x08
};
} // namespace ClientEntityBatch9E
using namespace ClientEntityBatch9E;

extern "C" s32 (*g_pInit764_14C1DF2F8)();
extern "C" void* (*g_pPush764_14C1DF318)(void* fn, s32 a, s32 b);
extern "C" void (*g_pCommit764_14C1DF328)(s32 a);
extern "C" void Fn764_14026AA50();
extern "C" u8 g_p764Obj_14D403A30[];
extern "C" void* g_p764Ptr_14171AE88;
extern "C" u8 g_Pool71E_1646E4680[];
extern "C" void Func764_1403B3720();
extern "C" void Ent5D6_Prep_1405D5DC0(void* sub, void* dst);
extern "C" void Ent5D6_Read_14074D610(s32 idx, void* a, void* b, void* c, void* d);
extern "C" void Pool71E_Run_14071DFA0(u8* entry);

// @decomp va=0x140764f10 symbol=Init764_Run_140764F10 status=cleaned name=sub_140764f10 subsys=client_entities
extern "C" DECOMP_NOINLINE void Init764_Run_140764F10()
{
    if (g_pInit764_14C1DF2F8())
    {
        u8* slot = static_cast<u8*>(g_pPush764_14C1DF318(Fn764_14026AA50, 8, 7));
        u32 off = *reinterpret_cast<u32*>(slot + 0x10);
        *reinterpret_cast<void (**)(void)>(*reinterpret_cast<u8**>(slot + 0x08) + off) = Init764_Run_140764F10;
        g_pCommit764_14C1DF328(8);
    }
    else
    {
        g_p764Ptr_14171AE88 = g_p764Obj_14D403A30;
        Func764_1403B3720();
    }
}

// @decomp va=0x1405d6050 symbol=Ent5D6_Dispatch_1405D6050 status=cleaned name=sub_1405d6050 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent5D6_Dispatch_1405D6050(Ent5D6* self, s32 idx)
{
    u8* base = reinterpret_cast<u8*>(self);
    u8* sub = (idx == -1) ? (base + 0x10) : (base + static_cast<s64>(idx) * 0x180 + 0x10);
    Ent5D6_Prep_1405D5DC0(sub, base + 0x1A90C0);
    Ent5D6_Read_14074D610(idx, base + 0x1A92F0, base + 0x1A92F4, base + 0x1A92F8, base + 0x1A92FC);
    self->vtbl->Finish(self, base + 0x1A90C0);
}

// @decomp va=0x14071e3e0 symbol=Pool71E_ScanRange_14071E3E0 status=cleaned name=sub_14071e3e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Pool71E_ScanRange_14071E3E0(u64 range)
{
    u32 start = static_cast<u32>(range);
    u32 end = static_cast<u32>(range >> 32);
    for (u32 i = start; i < end; ++i)
    {
        u16 id = *reinterpret_cast<u16*>(g_Pool71E_1646E4680 + (static_cast<size_t>(i) + 0x17679) * 2);
        u8* entry = g_Pool71E_1646E4680 + static_cast<size_t>(id) * 40;
        if (*reinterpret_cast<u64*>(entry + 0x10) && *reinterpret_cast<s32*>(entry + 0x1C) == -1)
            Pool71E_Run_14071DFA0(entry);
    }
}

// @decomp va=0x1406220d0 symbol=RingBuf_PopOld_1406220D0 status=cleaned name=sub_1406220d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RingBuf_PopOld_1406220D0(u8* self, s32 limit)
{
    if (!self[0x8A0])
        return;
    RingBuf* rb = *reinterpret_cast<RingBuf**>(self + 0x8A8);
    if (!rb->m_uActive)
        return;
    u8* base = reinterpret_cast<u8*>(rb);
    u8* slot = base + static_cast<s64>(rb->m_nHead) * 16;
    while (slot[0] && *reinterpret_cast<s32*>(slot + 4) < limit)
    {
        slot[0] = 0;
        --rb->m_nCount;
        rb->m_nHead = static_cast<s32>((static_cast<u64>(rb->m_nHead) + 1) % 0x2EE);
        slot = base + static_cast<s64>(rb->m_nHead) * 16;
    }
}
} // namespace W5Sec_3

// --- Section: ag_s1e_entity_batch10.cpp (3 functions) ---
namespace W5Sec_4
{
namespace ClientEntityBatch10E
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
    float curtime; // +0x10
};

struct ConVar
{
    u8 m_pad00[0x6C];
    s32 m_nValue; // +0x6C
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

struct SqObj16
{
    u64 value;
    u32 pad;
    u32 type;
};

struct FadeItemC
{
    u8 m_pad00[0x2D4];
    u16 m_hHandle; // +0x2D4
    u8 m_pad2D6[0x136];
    char m_szName[1]; // +0x40C
    u8 m_pad40D[0x63];
    s32 m_nFilter; // +0x470
};

struct FadeMgrVtbl
{
    u8 m_pad00[0x1D8];
    void (*OnStop)(void* self, u16 handle);
};

struct FadeMgr
{
    FadeMgrVtbl* vtbl;
};

struct ModelSysVtbl
{
    u8 m_pad00[0xA8];
    bool (*CheckA8)(void* self, void* model);
    u8 m_padB0[0x78];
    bool (*Check128)(void* self, void* model);
};

struct ModelSys
{
    ModelSysVtbl* vtbl;
};

struct Node729
{
    u8 m_pad00[0x18];
    void* m_pModel;   // +0x18
    u8 m_pad20[0x08];
    s32 m_nWeight;    // +0x28
    u8 m_pad2C[0x0C];
    Node729* m_pNext; // +0x38
};

struct MatVtbl
{
    u8 m_pad00[0x148];
    void (*SetFlag)(void* self, s32 bit, bool val);
    u8 m_pad150[0x1C8];
    u16 (*FindVar)(void* self, const char* name, s32 a3, s32 a4);
};

struct Material
{
    MatVtbl* vtbl;
};

struct Ent620Vtbl
{
    u8 m_pad00[0x3F8];
    void (*Func3F8)(void* self, s32 zero);
    u8 m_pad400[0x18];
    void (*Func418)(void* self);
};

struct Ent620
{
    Ent620Vtbl* vtbl;
};

struct Vec620
{
    void** m_pData; // +0x00
    u8 m_pad08[0x10];
    s32 m_nCount;   // +0x18
};

struct Ent896Vtbl
{
    u8 m_pad00[0x2E8];
    void (*Init)(void* self, s32 a, s32 b);
};

struct Ent896
{
    Ent896Vtbl* vtbl;
};

struct TraceLookupVtbl
{
    u8 m_pad00[0x18];
    void* (*Lookup)(void* self, s32* key);
};

struct TraceLookup
{
    TraceLookupVtbl* vtbl;
};

struct TraceObjVtbl
{
    u8 m_pad00[0x30];
    void* (*GetEnt)(void* self);
};

struct TraceObj
{
    TraceObjVtbl* vtbl;
};

struct AudioSysVtbl
{
    u8 m_pad00[0x6A0];
    bool (*IsReady)(void* self);
};

struct AudioSys
{
    AudioSysVtbl* vtbl;
};

struct SndOutVtbl
{
    u8 m_pad00[0x2B8];
    bool (*Check)(void* self, void* arg);
};

struct SndOut
{
    SndOutVtbl* vtbl;
};

struct Ent609Vtbl
{
    u8 m_pad00[0x3C0];
    bool (*Check3C0)(void* self);
};

struct Ent609
{
    Ent609Vtbl* vtbl;
    u8 m_pad08[0x75C];
    u32 m_f764; // +0x764
};

struct Pool625Vtbl
{
    u8 m_pad00[0x58];
    void (*Init)(void* self, s32 a, s32 b, bool flag);
};

struct Pool625
{
    Pool625Vtbl* vtbl;
};

struct Node6B7
{
    u8 m_pad00[0x130];
    u16 m_nPrev; // +0x130
    u16 m_nNext; // +0x132
    u8 m_pad134[0x0C];
};

struct List6B7
{
    Node6B7* m_pMem; // +0x00
    u16 m_nCap;      // +0x08
    u8 m_pad0A[0x0E];
    u16 m_nHead;     // +0x18
    u16 m_nTail;     // +0x1A
    u8 m_pad1C[0x02];
    u16 m_nCount;    // +0x1E
    u8 m_pad20[0x02];
    u16 m_nPeak;     // +0x22
};

struct Item76AVtbl
{
    u8 m_pad00[0x08];
    void (*Destroy)(void* self, s32 one);
};

struct Item76A
{
    Item76AVtbl* vtbl;
    u8 m_pad08[0x10];
    u16 m_hNode;      // +0x18
    u8 m_pad1A[0x06];
    u64 m_u20;        // +0x20
    u64 m_u28;        // +0x28
    u64 m_u30;        // +0x30
    u64 m_u38;        // +0x38
    u8 m_pad40[0x08];
    Item76A* m_pNext; // +0x48
    u64 m_u50;        // +0x50
    u8 m_pad58[0x330];
    u64 m_u388;       // +0x388
    u8 m_pad390[0x08];
    u8 m_b398;        // +0x398
    u8 m_pad399[0x03];
    float m_fl39C;    // +0x39C
};

struct Pool76A
{
    u8 m_pad00[0x10];
    Item76A* m_pFree; // +0x10
    s32 m_nCount;     // +0x18
};

struct BufPair788
{
    u8* m_pMem;     // +0x00
    s64 m_nCap;     // +0x08
    u8 m_pad10[0x08];
    s64 m_nSize;    // +0x18
};
} // namespace ClientEntityBatch10E
using namespace ClientEntityBatch10E;

extern "C" EntInfo W5S4_g_EntInfo_141F33F58[];
extern "C" s32 W5S4_g_nFadeCount_1647B4FD0;
extern "C" FadeItemC** W5S4_g_ppFadeItems_1647B4FB8;
extern "C" FadeMgr* W5S4_g_pFadeMgr_14C119A68;
extern "C" s32 W5S4_g_nSoundMode_1655B9644;
extern "C" ConVar* g_pCv6FE_142324568;
extern "C" void W5S4_Fade_StopA_14095B480(const char* name);
extern "C" void W5S4_Fade_StopB_140956660(s32 code);
extern "C" void* Get6FE_140672090(const void* a);
extern "C" u8* Get788_1407861B0();
extern "C" void Buf788_Clear_1401C8320(BufPair788* buf, s64 size);

// @decomp va=0x140750600 symbol=Fade_StopFiltered_140750600 status=cleaned name=sub_140750600 subsys=client_entities
extern "C" DECOMP_NOINLINE void Fade_StopFiltered_140750600(s32 filter)
{
    for (s32 i = W5S4_g_nFadeCount_1647B4FD0 - 1; i >= 0; --i)
    {
        FadeItemC* item = W5S4_g_ppFadeItems_1647B4FB8[i];
        if (item && (item->m_nFilter == filter || item->m_nFilter == 0 || filter == 0) && item->m_hHandle != 0xFFFF)
        {
            W5S4_g_pFadeMgr_14C119A68->vtbl->OnStop(W5S4_g_pFadeMgr_14C119A68, item->m_hHandle);
            if (item->m_szName[0])
            {
                W5S4_g_nSoundMode_1655B9644 = 2;
                W5S4_Fade_StopA_14095B480(item->m_szName);
                W5S4_Fade_StopB_140956660(4);
            }
        }
    }
}

// @decomp va=0x1406fe3b0 symbol=Ent6FE_CopyVec_1406FE3B0 status=cleaned name=sub_1406fe3b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Ent6FE_CopyVec_1406FE3B0(const u8* src, u8* dst)
{
    if (!dst)
        return;
    void* cur = Get6FE_140672090(src);
    if (cur && cur != dst)
        return;
    u32 h = *reinterpret_cast<u32*>(dst + 0x2628);
    if (h != 0xFFFFFFFF && g_pCv6FE_142324568->m_nValue)
    {
        EntInfo& info = W5S4_g_EntInfo_141F33F58[static_cast<u16>(h)];
        if (info.m_nSerial == (h >> 16) && info.m_pEntity)
        {
            u8* ent = static_cast<u8*>(info.m_pEntity);
            *reinterpret_cast<u32*>(ent + 0x134C) = *reinterpret_cast<const u32*>(src + 0x0C);
            *reinterpret_cast<u32*>(ent + 0x1350) = *reinterpret_cast<const u32*>(src + 0x10);
            *reinterpret_cast<u32*>(ent + 0x1354) = *reinterpret_cast<const u32*>(src + 0x14);
            return;
        }
    }
    *reinterpret_cast<u32*>(dst + 0x2188) = *reinterpret_cast<const u32*>(src + 0x0C);
    *reinterpret_cast<u32*>(dst + 0x218C) = *reinterpret_cast<const u32*>(src + 0x10);
    *reinterpret_cast<u32*>(dst + 0x2190) = *reinterpret_cast<const u32*>(src + 0x14);
}

// @decomp va=0x140788e20 symbol=Buf788_ClearAll_140788E20 status=cleaned name=sub_140788e20 subsys=client_entities
extern "C" DECOMP_NOINLINE void Buf788_ClearAll_140788E20()
{
    u8* base = Get788_1407861B0();
    if (!base)
        return;
    for (s32 i = 0; i < *reinterpret_cast<s32*>(base + 0xC00); ++i)
    {
        BufPair788* pair = reinterpret_cast<BufPair788*>(base + static_cast<s64>(i) * 0x40 + 0x400);
        pair[0].m_nSize = 0;
        if (pair[0].m_nCap < 0)
        {
            Buf788_Clear_1401C8320(&pair[0], -pair[0].m_nCap);
            if (pair[0].m_nCap < 0)
                pair[0].m_nSize = pair[0].m_nCap;
        }
        pair[1].m_nSize = 0;
        if (pair[1].m_nCap < 0)
        {
            Buf788_Clear_1401C8320(&pair[1], -pair[1].m_nCap);
            if (pair[1].m_nCap < 0)
                pair[1].m_nSize = pair[1].m_nCap;
        }
    }
    *reinterpret_cast<s32*>(base + 0xC00) = 0;
}
} // namespace W5Sec_4

// --- Section: ag_s1e_entity_batch11.cpp (3 functions) ---
namespace W5Sec_5
{
namespace ClientEntityBatch11E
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

struct ListElem5EC
{
    void* m_pObj;  // +0x00
    u8 m_pad08[0x02];
    u16 m_nNext;   // +0x0A
    u8 m_pad0C[0x04];
};

struct MatSysVtbl
{
    u8 m_pad00[0x3F0];
    void* (*GetCtx)(void* self);
};

struct MatSys
{
    MatSysVtbl* vtbl;
};

struct MatCtxVtbl
{
    u8 m_pad00[0x08];
    void (*Release)(void* self);
    u8 m_pad10[0x128];
    void (*Bind)(void* self, void* target);
};

struct MatCtx
{
    MatCtxVtbl* vtbl;
};

struct HwCfgVtbl
{
    u8 m_pad00[0xD0];
    void* (*Query)(void* self, const char* name, void* a3);
    u8 m_padD8[0x10];
    u8* (*GetCaps)(void* self);
};

struct HwCfg
{
    HwCfgVtbl* vtbl;
};

struct Item728Vtbl
{
    u8 m_pad00[0x78];
    void (*Unbind)(void* self, s32 negOne);
    u8 m_pad80[0x70];
    void (*Release)(void* self);
};

struct Item728
{
    Item728Vtbl* vtbl;
};

struct Item6F1Vtbl
{
    u8 m_pad00[0x18];
    void (*StepA)(void* self);
    u8 m_pad20[0x10];
    void (*StepB)(void* self);
};

struct Item6F1
{
    Item6F1Vtbl* vtbl;
};

struct InputSys6F1Vtbl
{
    u8 m_pad00[0x58];
    u8* (*GetState)(void* self);
};

struct InputSys6F1
{
    InputSys6F1Vtbl* vtbl;
};

struct Sys702Vtbl
{
    u8 m_pad00[0x98];
    bool (*Check98)(void* self);
};

struct Sys702
{
    Sys702Vtbl* vtbl;
};

struct SqSlot
{
    u32 m_nType;
    u8 m_pad04[0x04];
    u8* m_pObj;
};

struct SqVM
{
    u8 m_pad00[0x54];
    s32 m_nBase;      // +0x54
    u8 m_pad58[0x20];
    s32 m_nTop;       // +0x78
    u8 m_pad7C[0x0C];
    SqSlot* m_pStack; // +0x88
};

struct HandlePair889
{
    u32 m_hEnt;  // +0x00
    s32 m_nKind; // +0x04
};

struct Owner889
{
    u8 m_pad00[0x04];
    HandlePair889 m_pairs[16]; // +0x04
    s32 m_nCount;              // +0x84
};
} // namespace ClientEntityBatch11E
using namespace ClientEntityBatch11E;

extern "C" MemAlloc* W5S5_g_pMemAlloc_14D40B538;
extern "C" MatSys* W5S5_g_pMatSys_14D40B378;
extern "C" InputSys6F1* g_pInputSys_167F508D8;
extern "C" void* g_p728Vtbl00_141429478;
extern "C" void* g_p728Vtbl18_14142AA78;
extern "C" void* g_p728VtblBase_1413EA028;
extern "C" MemAlloc* W5S5_MemAlloc_Get_140462930();
extern "C" void Func6F1_A_140486BD0(void* state, bool flag);
extern "C" void Func6F1_B_140487110(void* state, bool flag);
extern "C" void Str728_Reset_140479900(void* sub);
extern "C" void Base728_Dtor_14083B410(void* self);
extern "C" const char* StrChr_14119E744(const char* s, s32 ch);
extern "C" s32 StrCmpI_140466D30(const char* a, const char* b);
extern "C" void StrNCpy_1411BD6D0(char* dst, const char* src, size_t n);
extern "C" char* StrTok_1411BC25C(char* s, const char* delim);

// @decomp va=0x1406f16c0 symbol=List6F1_RunAll_1406F16C0 status=cleaned name=sub_1406f16c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void List6F1_RunAll_1406F16C0(u8* self)
{
    for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x28); ++i)
    {
        Item6F1* item = (*reinterpret_cast<Item6F1***>(self + 0x10))[i];
        item->vtbl->StepA(item);
    }
    u8* state = g_pInputSys_167F508D8->vtbl->GetState(g_pInputSys_167F508D8);
    *reinterpret_cast<s32*>(state + 0x2B8) = 0;
    *reinterpret_cast<s32*>(state + 0x2D8) = 0;
    for (s32 i = 0; i < *reinterpret_cast<s32*>(self + 0x28); ++i)
    {
        Item6F1* item = (*reinterpret_cast<Item6F1***>(self + 0x10))[i];
        item->vtbl->StepB(item);
    }
    u8* state2 = g_pInputSys_167F508D8->vtbl->GetState(g_pInputSys_167F508D8);
    Func6F1_A_140486BD0(state2, true);
    Func6F1_B_140487110(state2, true);
}

// @decomp va=0x1407288a0 symbol=Obj728_Dtor_1407288A0 status=cleaned name=sub_1407288a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Obj728_Dtor_1407288A0(u8* self)
{
    *reinterpret_cast<void**>(self) = &g_p728Vtbl00_141429478;
    *reinterpret_cast<void**>(self + 0x18) = &g_p728Vtbl18_14142AA78;
    Str728_Reset_140479900(self + 0x20);
    Item728* item = *reinterpret_cast<Item728**>(self + 0x88);
    if (item && W5S5_g_pMatSys_14D40B378)
    {
        item->vtbl->Unbind(item, -1);
        (*reinterpret_cast<Item728**>(self + 0x88))->vtbl->Release(*reinterpret_cast<Item728**>(self + 0x88));
        *reinterpret_cast<Item728**>(self + 0x88) = nullptr;
    }
    if (*reinterpret_cast<void**>(self + 0x38))
        Str728_Reset_140479900(self + 0x20);
    MemAlloc* alloc = W5S5_g_pMemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = W5S5_MemAlloc_Get_140462930();
        W5S5_g_pMemAlloc_14D40B538 = alloc;
    }
    alloc->vtbl->Free(alloc, *reinterpret_cast<void**>(self + 0x58));
    *reinterpret_cast<void**>(self) = &g_p728VtblBase_1413EA028;
    Base728_Dtor_14083B410(self);
}

// @decomp va=0x1405cd3b0 symbol=StrList_Contains_1405CD3B0 status=cleaned name=sub_1405cd3b0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool StrList_Contains_1405CD3B0(const char* list, const char* target)
{
    if (!StrChr_14119E744(list, ';'))
        return StrCmpI_140466D30(list, target) == 0;
    char buf[0x100];
    StrNCpy_1411BD6D0(buf, list, sizeof(buf));
    buf[0xFF] = '\0';
    for (char* tok = StrTok_1411BC25C(buf, ";"); tok; tok = StrTok_1411BC25C(nullptr, ";"))
    {
        if (StrCmpI_140466D30(target, tok) == 0)
            return true;
    }
    return false;
}
} // namespace W5Sec_5
