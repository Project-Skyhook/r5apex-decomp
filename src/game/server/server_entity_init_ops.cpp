// Server-side entity destructors, copy operators, trace helpers, and initialization routines.

#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"
#include "tier0/sized_delete.h"
#include "vscript/script_diagnostics.h"
#include "mathlib/vector.h"
#include <string.h>

struct MergeElem16_SEIO
{
    u64 a;
    u64 b;
};

struct MergeBuf_SEIO
{
    void* data;
    s64 capacity;
};

struct CUtlVectorPtr_SEIO
{
    void** m_pElements;     // +0x00
    s32 m_nAllocationCount; // +0x08
    s32 m_nGrowSize;        // +0x0c
    u8  pad10[8];
    s32 m_nSize;            // +0x18
};

struct StringTriple_SEIO
{
    const char* a;
    const char* b;
    const char* c;
};

struct CGlobalVars_SEIO
{
    u8 pad_00[0x10];
    f32 curtime;    // +0x10
    u8 pad_14[0x64];
    u8* edictList;  // +0x78
};

struct CSpawnEntry1B0_SEIO
{
    u8* ent;          // +0x00
    u8 data[0x78];    // +0x08
    u8* other;        // +0x80
    u8 pad_88[0x128];
};                    // sizeof == 0x1b0

struct CFreeNode_SEIO
{
    CFreeNode_SEIO* nextFree; // +0x00
    u8 pad_08[0x60];
    CFreeNode_SEIO* nextLink; // +0x68
};

struct CAssetTableEntry_SEIO
{
    u8 pad_00[0xa00];
    s32 nValA00;      // +0xa00
    u8 pad_a04[0x1404];
    void* pKeyValues; // +0x1e08
};                    // sizeof == 0x1e10

struct IEdictVTable_SEIO
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0;
    virtual s32 GetCollisionGroup() = 0; // +0xa8
};

struct IEngineTrace_SEIO
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void TraceEntity(void* collideable, const void* start, const void* end, u32 mask, void* filter, void* trace) = 0; // +0x40
};

struct IEngineServer_SEIO
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0;
    virtual void ClientCommand(s32 clientIdx, const char* cmd) = 0; // +0xd0
};

#pragma pack(push, 4)
struct DamageInfo80_SEIO
{
    u32 f00;
    Vector v04;
    Vector v10;
    Vector v1c;
    u32 f28;
    u32 f2c;
    u32 f30;
    u16 f34;
    u8 f36;
    u8 pad37;
    u32 f38;
    u32 f3c;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4c;
    u32 f50;
    u32 f54;
    u32 f58;
    u64 f5c;
    u32 f64;
    u32 f68;
    u32 f6c;
    u8 f70;
    u8 pad71[3];
    u32 f74;
    u32 f78;
    u32 f7c;
};
#pragma pack(pop)

extern "C" CGlobalVars_SEIO* g_pGlobals_SEIO;
extern "C" IEngineTrace_SEIO* g_pEngineTrace_SEIO;
extern "C" IEngineServer_SEIO* g_pEngineServer_SEIO;
extern "C" void* g_vtable_ArrayDtor_SEIO[];
extern "C" void* g_vtable_AI0_SEIO[];
extern "C" void* g_vtable_AI1_SEIO[];
extern "C" void* g_vtable_AI2_SEIO[];
extern "C" void* g_vtable_AI3_SEIO[];
extern "C" void* g_vtable_AI4_SEIO[];
extern "C" void* g_vtable_AI5_SEIO[];
extern "C" void* g_vtable_TraceFilter1_SEIO[];
extern "C" void* g_vtable_DtorCC5120_SEIO[];
extern "C" void* g_vtable_CtorD858C0_0_SEIO[];
extern "C" void* g_vtable_CtorD858C0_1_SEIO[];
extern "C" void* g_vtable_CtorD858C0_2_SEIO[];
extern "C" void* g_vtable_CtorD858C0_3_SEIO[];
extern "C" void ProxyA_SEIO();
extern "C" void ProxyB_SEIO();
extern "C" void ProxyC_SEIO();
extern "C" void ProxyD_SEIO();
extern "C" s32 g_nTripleCount_SEIO;
extern "C" StringTriple_SEIO g_Triples_SEIO[64];
extern "C" u8 g_StringPool_SEIO[];
extern "C" u8* g_pConVarFlag_SEIO;
extern "C" u8 g_RTTI_Base_SEIO[];
extern "C" u8 g_RTTI_DerivedA_SEIO[];
extern "C" u8 g_RTTI_DerivedB_SEIO[];
extern "C" CUtlVectorPtr_SEIO g_VecSpawnA_SEIO;
extern "C" CUtlVectorPtr_SEIO g_VecSpawnB_SEIO;
extern "C" CUtlVectorPtr_SEIO g_VecSpawnC_SEIO;
extern "C" CUtlVectorPtr_SEIO g_VecSpawnD_SEIO;
extern "C" CUtlVectorPtr_SEIO g_VecSpawnE_SEIO;
extern "C" CUtlVectorPtr_SEIO g_VecSpawnF_SEIO;
extern "C" u8* g_pScriptVM_SEIO;
extern "C" u8* g_pScriptMgr_SEIO;
extern "C" u8* g_pGameRules_SEIO;
extern "C" u8* g_pConVarA_SEIO;
extern "C" u8* g_pConVarB_SEIO;
extern "C" u32 g_nGlobalModeFlags_SEIO_1427AA3C8;
extern "C" u32 g_nGlobalModeFlags_SEIO_1427BA9E8;
extern "C" u8* g_pModeConfig_SEIO_1427AA3D8;
extern "C" u8* g_pModeConfig_SEIO_1427BA9F8;
extern "C" void* g_pDefaultSpawnObj_SEIO;
extern "C" s32 g_nEntryCount_SEIO;
extern "C" CSpawnEntry1B0_SEIO* g_pEntries_SEIO;
extern "C" CFreeNode_SEIO* g_pActiveListHead_SEIO;
extern "C" CFreeNode_SEIO* g_pFreeListHead_SEIO_1423A3310;
extern "C" CFreeNode_SEIO* g_pFreeListHead_SEIO_1423A4410;
extern "C" s32 g_nFreeListAllocCount_SEIO_1423A32FC;
extern "C" s32 g_nFreeListAllocCount_SEIO_1423A43FC;
extern "C" s32 g_nIntVecSize_SEIO;
extern "C" s32* g_pIntVecData_SEIO;
extern "C" CAssetTableEntry_SEIO* g_pAssetTable_SEIO;
extern "C" void* g_vtable_D03E00_SEIO[];
extern "C" void* g_vtable_E0D910_SEIO[];
extern "C" void* g_vtable_D8F1B0_0_SEIO[];
extern "C" void* g_vtable_D8F1B0_1_SEIO[];
extern "C" void* g_vtable_E51A60_0_SEIO[];
extern "C" void* g_vtable_E51A60_1_SEIO[];
extern "C" void* g_vtable_E38FF0_SEIO[];
extern "C" void* g_vtable_D2A360_SEIO[];

