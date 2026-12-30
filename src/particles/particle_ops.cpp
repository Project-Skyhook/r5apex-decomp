// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include <cmath>

// --- Merged from particle_ops.cpp ---
namespace ag_u0 {
// Particles/spatial query: Acquire spatial lock for thread slot index.

extern "C" u8 g_spatialDepths_142364ae8[];
extern "C" u8 g_spatialLock_142364ae0;
extern "C" void (*g_pfnAcquireSpatial_141296840)(void* lock);

// @decomp va=0x140b718a0 symbol=SpatialLock_Acquire_140B718A0 status=cleaned name=sub_140b718a0 subsys=particles
extern "C" DECOMP_NOINLINE void SpatialLock_Acquire_140B718A0(u32 slotIdx)
{
    if (g_spatialDepths_142364ae8[slotIdx] == 0)
        g_pfnAcquireSpatial_141296840(&g_spatialLock_142364ae0);
    g_spatialDepths_142364ae8[slotIdx] += 2;
}
} // namespace ag_u0

// --- Merged from particle_ops_10.cpp ---
namespace ag_u1 {
// Entity script helpers: push valid entity handles from fixed-size handle arrays into a Squirrel array.

struct EntInfoSlot
{
    void* m_pEntity;
    u32 m_nSerialNumber;
    u32 m_nPad;
    u8 m_rest[0x20];
};
static_assert(sizeof(EntInfoSlot) == 0x30, "EntInfoSlot size");

extern "C" EntInfoSlot g_EntList_14241F1A8[];

struct SQRefObj
{
    virtual void v0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount;
};

struct SQObject
{
    u32 m_Type;
    u32 m_Pad;
    union
    {
        u64 m_Raw;
        SQRefObj* m_pRef;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct HSQUIRRELVM_Impl
{
    u8 pad_00[0x78];
    u32 m_nTop;
    u8 pad_7c[0x0c];
    SQObject* m_pStack;
};

extern "C" void sq_newarray_141062040(HSQUIRRELVM_Impl* vm, s32 initialCapacity);
extern "C" s32 sq_arrayappend_1410621F0(HSQUIRRELVM_Impl* vm, s32 idx);
extern "C" SQObject* Entity_GetScriptInstance_140B5EB70(void* ent);

static FORCEINLINE void SQAddRef(SQObject& obj)
{
    if (obj.m_Type & 0x08000000u)
        ++obj.m_pRef->m_nRefCount;
}

static FORCEINLINE void SQRelease(SQObject& obj)
{
    if (obj.m_Type & 0x08000000u)
    {
        SQRefObj* ref = obj.m_pRef;
        if (--ref->m_nRefCount == 0)
            ref->Release();
    }
}

static FORCEINLINE SQObject& SQAssign(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000u)
    {
        SQRefObj* oldRef = dst.m_pRef;
        dst = src;
        if (--oldRef->m_nRefCount == 0)
            oldRef->Release();
    }
    else
    {
        dst = src;
    }
    return dst;
}

static FORCEINLINE void* ResolveEntityHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    EntInfoSlot* slot = &g_EntList_14241F1A8[static_cast<u16>(handle)];
    if (slot->m_nSerialNumber != (handle >> 16))
        return nullptr;
    return slot->m_pEntity;
}

template <s32 Count>
static FORCEINLINE s32 PushEntityHandleArray(HSQUIRRELVM_Impl* vm, const u32* handles)
{
    sq_newarray_141062040(vm, 0);
    for (s32 i = 0; i < Count; ++i)
    {
        if (static_cast<u32>(i) >= static_cast<u32>(Count))
            continue;
        void* ent = ResolveEntityHandle(handles[i]);
        if (!ent)
            continue;
        SQObject* scriptObj = Entity_GetScriptInstance_140B5EB70(ent);
        if (!scriptObj)
            continue;
        SQObject copy = *scriptObj;
        SQAddRef(copy);
        u32 top = vm->m_nTop;
        vm->m_nTop = top + 1;
        SQObject& slot = vm->m_pStack[top];
        SQAssign(slot, copy);
        SQRelease(copy);
        sq_arrayappend_1410621F0(vm, -2);
    }
    return 1;
}

// @decomp va=0x140b541e0 symbol=Entity_PushHandleArray9_140B541E0 status=cleaned name=Entity_PushHandleArray9 subsys=particles
extern "C" DECOMP_NOINLINE s32 Entity_PushHandleArray9_140B541E0(u8* self, HSQUIRRELVM_Impl* vm)
{
    return PushEntityHandleArray<9>(vm, reinterpret_cast<const u32*>(self + 0x1690));
}

// @decomp va=0x140b543a0 symbol=Entity_PushHandleArray6_140B543A0 status=cleaned name=Entity_PushHandleArray6 subsys=particles
extern "C" DECOMP_NOINLINE s32 Entity_PushHandleArray6_140B543A0(u8* self, HSQUIRRELVM_Impl* vm)
{
    return PushEntityHandleArray<6>(vm, reinterpret_cast<const u32*>(self + 0x16b4));
}
} // namespace ag_u1

// --- Merged from particle_ops_11.cpp ---
namespace ag_u2 {
// CBaseAnimating skin name lookup helper.

struct ModelInfoVTable
{
    void* pad_00;
    void* (*GetModel)(void*, s32);
};

struct IModelInfo
{
    ModelInfoVTable* vtbl;
};

extern "C" IModelInfo* g_ModelInfo_14D4EC360;
extern "C" void Warning_1408DDB70(const char* fmt, ...);

struct StudioHdrData
{
    u8 pad_00[0xe0];
    s32 m_nNumSkinRef;      // +0xe0
    s32 m_nNumSkinFamilies; // +0xe4
    s32 m_nSkinIndex;       // +0xe8
};

struct CStudioHdrWrap
{
    u8 pad_00[0x08];
    StudioHdrData* m_pStudioHdr;
};

struct AnimatingEnt
{
    u8 pad_00[0xde];
    s16 m_nModelIndex;      // +0xde
    u8 pad_e0[0xfd8 - 0xe0];
    CStudioHdrWrap* m_pStudioHdr; // +0xfd8
};

extern "C" void BaseAnimating_LockStudioHdr_140B4F170(AnimatingEnt* self);

// @decomp va=0x140b51b70 symbol=BaseAnimating_GetSkinName_140B51B70 status=cleaned name=CBaseAnimating::GetSkinName subsys=particles
extern "C" DECOMP_NOINLINE const char* BaseAnimating_GetSkinName_140B51B70(AnimatingEnt* self, s32 skinIdx)
{
    if (!self->m_pStudioHdr)
    {
        s32 modelIdx = self->m_nModelIndex;
        if (g_ModelInfo_14D4EC360->vtbl->GetModel(g_ModelInfo_14D4EC360, modelIdx))
            BaseAnimating_LockStudioHdr_140B4F170(self);
    }
    CStudioHdrWrap* hdr = self->m_pStudioHdr;
    if (!hdr || !hdr->m_pStudioHdr)
    {
        Warning_1408DDB70("Invalid skin index %i (total 0)\n", skinIdx);
        return "";
    }
    StudioHdrData* data = hdr->m_pStudioHdr;
    if (skinIdx < 0 || skinIdx > data->m_nNumSkinFamilies)
    {
        Warning_1408DDB70("Invalid skin index %i (total %i)\n", skinIdx, data->m_nNumSkinFamilies);
        return "";
    }
    if (skinIdx == 0)
        return "";
    u8* skinBase = reinterpret_cast<u8*>(data) + data->m_nSkinIndex;
    size_t tableBytes = static_cast<size_t>(data->m_nNumSkinRef) * static_cast<size_t>(data->m_nNumSkinFamilies) * 2;
    size_t aligned = (reinterpret_cast<size_t>(skinBase) + tableBytes + 3) & ~static_cast<size_t>(3);
    s32* nameOffsets = reinterpret_cast<s32*>(aligned);
    return reinterpret_cast<const char*>(data) + nameOffsets[skinIdx - 1];
}
} // namespace ag_u2

// --- Merged from particle_ops_12.cpp ---
namespace ag_u3 {
// Split a colon-delimited "key:value" string into two SSO strings.

struct SimpleStr
{
    u8 data[0x20];
};
static_assert(sizeof(SimpleStr) == 0x20, "SimpleStr size");

extern "C" char g_KeyBuf_16A3038F0[256];
extern "C" void SimpleStr_Assign_1401E1300(SimpleStr* dst, const char* src, u64 len);

// @decomp va=0x140b278f0 symbol=SplitColonKV_140B278F0 status=cleaned name=SplitColonKV subsys=particles
extern "C" DECOMP_NOINLINE bool SplitColonKV_140B278F0(void*, const char* input, SimpleStr* outPair)
{
    const char* colon = strstr(input, ":");
    if (!colon)
    {
        if (!*input)
            return false;
        SimpleStr_Assign_1401E1300(&outPair[0], input, strlen(input));
        return true;
    }

    ptrdiff_t keyLen = colon - input;
    if (keyLen > 255)
        return false;
    strncpy(g_KeyBuf_16A3038F0, input, keyLen);
    g_KeyBuf_16A3038F0[keyLen] = '\0';
    SimpleStr_Assign_1401E1300(&outPair[0], g_KeyBuf_16A3038F0, strlen(g_KeyBuf_16A3038F0));
    const char* val = colon + 1;
    SimpleStr_Assign_1401E1300(&outPair[1], val, strlen(val));
    return true;
}
} // namespace ag_u3

// --- Merged from particle_ops_13.cpp ---
namespace ag_u4 {
// CUtlRBTree::Insert instantiations used by CPhysSaveRestoreBlockHandler.

struct RBLinks
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
};

template <typename ValT>
struct RBNode
{
    RBLinks m_Links;
    u64 m_Key;
    ValT m_Value;
};
static_assert(sizeof(RBNode<s32>) == 0x18, "RBNode<s32> size");
static_assert(sizeof(RBNode<u64>) == 0x18, "RBNode<u64> size");

template <typename ValT>
struct RBTree
{
    bool (*m_LessFunc)(const void* a, const void* b);
    RBNode<ValT>* m_Elements;
    u8 pad_10[0x10];
    u16 m_Root;
    u16 m_NumElements;
};

extern "C" u16 RBTree_NewNode_1401B5280(void* tree);
extern "C" RBLinks* RBTree_Links3_140C8EC40(void* tree, u16 idx);
extern "C" void RBTree_InsertRebalance3_140C902E0(void* tree, u16 idx);
extern "C" RBLinks* RBTree_Links2_140C8EFA0(void* tree, u16 idx);
extern "C" void RBTree_InsertRebalance2_140C908F0(void* tree, u16 idx);

struct SaveEntry32
{
    u64 key;
    s32 val;
};

struct SaveEntry64
{
    u64 key;
    u64 val;
};

template <typename ValT, typename EntryT,
          RBLinks* (*LinksFn)(void*, u16),
          void (*RebalanceFn)(void*, u16)>
