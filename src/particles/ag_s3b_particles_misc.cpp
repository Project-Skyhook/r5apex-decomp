// Small particle, entity, physics, collision, studio, and playlist helpers.
#include "tier0/platform.h"
#include <intrin.h>
#include <cmath>
#include <cstring>

// ---------------------------------------------------------------------------
// Shared structs & layouts
// ---------------------------------------------------------------------------

struct EntHandleEntry
{
    void* ent;
    u32   serial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

struct DirtyFlagTable
{
    u8  pad_00[0x40];
    u16 flags[1];
};

struct GlobalVarsState
{
    u8              pad_00[0x10];
    float           curtime;    // +0x10
    u8              pad_14[0x28];
    s32             gameState;  // +0x3c
    u8              pad_40[0x38];
    DirtyFlagTable* dirty;      // +0x78
};

struct Vec3Pt
{
    float x;
    float y;
    float z;
};

struct SolidDefaults
{
    u32 data[16];
};

struct ConVarIntVal
{
    u8  pad_00[0x6c];
    s32 value;
};

struct PhysCtxWrap
{
    u8  pad_00[0x08];
    u8* base;        // +0x08
    u8* overridePtr; // +0x10
};

struct Entry20
{
    u8  pad_00[0x18];
    s32 val;         // +0x18
    u32 pad_1c;
};

struct IntListOwner
{
    u8       pad_00[0x98];
    Entry20* items;   // +0x98
    u8       pad_a0[0x10];
    s32      count;   // +0xb0
    u8       pad_b4[0x10];
    s32      initial; // +0xc4
};

struct StringEntry8
{
    s32 id;
    s32 pad;
};

struct StudioHdrSmall
{
    u8  pad_00[0xc0];
    s32 countC0;      // +0xc0
    u8  pad_c4[0x2c];
    s32 offF0;        // +0xf0
};

struct StudioBBox
{
    u8  pad00[0x40];
    s32 nameOffset;   // +0x40
    u8  pad44[0x44];
};
static_assert(sizeof(StudioBBox) == 0x88, "StudioBBox size");

struct StudioHitboxSet
{
    s32 sznameindex;  // +0x00
    s32 numhitboxes;  // +0x04
    s32 pad08;        // +0x08
    s32 hitboxindex;  // +0x0c
};
static_assert(sizeof(StudioHitboxSet) == 0x10, "StudioHitboxSet size");

struct OverrideTblSmall
{
    u8  pad_00[0x20];
    s32 count;        // +0x20
};

struct StudioModelSmall
{
    u8                pad_00[0x08];
    StudioHdrSmall*   hdr;         // +0x08
    OverrideTblSmall* overrideTbl; // +0x10
};

struct SaveOpsSmall
{
    u8  pad_00[0x08];
    u32 count;        // +0x08
};

struct SaveRestoreDescSmall
{
    void* saveObj;    // +0x00
    u8    pad_08[0x08];
    void* extra;      // +0x10
};

struct PhysListNode
{
    void*         ptr;  // +0x00
    u8            pad_08[0x10];
    PhysListNode* next; // +0x18
};

struct U16Group
{
    u16 id;
    u8  flag;
    u8  pad;
};
static_assert(sizeof(U16Group) == 4, "U16Group size");

struct U16GroupList
{
    u8        pad_00[0x08];
    U16Group* items; // +0x08
    s32       count; // +0x10
};

struct HighlightEnt
{
    u8  pad_00[0x58];
    s16 dirtyIdx;    // +0x58
    u8  pad_5a[0x1be];
    s32 activeCtx;   // +0x218
};

struct DispatchCtx
{
    void (*fn)(s32, void*, void*, void*); // +0x00
    void* user;                            // +0x08
    void* arg3;                            // +0x10
    u32   arg4;                            // +0x18
    float arg5;                            // +0x1c
    float arg6;                            // +0x20
};

struct EntitySmall
{
    void** vtable;
    u8     pad_08[0x50];
    s16    dirtyIdx;    // +0x58
    u8     pad_5a[0x84];
    s16    modelIdx;    // +0xde
    u8     pad_e0[0xef8];
    u8*    objFD8;      // +0xfd8
};

struct PlayerSmall
{
    u8  pad_00[0x5b40];
    s32 stateIdx;       // +0x5b40
    u8  pad_5b44[0x3c4];
    u8* playerData;     // +0x5f08
    u8  pad_5f10[0x598];
    u32 flags64A8;      // +0x64a8
};

struct EHandle
{
    u32 index;
    void* Get() const;
};

struct HandleArrayEnt
{
    u8      pad00[0x1690];
    EHandle handles[9]; // +0x1690
};

struct BlendTargetEnt
{
    u8    pad00[0x1e54];
    float minVal;       // +0x1e54
    float pad1E58;
    float maxVal;       // +0x1e5c
};

struct BlendOwnerEnt
{
    u8      pad00[0x16cc];
    EHandle hTarget;    // +0x16cc
};

struct ParentStateEnt
{
    u8      pad00[0x310];
    EHandle hParent;    // +0x310
    u8      pad314[0xb24];
    void*   netVtbl;    // +0xe38 (offset -0x7c from stateEB4)
    u8      padE40[0x74];
    s32     stateEB4;   // +0xeb4
};

struct ChildEnt
{
    u8      pad00[0x2f8];
    s32     mode2F8;    // +0x2f8
    s32     idx2FC;     // +0x2fc
    u8      pad300[0x10];
    EHandle hParent;    // +0x310
};

struct MoveTypeEnt
{
    u8      pad00[0x310];
    EHandle hParent;    // +0x310
};

struct ListEnt
{
    void** vtbl;
};

struct ResetEnt
{
    u8    pad00[0x38];
    void* thinkFn;       // +0x38
    u8    pad40[0x18];
    s16   entIdx;        // +0x58
    u8    pad5A[0x2ce];
    u8    coll328[0x168];// +0x328
    u64   field490;      // +0x490
};

struct WeaponDesc
{
    u8  pad00[0x25a];
    u16 nameOff;         // +0x25a
};

struct WeaponObj
{
    u8          pad00[0x15a8];
    WeaponDesc* desc;    // +0x15a8
};

struct PlayerWeaponCheck
{
    void** vtbl;
    u8     pad08[0x5f00];
    u8*    data5F08;     // +0x5f08
};

struct AvoidCrushFilter
{
    void** vtbl;
    u8     pad08[0x08];
    void*  skipA;        // +0x10
    void*  groupA;       // +0x18
    s32    extraA;       // +0x20
    s32    pad24;        // +0x24
    void*  groupB;       // +0x28
    s32    extraB;       // +0x30
    s32    pad34;        // +0x34
    void*  skipB;        // +0x38
};

struct TraceEnt
{
    void** vtbl;
};

// ---------------------------------------------------------------------------
// External symbols
// ---------------------------------------------------------------------------

extern "C" EntHandleEntry  g_EntityList_14241f1a8[];
extern "C" GlobalVarsState* g_pGlobals_14d4ec368;
extern "C" void*           g_pModelInfo_14d4ec360;
extern "C" void*           g_pPlaylistMgr_14d4ec388;
extern "C" void*           g_pPoolAlloc_14d40b538;
extern "C" u8*             g_pStateTable_165e4b850;
extern "C" u32             g_off94_1423880e0;
extern "C" u32             g_PlayerStrOff_142386118;
extern "C" ConVarIntVal*   g_pCvarA_1422e7f48;
extern "C" ConVarIntVal*   g_pCvarB_14236d6b8;
extern "C" u8              g_StringMap_1657895e0[];
extern "C" StringEntry8*   g_StringIds_1657892e8;
extern "C" PhysListNode*   g_pPhysList_14271f1a8;
extern "C" const char      g_EmptyString_141324120[];
extern "C" char            g_ModelName_167215060[];

extern "C" void        Warning_1408ddb70(const char* fmt, ...);
extern "C" void        Entity_InitObjFD8_140b4f170(EntitySmall* ent);
extern "C" s32         StringMap_Find_140c95e10(void* map, const char* name);
extern "C" void*       CreatePoolAlloc_140462930();
extern "C" void*       InitObj1C8_140f7a790(void* obj, void* arg);
extern "C" void        Decoy_PreInit_140cc9710(u8* self);
extern "C" void        SetAbsBounds_140b73330(void* prop, const Vec3Pt* mins, const Vec3Pt* maxs);
extern "C" bool        StudioModel_IsValid_14033d9c0(StudioModelSmall* self);
extern "C" u8*         StudioModel_GetEntry_1401d1f80(StudioModelSmall* self, s32 idx);
extern "C" void        SaveOps_Write_140bd4d30(s32 countArg, void* item, void* extra, void* saveObj, s32 count);
extern "C" bool        Highlight_ValidateCtx_140b5a1e0(HighlightEnt* self, s32 ctxId);
extern "C" void        Highlight_OnCtxChanged_140b5a260(HighlightEnt* self);
extern "C" bool        QueryTest_140f4d2e0(void* a, void* b, void* c, u32 d, float e, float f);
extern "C" float       Entity_GetBlendFrac_140bee700(void* self);
extern "C" const char* Studio_GetEntryName_140b4dcd0(void* hdr, s32 idx);
extern "C" void        Entity_SetMoveTypeInternal_140cfa4a0(void* ent, u32 moveType, s32 moveCollide);
extern "C" void        ThinkCallback_140e0ff80();
extern "C" void        Ent_ClearColl_140b72690(void* coll, s32 val);
extern "C" void        Ent_SetSolid_140b59db0(void* ent, s32 val);
extern "C" void        Ent_SetModel_140d01d90(void* ent, const char* model);
extern "C" void        Ent_SetNextThink_140b5cec0(void* ent, float t, s32 ctx);
extern "C" bool        TraceFilter_Check_140c412d0(void* ent, void* skip, void* group, s32 contentsMask, s32 extra);

inline void* EHandle::Get() const
{
    if (index == 0xffffffffu)
        return nullptr;
    EntHandleEntry* entry = &g_EntityList_14241f1a8[index & 0xffffu];
    if (entry->serial != (index >> 16))
        return nullptr;
    return entry->ent;
}

static FORCEINLINE void MarkNetworkDirty(s16 dirtyIdx)
{
    if (dirtyIdx != -1)
    {
        DirtyFlagTable* tbl = g_pGlobals_14d4ec368->dirty;
        _InterlockedOr16(reinterpret_cast<short*>(&tbl->flags[dirtyIdx]), 0x200);
    }
}

static const SolidDefaults kSolidDefaults = {
    {
        0x00000000u, 0x00000000u, 0x3f800000u, 0x3f800000u,
        0x3dcccccd,  0x3dcccccd,  0x3d4ccccd,  0x00000000u,
        0x414e4108u, 0x00000001u, 0x00000000u, 0x00000000u,
        0x00000000u, 0x3f800000u, 0x00000001u, 0x00000000u
    }
};

// ---------------------------------------------------------------------------
// Exact-matched functions (27, default compiler flags)
// ---------------------------------------------------------------------------

// @decomp va=0x140bf2940 symbol=CPlayer_vfunc94_140BF2940 status=cleaned name=sub_140bf2940 subsys=particles
extern "C" DECOMP_NOINLINE bool CPlayer_vfunc94_140BF2940(PlayerSmall* self)
{
    u32 val = *reinterpret_cast<u32*>(self->playerData + g_off94_1423880e0);
    return val == 1 || val == 3;
}

// @decomp va=0x140bc0090 symbol=IsGameState1Or2_140BC0090 status=cleaned name=sub_140bc0090 subsys=particles
extern "C" DECOMP_NOINLINE bool IsGameState1Or2_140BC0090()
{
    GlobalVarsState* g = g_pGlobals_14d4ec368;
    if (g && (g->gameState == 1 || g->gameState == 2))
        return true;
    return false;
}

// @decomp va=0x140b3d8d0 symbol=CBaseEntity_CheckStateFlag_140B3D8D0 status=cleaned name=sub_140b3d8d0 subsys=particles
extern "C" DECOMP_NOINLINE bool CBaseEntity_CheckStateFlag_140B3D8D0(PlayerSmall* self)
{
    s64 idx = self->stateIdx;
    u8* entry = g_pStateTable_165e4b850 + idx * 0x1e10;
    return entry[0x18e2] != 0 && (self->flags64A8 & 1) == 0;
}

// @decomp va=0x140bd5e30 symbol=CSolidSetDefaults_SetDefaults_140BD5E30 status=cleaned name=sub_140bd5e30 subsys=particles
extern "C" DECOMP_NOINLINE void CSolidSetDefaults_SetDefaults_140BD5E30(void* /*self*/, u8* out)
{
    *reinterpret_cast<SolidDefaults*>(out + 0x618) = kSolidDefaults;
}

// @decomp va=0x140b38ee0 symbol=LookupStringIndex_140B38EE0 status=cleaned name=sub_140b38ee0 subsys=particles
extern "C" DECOMP_NOINLINE s32 LookupStringIndex_140B38EE0(const char* name)
{
    s32 idx = StringMap_Find_140c95e10(g_StringMap_1657895e0, name);
    if (idx >= 0)
    {
        StringEntry8* p = &g_StringIds_1657892e8[idx];
        if (p)
            return p->id;
    }
    return -1;
}

// @decomp va=0x140b49bf0 symbol=CheckFlagAndConVars_140B49BF0 status=cleaned name=sub_140b49bf0 subsys=particles
extern "C" DECOMP_NOINLINE bool CheckFlagAndConVars_140B49BF0(void* /*unused*/, PhysCtxWrap* wrap)
{
    if (!wrap)
        return false;
    u32 val = !wrap->overridePtr
        ? *reinterpret_cast<u32*>(wrap->base + 0x124)
        : *reinterpret_cast<u32*>(wrap->overridePtr + 0xc0);
    if (!val)
        return false;
    if (!g_pCvarA_1422e7f48->value)
        return false;
    return g_pCvarB_14236d6b8->value != 0;
}

// @decomp va=0x140bb6030 symbol=CheckPlaylistExists_140BB6030 status=cleaned name=sub_140bb6030 subsys=particles
extern "C" DECOMP_NOINLINE bool CheckPlaylistExists_140BB6030(const char* name)
{
    typedef bool (*HasPlaylistFn)(void*, const char*);
    void* mgr = g_pPlaylistMgr_14d4ec388;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    bool exists = reinterpret_cast<HasPlaylistFn>(vtbl[0x2d0 / 8])(mgr, name);
    if (!exists)
        Warning_1408ddb70("There is no playlist called '%s'", name);
    return exists;
}

// @decomp va=0x140b5d060 symbol=FindMinNonNegativeInt_140B5D060 status=cleaned name=sub_140b5d060 subsys=particles
extern "C" DECOMP_NOINLINE s32 FindMinNonNegativeInt_140B5D060(IntListOwner* self)
{
    s32 best = -1;
    if (self->initial >= 0)
        best = self->initial;
    s64 count = self->count;
    for (s64 i = 0; i < count; ++i)
    {
        s32 v = self->items[i].val;
        if (v >= 0 && (v < best || best == -1))
            best = v;
    }
    return best;
}

// @decomp va=0x140f7fe60 symbol=AllocAndInit1C8_140F7FE60 status=cleaned name=sub_140f7fe60 subsys=particles
extern "C" DECOMP_NOINLINE void* AllocAndInit1C8_140F7FE60(void* arg)
{
    void* pool = g_pPoolAlloc_14d40b538;
    if (!pool)
    {
        pool = CreatePoolAlloc_140462930();
        g_pPoolAlloc_14d40b538 = pool;
    }
    typedef void* (*AllocFn)(void*, u64);
    void** vtbl = *reinterpret_cast<void***>(pool);
    void* mem = reinterpret_cast<AllocFn>(vtbl[1])(pool, 0x1c8);
    if (mem)
        return InitObj1C8_140f7a790(mem, arg);
    return nullptr;
}

// @decomp va=0x140b38a40 symbol=CBaseEntity_EnsureObjFD8_140B38A40 status=cleaned name=sub_140b38a40 subsys=particles
extern "C" DECOMP_NOINLINE u8* CBaseEntity_EnsureObjFD8_140B38A40(EntitySmall* self)
{
    if (!self->objFD8)
    {
        typedef void* (*GetModelFn)(void*, s32);
        s32 modelIdx = self->modelIdx;
        void* info = g_pModelInfo_14d4ec360;
        if (reinterpret_cast<GetModelFn>((*reinterpret_cast<void***>(info))[1])(info, modelIdx))
            Entity_InitObjFD8_140b4f170(self);
    }
    u8* obj = self->objFD8;
    if (obj && *reinterpret_cast<void**>(obj + 0x08))
        return obj;
    return nullptr;
}

// @decomp va=0x140bdcd00 symbol=CPlayerDecoy_vfunc8_140BDCD00 status=cleaned name=sub_140bdcd00 subsys=particles
extern "C" DECOMP_NOINLINE void CPlayerDecoy_vfunc8_140BDCD00(u8* self)
{
    Decoy_PreInit_140cc9710(self);
    Vec3Pt bounds[2];
    bounds[0].x = 16.0f;
    bounds[0].y = 16.0f;
    bounds[0].z = *reinterpret_cast<float*>(self + 0x1254);
    bounds[1].x = -16.0f;
    bounds[1].y = -16.0f;
    bounds[1].z = 0.0f;
    SetAbsBounds_140b73330(self + 0x328, &bounds[1], &bounds[0]);
}

// @decomp va=0x140b416e0 symbol=StudioModel_GetEntryField0C_140B416E0 status=cleaned name=sub_140b416e0 subsys=particles
extern "C" DECOMP_NOINLINE u32 StudioModel_GetEntryField0C_140B416E0(StudioModelSmall* self, s32 idx)
{
    if (self && StudioModel_IsValid_14033d9c0(self) && idx >= 0)
    {
        s32 count = !self->overrideTbl ? self->hdr->countC0 : self->overrideTbl->count;
        if (idx < count)
        {
            u8* entry = StudioModel_GetEntry_1401d1f80(self, idx);
            return *reinterpret_cast<u32*>(entry + 0x0c);
        }
    }
    return 0;
}

// @decomp va=0x140bd5d30 symbol=CPhysObjSaveRestoreOps_vfunc1_140BD5D30 status=cleaned name=sub_140bd5d30 subsys=particles
extern "C" DECOMP_NOINLINE void CPhysObjSaveRestoreOps_vfunc1_140BD5D30(
    SaveOpsSmall* self, SaveRestoreDescSmall* desc, void* obj)
{
    typedef void* (*GetPhysFn)(void*);
    void* phys = reinterpret_cast<GetPhysFn>((*reinterpret_cast<void***>(obj))[0x160 / 8])(obj);
    if (phys)
    {
        PhysListNode* node = g_pPhysList_14271f1a8;
        while (node && phys != node->ptr)
            node = node->next;
    }
    if (self->count != 0)
        SaveOps_Write_140bd4d30(static_cast<s32>(self->count), phys, desc->extra, desc->saveObj, static_cast<s32>(self->count));
}

// @decomp va=0x140b80380 symbol=Attach_ValidateParams_140B80380 status=cleaned name=sub_140b80380 subsys=particles
extern "C" DECOMP_NOINLINE bool Attach_ValidateParams_140B80380(
    void* ent, u32 attachType, s32 attachIndex)
{
    if (!ent)
    {
        Warning_1408ddb70("Entity is null");
        return false;
    }
    if (attachType <= 0x37u)
    {
        if (attachIndex <= 0 && (attachType == 6 || attachType == 7))
        {
            Warning_1408ddb70(
                "Invalid attachmentIndex '%d' for attachment type '%d'.",
                attachIndex, attachType);
            return false;
        }
        return true;
    }
    Warning_1408ddb70("Invalid attach type '%d'.", attachType);
    return false;
}

// @decomp va=0x140b54810 symbol=Entity_FindHandleSlot_140B54810 status=cleaned name=sub_140b54810 subsys=particles
extern "C" DECOMP_NOINLINE s32 Entity_FindHandleSlot_140B54810(
    HandleArrayEnt* self, void* target)
{
    if (!target)
        return -1;
    for (s32 i = 0; i < 9; ++i)
    {
        void* p = (static_cast<u32>(i) < 9u) ? self->handles[i].Get() : nullptr;
        if (p == target)
            return i;
    }
    return -1;
}

// @decomp va=0x140be0bc0 symbol=Entity_GetLerpedTargetVal_140BE0BC0 status=cleaned name=sub_140be0bc0 subsys=particles
extern "C" DECOMP_NOINLINE float Entity_GetLerpedTargetVal_140BE0BC0(BlendOwnerEnt* self)
{
    auto* t = static_cast<BlendTargetEnt*>(self->hTarget.Get());
    if (!t)
        return 0.0f;
    float frac = Entity_GetBlendFrac_140bee700(self);
    return t->minVal + (t->maxVal - t->minVal) * frac;
}

// @decomp va=0x140b47730 symbol=Entity_EnableParentedState_140B47730 status=cleaned name=sub_140b47730 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_EnableParentedState_140B47730(ParentStateEnt* self)
{
    if (!self->hParent.Get())
    {
        Warning_1408ddb70("Valid only if parented.");
        return;
    }
    s32* pState = &self->stateEB4;
    if (*pState != 1)
    {
        u8* net = reinterpret_cast<u8*>(pState) - 0x7c;
        auto fn = **reinterpret_cast<void (***)(void*, s32*)>(net);
        fn(net, pState);
        *pState = 1;
    }
}

// @decomp va=0x140f4d520 symbol=Query_DispatchIfHit_140F4D520 status=cleaned name=sub_140f4d520 subsys=particles
extern "C" DECOMP_NOINLINE bool Query_DispatchIfHit_140F4D520(
    s32 id, void* a, void* b, DispatchCtx* ctx)
{
    if (QueryTest_140f4d2e0(a, b, ctx->arg3, ctx->arg4, ctx->arg5, ctx->arg6))
        ctx->fn(id, a, b, ctx->user);
    return true;
}

// @decomp va=0x140b5e570 symbol=Entity_GetParentEntryName_140B5E570 status=cleaned name=sub_140b5e570 subsys=particles
extern "C" DECOMP_NOINLINE const char* Entity_GetParentEntryName_140B5E570(ChildEnt* self)
{
    if (self->mode2F8 == 0 && self->idx2FC > 0)
    {
        void* parent = self->hParent.Get();
        if (parent)
        {
            auto vtbl = *reinterpret_cast<void* (***)(void*)>(parent);
            void* hdr = vtbl[0x188 / 8](parent);
            if (hdr)
                return Studio_GetEntryName_140b4dcd0(hdr, self->idx2FC);
        }
    }
    return g_EmptyString_141324120;
}

// @decomp va=0x140b40550 symbol=U16GroupList_Score_140B40550 status=cleaned name=sub_140b40550 subsys=particles
extern "C" DECOMP_NOINLINE s32 U16GroupList_Score_140B40550(
    U16GroupList* self, const u16* targets, s32 targetCount)
{
    s32 score = self->count;
    for (s32 i = 0; i < self->count; ++i)
    {
        U16Group& grp = self->items[i];
        if (grp.flag)
        {
            bool found = false;
            for (s32 j = 0; j < targetCount; ++j)
            {
                if (grp.id == targets[j])
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                continue;
            score -= 1001;
        }
        else
        {
            bool found = false;
            for (s32 j = 0; j < targetCount; ++j)
            {
                if (grp.id == targets[j])
                {
                    found = true;
                    break;
                }
            }
            if (found)
                continue;
            score -= 1001;
        }
    }
    return score;
}

// @decomp va=0x140b5fe50 symbol=Entity_SetMoveType_140B5FE50 status=cleaned name=sub_140b5fe50 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_SetMoveType_140B5FE50(
    MoveTypeEnt* self, u32 moveType)
{
    if (moveType <= 0x10u)
    {
        if (self->hParent.Get())
            Warning_1408ddb70(
                "Can't change movetype of an entity that is parented to another entity.");
        Entity_SetMoveTypeInternal_140cfa4a0(self, moveType, 0);
        return;
    }
    Warning_1408ddb70("type(%d) must be in interval [0, %d)", moveType, 0x11);
}

// @decomp va=0x140b5a5d0 symbol=Highlight_SetActiveCtx_140B5A5D0 status=cleaned name=sub_140b5a5d0 subsys=particles
extern "C" DECOMP_NOINLINE void Highlight_SetActiveCtx_140B5A5D0(HighlightEnt* self, s32 ctxId)
{
    if (static_cast<u32>(ctxId + 1) <= 8u)
    {
        if (Highlight_ValidateCtx_140b5a1e0(self, ctxId) && self->activeCtx != ctxId)
        {
            MarkNetworkDirty(self->dirtyIdx);
            self->activeCtx = ctxId;
            Highlight_OnCtxChanged_140b5a260(self);
        }
        return;
    }
    Warning_1408ddb70("Highlight: context ID should be >= -1 and < %d. Actual value is %d.\n", 8, ctxId);
}

// @decomp va=0x140bd65d0 symbol=Entity_SumChildWeights_140BD65D0 status=cleaned name=sub_140bd65d0 subsys=particles
extern "C" DECOMP_NOINLINE float Entity_SumChildWeights_140BD65D0(ListEnt* self)
{
    ListEnt* items[1024];
    s32 count = reinterpret_cast<s32 (*)(ListEnt*, ListEnt**, s32)>(
        self->vtbl[0x5b8 / 8])(self, items, 1024);
    float sum = 0.0f;
    for (s32 i = 0; i < count; ++i)
        sum += reinterpret_cast<float (*)(ListEnt*)>(
            items[i]->vtbl[0xd0 / 8])(items[i]);
    return sum;
}

// @decomp va=0x140b665c0 symbol=Entity_ResetAndSchedule_140B665C0 status=cleaned name=sub_140b665c0 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_ResetAndSchedule_140B665C0(ResetEnt* self)
{
    self->field490 = 0;
    self->thinkFn = reinterpret_cast<void*>(&ThinkCallback_140e0ff80);
    Ent_ClearColl_140b72690(self->coll328, 0);
    Ent_SetSolid_140b59db0(self, 0x24);
    Ent_SetModel_140d01d90(self, g_ModelName_167215060);
    _InterlockedAnd16(
        reinterpret_cast<short*>(&g_pGlobals_14d4ec368->dirty->flags[self->entIdx]),
        static_cast<short>(0xffef));
    Ent_SetNextThink_140b5cec0(self, g_pGlobals_14d4ec368->curtime + 0.016f, 0);
}

// @decomp va=0x140b52440 symbol=Player_MatchesWeaponName_140B52440 status=cleaned name=sub_140b52440 subsys=particles
extern "C" DECOMP_NOINLINE bool Player_MatchesWeaponName_140B52440(
    PlayerWeaponCheck* self, WeaponObj* weapon)
{
    if (reinterpret_cast<bool (*)(PlayerWeaponCheck*)>(self->vtbl[0x2e8 / 8])(self))
    {
        PlayerWeaponCheck* p = reinterpret_cast<bool (*)(PlayerWeaponCheck*)>(self->vtbl[0x2e8 / 8])(self)
            ? self : nullptr;
        const char* nameA = reinterpret_cast<const char*>(weapon->desc) + weapon->desc->nameOff + 0x6f8;
        const char* nameB = *reinterpret_cast<const char* const*>(p->data5F08 + g_PlayerStrOff_142386118);
        return std::strcmp(nameA, nameB) == 0;
    }
    return true;
}

// @decomp va=0x140bcf9a0 symbol=AvoidCrushTraceFilter_ShouldHit_140BCF9A0 status=cleaned name=sub_140bcf9a0 subsys=particles
extern "C" DECOMP_NOINLINE bool AvoidCrushTraceFilter_ShouldHit_140BCF9A0(
    AvoidCrushFilter* self, TraceEnt* ent, s32 contentsMask)
{
    if (TraceFilter_Check_140c412d0(ent, self->skipA, self->groupA, contentsMask, self->extraA) &&
        !reinterpret_cast<bool (*)(TraceEnt*)>(ent->vtbl[0x230 / 8])(ent) &&
        !reinterpret_cast<bool (*)(TraceEnt*)>(ent->vtbl[0x2e8 / 8])(ent))
    {
        return TraceFilter_Check_140c412d0(ent, self->skipB, self->groupB, contentsMask, self->extraB);
    }
    return false;
}

// @decomp va=0x140b41b90 symbol=Studio_FindHitboxByName_140B41B90 status=cleaned name=sub_140b41b90 subsys=particles
extern "C" DECOMP_NOINLINE s32 Studio_FindHitboxByName_140B41B90(
    StudioModelSmall* wrap, s32 setIdx, const char* name)
{
    u8* hdr = reinterpret_cast<u8*>(wrap->hdr);
    s32 setOffset = *reinterpret_cast<const s32*>(hdr + 0xf0);
    auto* set = reinterpret_cast<const StudioHitboxSet*>(hdr + setOffset) + setIdx;
    for (s32 i = 0; i < set->numhitboxes; ++i)
    {
        auto* box = reinterpret_cast<const StudioBBox*>(
            reinterpret_cast<const u8*>(set) + set->hitboxindex) + i;
        const char* boxName = reinterpret_cast<const char*>(box) + box->nameOffset;
        if (std::strcmp(boxName, name) == 0)
            return i;
    }
    return -1;
}