extern "C" void* FindNamedResource_SEIO(void* self, const char* name);
extern "C" void LogWarn_SEIO(const char* fmt, ...);
extern "C" void NPC_InitSub_SEIO(void* self, void* target);
extern "C" void NPC_PostSub_SEIO(void* self, void* target);
extern "C" bool CheckBoundsPair_SEIO(void* a, void* b, void* c, s32 d, s32 e);
extern "C" s32 LookupSlot_SEIO(void* self, s32 a, u8 b);
extern "C" s32 FindSlotIndex_SEIO(void* self, s32 a);
extern "C" s32 CreateSlot_SEIO(void* self, s32 a, s32 idx, u8 b, s32 extra);
extern "C" void CopyStringMax_SEIO(char* dst, const char* src, u64 maxLen);
extern "C" void EntryApply_SEIO(void* ent, void* data);
extern "C" void PlayerCleanupA_SEIO(void* ent);
extern "C" void PlayerCleanupB_SEIO(void* ent);
extern "C" void PlayerCleanupC_SEIO(void* ent);
extern "C" void CCollisionProperty_OpA_SEIO(void* col);
extern "C" void CCollisionProperty_OpB_SEIO(void* col);
extern "C" void FreeNode_Release_SEIO(void* node);
extern "C" void* LookupScriptKey_SEIO(void* arg);
extern "C" bool EntHasScript_SEIO(void* self);
extern "C" void* ScriptFindMethod_SEIO(void* vm, void* key, const char* name, void* scope);
extern "C" void ScriptInvokeMethod_SEIO(void* self, void* fn, s32 zero);
extern "C" void* FindSpawnAsset_SEIO(const char* name);
extern "C" void NotifyCollision_SEIO(void* ent, void* other, void* data);
extern "C" void* BaseEntD03E00_Ctor_SEIO(void* self);
extern "C" void SQObject_Release_SEIO(void* shared, void* obj);
extern "C" bool PlayerCanQueue_SEIO(void* self, void* same);
extern "C" void PlayerQueueFallback_SEIO(void* self, s32 val);
extern "C" void PlayerInitSession_SEIO(void* self);
extern "C" void DamageInfo_Init_SEIO(void* info);
extern "C" void ApplyDamageInfo_SEIO(void* self, void* target, void* info);
extern "C" void RegisterSubComp_SEIO(void* self, void* sub);
extern "C" void StateOnChanged_SEIO(void* self);
extern "C" void BaseObj_Dtor_SEIO(void* self);
extern "C" void MemberObj_Dtor_SEIO(void* sub);
extern "C" void* EntGetStudioHdr_SEIO(void* self);
extern "C" s32 StudioLookup_SEIO(void* hdr, s32 idx, s32 flag);
extern "C" void BasePoint_Spawn_SEIO(void* self);
extern "C" void Elem1DC_Ctor_SEIO(void* elem);
extern "C" s32 LookupAssetIndex_SEIO(const char* name);
extern "C" void KeyValues_ParseOut_SEIO(void* kv, void* out);
extern "C" void EntryPrep_SEIO(void* self, void* ent, void* a3, void* outTmp, void* a5);
extern "C" bool EntryProcess_SEIO(void* self, void* entry, void* tmp, bool flag, void* a5);
extern "C" void EntSub_SetState_SEIO(void* sub, u64 state);
extern "C" void EntFlag_SetAll_SEIO(void* zero, const char* cls, s32 flag, s32 val);
extern "C" u8* EntFindNextByClass_SEIO(void* zero, const char* cls, void* prev);
extern "C" void MemMove_SEIO(void* dst, const void* src, u64 size);
extern "C" void FadeoutThinkFunc_SEIO(void* ent);

extern "C" void MergeInsertionSort_SEIO(MergeElem16_SEIO* first, MergeElem16_SEIO* last, s64 count, MergeBuf_SEIO* buf, u8 pred);
extern "C" void MergeChunkSort_SEIO(MergeElem16_SEIO* first, MergeElem16_SEIO* last, s64 count, MergeBuf_SEIO* buf, u8 pred);
extern "C" void MergeInplace_SEIO(MergeElem16_SEIO* first, MergeElem16_SEIO* mid, MergeElem16_SEIO* last, s64 count1, s64 count2, MergeBuf_SEIO* buf, u8 pred);
extern "C" MergeElem16_SEIO* MergeRotate_SEIO(MergeElem16_SEIO* first, MergeElem16_SEIO* mid, MergeElem16_SEIO* last, s64 count1, s64 count2, MergeBuf_SEIO* buf);
extern "C" const char* StringPool_Intern_SEIO(void* pool, const char* s);
extern "C" void StringTable_OverflowError_SEIO(const char* msg);
extern "C" void EntSub_Cleanup_SEIO(void* sub);
extern "C" void EntOwned_Dtor_SEIO(void* sub);
extern "C" void EntOwned_Free_SEIO(void* sub);
extern "C" void EntSub_PostCleanup_SEIO(void* self);
extern "C" void CBaseAnimating_Dtor_SEIO(void* self);
extern "C" void CBaseAnimating_Ctor_SEIO(void* self, s32 flag);
extern "C" void CCollisionProperty_SetSolid_SEIO(void* col, s32 solid);
extern "C" void CCollisionProperty_SetSolidFlags_SEIO(void* col, u32 flags);
extern "C" void CBaseEntity_InitSpawn_SEIO(void* self, s32 a, s32 b);
extern "C" void CBaseEntity_SetModel_SEIO(void* self, const char* model);
extern "C" void CBaseEntity_AddEffects_SEIO(void* self, u32 effects);
extern "C" void* CGlobalEntityList_FindByName_SEIO(void* self, void* start, const char* name, void* a4, void* a5, void* a6);
extern "C" void* __RTDynamicCast_SEIO(void* ptr, s32 vfDelta, void* srcType, void* dstType, s32 isReference);
extern "C" void CBaseEntity_BaseSpawn_SEIO(void* self);
extern "C" u8 CheckNameFlag_SEIO(const char* name);
extern "C" void CUtlVector_EnsureCount_SEIO(CUtlVectorPtr_SEIO* vec, s32 delta);
extern "C" void MemSet_SEIO(void* dst, s32 val, u64 size);