static FORCEINLINE void RBInsert(RBTree<ValT>* tree, u64 key, ValT val)
{
    EntryT entry;
    entry.key = key;
    entry.val = val;

    u16 cur = tree->m_Root;
    u16 parent = 0xffffu;
    bool leftChild = false;
    while (cur != 0xffffu)
    {
        parent = cur;
        leftChild = tree->m_LessFunc(&entry, &tree->m_Elements[cur].m_Key);
        RBLinks* lnk = LinksFn(tree, cur);
        if (leftChild)
        {
            cur = lnk->m_Left;
            leftChild = true;
        }
        else
        {
            cur = lnk->m_Right;
            leftChild = false;
        }
    }

    u16 newIdx = RBTree_NewNode_1401B5280(tree);
    RBNode<ValT>* node = &tree->m_Elements[newIdx];
    node->m_Links.m_Parent = parent;
    node->m_Links.m_Left = 0xffffu;
    node->m_Links.m_Right = 0xffffu;
    node->m_Links.m_Tag = 0;

    if (parent != 0xffffu)
    {
        if (leftChild)
            tree->m_Elements[parent].m_Links.m_Left = newIdx;
        else
            tree->m_Elements[parent].m_Links.m_Right = newIdx;
    }
    else
    {
        tree->m_Root = newIdx;
    }

    RebalanceFn(tree, newIdx);
    ++tree->m_NumElements;
    RBNode<ValT>* dst = &tree->m_Elements[newIdx];
    dst->m_Key = entry.key;
    dst->m_Value = entry.val;
}

// @decomp va=0x140bd5210 symbol=CPhysSaveRestoreBlockHandler_Insert3_140BD5210 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void CPhysSaveRestoreBlockHandler_Insert3_140BD5210(u8* self, u64 key, s32 val)
{
    RBInsert<s32, SaveEntry32, RBTree_Links3_140C8EC40, RBTree_InsertRebalance3_140C902E0>(
        reinterpret_cast<RBTree<s32>*>(self + 0x70), key, val);
}

// @decomp va=0x140bd5330 symbol=CPhysSaveRestoreBlockHandler_Insert2_140BD5330 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CPhysSaveRestoreBlockHandler_Insert2_140BD5330(u8* self, u64 key, u64 val)
{
    RBInsert<u64, SaveEntry64, RBTree_Links2_140C8EFA0, RBTree_InsertRebalance2_140C908F0>(
        reinterpret_cast<RBTree<u64>*>(self + 0xa0), key, val);
}
} // namespace ag_u4

// --- Merged from particle_ops_14.cpp ---
namespace ag_u5 {
// Small particle, entity, physics, collision, studio, and playlist helpers.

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
} // namespace ag_u5