extern "C" void CBaseEntity_Dtor_SEIO(void* self);
extern "C" void DestroyOutput_140D0D0C0(void* sub);
extern "C" void SubObjAI_Dtor_SEIO(void* sub);
extern "C" void SubObjNav_Dtor_SEIO(void* sub);
extern "C" void CAI_BaseNPC_Dtor_SEIO(void* self);
extern "C" void EntD85AF0_Dtor_SEIO(void* self);
extern "C" void CCollisionProperty_SetBounds_SEIO(void* coll, const Vector* mins, const Vector* maxs);
extern "C" void CBaseEntity_SetNextThink_SEIO(void* self, f32 nextTime, void* ctx);
extern "C" s32 CBaseEntity_GetThinkIndex_SEIO(void* self, const char* ctx);
extern "C" s32 CBaseEntity_RegisterThink_SEIO(void* self, const char* ctx);
extern "C" bool TraceCheck_Sub_SEIO(void* ent, void* a, void* b, void* c, void* d);
extern "C" void TraceFilter_Init_SEIO(void* filter, void* ent, s32 collGroup);
extern "C" bool TraceEntity_FastPath_SEIO(void* ent, const void* start, const void* end, u32 mask, void* filter, void* trace);
extern "C" void Trace_CopyOut_SEIO(void* dst, const void* src);
extern "C" void TraceFilter_Dtor_SEIO(void* filter);
extern "C" s32 V_snprintf_SEIO(char* dst, s32 len, const char* fmt, ...);

// ============================================================================
// Entity Destructors
// ============================================================================

// @decomp va=0x140d618d0 symbol=CEntityList_ArrayDtor43_0x140d618d0 status=cleaned name=sub_140d618d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEntityList_ArrayDtor43_0x140d618d0(u8* self)
{
    *(void***)self = g_vtable_ArrayDtor_SEIO;
    DestroyOutput_140D0D0C0(self + 0x11b0);
    DestroyOutput_140D0D0C0(self + 0x1188);
    DestroyOutput_140D0D0C0(self + 0x1160);
    DestroyOutput_140D0D0C0(self + 0x1138);
    DestroyOutput_140D0D0C0(self + 0x1110);
    DestroyOutput_140D0D0C0(self + 0x10e8);
    DestroyOutput_140D0D0C0(self + 0x10c0);
    DestroyOutput_140D0D0C0(self + 0x1098);
    DestroyOutput_140D0D0C0(self + 0x1070);
    DestroyOutput_140D0D0C0(self + 0x1048);
    DestroyOutput_140D0D0C0(self + 0x1020);
    DestroyOutput_140D0D0C0(self + 0x0ff8);
    DestroyOutput_140D0D0C0(self + 0x0fd0);
    DestroyOutput_140D0D0C0(self + 0x0fa8);
    DestroyOutput_140D0D0C0(self + 0x0f80);
    DestroyOutput_140D0D0C0(self + 0x0f58);
    DestroyOutput_140D0D0C0(self + 0x0f30);
    DestroyOutput_140D0D0C0(self + 0x0f08);
    DestroyOutput_140D0D0C0(self + 0x0ee0);
    DestroyOutput_140D0D0C0(self + 0x0eb8);
    DestroyOutput_140D0D0C0(self + 0x0e90);
    DestroyOutput_140D0D0C0(self + 0x0e68);
    DestroyOutput_140D0D0C0(self + 0x0e40);
    DestroyOutput_140D0D0C0(self + 0x0e18);
    DestroyOutput_140D0D0C0(self + 0x0df0);
    DestroyOutput_140D0D0C0(self + 0x0dc8);
    DestroyOutput_140D0D0C0(self + 0x0da0);
    DestroyOutput_140D0D0C0(self + 0x0d78);
    DestroyOutput_140D0D0C0(self + 0x0d50);
    DestroyOutput_140D0D0C0(self + 0x0d28);
    DestroyOutput_140D0D0C0(self + 0x0d00);
    DestroyOutput_140D0D0C0(self + 0x0cd8);
    DestroyOutput_140D0D0C0(self + 0x0cb0);
    DestroyOutput_140D0D0C0(self + 0x0c88);
    DestroyOutput_140D0D0C0(self + 0x0c60);
    DestroyOutput_140D0D0C0(self + 0x0c38);
    DestroyOutput_140D0D0C0(self + 0x0c10);
    DestroyOutput_140D0D0C0(self + 0x0be8);
    DestroyOutput_140D0D0C0(self + 0x0bc0);
    DestroyOutput_140D0D0C0(self + 0x0b98);
    DestroyOutput_140D0D0C0(self + 0x0b70);
    DestroyOutput_140D0D0C0(self + 0x0b48);
    DestroyOutput_140D0D0C0(self + 0x0b20);
    CBaseEntity_Dtor_SEIO(self);
}

// @decomp va=0x140d2c8d0 symbol=CBaseHelicopter_Dtor_0x140d2c8d0 status=cleaned name=sub_140d2c8d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_Dtor_0x140d2c8d0(u8* self)
{
    u8* s1 = self + 0x6a00;
    *(void***)s1 = g_vtable_AI2_SEIO;
    *(void***)(s1 + 0x10) = g_vtable_AI3_SEIO;
    SubObjAI_Dtor_SEIO(s1);
    u8* s2 = self + 0x69b0;
    *(void***)s2 = g_vtable_AI0_SEIO;
    *(void***)(s2 + 0x10) = g_vtable_AI1_SEIO;
    SubObjAI_Dtor_SEIO(s2);
    u8* s3 = self + 0x6878;
    *(void***)s3 = g_vtable_AI4_SEIO;
    *(void***)(s3 + 0x10) = g_vtable_AI5_SEIO;
    SubObjAI_Dtor_SEIO(s3);
    SubObjNav_Dtor_SEIO(self + 0x6790);
    DestroyOutput_140D0D0C0(self + 0x6700);
    CAI_BaseNPC_Dtor_SEIO(self);
}

// @decomp va=0x140d6f070 symbol=CNPC_Flyer_Dtor_0x140d6f070 status=cleaned name=sub_140d6f070 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Flyer_Dtor_0x140d6f070(u8* self)
{
    u8* s1 = self + 0x6998;
    *(void***)s1 = g_vtable_AI2_SEIO;
    *(void***)(s1 + 0x10) = g_vtable_AI3_SEIO;
    SubObjAI_Dtor_SEIO(s1);
    u8* s2 = self + 0x6948;
    *(void***)s2 = g_vtable_AI0_SEIO;
    *(void***)(s2 + 0x10) = g_vtable_AI1_SEIO;
    SubObjAI_Dtor_SEIO(s2);
    u8* s3 = self + 0x6810;
    *(void***)s3 = g_vtable_AI4_SEIO;
    *(void***)(s3 + 0x10) = g_vtable_AI5_SEIO;
    SubObjAI_Dtor_SEIO(s3);
    SubObjNav_Dtor_SEIO(self + 0x6728);
    CAI_BaseNPC_Dtor_SEIO(self);
}

// @decomp va=0x140d859c0 symbol=CNPC_Drone_Dtor_0x140d859c0 status=cleaned name=sub_140d859c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Drone_Dtor_0x140d859c0(u8* self)
{
    u8* s1 = self + 0x6a18;
    *(void***)s1 = g_vtable_AI2_SEIO;
    *(void***)(s1 + 0x10) = g_vtable_AI3_SEIO;
    SubObjAI_Dtor_SEIO(s1);
    u8* s2 = self + 0x69c8;
    *(void***)s2 = g_vtable_AI0_SEIO;
    *(void***)(s2 + 0x10) = g_vtable_AI1_SEIO;
    SubObjAI_Dtor_SEIO(s2);
    u8* s3 = self + 0x6890;
    *(void***)s3 = g_vtable_AI4_SEIO;
    *(void***)(s3 + 0x10) = g_vtable_AI5_SEIO;
    SubObjAI_Dtor_SEIO(s3);
    SubObjNav_Dtor_SEIO(self + 0x67a8);
    EntD85AF0_Dtor_SEIO(self);
}

// ============================================================================
// Damage Info Copy, Trace, and Player Helpers
// ============================================================================

// @decomp va=0x140c37fd0 symbol=CTakeDamageInfo_Copy_0x140c37fd0 status=cleaned name=sub_140c37fd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE DamageInfo80_SEIO* CTakeDamageInfo_Copy_0x140c37fd0(DamageInfo80_SEIO* dst, const DamageInfo80_SEIO* src)
{
    dst->f00 = src->f00;
    dst->v04 = src->v04;
    dst->v10 = src->v10;
    dst->v1c = src->v1c;
    dst->f28 = src->f28;
    dst->f2c = src->f2c;
    dst->f30 = src->f30;
    dst->f34 = src->f34;
    dst->f36 = src->f36;
    dst->f38 = src->f38;
    dst->f3c = src->f3c;
    dst->f40 = src->f40;
    dst->f44 = src->f44;
    dst->f48 = src->f48;
    dst->f4c = src->f4c;
    dst->f50 = src->f50;
    dst->f54 = src->f54;
    dst->f58 = src->f58;
    dst->f5c = src->f5c;
    dst->f64 = src->f64;
    dst->f68 = src->f68;
    dst->f6c = src->f6c;
    dst->f70 = src->f70;
    dst->f74 = src->f74;
    dst->f78 = src->f78;
    dst->f7c = src->f7c;
    return dst;
}

// @decomp va=0x140d2a440 symbol=CTakeDamageInfo_CopyFields_0x140d2a440 status=cleaned name=sub_140d2a440 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CTakeDamageInfo_CopyFields_0x140d2a440(u8* dst, const u8* src)
{
    *(u32*)(dst + 0x00) = *(const u32*)(src + 0x00);
    *(u32*)(dst + 0x04) = *(const u32*)(src + 0x04);
    *(u32*)(dst + 0x08) = *(const u32*)(src + 0x08);
    *(u32*)(dst + 0x0c) = *(const u32*)(src + 0x0c);
    *(u32*)(dst + 0x10) = *(const u32*)(src + 0x10);
    *(u32*)(dst + 0x14) = *(const u32*)(src + 0x14);
    *(u32*)(dst + 0x18) = *(const u32*)(src + 0x18);
    *(u32*)(dst + 0x1c) = *(const u32*)(src + 0x1c);
    *(u32*)(dst + 0x20) = *(const u32*)(src + 0x20);
    *(u32*)(dst + 0x24) = *(const u32*)(src + 0x24);
    *(u32*)(dst + 0x28) = *(const u32*)(src + 0x28);
    *(u32*)(dst + 0x2c) = *(const u32*)(src + 0x2c);
    *(u32*)(dst + 0x30) = *(const u32*)(src + 0x30);
    *(u16*)(dst + 0x34) = *(const u16*)(src + 0x34);
    *(u8*)(dst + 0x36) = *(const u8*)(src + 0x36);
    *(u32*)(dst + 0x38) = *(const u32*)(src + 0x38);
    *(u32*)(dst + 0x3c) = *(const u32*)(src + 0x3c);
    *(u32*)(dst + 0x40) = *(const u32*)(src + 0x40);
    *(u32*)(dst + 0x44) = *(const u32*)(src + 0x44);
    *(u32*)(dst + 0x48) = *(const u32*)(src + 0x48);
    *(u32*)(dst + 0x4c) = *(const u32*)(src + 0x4c);
    *(u32*)(dst + 0x50) = *(const u32*)(src + 0x50);
    *(u32*)(dst + 0x54) = *(const u32*)(src + 0x54);
    *(u32*)(dst + 0x58) = *(const u32*)(src + 0x58);
    *(u64*)(dst + 0x5c) = *(const u64*)(src + 0x5c);
    *(u32*)(dst + 0x64) = *(const u32*)(src + 0x64);
    *(u32*)(dst + 0x68) = *(const u32*)(src + 0x68);
    *(u32*)(dst + 0x6c) = *(const u32*)(src + 0x6c);
    *(u8*)(dst + 0x70) = *(const u8*)(src + 0x70);
    *(u32*)(dst + 0x74) = *(const u32*)(src + 0x74);
    *(u32*)(dst + 0x78) = *(const u32*)(src + 0x78);
    *(u32*)(dst + 0x7c) = *(const u32*)(src + 0x7c);
    return dst;
}