// --- Merged from particle_ops_15.cpp ---
namespace ag_u6 {
// Wave 3 (< 400 B) particles subsystem helpers compiled with default flags (/fp:fast).


struct Vec3
{
    float x;
    float y;
    float z;
};

struct Matrix3x4
{
    float m[3][4];
};

struct DirtyFlagTable
{
    u8  pad_00[0x40];
    u16 flags[1];
};

struct GlobalVars
{
    u8              pad_00[0x78];
    DirtyFlagTable* dirty; // +0x78
};

struct SQObject
{
    u32 type;
    u32 pad04;
    u64 value;
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct ScriptDamageInfo
{
    u8  pad_00[0x34];
    u16 sourceId; // +0x34
    u8  pad_36[0x3e];
    u32 flags;    // +0x74
};

struct ScriptDamageWrap
{
    ScriptDamageInfo* mutableInfo; // +0x00
    ScriptDamageInfo* info;        // +0x08
};

struct DamageSourceEntry
{
    u8    pad_00[0x06];
    char  name[0x692];
    float scale; // +0x698
};

struct PhysFrame
{
    u8        pad_00[0x60];
    Matrix3x4 rot; // +0x60
};

struct PhysJoint
{
    u8         pad_00[0x40];
    PhysFrame* frameA; // +0x40
    u8         pad_48[0x10];
    PhysFrame* frameB; // +0x58
    u8         pad_60[0x60];
    Vec3       localA; // +0xc0
    u32        pad_cc;
    Vec3       localB; // +0xd0
    u32        pad_dc;
    u8         pad_e0[0x10];
    Vec3       axisX;  // +0xf0
    u32        pad_fc;
    Vec3       axisY;  // +0x100
};

struct StudioHdrWrap
{
    u8  pad_00[0x08];
    u8* hdr; // +0x08
};

extern "C" GlobalVars* g_pGlobals_14d4ec368;
extern "C" void*       g_DamageSources_142391238;
extern "C" u8          g_ScriptDamageInfoType_142348d70[];
extern "C" u8          g_RngObj_14241d000[];
extern "C" void*       g_pModelInfo_14d4ec360;
extern "C" Vec3        g_VecZero_167215060;
extern "C" Vec3        g_AngZero_167215070;

extern "C" void*             sq_getinstance_141056980(void* vm, SQObject* obj, void* typeTag);
extern "C" u16               DamageSource_InvalidId_140c73030();
extern "C" void              Warning_1408ddb70(const char* fmt, ...);
extern "C" float             Atan2Vec_1402fe780(const __m128* v);
extern "C" void              Coll_GetMatrix_140B37FC0(void* coll, const Vec3* local, Vec3* out);
extern "C" bool              SQDbgServer_BlockingSend_140b25200(void* self, const char* buf, s32 len);
extern "C" void*             CopyMem_14119e100(void* dst, const void* src, size_t n);
extern "C" void              CBaseAnimating__LockStudioHdr(void* self);
extern "C" const char*       Entity_GetDebugName_140b61e30(void* ent);
extern "C" void              Entity_SetParent_140ce6680(void* ent, void* parent, s32 flags, s32 bone);
extern "C" void              Entity_SetLocalOrigin_140d02110(void* ent, const Vec3* pos);
extern "C" void              Entity_SetLocalAngles_140d02300(void* ent, const Vec3* ang);

static FORCEINLINE ScriptDamageWrap* GetDamageInfo(SQObject* obj)
{
    if (obj)
        return static_cast<ScriptDamageWrap*>(sq_getinstance_141056980(obj, obj, g_ScriptDamageInfoType_142348d70));
    return nullptr;
}

static FORCEINLINE bool IsFlagSet(u32 flags, u32 mask)
{
    return (flags & mask) != 0;
}

static FORCEINLINE void MarkEntityDirty(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        DirtyFlagTable* dt = g_pGlobals_14d4ec368->dirty;
        _InterlockedOr16(reinterpret_cast<short*>(&dt->flags[idx]), 0x200);
    }
}

// @decomp va=0x140bb2fa0 symbol=ScriptDamageInfo_GetSourceScale_140BB2FA0 status=cleaned name=sub_140bb2fa0 subsys=particles
extern "C" DECOMP_NOINLINE float ScriptDamageInfo_GetSourceScale_140BB2FA0(SQObject* obj)
{
    ScriptDamageWrap* wrap = GetDamageInfo(obj);
    if (!wrap)
    {
        Warning_1408ddb70("first parameter is not a ScriptDamageInfo object");
        return 0.0f;
    }
    ScriptDamageInfo* info = wrap->info;
    if (info)
    {
        u16 id = info->sourceId;
        if (id != DamageSource_InvalidId_140c73030())
        {
            auto* tbl = reinterpret_cast<u8*>(g_DamageSources_142391238);
            auto* entry = *reinterpret_cast<DamageSourceEntry**>(tbl + static_cast<u32>(id) * 0x18 + 0x10);
            if (entry)
                return entry->scale;
        }
    }
    return 1.0f;
}

// @decomp va=0x140b8ade0 symbol=CGameMovement_SetMoveTarget_140B8ADE0 status=cleaned name=CGameMovement::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE void CGameMovement_SetMoveTarget_140B8ADE0(u8* self, u8* ent)
{
    if (!IsFlagSet(*reinterpret_cast<u32*>(ent + 0x234), 1u << 7))
        *reinterpret_cast<u8**>(self + 0x08) = ent;
}

// @decomp va=0x140f74a90 symbol=PhysJoint_GetAngle_140F74A90 status=cleaned name=sub_140f74a90 subsys=particles
extern "C" DECOMP_NOINLINE float PhysJoint_GetAngle_140F74A90(PhysJoint* self)
{
    PhysFrame* fb = self->frameB;
    float x = self->localB.x, y = self->localB.y, z = self->localB.z;
    float bx = x * fb->rot.m[0][0] + y * fb->rot.m[0][1] + z * fb->rot.m[0][2];
    float by = x * fb->rot.m[1][0] + y * fb->rot.m[1][1] + z * fb->rot.m[1][2];
    float bz = x * fb->rot.m[2][0] + y * fb->rot.m[2][1] + z * fb->rot.m[2][2];

    PhysFrame* fa = self->frameA;
    float lx = bx * fa->rot.m[0][0] + by * fa->rot.m[1][0] + bz * fa->rot.m[2][0];
    float ly = bx * fa->rot.m[0][1] + by * fa->rot.m[1][1] + bz * fa->rot.m[2][1];
    float lz = bx * fa->rot.m[0][2] + by * fa->rot.m[1][2] + bz * fa->rot.m[2][2];

    float d1 = lx * self->axisX.x + ly * self->axisX.y + lz * self->axisX.z;
    float d2 = lx * self->axisY.x + ly * self->axisY.y + lz * self->axisY.z;
    __m128 v = _mm_shuffle_ps(_mm_set_ss(d2), _mm_set_ss(d1), 0);
    return Atan2Vec_1402fe780(&v) * -6.28318548f;
}

// @decomp va=0x140b73890 symbol=Coll_RandomPointInBox_140B73890 status=cleaned name=sub_140b73890 subsys=particles
extern "C" DECOMP_NOINLINE void Coll_RandomPointInBox_140B73890(u8* coll, const Vec3* lo, const Vec3* hi, Vec3* out)
{
    using RandFn = float (*)(void*, float, float);
    void** rngVtbl = *reinterpret_cast<void***>(g_RngObj_14241d000);
    float rx = reinterpret_cast<RandFn>(rngVtbl[2])(g_RngObj_14241d000, lo->x, hi->x);
    rngVtbl = *reinterpret_cast<void***>(g_RngObj_14241d000);
    float ry = reinterpret_cast<RandFn>(rngVtbl[2])(g_RngObj_14241d000, lo->y, hi->y);
    rngVtbl = *reinterpret_cast<void***>(g_RngObj_14241d000);
    float rz = reinterpret_cast<RandFn>(rngVtbl[2])(g_RngObj_14241d000, lo->z, hi->z);
    Vec3* mins = reinterpret_cast<Vec3*>(coll + 0x10);
    Vec3* maxs = reinterpret_cast<Vec3*>(coll + 0x1c);
    Vec3 local;
    local.x = mins->x + (maxs->x - mins->x) * rx;
    local.y = mins->y + (maxs->y - mins->y) * ry;
    local.z = mins->z + (maxs->z - mins->z) * rz;
    reinterpret_cast<void (*)(void*, const Vec3*, Vec3*)>(Coll_GetMatrix_140B37FC0)(coll, &local, out);
}

// @decomp va=0x140b25130 symbol=SQDbgServer_SendString_140B25130 status=cleaned name=sub_140b25130 subsys=particles
extern "C" DECOMP_NOINLINE bool SQDbgServer_SendString_140B25130(u8* self, const char* str)
{
    s32 len = static_cast<s32>(std::strlen(str));
    u32 cur = *reinterpret_cast<u32*>(self + 0x1314);
    if (cur + static_cast<u32>(len) > 0x400u)
    {
        if (cur != 0)
        {
            if (SQDbgServer_BlockingSend_140b25200(self, reinterpret_cast<const char*>(self + 0xf14), static_cast<s32>(cur)))
            {
                cur = 0;
                *reinterpret_cast<u32*>(self + 0x1314) = 0;
            }
            else
                return false;
        }
        if (cur + static_cast<u32>(len) > 0x400u)
            return SQDbgServer_BlockingSend_140b25200(self, str, len);
    }
    CopyMem_14119e100(self + 0xf14 + cur, str, len);
    *reinterpret_cast<u32*>(self + 0x1314) += len;
    return true;
}

// @decomp va=0x140b4f2e0 symbol=CBaseAnimating_GetBodygroupCount_140B4F2E0 status=cleaned name=sub_140b4f2e0 subsys=particles
extern "C" DECOMP_NOINLINE s32 CBaseAnimating_GetBodygroupCount_140B4F2E0(u8* self, s32 group)
{
    if (!*reinterpret_cast<StudioHdrWrap**>(self + 0xfd8))
    {
        using GetFn = void* (*)(void*, s32);
        s32 modelIdx = *reinterpret_cast<s16*>(self + 0xde);
        if (reinterpret_cast<GetFn>((*reinterpret_cast<void***>(g_pModelInfo_14d4ec360))[1])(g_pModelInfo_14d4ec360, modelIdx))
            CBaseAnimating__LockStudioHdr(self);
    }
    StudioHdrWrap* wrap = *reinterpret_cast<StudioHdrWrap**>(self + 0xfd8);
    if (!wrap || !wrap->hdr)
        wrap = nullptr;
    if (group < 0 || group >= *reinterpret_cast<s32*>(wrap->hdr + 0xec))
    {
        Warning_1408ddb70("Body group index must be in [0, %i)", *reinterpret_cast<s32*>(wrap->hdr + 0xec));
        return -1;
    }
    s32 off = *reinterpret_cast<s32*>(wrap->hdr + 0xf0);
    return *reinterpret_cast<s32*>(wrap->hdr + off + static_cast<s64>(group) * 0x10 + 4);
}

// @decomp va=0x140bfe2e0 symbol=Player_FollowSkydiver_140BFE2E0 status=cleaned name=sub_140bfe2e0 subsys=particles
extern "C" DECOMP_NOINLINE void Player_FollowSkydiver_140BFE2E0(u8* self, u8* target)
{
    if (*reinterpret_cast<s32*>(self + 0x7b60) == 0)
    {
        Warning_1408ddb70("Player (%s) not currently skydiving", Entity_GetDebugName_140b61e30(self));
        return;
    }
    if (!target)
    {
        Warning_1408ddb70("No entity given to follow");
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(target);
    if (!reinterpret_cast<bool (*)(u8*)>(vtbl[0x2e8 / 8])(target))
    {
        Warning_1408ddb70("Given entity to follow is not a player (%s)", Entity_GetDebugName_140b61e30(target));
        return;
    }
    s32 bone = 0;
    if (*reinterpret_cast<s32*>(self + 0x2f8) == 0)
        bone = *reinterpret_cast<s32*>(self + 0x2fc);
    Entity_SetParent_140ce6680(self, target, 0, bone);
    Entity_SetLocalOrigin_140d02110(self, &g_VecZero_167215060);
    Entity_SetLocalAngles_140d02300(self, &g_AngZero_167215070);
    MarkEntityDirty(self);
    self[0x7ba0] = 1;
}
} // namespace ag_u6

// --- Merged from particle_ops_16.cpp ---
namespace ag_u7 {
// Source Engine particle/entity and script-binding helpers (default /fp:fast).

struct ConVarInt
{
    u8  pad_00[0x6c];
    s32 value;
};

struct SQObj16
{
    u32 type;
    u32 pad04;
    u64 val;
};
static_assert(sizeof(SQObj16) == 0x10, "SQObj16 size");

struct SQVMMin
{
    u8       pad_00[0x78];
    u32      top;   // +0x78
    u8       pad_7c[0x0c];
    SQObj16* stack; // +0x88
};

extern "C" ConVarInt* g_PlaylistWarnCvar_14236eb08;
extern "C" void*      g_pPlaylistMgr_14d4ec388;

extern "C" float ParseFloat_1411b2850(const char* str, const char** endPtr);
extern "C" void  Warning_1408ddb70(const char* fmt, ...);
extern "C" void  SQ_Helper_140b1dfa0(SQVMMin* vm, s32 val);

// Look up a playlist key as a float, warning when the value fails to parse cleanly.
// @decomp va=0x140bb5d70 symbol=GetPlaylistVarFloat_140BB5D70 status=cleaned name=sub_140bb5d70 subsys=particles
extern "C" DECOMP_NOINLINE float GetPlaylistVarFloat_140BB5D70(const char* section, const char* varName, float defaultVal)
{
    using GetFn = const char* (*)(void*, const char*, const char*);
    void* mgr = g_pPlaylistMgr_14d4ec388;
    const char* str = reinterpret_cast<GetFn>((*reinterpret_cast<void***>(mgr))[0x278 / 8])(mgr, section, varName);
    if (str)
    {
        const char* endPtr;
        float result = ParseFloat_1411b2850(str, &endPtr);
        if (!g_PlaylistWarnCvar_14236eb08->value || *endPtr == '\0')
            return result;
        Warning_1408ddb70(
            "%s( %s, %f ) - Playlist value is not a float - Received (%s)",
            "GetPlaylistVarFloat",
            varName,
            static_cast<double>(defaultVal),
            str);
    }
    return defaultVal;
}

// Validate the hit entity pointer and tail-dispatch impact effect handling through the vtable.
// @decomp va=0x140b5cc70 symbol=Ent_DispatchImpactEffects_140B5CC70 status=cleaned name=sub_140b5cc70 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_DispatchImpactEffects_140B5CC70(
    void* self, void* hitEnt, void* a, void* b, u64 c, u16 d, u32 e, u32 f, u32 g, u32 h, s32 i)
{
    if (!hitEnt)
    {
        Warning_1408ddb70("DispatchImpactEffects: No hit entity given");
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void (*)(void*, void*, void*, void*, u64, u16, u32, u32, u32, u32, s64)>(vtbl[0x2d8 / 8])(
        self, hitEnt, a, b, c, d, e, f, g, h, i);
}

#pragma warning(push)
#pragma warning(disable: 4700)
// Read a numeric argument from the top of the Squirrel VM stack and tail-call the integer helper.
// @decomp va=0x140b1e3c0 symbol=SQVM_DispatchInt_140B1E3C0 status=cleaned name=sub_140b1e3c0 subsys=particles
extern "C" DECOMP_NOINLINE void SQVM_DispatchInt_140B1E3C0(SQVMMin* vm)
{
    SQObj16* obj = &vm->stack[vm->top - 1];
    s32 v;
    if (obj->type & 0x4000000)
    {
        if (obj->type == 0x5000004)
            v = static_cast<s32>(*reinterpret_cast<const float*>(&obj->val));
        else
            v = static_cast<s32>(obj->val);
    }
    SQ_Helper_140b1dfa0(vm, v);
}
#pragma warning(pop)
} // namespace ag_u7

// --- Merged from particle_ops_17.cpp ---
namespace ag_u8 {
// Source Engine particles/script expression tree evaluator (default /fp:fast).


struct ExprNode
{
    s32 op;
    u32 pad_04;
    union
    {
        struct
        {
            s32 lhs;
            s32 rhs;
        };
        u8* ptr;
    };
};
static_assert(sizeof(ExprNode) == 0x10, "ExprNode size");

struct ExprGroupData
{
    u8  count;
    u8  pad_01[3];
    s16 childOffsets[1];
};

// Recursively evaluate a script expression node tree.
// @decomp va=0x140b2d1f0 symbol=ExprNode_Eval_140B2D1F0 status=cleaned name=sub_140b2d1f0 subsys=particles
extern "C" DECOMP_NOINLINE bool ExprNode_Eval_140B2D1F0(const ExprNode* node)
{
    for (;;)
    {
        switch (node->op)
        {
        case 0:
            return false;
        case 1:
        case 6:
            node += node->rhs;
            continue;
        case 3:
        case 4:
            node += node->lhs;
            continue;
        case 7:
            return ExprNode_Eval_140B2D1F0(node + node->lhs) || ExprNode_Eval_140B2D1F0(node + node->rhs);
        case 2:
            return *reinterpret_cast<const bool*>(node->ptr + 0x98);
        case 5:
        {
            if (ExprNode_Eval_140B2D1F0(node + reinterpret_cast<const ExprGroupData*>(node->ptr)->childOffsets[0]))
                return true;
            for (s32 i = 0; i < reinterpret_cast<const ExprGroupData*>(node->ptr)->count; ++i)
            {
                if (ExprNode_Eval_140B2D1F0(node + reinterpret_cast<const ExprGroupData*>(node->ptr)->childOffsets[i + 1]))
                    return true;
            }
            return false;
        }
        default:
            return false;
        }
    }
}
} // namespace ag_u8

// --- Merged from particle_ops_18.cpp ---
namespace ag_u9 {
// Source Engine particles, entity handle, Squirrel VM, and player helpers (default /fp:fast).


extern "C" short _InterlockedOr16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedOr16)
extern "C" short _InterlockedAnd16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedAnd16)

struct EntityEntry
{
    u8* ent;
    u32 serial;
    u32 pad_0c;
    u8  pad_10[0x20];
};
static_assert(sizeof(EntityEntry) == 0x30, "EntityEntry size");

struct EHandle
{
    u32 index;
    u8* Get() const;
};

struct DirtyFlagTable
{
    u8  pad_00[0x40];
    s16 flags[1];
};

struct GlobalsBase
{
    u8              pad_00[0x10];
    s32             tickCount; // +0x10
    u8              pad_14[0x28];
    s32             gameMode;  // +0x3c
    u8              pad_40[0x38];
    DirtyFlagTable* dirty;     // +0x78
};