// @decomp va=0x140c70b80 symbol=CBaseEntity_ScopedBoundsCheck_0x140c70b80 status=cleaned name=sub_140c70b80 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CBaseEntity_ScopedBoundsCheck_0x140c70b80(u8* self, void* a, void* b, void* c, void* d, const Vector* newMins, const Vector* newMaxs)
{
    Vector oldMins = *(Vector*)(self + 0x338);
    Vector oldMaxs = *(Vector*)(self + 0x344);
    CCollisionProperty_SetBounds_SEIO(self + 0x328, newMins, newMaxs);
    bool result = TraceCheck_Sub_SEIO(self, a, b, c, d);
    CCollisionProperty_SetBounds_SEIO(self + 0x328, &oldMins, &oldMaxs);
    return result;
}

// @decomp va=0x140dd86e0 symbol=CPlayer_StopTransitionFadeout_0x140dd86e0 status=cleaned name=sub_140dd86e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_StopTransitionFadeout_0x140dd86e0(u8* self)
{
    char cmd[256];
    V_snprintf_SEIO(cmd, sizeof(cmd), "%s %f\n", "stop_transition_videos_fadeout", 1.5);
    g_pEngineServer_SEIO->ClientCommand(*(s16*)(self + 0x58), cmd);
    *(void**)(self + 0x38) = (void*)&FadeoutThinkFunc_SEIO;
    CBaseEntity_SetNextThink_SEIO(self, g_pGlobals_SEIO->curtime + 0.1f, NULL);
    s32 idx = CBaseEntity_GetThinkIndex_SEIO(self, "CatchPatnerNotConnectingThinkContext");
    if (idx == -1)
        idx = CBaseEntity_RegisterThink_SEIO(self, "CatchPatnerNotConnectingThinkContext");
    *(u64*)(*(u8**)(self + 0x98) + (s64)idx * 0x20) = 0;
}

// @decomp va=0x140c421d0 symbol=UTIL_TraceEntity_0x140c421d0 status=cleaned name=sub_140c421d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UTIL_TraceEntity_0x140c421d0(
    u8* ent, const void* start, const void* end, u32 mask, void* outTrace)
{
    u8 filter[0xf0];
    s32 collGroup = (*(IEdictVTable_SEIO**)(ent + 0x10))->GetCollisionGroup();
    TraceFilter_Init_SEIO(filter, ent, collGroup);
    if (!TraceEntity_FastPath_SEIO(ent, start, end, mask, filter, outTrace))
    {
        u8 tmpTrace[0x180];
        g_pEngineTrace_SEIO->TraceEntity(*(void**)(ent + 0x10), start, end, mask, filter, tmpTrace);
        Trace_CopyOut_SEIO(outTrace, tmpTrace);
    }
    TraceFilter_Dtor_SEIO(filter);
}

// @decomp va=0x140c422b0 symbol=UTIL_TraceEntityCustom_0x140c422b0 status=cleaned name=sub_140c422b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UTIL_TraceEntityCustom_0x140c422b0(
    u8* ent, const void* start, const void* end, u32 mask, void* extra, s32 collGroup, void* outTrace)
{
    u8 filter[0xf0];
    TraceFilter_Init_SEIO(filter, ent, collGroup);
    *(void***)filter = g_vtable_TraceFilter1_SEIO;
    *(void**)(filter + 0xe8) = extra;
    if (!TraceEntity_FastPath_SEIO(ent, start, end, mask, filter, outTrace))
    {
        u8 tmpTrace[0x180];
        g_pEngineTrace_SEIO->TraceEntity(*(void**)(ent + 0x10), start, end, mask, filter, tmpTrace);
        Trace_CopyOut_SEIO(outTrace, tmpTrace);
    }
    TraceFilter_Dtor_SEIO(filter);
}

// ============================================================================
// Entity Lifecycle, Spawn, Lookup, and Destructor Helpers
// ============================================================================

// @decomp va=0x140cc5120 symbol=CEntityCC5120_Dtor_0x140cc5120 status=cleaned name=sub_140cc5120 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEntityCC5120_Dtor_0x140cc5120(u8* self)
{
    *(void***)self = g_vtable_DtorCC5120_SEIO;
    EntSub_Cleanup_SEIO(*(void**)(self + 0xdb0));
    void* owned = *(void**)(self + 0xce8);
    if (owned != NULL)
    {
        EntOwned_Dtor_SEIO(owned);
        operator_delete_sized(owned, 0x15a0);
        *(void**)(self + 0xce8) = NULL;
    }
    void* aux = *(void**)(self + 0xfd8);
    if (aux != NULL)
        EntOwned_Free_SEIO(aux);
    *(void**)(self + 0xfd8) = NULL;
    EntSub_PostCleanup_SEIO(self);
    CBaseAnimating_Dtor_SEIO(self);
}

// @decomp va=0x140d6b2e0 symbol=CBaseTrigger_Spawn_0x140d6b2e0 status=cleaned name=sub_140d6b2e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseTrigger_Spawn_0x140d6b2e0(u8* self)
{
    CCollisionProperty_SetSolid_SEIO(self + 0x328, 1);
    CCollisionProperty_SetSolidFlags_SEIO(self + 0x328, *(u32*)(self + 0x350) | 8);
    CBaseEntity_InitSpawn_SEIO(self, 0, 0);
    const char* model = *(const char**)(self + 0x68);
    CBaseEntity_SetModel_SEIO(self, model ? model : "");
    if (*(s32*)(g_pConVarFlag_SEIO + 0x6c) == 0)
        CBaseEntity_AddEffects_SEIO(self, 0x20);
}

// @decomp va=0x140e19180 symbol=CSpawnPointA_Spawn_0x140e19180 status=cleaned name=sub_140e19180 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSpawnPointA_Spawn_0x140e19180(u8* self)
{
    CBaseEntity_BaseSpawn_SEIO(self);
    u8 flag = CheckNameFlag_SEIO(*(const char**)(self + 0x78));
    *(u8*)(self + 0xb38) = flag;
    if (flag != 0)
    {
        s64 idx = g_VecSpawnA_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnA_SEIO, 1);
        g_VecSpawnA_SEIO.m_pElements[idx] = self;
    }
    else
    {
        s64 idx = g_VecSpawnB_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnB_SEIO, 1);
        g_VecSpawnB_SEIO.m_pElements[idx] = self;
    }
}

// @decomp va=0x140e19790 symbol=CSpawnPointB_Spawn_0x140e19790 status=cleaned name=sub_140e19790 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSpawnPointB_Spawn_0x140e19790(u8* self)
{
    CBaseEntity_BaseSpawn_SEIO(self);
    u8 flag = CheckNameFlag_SEIO(*(const char**)(self + 0x78));
    *(u8*)(self + 0xb38) = flag;
    if (flag != 0)
    {
        s64 idx = g_VecSpawnC_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnC_SEIO, 1);
        g_VecSpawnC_SEIO.m_pElements[idx] = self;
    }
    else
    {
        s64 idx = g_VecSpawnD_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnD_SEIO, 1);
        g_VecSpawnD_SEIO.m_pElements[idx] = self;
    }
}

// @decomp va=0x140e19a40 symbol=CSpawnPointC_Spawn_0x140e19a40 status=cleaned name=sub_140e19a40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSpawnPointC_Spawn_0x140e19a40(u8* self)
{
    CBaseEntity_BaseSpawn_SEIO(self);
    u8 flag = CheckNameFlag_SEIO(*(const char**)(self + 0x78));
    *(u8*)(self + 0xb38) = flag;
    if (flag != 0)
    {
        s64 idx = g_VecSpawnF_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnF_SEIO, 1);
        g_VecSpawnF_SEIO.m_pElements[idx] = self;
    }
    else
    {
        s64 idx = g_VecSpawnE_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnE_SEIO, 1);
        g_VecSpawnE_SEIO.m_pElements[idx] = self;
    }
}

// @decomp va=0x140e19200 symbol=CSpawnPointA_PostSpawn_0x140e19200 status=cleaned name=sub_140e19200 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSpawnPointA_PostSpawn_0x140e19200(u8* self)
{
    u8 flag = CheckNameFlag_SEIO(*(const char**)(self + 0x78));
    *(u8*)(self + 0xb38) = flag;
    if (flag != 0)
    {
        s64 idx = g_VecSpawnA_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnA_SEIO, 1);
        g_VecSpawnA_SEIO.m_pElements[idx] = self;
    }
    else
    {
        s64 idx = g_VecSpawnB_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnB_SEIO, 1);
        g_VecSpawnB_SEIO.m_pElements[idx] = self;
    }
}

// @decomp va=0x140e19810 symbol=CSpawnPointB_PostSpawn_0x140e19810 status=cleaned name=sub_140e19810 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSpawnPointB_PostSpawn_0x140e19810(u8* self)
{
    u8 flag = CheckNameFlag_SEIO(*(const char**)(self + 0x78));
    *(u8*)(self + 0xb38) = flag;
    if (flag != 0)
    {
        s64 idx = g_VecSpawnC_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnC_SEIO, 1);
        g_VecSpawnC_SEIO.m_pElements[idx] = self;
    }
    else
    {
        s64 idx = g_VecSpawnD_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnD_SEIO, 1);
        g_VecSpawnD_SEIO.m_pElements[idx] = self;
    }
}

// @decomp va=0x140e19ac0 symbol=CSpawnPointC_PostSpawn_0x140e19ac0 status=cleaned name=sub_140e19ac0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSpawnPointC_PostSpawn_0x140e19ac0(u8* self)
{
    u8 flag = CheckNameFlag_SEIO(*(const char**)(self + 0x78));
    *(u8*)(self + 0xb38) = flag;
    if (flag != 0)
    {
        s64 idx = g_VecSpawnF_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnF_SEIO, 1);
        g_VecSpawnF_SEIO.m_pElements[idx] = self;
    }
    else
    {
        s64 idx = g_VecSpawnE_SEIO.m_nSize;
        CUtlVector_EnsureCount_SEIO(&g_VecSpawnE_SEIO, 1);
        g_VecSpawnE_SEIO.m_pElements[idx] = self;
    }
}

// @decomp va=0x140c73480 symbol=CResourceMgr_FindVariant_0x140c73480 status=cleaned name=sub_140c73480 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CResourceMgr_FindVariant_0x140c73480(void* self, const char* name)
{
    char buf[256];
    V_snprintf_SEIO(buf, sizeof(buf), "scripts/weapons/%s", name);
    void* res = FindNamedResource_SEIO(self, buf);
    if (res == NULL)
    {
        V_snprintf_SEIO(buf, sizeof(buf), "scripts/%s", name);
        res = FindNamedResource_SEIO(self, buf);
    }
    return res;
}

// @decomp va=0x140cb1f30 symbol=CAI_AttachTarget_0x140cb1f30 status=cleaned name=sub_140cb1f30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAI_AttachTarget_0x140cb1f30(u8* self, void* target)
{
    void* cast = __RTDynamicCast_SEIO(target, 0, g_RTTI_Base_SEIO, g_RTTI_DerivedA_SEIO, 0);
    if (cast == NULL)
    {
        DevWarning_8ddb70("Argument is not a valid path node.");
        return;
    }
    *(s32*)(self + 0x666c) = -1;
    NPC_InitSub_SEIO(self, cast);
    *(u8*)(self + 0x66d0) = 1;
    *(u8*)(self + 0x66a8) = 1;
    *(s32*)(self + 0x6728) = 0;
}