struct RefObj
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct SQVal
{
    u32 type;
    u32 pad_04;
    union
    {
        RefObj*     ref;
        const char* strObj;
        u64         u64Val;
        s32         intVal;
    };

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQShared
{
    u8    pad_00[0x4250];
    void* activeVM;    // +0x4250
    void* keyCtx;      // +0x4258
    u8    pad_4260[0x128];
    void  (__fastcall* printFn)(void* vm, const char* fmt, const char* text); // +0x4388
};

struct SQVM
{
    u8        pad_00[0x08];
    SQVM*     rootVM;       // +0x08
    u8        pad_10[0x44];
    s32       stackBaseIdx; // +0x54
    SQVal*    stackBase;    // +0x58
    SQShared* shared;       // +0x60
    u8        pad_68[0x10];
    u32       top;          // +0x78
    u8        pad_7c[0x0c];
    SQVal*    stack;        // +0x88
};

struct SQArray
{
    u8     pad_00[0x48];
    SQVal* data; // +0x48
    s32    size; // +0x50
    FORCEINLINE SQVal& operator[](u32 i) { return data[i]; }
};

struct SQTable
{
    u8 pad_00[0x00];
};

struct DataTable
{
    s32          count; // +0x00
    u32          pad_04;
    const char** names; // +0x08 (stride 0x10)
};

struct DataTableEntry
{
    const char* name; // +0x00
    u64         pad;  // +0x08
};
static_assert(sizeof(DataTableEntry) == 0x10, "DataTableEntry size");

struct DataTableHashEntry
{
    u64        key;   // +0x00
    u64        pad08; // +0x08
    DataTable* table; // +0x10
    u64        pad18; // +0x18
};
static_assert(sizeof(DataTableHashEntry) == 0x20, "DataTableHashEntry size");

struct DataTableHash
{
    u8                 pad_00[0x1000];
    DataTableHashEntry entries[0x40000];
};

struct StudioHdrWrap
{
    u8    pad_00[0x08];
    void* hdr;   // +0x08
    void* extra; // +0x10
};

struct EntEffects
{
    u8  pad_00[0x58];
    s16 edict;   // +0x58
    u8  pad_5a[0x6e];
    u32 effects; // +0xc8
};

extern "C" EntityEntry    g_EntityList_14241f1a8[];
extern "C" GlobalsBase*   g_pGlobals_14d4ec368;
extern "C" void*          g_pConVar_14d4ec388;
extern "C" SQVM*          g_pServerVM_14d4ea680;
extern "C" SQVM*          g_pClientVM_14d4d9700;
extern "C" u32            g_MainThreadId_1641e443c;
extern "C" s32            g_VMThreadSlot_14d4ee8b8[];
extern "C" u64            g_CachedDTKey_1694fe658;
extern "C" DataTable*     g_CachedDTVal_1694fe668;
extern "C" DataTableHash  g_DTHash_16723fb30;
extern "C" u32 (__stdcall *__imp_GetCurrentThreadId_141296978)(void);

extern "C" void Error_1408ddb70(const char* fmt, ...);
extern "C" bool CheckWeapon_140b51f80(u8* wepArray, u8* ent);
extern "C" u8*  Player_GetActiveWeapon_140b54880(u8* player);
extern "C" StudioHdrWrap* Entity_LockStudioHdr_140b38a40(u8* self);
extern "C" s32  Studio_GetActivity_140b41c30(StudioHdrWrap* hdr, s32 seq, s32 flag);
extern "C" u8*  Studio_GetSeqDesc_1401d1f80(StudioHdrWrap* hdr, s32 seq);
extern "C" void Entity_FlagChanged_140d649b0(u8* self);
extern "C" const char* Entity_GetDebugName_140b61e30(u8* self);
extern "C" void SQ_ToString_141063980(SQVM* vm, s32 idx);
extern "C" void SQVM_PrintObjVal_14109aed0(SQVM* vm, SQVal* src, SQVal* dst);
extern "C" void SQVM_RaiseError_1410833a0(SQVM* vm, const char* fmt, ...);
extern "C" s32  SQ_ThrowError_1410651e0(SQVM* vm, const char* msg);
extern "C" void SQ_PushItem_140b1d320(SQVM* vm, SQVal* val);
extern "C" void SQ_ArrayShrink_140b1d8c0(SQArray* arr);
extern "C" void SQ_SetKey_140b294a0(void* ctx, const char* k, const char* v);
extern "C" bool SQ_TableGet_140b373c0(void* tbl, SQVal* key, SQVal* out);
extern "C" void SQ_TableRemove_140b36b60(void* tbl, SQVal* key);
extern "C" void Script_SetNetVar_140c18a70(u8* self, const char* name, s32 a, s32 b, void* val);
extern "C" void StdString_Assign_1401e1300(void* dst, const char* src, u64 len);
extern "C" void* SQ_Realloc_14108d990(void* ptr, u32 oldBytes, u32 newBytes, u32 type);
extern "C" u8*  SQ_TrackObj_140b34650(void* tbl, SQVal* val, void* out1, void* out2, u8 flag);
extern "C" void SQ_PostCall_1410617d0(SQVM* vm);
extern "C" s32  V_stricmp_140466d30(const char* a, const char* b);
extern "C" SQVal g_GlobalSQVal_142348b20;

inline u8* EHandle::Get() const
{
    if (index != 0xFFFFFFFFu)
    {
        EntityEntry* entry = &g_EntityList_14241f1a8[index & 0xFFFFu];
        if (entry->serial == (index >> 16))
            return entry->ent;
    }
    return nullptr;
}

static FORCEINLINE void MarkNetworkDirty(s16 dirtyIdx)
{
    if (dirtyIdx != -1)
    {
        DirtyFlagTable* tbl = g_pGlobals_14d4ec368->dirty;
        _InterlockedOr16(&tbl->flags[dirtyIdx], 0x200);
    }
}

static FORCEINLINE void ReleaseSQVal(SQVal* v)
{
    if ((v->type & 0x8000000u) && (v->ref->refs += -1) == 0)
        v->ref->Release();
}

static FORCEINLINE void WrongArgType(SQVM* vm, SQVal* arg, const char* expected)
{
    SQVal tmp;
    tmp.type = 0x1000001u;
    tmp.pad_04 = 0;
    tmp.ref = nullptr;
    SQVM_PrintObjVal_14109aed0(vm, arg, &tmp);
    SQVM_RaiseError_1410833a0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x8000000u) != 0 && --tmp.ref->refs == 0)
        tmp.ref->Release();
}

static FORCEINLINE bool GetStringArg(SQVM* vm, s32 idx, const char** out)
{
    SQVal* arg = &vm->stackBase[idx];
    if (arg->type != 0x8000010u)
    {
        WrongArgType(vm, arg, "string");
        return false;
    }
    *out = arg->Text();
    return true;
}

static FORCEINLINE void AssignSQVal(SQVal* dst, const SQVal& src)
{
    if (src.type & 0x8000000u)
        ++src.ref->refs;
    if (dst->type & 0x8000000u)
    {
        RefObj* old = dst->ref;
        *dst = src;
        old->refs += -1;
        if (old->refs == 0)
            old->Release();
    }
    else
    {
        *dst = src;
    }
}

static FORCEINLINE void PushSQObj(SQVM* vm, const SQVal& val)
{
    if (val.type & 0x8000000u)
        ++val.ref->refs;
    SQVal* dst = &vm->stack[vm->top++];
    AssignSQVal(dst, val);
    if ((val.type & 0x8000000u) != 0 && --val.ref->refs == 0)
        val.ref->Release();
}

static FORCEINLINE SQVM* GetActiveThreadVM()
{
    u32 tid = __imp_GetCurrentThreadId_141296978();
    u32 isClient = (tid != g_MainThreadId_1641e443c) ? 1u : 0u;
    s32 slot = g_VMThreadSlot_14d4ee8b8[isClient];
    if (slot)
    {
        SQVM** base = reinterpret_cast<SQVM**>(g_VMThreadSlot_14d4ee8b8);
        SQVM* vm = base[(static_cast<u64>(isClient) << 9) + slot];
        if (vm)
            return static_cast<SQVM*>(vm->rootVM->shared->activeVM);
    }
    SQVM* fallback = g_pServerVM_14d4ea680;
    if (!isClient)
        fallback = g_pClientVM_14d4d9700;
    return static_cast<SQVM*>(fallback->rootVM->shared->activeVM);
}

static FORCEINLINE void* GetWeaponOrViewEntity(u8* self)
{
    u8* ent = reinterpret_cast<EHandle*>(self + 0x16cc)->Get();
    if (ent)
        return ent;
    return Player_GetActiveWeapon_140b54880(self);
}

static FORCEINLINE bool HasWeaponFlag(u8* wep)
{
    s32 idx = *reinterpret_cast<s32*>(wep + 0x1324);
    if (idx >= 0)
    {
        u8* data = *reinterpret_cast<u8**>(wep + 0x15a8);
        if (data[(static_cast<s64>(idx) << 8) + 0x578a4])
            return true;
    }
    return *reinterpret_cast<u16*>(wep + 0x2776) != 0;
}

// Return whether three-weapon mode is enabled for the current game mode.
// @decomp va=0x140bf2720 symbol=Player_ThreeWeaponsEnabled_140BF2720 status=cleaned name=sub_140bf2720 subsys=particles
extern "C" DECOMP_NOINLINE bool Player_ThreeWeaponsEnabled_140BF2720()
{
    if (g_pGlobals_14d4ec368->gameMode == 3)
        return false;
    void* cv = g_pConVar_14d4ec388;
    using GetKeyFn = const char* (*)(void*, const char*);
    const char* val = (*reinterpret_cast<GetKeyFn**>(cv))[0x2e0 / 8](cv, "enable_three_weapons");
    if (val && val[0] != '1')
        return false;
    return true;
}

// Return weapon entity at +0x16dc if validated by CheckWeapon_140b51f80.
// @decomp va=0x140b52e60 symbol=Entity_GetValidatedWeapon_140B52E60 status=cleaned name=sub_140b52e60 subsys=particles
extern "C" DECOMP_NOINLINE u8* Entity_GetValidatedWeapon_140B52E60(u8* self)
{
    u8* ent = reinterpret_cast<EHandle*>(self + 0x16dc)->Get();
    if (!CheckWeapon_140b51f80(self + 0x1688, ent))
        return nullptr;
    return ent;
}

// Return indexed weapon entity at +0x16dc if validated by CheckWeapon_140b51f80.
// @decomp va=0x140bf2550 symbol=Player_GetValidatedWeaponAt_140BF2550 status=cleaned name=sub_140bf2550 subsys=particles
extern "C" DECOMP_NOINLINE u8* Player_GetValidatedWeaponAt_140BF2550(u8* self, s32 idx)
{
    u8* ent = reinterpret_cast<EHandle*>(self + 0x16dc)[idx].Get();
    if (!CheckWeapon_140b51f80(self + 0x1688, ent))
        return nullptr;
    return ent;
}