// @decomp va=0x140cb1fd0 symbol=CAI_DetachTarget_0x140cb1fd0 status=cleaned name=sub_140cb1fd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAI_DetachTarget_0x140cb1fd0(u8* self, void* target)
{
    void* cast = __RTDynamicCast_SEIO(target, 0, g_RTTI_Base_SEIO, g_RTTI_DerivedA_SEIO, 0);
    if (cast == NULL)
    {
        DevWarning_8ddb70("Argument is not a valid path node.");
        return;
    }
    NPC_PostSub_SEIO(self, cast);
}

// @decomp va=0x140c41510 symbol=CTracePair_TestBoth_0x140c41510 status=cleaned name=sub_140c41510 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTracePair_TestBoth_0x140c41510(u8* self, void* ray, s32 mask)
{
    if (!CheckBoundsPair_SEIO(ray, *(void**)(self + 0x28), *(void**)(self + 0x18), mask, *(s32*)(self + 0x20)))
        return false;
    return CheckBoundsPair_SEIO(ray, *(void**)(self + 0x10), *(void**)(self + 0x18), mask, *(s32*)(self + 0x20));
}

// @decomp va=0x140cce2a0 symbol=CSlotMgr_FindOrCreate_0x140cce2a0 status=cleaned name=sub_140cce2a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CSlotMgr_FindOrCreate_0x140cce2a0(void* self, s32 key, u8 flag)
{
    s32 res = LookupSlot_SEIO(self, key, flag);
    if (res == -1)
    {
        s32 idx = FindSlotIndex_SEIO(self, key);
        if (idx < 0)
            return -1;
        res = CreateSlot_SEIO(self, key, idx, flag, 0);
    }
    return res;
}

// @decomp va=0x140cce310 symbol=CSlotMgr_CreateExplicit_0x140cce310 status=cleaned name=sub_140cce310 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CSlotMgr_CreateExplicit_0x140cce310(void* self, s32 key, u8 flag, s32 extra)
{
    s32 idx = FindSlotIndex_SEIO(self, key);
    if (idx < 0)
        return -1;
    return CreateSlot_SEIO(self, key, idx, flag, extra);
}

// @decomp va=0x140d5fa60 symbol=CServerGameClients_SetPlayerTag_0x140d5fa60 status=cleaned name=sub_140d5fa60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameClients_SetPlayerTag_0x140d5fa60(void* self, s16 edictIdx, const char* tag)
{
    void* ent = (edictIdx == -1) ? NULL : *(void**)(g_pGlobals_SEIO->edictList + (s64)edictIdx * 8 + 0x3c040);
    u8* player = (u8*)__RTDynamicCast_SEIO(ent, 0, g_RTTI_Base_SEIO, g_RTTI_DerivedB_SEIO, 0);
    if (tag != NULL)
        CopyStringMax_SEIO((char*)(player + 0x5960), tag, 0x100);
}

// @decomp va=0x140d0dac0 symbol=CNodePool_ClearAll_0x140d0dac0 status=cleaned name=sub_140d0dac0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNodePool_ClearAll_0x140d0dac0()
{
    CFreeNode_SEIO* cur = g_pActiveListHead_SEIO;
    while (cur != NULL)
    {
        CFreeNode_SEIO* next = cur->nextLink;
        FreeNode_Release_SEIO(cur);
        CFreeNode_SEIO* oldFree = g_pFreeListHead_SEIO_1423A3310;
        --g_nFreeListAllocCount_SEIO_1423A32FC;
        cur->nextFree = oldFree;
        g_pFreeListHead_SEIO_1423A3310 = cur;
        cur = next;
    }
    g_pActiveListHead_SEIO = NULL;
}

// @decomp va=0x140d02be0 symbol=CBaseEntity_DispatchScriptEvent_0x140d02be0 status=cleaned name=sub_140d02be0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseEntity_DispatchScriptEvent_0x140d02be0(u8* self, u8* eventArg)
{
    void* key = LookupScriptKey_SEIO(eventArg + 0x10);
    if (EntHasScript_SEIO(self))
    {
        void* fn = ScriptFindMethod_SEIO(g_pScriptVM_SEIO, key, "var functionref()", *(void**)(self + 0x5f0));
        if (fn != NULL)
            ScriptInvokeMethod_SEIO(self, fn, 0);
    }
}

// @decomp va=0x140e19890 symbol=CSpawnConfig_GetAssetA_0x140e19890 status=cleaned name=sub_140e19890 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CSpawnConfig_GetAssetA_0x140e19890()
{
    const char* name;
    if ((g_nGlobalModeFlags_SEIO_1427AA3C8 & 0x1000) != 0)
    {
        name = "FCVAR_NEVER_AS_STRING";
    }
    else
    {
        const char* cfg = *(const char**)(g_pModeConfig_SEIO_1427AA3D8 + 0x58);
        name = cfg ? cfg : "";
    }
    void* res = FindSpawnAsset_SEIO(name);
    if (res == NULL)
    {
        LogWarn_SEIO("Could not find player class \"%s\" for info_spawnpoint_human hull; change convar info_spawnpoint_human_classname\n", name);
        res = g_pDefaultSpawnObj_SEIO;
    }
    return res;
}

// @decomp va=0x140e19b40 symbol=CSpawnConfig_GetAssetB_0x140e19b40 status=cleaned name=sub_140e19b40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CSpawnConfig_GetAssetB_0x140e19b40()
{
    const char* name;
    if ((g_nGlobalModeFlags_SEIO_1427BA9E8 & 0x1000) != 0)
    {
        name = "FCVAR_NEVER_AS_STRING";
    }
    else
    {
        const char* cfg = *(const char**)(g_pModeConfig_SEIO_1427BA9F8 + 0x58);
        name = cfg ? cfg : "";
    }
    void* res = FindSpawnAsset_SEIO(name);
    if (res == NULL)
    {
        LogWarn_SEIO("Could not find player class \"%s\" for info_spawnpoint_titan hull; change convar info_spawnpoint_titan_classname\n", name);
        res = g_pDefaultSpawnObj_SEIO;
    }
    return res;
}

// @decomp va=0x140d033d0 symbol=CScriptHandleNode_Recycle_0x140d033d0 status=cleaned name=sub_140d033d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE CFreeNode_SEIO* CScriptHandleNode_Recycle_0x140d033d0(u8* self)
{
    if (*(s32*)self == 1 && (*(u32*)(self + 0x28) & 0x8000000) != 0)
    {
        u8* vm = *(u8**)(g_pScriptMgr_SEIO + 8);
        u8* shared = *(u8**)(vm + 0x60);
        SQObject_Release_SEIO(shared + 0x4050, self + 0x28);
    }
    CFreeNode_SEIO* node = (CFreeNode_SEIO*)self;
    CFreeNode_SEIO* oldFree = g_pFreeListHead_SEIO_1423A4410;
    --g_nFreeListAllocCount_SEIO_1423A43FC;
    node->nextFree = oldFree;
    g_pFreeListHead_SEIO_1423A4410 = node;
    return node;
}

// @decomp va=0x140dd9980 symbol=CPlayer_EnsureSession_0x140dd9980 status=cleaned name=sub_140dd9980 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_EnsureSession_0x140dd9980(u8* self)
{
    if (*(void**)(self + 0x78d8) != NULL)
    {
        DevWarning_8ddb70("Player is already recording animation");
        return;
    }
    *(u64*)(self + 0x78e0) = 0;
    PlayerInitSession_SEIO(self);
    if (*(void**)(self + 0x78d8) == NULL)
        DevWarning_8ddb70("Can't record player animations: too many animation recordings loaded\n");
}

// @decomp va=0x140df2a80 symbol=CPlayer_ApplySelfDamage_0x140df2a80 status=cleaned name=sub_140df2a80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_ApplySelfDamage_0x140df2a80(u8* self, void** targetPtr)
{
    u8 dmgInfo[0x80];
    DamageInfo_Init_SEIO(dmgInfo);
    if (self != NULL)
        *(s32*)(dmgInfo + 0x2c) = *(s32*)(self + 8);
    else
        *(s32*)(dmgInfo + 0x2c) = -1;
    ApplyDamageInfo_SEIO(self, *targetPtr, dmgInfo);
}

// @decomp va=0x140d2cd30 symbol=CBaseHelicopter_RegisterComps_0x140d2cd30 status=cleaned name=sub_140d2cd30 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CBaseHelicopter_RegisterComps_0x140d2cd30(u8* self)
{
    RegisterSubComp_SEIO(self, self + 0x6790);
    RegisterSubComp_SEIO(self, self + 0x6878);
    RegisterSubComp_SEIO(self, self + 0x69b0);
    RegisterSubComp_SEIO(self, self + 0x6a00);
    *(u8*)(self + 0x6841) = 1;
    return true;
}

// @decomp va=0x140d04590 symbol=CBaseEntity_SetBBoxSolid_0x140d04590 status=cleaned name=sub_140d04590 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseEntity_SetBBoxSolid_0x140d04590(u8* self, const Vector* mins, const Vector* maxs)
{
    CCollisionProperty_SetSolid_SEIO(self + 0x328, 2);
    CCollisionProperty_SetBounds_SEIO(self + 0x328, mins, maxs);
}

// @decomp va=0x140e48ff0 symbol=CAssetTable_GetValA00_0x140e48ff0 status=cleaned name=sub_140e48ff0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CAssetTable_GetValA00_0x140e48ff0(const char* name)
{
    s32 idx = LookupAssetIndex_SEIO(name);
    if (idx < 0)
    {
        DevWarning_8ddb70("Invalid setting '%s'", name);
        return 0;
    }
    return g_pAssetTable_SEIO[idx].nValA00;
}

// @decomp va=0x140d69620 symbol=CEnvTrigger_Spawn_0x140d69620 status=cleaned name=sub_140d69620 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEnvTrigger_Spawn_0x140d69620(u8* self)
{
    CCollisionProperty_SetSolid_SEIO(self + 0x328, 0);
    CBaseEntity_InitSpawn_SEIO(self, 0, 0);
    CBaseEntity_AddEffects_SEIO(self, 0x20);
    *(u64*)(self + 0x68) = 0;
    *(u32*)(self + 0xb20) = 0;
}

// @decomp va=0x140c47b00 symbol=CAssetTable_LookupKeyValues_0x140c47b00 status=cleaned name=sub_140c47b00 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CAssetTable_LookupKeyValues_0x140c47b00(u8* outVal, const char* assetName, const char* keyName)
{
    *(u32*)(outVal + 0x0c) = 0;
    *(u64*)(outVal + 0x00) = 0;
    s32 idx = LookupAssetIndex_SEIO(assetName);
    if (idx < 0)
    {
        DevWarning_8ddb70("Invalid setting '%s'", assetName);
        return outVal;
    }
    void* kv = g_pAssetTable_SEIO[idx].pKeyValues;
    if (kv == NULL)
    {
        DevWarning_8ddb70("AI setting not loaded for '%s'", assetName);
        return outVal;
    }
    void* sub = KeyValueTree::FindKey(kv, keyName, false);
    if (sub != NULL)
        KeyValues_ParseOut_SEIO(sub, outVal);
    return outVal;
}

// @decomp va=0x140e13c10 symbol=CWorld_ResetSpawnFlags_0x140e13c10 status=cleaned name=sub_140e13c10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CWorld_ResetSpawnFlags_0x140e13c10()
{
    s32 enabled = (*(s32*)(g_pConVarA_SEIO + 0x6c) == 0);
    EntFlag_SetAll_SEIO(NULL, "info_player_teamspawn", 5, enabled);
    EntFlag_SetAll_SEIO(NULL, "info_spawnpoint_*", 5, enabled);
    for (u8* ent = EntFindNextByClass_SEIO(NULL, "info_spawnpoint_*start*", NULL);
         ent != NULL;
         ent = EntFindNextByClass_SEIO(NULL, "info_spawnpoint_*start*", ent))
    {
        u32 f = *(u32*)(ent + 0x5e0);
        if ((f & 1) != 0)
            *(u32*)(ent + 0x5e0) = f & ~1u;
    }
}