// Print script argument 2 via VM print callback.
// @decomp va=0x140b1e400 symbol=SQ_PrintArg_140B1E400 status=cleaned name=sub_140b1e400 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_PrintArg_140B1E400(SQVM* vm)
{
    SQ_ToString_141063980(vm, 2);
    SQVal* topVal = &vm->stack[vm->top - 1];
    const char* text;
    if (topVal->type != 0x8000010u)
    {
        WrongArgType(vm, topVal, "string");
    }
    else
    {
        text = topVal->Text();
    }
    auto printFn = vm->shared->printFn;
    if (printFn)
        printFn(vm, "%s", text);
    return 0;
}

// Set a string key-value pair on VM context object (+0x4258).
// @decomp va=0x140b245c0 symbol=SQ_SetContextKeyValue_140B245C0 status=cleaned name=sub_140b245c0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_SetContextKeyValue_140B245C0(SQVM* vm)
{
    void* ctx = vm->shared->keyCtx;
    const char* key = "";
    const char* val = "";
    GetStringArg(vm, 1, &key);
    GetStringArg(vm, 2, &val);
    SQ_SetKey_140b294a0(ctx, key, val);
    return 0;
}

struct StdStrBuf
{
    union
    {
        char  buf[16];
        char* ptr;
    };
    u64 size; // +0x10
    u64 cap;  // +0x18

    FORCEINLINE const char* CStr() const
    {
        return (cap < 16) ? buf : ptr;
    }

    FORCEINLINE void InitEmpty()
    {
        size = 0;
        cap = 15;
        buf[0] = '\0';
    }

    FORCEINLINE void CopyFrom(const StdStrBuf& other)
    {
        if (this != &other)
            StdString_Assign_1401e1300(this, other.CStr(), other.size);
    }
};
static_assert(sizeof(StdStrBuf) == 0x20, "StdStrBuf size");

struct StrEntryA
{
    s32       id;      // +0x00
    u32       pad04;   // +0x04
    StdStrBuf str;     // +0x08
    s32       f28;     // +0x28
    u32       pad2c;   // +0x2c
    u8        b30[16]; // +0x30
    s32       f40;     // +0x40
    u32       pad44;   // +0x44
    u8        b48[16]; // +0x48
};

struct StrEntryB
{
    s32       a;  // +0x00
    s32       b;  // +0x04
    StdStrBuf s1; // +0x08
    StdStrBuf s2; // +0x28
};

extern "C" void SQ_ArrayResize_140b241f0(void* arrVec, s32 newSize, const SQVal* fillVal);

static FORCEINLINE bool SQValsEqual(const SQVal& a, const SQVal& b)
{
    return a.ref == b.ref && a.type == b.type && a.pad_04 == b.pad_04;
}

// Copy-construct StrEntryA containing a std::string and fixed payload.
// @decomp va=0x140b243c0 symbol=StrEntryA_CopyCtor_140B243C0 status=cleaned name=sub_140b243c0 subsys=particles
extern "C" DECOMP_NOINLINE StrEntryA* StrEntryA_CopyCtor_140B243C0(StrEntryA* dst, const StrEntryA* src)
{
    dst->str.InitEmpty();
    dst->id = src->id;
    dst->str.CopyFrom(src->str);
    dst->f28 = src->f28;
    std::memcpy(dst->b48, src->b48, 16);
    std::memcpy(dst->b30, src->b30, 16);
    dst->f40 = src->f40;
    return dst;
}

// Copy-construct StrEntryB containing two std::string fields.
// @decomp va=0x140b24320 symbol=StrEntryB_CopyCtor_140B24320 status=cleaned name=sub_140b24320 subsys=particles
extern "C" DECOMP_NOINLINE StrEntryB* StrEntryB_CopyCtor_140B24320(StrEntryB* dst, const StrEntryB* src)
{
    dst->s1.InitEmpty();
    dst->s2.InitEmpty();
    dst->a = src->a;
    dst->b = src->b;
    dst->s1.CopyFrom(src->s1);
    dst->s2.CopyFrom(src->s2);
    return dst;
}

// Remove the first matching element from a Squirrel array by swapping with the end.
// @decomp va=0x140b20200 symbol=SQ_ArrayRemoveValue_140B20200 status=cleaned name=sub_140b20200 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_ArrayRemoveValue_140B20200(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    SQArray* arr = reinterpret_cast<SQArray*>(base[0].ref);
    s32 size = arr->size;
    for (s32 i = 0; i < size; )
    {
        if (SQValsEqual((*arr)[i], base[1]))
        {
            --size;
            AssignSQVal(&(*arr)[i], (*arr)[size]);
        }
        else
        {
            ++i;
        }
    }
    SQVal nullVal;
    nullVal.type = 0x1000001u;
    nullVal.pad_04 = 0;
    nullVal.u64Val = 0;
    SQ_ArrayResize_140b241f0(reinterpret_cast<u8*>(arr) + 0x40, size, &nullVal);
    return 0;
}
} // namespace ag_u9

// --- Merged from particle_ops_19.cpp ---
namespace ag_u10 {
// Source Engine CBaseAnimating studio bodygroup helpers.


struct StudioModel
{
    u8  pad_00[0x40];
    s32 m_nNameOffset;
    u8  pad_44[0x44];
};
static_assert(sizeof(StudioModel) == 0x88, "StudioModel size");

struct BodyPart
{
    u8  pad_00[0x0c];
    s32 m_nModelIndex;
};
static_assert(sizeof(BodyPart) == 0x10, "BodyPart size");

struct StudioHdrData
{
    u8  pad_00[0xec];
    s32 m_nNumBodyParts;
    s32 m_nBodyPartIndex;
};

struct CStudioHdrWrap
{
    u8             pad_00[0x08];
    StudioHdrData* m_pStudioHdr;
};

struct AnimatingEnt
{
    u8              pad_00[0xde];
    s16             m_nModelIndex;
    u8              pad_e0[0xef8];
    CStudioHdrWrap* m_pStudioHdr;
};

extern "C" {
extern void* g_pModelInfo_14d4ec360;

void __cdecl    Warning_1408ddb70(const char* fmt, ...);
void __fastcall CBaseAnimating_LockStudioHdr(AnimatingEnt* self);
bool __fastcall CStudioHdr_IsValidBodygroupModel_1407CA9F0(CStudioHdrWrap* hdr, s32 group, s32 idx);
}

// @decomp va=0x140b4fa10 symbol=BaseAnimating_GetBodygroupModelNameByIdx_140B4FA10 status=cleaned name=CBaseAnimating::GetBodygroupModelNameByIdx subsys=particles
extern "C" DECOMP_NOINLINE const char* BaseAnimating_GetBodygroupModelNameByIdx_140B4FA10(
    AnimatingEnt* self, s32 group, s32 modelIdx)
{
    if (!self->m_pStudioHdr)
    {
        s32 mi = self->m_nModelIndex;
        void* mdl = reinterpret_cast<void*(*)(void*, s32)>(
            (*reinterpret_cast<void***>(g_pModelInfo_14d4ec360))[1])(g_pModelInfo_14d4ec360, mi);
        if (mdl)
            CBaseAnimating_LockStudioHdr(self);
    }
    CStudioHdrWrap* hdr = self->m_pStudioHdr;
    if (!hdr || !hdr->m_pStudioHdr)
        hdr = nullptr;
    if (group < 0 || group >= hdr->m_pStudioHdr->m_nNumBodyParts)
    {
        Warning_1408ddb70("Body group index must be in [0, %i)", hdr->m_pStudioHdr->m_nNumBodyParts);
        return "";
    }
    if (!CStudioHdr_IsValidBodygroupModel_1407CA9F0(hdr, group, modelIdx))
        return "";
    StudioHdrData* data = hdr->m_pStudioHdr;
    u8* raw = reinterpret_cast<u8*>(data);
    s64 modelOff = static_cast<s64>(modelIdx) * 0x88;
    BodyPart* part = reinterpret_cast<BodyPart*>(raw + data->m_nBodyPartIndex) + group;
    StudioModel* model = reinterpret_cast<StudioModel*>(reinterpret_cast<u8*>(part) + part->m_nModelIndex + modelOff);
    return reinterpret_cast<const char*>(model) + model->m_nNameOffset;
}
} // namespace ag_u10

// --- Merged from particle_ops_2.cpp ---
namespace ag_u11 {
// Source Engine Squirrel/script binding helpers.

struct RefObj
{
    void** vtbl;
    u32    refs;
    void   Release() { reinterpret_cast<void(__fastcall*)(RefObj*)>(vtbl[1])(this); }
};

struct SQVal
{
    u32 type;
    u32 pad_04;
    RefObj* ref;
    const char* Text() const { return reinterpret_cast<const char*>(ref) + 0x40; }
};

struct SQVM
{
    u8     pad_00[0x58];
    SQVal* stackBase;
    u8     pad_60[0x18];
    u32    top;
    u8     pad_7c[0x0c];
    SQVal* stack;
};

extern "C" {
void __fastcall SQVM_PrintObjVal_14109aed0(SQVM* vm, const SQVal* obj, SQVal* out);
void __cdecl SQVM_RaiseError_1410833a0(SQVM* vm, const char* fmt, ...);
}

static FORCEINLINE void AssignSQVal(SQVal* dst, const SQVal& src)
{
    if (src.type & 0x8000000u)
        ++src.ref->refs;
    if (dst->type & 0x8000000u)
    {
        RefObj* old = dst->ref;
        *dst = src;
        old->refs += -1;
        if (old->refs == 0)
            old->Release();
    }
    else
    {
        *dst = src;
    }
}

// Push class object of an instance argument onto the Squirrel stack.
// @decomp va=0x140b24020 symbol=SQ_InstanceGetClass_nm4 status=cleaned name=sub_140b24020 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_InstanceGetClass_nm4(SQVM* vm)
{
    SQVal* arg = vm->stackBase;
    SQVal tmp;
    SQVal cls;
    if (arg->type != 0xa008000u)
    {
        tmp.type = 0x1000001u;
        tmp.pad_04 = 0;
        tmp.ref = nullptr;
        SQVM_PrintObjVal_14109aed0(vm, arg, &tmp);
        SQVM_RaiseError_1410833a0(vm, "wrong argument type, expected '%s' got '%.50s'", "instance", tmp.Text());
        if ((tmp.type & 0x8000000u) != 0 && --tmp.ref->refs == 0)
            tmp.ref->Release();
        return -1;
    }
    cls.type = 0x8004000u;
    cls.pad_04 = 0;
    cls.ref = *reinterpret_cast<RefObj**>(reinterpret_cast<u8*>(arg->ref) + 0x48);
    ++cls.ref->refs;
    u32 t = vm->top;
    vm->top = t + 1;
    AssignSQVal(&vm->stack[t], cls);
    if ((cls.type & 0x8000000u) != 0 && --cls.ref->refs == 0)
        cls.ref->Release();
    return 1;
}
} // namespace ag_u11

// --- Merged from particle_ops_20.cpp ---
namespace ag_u12 {
// Source Engine particle operator initialization helpers.


struct Vec3
{
    float x;
    float y;
    float z;
};

extern "C" {
extern float g_MinAxisLen_163fea524;
}

static FORCEINLINE void NormalizeAxis_Exact(Vec3* v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;
    float l = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(s)));
    float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(l), _mm_set_ss(g_MinAxisLen_163fea524)));
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

// @decomp va=0x140addda0 symbol=C_OP_MovementRotateParticleAroundAxis_vfunc_1 status=cleaned name=C_OP_MovementRotateParticleAroundAxis::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_MovementRotateParticleAroundAxis_vfunc_1(u8* self)
{
    NormalizeAxis_Exact(reinterpret_cast<Vec3*>(self + 0x70));
}

// @decomp va=0x140add990 symbol=C_OP_SetControlPointRotation_vfunc_1 status=cleaned name=C_OP_SetControlPointRotation::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_SetControlPointRotation_vfunc_1(u8* self)
{
    NormalizeAxis_Exact(reinterpret_cast<Vec3*>(self + 0x70));
    s32 cp = *reinterpret_cast<s32*>(self + 0x80);
    *reinterpret_cast<s32*>(self + 0x80) = (cp < 0) ? 0 : cp;
}
} // namespace ag_u12

// --- Merged from particle_ops_21.cpp ---
namespace ag_u13 {
// Source Engine CEntityFactory creation helpers.


struct IMemAlloc
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" {
extern IMemAlloc* g_pMemAlloc_14d40b538;
extern void*      g_Vtbl_1414db6e8[];

IMemAlloc* __fastcall CreateGlobalMemAlloc_140462930();
u8*        __fastcall sub_140b69700(u8* p);
bool       __fastcall shared_vfunc_ce4cd0(u8* p, void* name);
void       __fastcall sub_140cc5120(u8* p);
}

// @decomp va=0x140bc1ee0 symbol=CEntityFactory_Create_140BC1EE0 status=cleaned name=CEntityFactory::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* CEntityFactory_Create_140BC1EE0(void*, void* name)
{
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
    u8* raw = static_cast<u8*>(g_pMemAlloc_14d40b538->Allocate(0x15d0));
    std::memset(raw, 0, 0x15d0);
    u8* ent = raw ? sub_140b69700(raw) : nullptr;
    if (!shared_vfunc_ce4cd0(ent, name))
    {
        if (ent)
        {
            *reinterpret_cast<void***>(ent) = g_Vtbl_1414db6e8;
            sub_140cc5120(ent);
            if (!g_pMemAlloc_14d40b538)
                g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14d40b538->Free(ent);
            return nullptr;
        }
    }
    if (!ent)
    {
        _ReadWriteBarrier();
        return nullptr;
    }
    return ent + 0x40;
}
} // namespace ag_u13

// --- Merged from particle_ops_22.cpp ---
namespace ag_u14 {
// Source Engine entity network variable getters.


struct EntHandleEntry
{
    void* ent;
    u32   serial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

extern "C" {
extern EntHandleEntry g_EntityList_14241f1a8[];

void* __fastcall sub_1407bee60(void* ent);
s32   __fastcall sub_140c18a70(const char* name, void* table, s32 kind, s32 flag, void* out);
void  __fastcall sub_140c18ea0(void* target, const char* name, s32 idx, s32* out);
}

static FORCEINLINE void* ResolveHdl(u32 h)
{
    void* r = nullptr;
    if (h != 0xFFFFFFFFu)
    {
        u32 idx = static_cast<u16>(h);
        if (g_EntityList_14241f1a8[idx].serial == (h >> 16))
            r = g_EntityList_14241f1a8[idx].ent;
    }
    return r;
}

// @decomp va=0x140b3fea0 symbol=Ent_GetNetVarInt status=cleaned name=sub_140b3fea0 subsys=particles
extern "C" DECOMP_NOINLINE s32 Ent_GetNetVarInt(u8* self, const char* name)
{
    void* tbl = sub_1407bee60(self);
    s32 idx = sub_140c18a70(name, tbl, 3, -1, nullptr);
    if (idx < 0)
        return 0;
    s32 out = 0;
    void* ent = ResolveHdl(*reinterpret_cast<u32*>(self + 0xb10));
    sub_140c18ea0(ent, name, idx, &out);
    return out;
}
} // namespace ag_u14

// --- Merged from particle_ops_23.cpp ---
namespace ag_u15 {
// Source Engine entity owner notification and dirty-flag helpers.


struct EntHandleEntry
{
    void* ent;
    u32   serial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

struct EntBase
{
    void** vtable;
    u8     pad_08[0x398];
    u32    ownerHdl3A0;
};

struct DirtyFlagTable
{
    u8  pad_00[0x40];
    s16 flags[1];
};

struct GlobalsBase
{
    u8              pad_00[0x78];
    DirtyFlagTable* dirty;
};

extern "C" {
extern EntHandleEntry g_EntityList_14241f1a8[];
extern GlobalsBase*   g_pGlobals_14d4ec368;

void __fastcall Ent_OnOwnerValid_140bf49e0(EntBase* owner);
}

// @decomp va=0x140b447c0 symbol=Ent_NotifyOwnerIfValid_140B447C0 status=cleaned name=sub_140b447c0 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_NotifyOwnerIfValid_140B447C0(EntBase* self)
{
    if (!reinterpret_cast<bool(*)(EntBase*)>(self->vtable[0x1b8 / 8])(self))
        return;
    u32 h = self->ownerHdl3A0;
    EntBase* owner = nullptr;
    if (h != 0xFFFFFFFFu)
    {
        EntHandleEntry* e = &g_EntityList_14241f1a8[static_cast<u16>(h)];
        if (e->serial == (h >> 16))
            owner = reinterpret_cast<EntBase*>(e->ent);
    }
    if (!owner)
        return;
    if (!reinterpret_cast<bool(*)(EntBase*)>(owner->vtable[0x2e8 / 8])(owner))
        return;
    Ent_OnOwnerValid_140bf49e0(owner);
}

namespace
{
struct ContextEntity
{
    byte pad[0x58];
    s16 index;
    byte gap[0x17fc - 0x5a];
    s32 action;
};

extern "C" const char* g_ContextActions_14131AF90[];
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140b562c0 symbol=ClearFastball_140B562C0 status=cleaned name=ContextAction_ClearFastball subsys=particles
extern "C" DECOMP_NOINLINE void ClearFastball_140B562C0(ContextEntity* self)
{
    int type = self->action;
    if (type != 10)
    {
        Warning_1408DDB70("ContextAction_ClearFastball: Not currently in a fastball context action: %s\n",
                             g_ContextActions_14131AF90[type], self);
        return;
    }
    s16 index = self->index;
    if (index != -1)
        _InterlockedOr16(&g_pGlobals_14d4ec368->dirty->flags[index], 0x200);
    self->action = 0;
}
} // namespace ag_u15

// --- Merged from particle_ops_24.cpp ---
namespace ag_u16 {
// Source Engine particle, collision, and viewmodel exact helpers.

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
};

struct EntHandleEntry
{
    void* entity;
    u32   serial;
    u32   pad_0c;
    u8    pad_10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

struct BaseEnt
{
    u8  pad_00[0x58];
    s16 edictIdx58;
    u8  pad_5a[0xaca];
    s32 activeSlotB24;
    u8  pad_b28[0x08];
    u32 handlesB30[1];
};

struct GlobalVars
{
    u8    pad_00[0x10];
    float curtime;
    u8    pad_14[0x1c];
    float altTime30;
};

struct RefObj
{
    void*   vtable;
    u32     refCount;
    u8      pad_0c[0x34];
    RefObj* parent;
};

struct RefVtbl
{
    void* pad_00;
    void(__fastcall* Destroy)(RefObj* self);
};
} // namespace

extern "C" {
extern EntHandleEntry g_EntList_14241f1a8[];
extern GlobalVars*    g_pGlobals_14d4ec368;
extern u8             g_UseAltTime_169582eec;

void __fastcall CCollisionProperty__SetCollisionBounds(void* prop, const Vec3& mins, const Vec3& maxs);
void __fastcall sub_140b72690(void* prop, s32 solidType);
}

static FORCEINLINE BaseEnt* ResolveEntHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntHandleEntry* e = &g_EntList_14241f1a8[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return static_cast<BaseEnt*>(e->entity);
}

static FORCEINLINE s32 ClampControlPoint(s32 point)
{
    if (point <= 63)
    {
        if (point < 0)
        {
            _ReadWriteBarrier();
            return 0;
        }
        return point;
    }
    return 63;
}

static FORCEINLINE float ClampFloatExact(float x, float lo, float hi)
{
    float a = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(x), _mm_set_ss(lo)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(hi)));
}

// @decomp va=0x140b6ccd0 symbol=sub_140b6ccd0 status=cleaned name=sub_140b6ccd0 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140b6ccd0(BaseEnt* self)
{
    BaseEnt* ent = ResolveEntHandle(self->handlesB30[self->activeSlotB24]);
    return ent ? (ent->edictIdx58 != -1 ? static_cast<s32>(ent->edictIdx58) : 0) : 0;
}

struct Hitbox
{
    int bone;
    int group;
};

// @decomp va=0x140b4d210 symbol=Filter_140B4D210 status=cleaned name=FilterHitboxGroup subsys=particles
extern "C" DECOMP_NOINLINE bool Filter_140B4D210(const Hitbox* hitbox)
{
    switch (hitbox->group)
    {
    case 4: case 5: case 6: case 7: case 8:
        return false;
    default:
        return true;
    }
}

// @decomp va=0x140b4d220 symbol=sub_140b4d220 status=cleaned name=sub_140b4d220 subsys=particles
extern "C" DECOMP_NOINLINE float sub_140b4d220(u8* self)
{
    if (g_UseAltTime_169582eec)
        return g_pGlobals_14d4ec368->altTime30;
    float dt = g_pGlobals_14d4ec368->curtime - *reinterpret_cast<float*>(self + 0x80);
    return ClampFloatExact(dt, 0.0f, 0.2f);
}

// @decomp va=0x140acbee0 symbol=C_OP_AttractToControlPoint_vfunc_1 status=cleaned name=C_OP_AttractToControlPoint::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_AttractToControlPoint_vfunc_1(u8* self)
{
    *reinterpret_cast<float*>(self + 0x74) = ClampFloatExact(*reinterpret_cast<float*>(self + 0x74), 0.0f, 4.0f);
}

// @decomp va=0x140ad57e0 symbol=shared_vfunc_ad57e0 status=cleaned name=shared_vfunc_ad57e0 subsys=particles
extern "C" DECOMP_NOINLINE void shared_vfunc_ad57e0(u8* self)
{
    *reinterpret_cast<s32*>(self + 0x70) = ClampControlPoint(*reinterpret_cast<s32*>(self + 0x70));
}

// @decomp va=0x140b69990 symbol=CBaseViewModel_vfunc_23 status=cleaned name=CBaseViewModel::vfunc_23 subsys=particles
extern "C" DECOMP_NOINLINE void CBaseViewModel_vfunc_23(u8* self)
{
    CCollisionProperty__SetCollisionBounds(self + 0x328, Vec3{ -8.0f, -4.0f, -2.0f }, Vec3{ 8.0f, 4.0f, 2.0f });
    sub_140b72690(self + 0x328, 0);
}

// @decomp va=0x140b2d760 symbol=sub_140b2d760 status=cleaned name=sub_140b2d760 subsys=particles
extern "C" DECOMP_NOINLINE bool sub_140b2d760(RefObj* self, RefObj* parent)
{
    RefObj* p = parent;
    if (parent == self)
        return false;
    while (p)
    {
        p = p->parent;
        if (p == self)
            return false;
    }
    if (parent)
        ++parent->refCount;
    if (self->parent)
    {
        if (--self->parent->refCount == 0)
            (*reinterpret_cast<RefVtbl**>(self->parent))->Destroy(self->parent);
        self->parent = nullptr;
    }
    self->parent = parent;
    return true;
}
} // namespace ag_u16

// --- Merged from particle_ops_25.cpp ---
namespace ag_u17 {
// Source Engine particle/entity Squirrel callback helpers.

namespace
{
struct SQVal
{
    union
    {
        u64   u;
        void* p;
        s32   i;
    };
    u32 pad_08;
    u32 type;
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");
} // namespace

extern "C" {
extern void* g_pScriptVM_14d4ea680;
void __fastcall sub_141055bf0(void* vm, void* cb, SQVal* args, s32 nargs, void* ret, void* err);
}

// @decomp va=0x140bc2950 symbol=sub_140bc2950 status=cleaned name=sub_140bc2950 subsys=particles
extern "C" DECOMP_NOINLINE void sub_140bc2950(
    void* /*unused*/, void* cb, void* /*unused2*/, void* /*unused3*/,
    void* /*unused4*/, void* scriptEnt, s32 a, s32 b, s32 c, s32 d)
{
    SQVal args[5];
    args[0].type = 0x230000u; args[0].u = 0;
    args[1].type = 0x50000u;  args[1].u = 0;
    args[2].type = 0x50000u;  args[2].u = 0;
    args[3].type = 0x50000u;  args[3].u = 0;
    args[4].type = 0x50000u;  args[4].u = 0;
    args[0].p = scriptEnt;
    args[1].i = a;
    args[2].i = b;
    args[3].i = c;
    args[4].i = d;
    sub_141055bf0(g_pScriptVM_14d4ea680, cb, args, 5, nullptr, nullptr);
}
} // namespace ag_u17

// --- Merged from particle_ops_26.cpp ---
namespace ag_u18 {
// Source Engine particles and server entity flag helpers.

namespace
{
struct DirtyTable
{
    u8           pad_00[0x40];
    volatile s16 flags[65536];
};

struct GlobalVars
{
    u8          pad_00[0x78];
    DirtyTable* world78;
};

struct BaseEnt
{
    u8  pad_00[0x58];
    s16 edictIdx58;
    u8  pad_5a[0x6e];
    u32 flagsC8;
};
} // namespace

extern "C" {
extern GlobalVars* g_pGlobals_14d4ec368;
void __fastcall sub_140d649b0(BaseEnt* ent);
}

// @decomp va=0x140b388f0 symbol=sub_140b388f0 status=cleaned name=sub_140b388f0 subsys=particles
extern "C" DECOMP_NOINLINE void sub_140b388f0(BaseEnt* entity, u32 mask)
{
    BaseEnt* savedEntity = entity;
    const u32 flags = entity->flagsC8;
    if (mask & flags)
    {
        _ReadWriteBarrier();
        const u32 cleared = flags & ~mask;
        if (flags != (flags & ~mask))
        {
            const s16 index = entity->edictIdx58;
            if (index != -1)
                _InterlockedOr16(&g_pGlobals_14d4ec368->world78->flags[index], 0x200);
            savedEntity->flagsC8 = cleared;
        }
    }
    if (static_cast<u8>(mask) & 0x20)
    {
        _InterlockedAnd16(&g_pGlobals_14d4ec368->world78->flags[entity->edictIdx58], ~0x40);
        sub_140d649b0(savedEntity);
    }
}
} // namespace ag_u18

// --- Merged from particle_ops_27.cpp ---
namespace ag_u19 {
// Source Engine particles, activity ops, entity hierarchy, and Squirrel callback helpers.

extern "C" short _InterlockedOr16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedOr16)

namespace
{
struct EntityEntry
{
    u8* ent;
    u32 serial;
    u32 pad_0c;
    u8  pad_10[0x20];
};
static_assert(sizeof(EntityEntry) == 0x30, "EntityEntry size");

struct DirtyFlagTable
{
    u8  pad_00[0x40];
    s16 flags[1];
};

struct GlobalsBase
{
    u8              pad_00[0x78];
    DirtyFlagTable* dirty; // +0x78
};

struct ActivityMapNode
{
    u64 pad_00;
    u64 pad_08;
    s32 vecIdx;
    s32 pad_14;
};

struct ActivityMap
{
    bool (__fastcall** vtbl)(const char** a, const char** b);
    u8* m_nodes;      // +0x08
    u16 m_maxIdx;     // +0x10
    u8  pad_12[0x0e];
    u16 m_root;       // +0x20
    u8  pad_22[0x04];
    u16 m_highIdx;    // +0x26
};

struct ActivityEntry
{
    s32 id;
    s32 pad_04;
};

struct SaveRestoreVtbl
{
    void* slots[14];
    s32 (__fastcall* ReadInt)(void* self);
    void* slots2[5];
    void (__fastcall* ReadString)(void* self, char* buf, s32 bufSize, u16 token);
};

struct SaveRestoreObj
{
    SaveRestoreVtbl* vtbl;
};

struct BaseEntityVtbl
{
    void* slots[31];
    void (__fastcall* SpawnOrInit)(void* self, void* parent, s32 flags); // +0xf8
    void* slots2[38];
    bool (__fastcall* IsAlive)(void* self); // +0x230
    void* slots3[151];
    void (__fastcall* OnFlagsChanged)(void* self, s32* pFlags); // +0x6f8
    void* slots4[2];
    void (__fastcall* OnOwnerChanged)(void* self, u32* pHandle); // +0x710
};

struct BaseEntity
{
    BaseEntityVtbl* vtbl;
    u32 m_handle;           // +0x08
    u8  pad_0c[0x4c];
    s16 m_edictIndex;       // +0x58
    u8  pad_5a[0x1da];
    s32 m_fEffects;         // +0x234
    u8  pad_238[0xd0];
    u8  m_moveType;         // +0x308
    u8  pad_309[0xbb];
    u32 m_hOwner;           // +0x3c4
    u8  pad_3c8[0x720];
    u64 m_visibilityBits;   // +0xae8
    u8  pad_af0[0x34];
    s32 m_controlPointType; // +0xb24
    s32 m_particleIndex;    // +0xb28
    u8  pad_b2c[0xa0];
    s32 m_attachmentIndex;  // +0xbcc
    u8  pad_bd0[0x7a8];
    u32 m_hScriptEnt;       // +0x1378
};

struct ParticleAllocResult
{
    void* pad_00;
    BaseEntity* ent;
};

struct ParticleFactoryVtbl
{
    void* slot0;
    ParticleAllocResult* (__fastcall* Create)(void* self, const char* cls);
};

struct ParticleFactory
{
    ParticleFactoryVtbl* vtbl;
};

struct ParticleDef
{
    u8  pad_00[0x1e8];
    const char* name; // +0x1e8
    u8  pad_1f0[0x10];
    void* data;       // +0x200
    u8  pad_208[0x1d0];
    u8  flags;        // +0x3d8
};

struct ParticleStringTable
{
    ParticleDef** items; // +0x00
    u8  pad_08[0x3a];
    u16 count;           // +0x42
    u8  pad_44[0x3c];
    volatile long lock;  // +0x80
};

struct ParticleMgr
{
    u8 pad_00[0x100];
    ParticleStringTable* table; // +0x100
};

struct ParticleQueryVtbl
{
    void* slots[8];
    void (__fastcall* Precache)(void* self, bool bPrecache, const char* name, s32 group, void* extra); // +0x40
};

struct ParticleQuery
{
    ParticleQueryVtbl* vtbl;
};

struct RefObj
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct SQVal
{
    u32 type;
    u32 pad_04;
    union
    {
        RefObj*     ref;
        u64         u64Val;
    };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQVM
{
    u8     pad_00[0x78];
    u32    top;   // +0x78
    u8     pad_7c[0x0c];
    SQVal* stack; // +0x88
};

struct SQVmWrap
{
    u8    pad_00[0x08];
    SQVM* vm; // +0x08
};

struct OpInitVtbl
{
    void* slots[6];
    bool (__fastcall* UsesDefault)(void* self); // +0x30
};

struct OpInit
{
    OpInitVtbl* vtbl;
};

struct ParticleOpVtbl
{
    void* slots[14];
    void (__fastcall* Init)(void* self, void* collection, float val, u8* data); // +0x70
};

struct ParticleOp
{
    ParticleOpVtbl* vtbl;
    u8 pad_08[0x41];
    u8 active;     // +0x49
    u8 pad_4a[0x0e];
    OpInit* init;  // +0x58
};

struct ParticleSystemDef
{
    u8  pad_00[0xe4];
    s32 maxParticles;     // +0xe4
    u8  pad_e8[0xf1];
    u8  createOne;        // +0x1d9
    u8  pad_1da[0x2e];
    ParticleOp** ops;     // +0x208
    u8  pad_210[0x10];
    s32 opCount;          // +0x220
    u8  pad_224[0xe4];
    u64* opOffsets;       // +0x308
};

struct ParticleCollection
{
    u8  pad_00[0x4c];
    s32 numAllocated;       // +0x4c
    u8  pad_50[0x04];
    u32 randSeed;           // +0x54
    u8  pad_58[0x04];
    s32 maxParticles;       // +0x5c
    float dt;               // +0x60
    float prevDt;           // +0x64
    float invDt;            // +0x68
    u8  pad_6c[0x2c];
    ParticleSystemDef* def; // +0x98
    s32 maxAllowed;         // +0xa0
    s32 defMax;             // +0xa4
    u8  pad_a8[0xb8];
    u8* opData;             // +0x160
    u8  pad_168[0x588];
    u8  flags;              // +0x6f0
    u8  pad_6f1[0x07];
    s32 state6f8;           // +0x6f8
    u8  pad_6fc[0x0c];
    s32 counter708;         // +0x708
};

FORCEINLINE void MarkDirty(BaseEntity* ent, GlobalsBase* globals)
{
    s16 idx = ent->m_edictIndex;
    if (idx != -1)
    {
        _InterlockedOr16(&globals->dirty->flags[idx], 0x200);
    }
}
} // namespace

extern "C" {
extern EntityEntry g_EntityList_14241F1A8[];             // 0x14241f1a8
extern GlobalsBase* g_pServerGlobals_14D4EC368;                // 0x14d4ec368
extern ActivityMap* g_pActivityMap;            // 0x1657895e0
extern ActivityEntry* g_pActivityEntries;      // 0x1657892e8
extern s16 g_spawnTempId;                      // 0x141725748
extern u8 g_particleAttachAnchor[];            // 0x167215060
extern ParticleMgr* g_pParticleMgr;            // 0x14d4ecfe0
extern ParticleQuery* g_pParticleQuery;        // 0x14d4ec378
extern SQVal* g_pCallbackObj;                  // 0x141729888
extern SQVal g_rootTable;                      // 0x142348b20
extern SQVmWrap* g_pScriptVm;                  // 0x14d4ea680

u16* __fastcall sub_1401b5460(ActivityMap* map, u16 node);
bool __fastcall sub_140b803f0(void* owner, s32 idx, s32 attach, s32 flag);
ParticleFactory* __cdecl sub_140e36520();
void __fastcall sub_140d37b30(s32 flag, BaseEntity* ent);
void __fastcall sub_140d02110(BaseEntity* ent, void* anchor);
void __fastcall sub_140b62290(BaseEntity* ent, u64 mask);
void __fastcall sub_140e39180(BaseEntity* ent);
void __fastcall sub_140d743f0(BaseEntity* ent);
void __cdecl sub_1408ddb70(const char* msg);

void __fastcall sub_1404631f0(volatile long* lock);
bool __fastcall sub_140b1c830(ParticleStringTable* tbl, u16 idx);
u16 __fastcall sub_140b1c900(ParticleStringTable* tbl, const char* name);

void __fastcall sub_140cfa4a0(BaseEntity* ent, s32 mode, s32 flag);
void __fastcall sub_140bcc980(BaseEntity* ent, BaseEntity* oldOwner);
void __fastcall sub_140bcc7b0(BaseEntity* newOwner, BaseEntity* ent);
void __fastcall sub_140e8fca0(BaseEntity* ent, BaseEntity* newOwner);

void __fastcall sub_140b38340(SQVM* vm, BaseEntity* ent);
void __fastcall sq_pushbool(SQVM* vm, bool val);
void __fastcall sub_141055f90(SQVmWrap* wrap, s32 nargs, s32 unused);

void __fastcall sub_140b15570(ParticleCollection* col);
bool __fastcall sub_140b14330(ParticleCollection* col, ParticleOp* op, float* outVal, s32 flags);
void __fastcall sub_140b15610(ParticleCollection* col, s32 a, s32 b, s32 c, bool d);
}


// @decomp va=0x140b82560 symbol=Particle_SpawnInfoSystem_ag status=cleaned name=sub_140b82560 subsys=particles
extern "C" DECOMP_NOINLINE BaseEntity* Particle_SpawnInfoSystem_ag(BaseEntity* owner, s32 particleIndex, s32 attachment, s32 spawnFlags)
{
    if (!sub_140b803f0(owner, particleIndex, attachment, spawnFlags))
        return nullptr;

    ParticleFactory* factory = sub_140e36520();
    ParticleAllocResult* res = factory->vtbl->Create(factory, "info_particle_system");
    s32 prevId = -1;
    g_spawnTempId = static_cast<s16>(prevId);
    BaseEntity* ent;
    if (!res)
        goto fail;

    ent = res->ent;
    sub_140d37b30(prevId, ent);
    if (!ent)
        goto fail;

    if (ent->m_particleIndex != particleIndex)
    {
        MarkDirty(ent, g_pServerGlobals_14D4EC368);
        ent->m_particleIndex = particleIndex;
    }

    if (ent->m_controlPointType != 2)
    {
        MarkDirty(ent, g_pServerGlobals_14D4EC368);
        ent->m_controlPointType = 2;
    }

    ent->vtbl->SpawnOrInit(ent, owner, spawnFlags);

    if (ent->m_attachmentIndex != attachment)
    {
        MarkDirty(ent, g_pServerGlobals_14D4EC368);
        ent->m_attachmentIndex = attachment;
    }

    sub_140d02110(ent, g_particleAttachAnchor);
    sub_140b62290(ent, 0);
    sub_140b62290(ent, ent->m_visibilityBits | owner->m_visibilityBits);
    sub_140e39180(ent);
    sub_140d743f0(ent);
    return ent;

fail:
    sub_1408ddb70("Failed to allocate \"info_particle_system\" entity.\n");
    return nullptr;
}


static FORCEINLINE void AcquireReadLock(volatile long* lock)
{
    long v = *lock;
    if ((v & 0x10000) == 0)
    {
        long cur = *lock & 0xffff;
        if (_InterlockedCompareExchange(lock, cur + 1, cur) == cur)
            return;
    }
    sub_1404631f0(lock);
}

// @decomp va=0x140bc13c0 symbol=Particle_PrecacheAll_ag status=cleaned name=sub_140bc13c0 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_PrecacheAll_ag()
{
    for (s32 i = 0; ; ++i)
    {
        ParticleStringTable* tbl = g_pParticleMgr->table;
        AcquireReadLock(&tbl->lock);
        u16 count = tbl->count;
        _InterlockedDecrement(&tbl->lock);
        if (i >= count)
            break;

        tbl = g_pParticleMgr->table;
        const char* name;
        if (sub_140b1c830(tbl, static_cast<u16>(i)))
        {
            AcquireReadLock(&tbl->lock);
            ParticleDef* def = tbl->items[static_cast<u16>(i)];
            _InterlockedDecrement(&tbl->lock);
            if (def && def->data)
                name = def->name;
            else
                name = "";
        }
        else
        {
            name = "";
        }

        tbl = g_pParticleMgr->table;
        u16 idx = sub_140b1c900(tbl, name);
        ParticleDef* def;
        if (idx == 0xffff)
        {
            def = nullptr;
        }
        else
        {
            AcquireReadLock(&tbl->lock);
            def = tbl->items[idx];
            _InterlockedDecrement(&tbl->lock);
        }

        if ((def->flags & 4) != 0)
        {
            g_pParticleQuery->vtbl->Precache(g_pParticleQuery, true, name, -1, nullptr);
        }
    }
}


struct EHandleWrap
{
    u32 value;
    FORCEINLINE u32 GetEntryIndex() const { return value == 0xffffffffu ? 0xffffu : (value & 0xffffu); }
    FORCEINLINE BaseEntity* Get() const
    {
        if (value == 0xffffffffu)
            return nullptr;
        EntityEntry* e = &g_EntityList_14241F1A8[value & 0xffffu];
        return (e->serial == (value >> 16)) ? reinterpret_cast<BaseEntity*>(e->ent) : nullptr;
    }
    FORCEINLINE BaseEntity* GetChecked() const
    {
        if (value == 0xffffffffu)
            return nullptr;
        EntityEntry* e = &g_EntityList_14241F1A8[GetEntryIndex()];
        return (e->serial == (value >> 16)) ? reinterpret_cast<BaseEntity*>(e->ent) : nullptr;
    }
};


static FORCEINLINE void PushSQVal(SQVM* vm, const SQVal& val)
{
    u32 top = vm->top;
    vm->top = top + 1;
    SQVal* dst = &vm->stack[top];
    if (val.type & 0x08000000u)
        ++val.ref->refs;
    if (dst->type & 0x08000000u)
    {
        RefObj* oldRef = dst->ref;
        *dst = val;
        if (--oldRef->refs == 0)
            oldRef->Release();
    }
    else
    {
        *dst = val;
    }
}

static FORCEINLINE BaseEntity* EHandle_Get(u32 h)
{
    if (h != 0xffffffffu)
    {
        EntityEntry* entry = &g_EntityList_14241F1A8[h & 0xffffu];
        if (entry->serial == (h >> 16))
            return reinterpret_cast<BaseEntity*>(entry->ent);
    }
    return nullptr;
}

// @decomp va=0x140b7e6e0 symbol=Particle_InvokeScriptCB_ag status=cleaned name=sub_140b7e6e0 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_InvokeScriptCB_ag(BaseEntity* self, BaseEntity* other, bool flag)
{
    SQVal* cb = g_pCallbackObj;
    if (!cb)
        return;

    SQVM* vm = g_pScriptVm->vm;
    SQVal localCb = *cb;
    if (localCb.type & 0x08000000u)
        ++localCb.ref->refs;

    PushSQVal(vm, localCb);

    if (localCb.type & 0x08000000u)
    {
        if (--localCb.ref->refs == 0)
            localCb.ref->Release();
    }

    PushSQVal(vm, g_rootTable);
    sub_140b38340(vm, self);
    sub_140b38340(vm, other);
    sub_140b38340(vm, reinterpret_cast<EHandleWrap*>(&self->m_hScriptEnt)->Get());
    sq_pushbool(vm, flag);
    sub_141055f90(g_pScriptVm, 5, 0);
}


// @decomp va=0x140b15a30 symbol=ParticleCollection_Init_ag status=cleaned name=sub_140b15a30 subsys=particles
extern "C" DECOMP_NOINLINE void ParticleCollection_Init_ag(ParticleCollection* self)
{
    self->randSeed = 0x65a96816u;
    self->state6f8 = 0;
    self->dt = 0.05f;
    if ((self->flags & 2) == 0)
        sub_140b15570(self);

    self->counter708 = 0;
    s64 opCount = self->def->opCount;
    for (s64 i = 0; i < opCount; ++i)
    {
        ParticleSystemDef* def = self->def;
        float val = 0.0f;
        ParticleOp* op = def->ops[i];
        if (op->active != 0)
        {
            float strength;
            if (op->init->vtbl->UsesDefault(op->init))
            {
                strength = 1.0f;
            }
            else if (sub_140b14330(self, op, &val, 0))
            {
                strength = val;
            }
            else
            {
                goto next_op;
            }
            op->vtbl->Init(op, self, strength, self->opData + self->def->opOffsets[i]);
        }
    next_op:
        self->counter708 += 17;
    }

    sub_140b15570(self);
    s32 maxAllowed = self->defMax;
    if (self->def->maxParticles < maxAllowed)
        maxAllowed = self->def->maxParticles;
    if (maxAllowed > 0)
    {
        self->maxParticles = maxAllowed;
        self->numAllocated = (maxAllowed + 3) / 4;
        sub_140b15610(self, 0, maxAllowed, 0, false);
    }
    else if (self->def->createOne != 0)
    {
        self->maxParticles = 1;
    }

    float dt = self->dt;
    self->prevDt = dt;
    self->invDt = 1.0f / dt;
}
} // namespace ag_u19
