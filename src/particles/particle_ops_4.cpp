// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from particle_ops_47.cpp ---
namespace ag_u0 {
// Source Engine particles: unlink and free entity handle list entries.

namespace AgW4nPartFreeList
{
struct Node
{
    union
    {
        u32 handle;
        Node* freeNext;
    };
    Node* next;
};

struct HandleEntry
{
    void* ent;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(HandleEntry) == 0x30, "HandleEntry size");

struct Registry
{
    void** vtbl;
};

extern "C"
{
    extern Registry* g_Registry_14238DC88;
    extern HandleEntry g_EntityList_14241F1A8[];
    extern Node* g_FreeHead_14238D580;
    extern s32 g_ActiveCount_14238D56C;
    extern s32 g_TotalCount_14D4EB6A8;
    void Unlink_140BCC980(u8* self, void* target);
    void Clear_140BCC1D0(u8* self, s32 arg);
}

static FORCEINLINE void* Resolve(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        HandleEntry& e = g_EntityList_14241F1A8[static_cast<u16>(h)];
        if (e.serial == (h >> 16))
            return e.ent;
    }
    return nullptr;
}
} // namespace AgW4nPartFreeList

using namespace AgW4nPartFreeList;

// @decomp va=0x140bccb00 size=221 status=cleaned symbol=Particle_ClearLinkedList_140BCCB00 name=sub_140bccb00 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_ClearLinkedList_140BCCB00(u8* self)
{
    if (!(self[0x22C] & 1))
        return;
    if (!g_Registry_14238DC88)
        return;
    Node* sentinel = reinterpret_cast<Node* (*)(Registry*, u8*)>(g_Registry_14238DC88->vtbl[0x08 / 8])(g_Registry_14238DC88, self);
    if (!sentinel)
        return;
    Node* cur = sentinel->next;
    while (cur && cur != sentinel)
    {
        Node* next = cur->next;
        void* ent = Resolve(cur->handle);
        Unlink_140BCC980(self, ent);
        --g_ActiveCount_14238D56C;
        --g_TotalCount_14D4EB6A8;
        cur->freeNext = g_FreeHead_14238D580;
        g_FreeHead_14238D580 = cur;
        cur = next;
    }
    Clear_140BCC1D0(self, 0);
}
} // namespace ag_u0

// --- Merged from particle_ops_48.cpp ---
namespace ag_u1 {
// Source Engine particles: server FreefallTraceFilter::ShouldHitEntity.

namespace AgW4nPartFreefall
{
struct CBaseEntityVtbl
{
    u8 m_pad00[0x2E8];
    bool (*IsPlayer)(void* self);
};

struct CBaseEntity
{
    CBaseEntityVtbl* vtbl;
};

struct FreefallTraceFilter
{
    u8 m_pad00[0xD0];
    void* m_pOwner; // +0xD0
};

extern "C" bool Entity_ShouldIgnore_140BABC00(void* owner, CBaseEntity* ent);
extern "C" bool ConeFilter_ShouldHitEntity_140C41580(FreefallTraceFilter* self, CBaseEntity* ent, s32 mask);
} // namespace AgW4nPartFreefall

using namespace AgW4nPartFreefall;


static FORCEINLINE CBaseEntity* GetBase(CBaseEntity* p)
{
    return reinterpret_cast<CBaseEntity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

// @decomp va=0x140bff400 size=116 status=cleaned symbol=FreefallTraceFilter_ShouldHitEntity_140BFF400 name=FreefallTraceFilter::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE bool FreefallTraceFilter_ShouldHitEntity_140BFF400(
    FreefallTraceFilter* self, CBaseEntity* ent, s32 contentsMask)
{
    if (!ent || !ent->vtbl->IsPlayer(ent))
    {
        _ReadWriteBarrier();
        if (!ent || Entity_ShouldIgnore_140BABC00(self->m_pOwner, ent))
            return ConeFilter_ShouldHitEntity_140C41580(self, ent, contentsMask);
    }
    return false;
}
} // namespace ag_u1

// --- Merged from particle_ops_49.cpp ---
namespace ag_u2 {
// Source Engine particles: maps a name string to its enum index case-insensitively.

namespace AgW4nPartStrLookup
{
extern "C" const char* g_Names_14131AF80[2];

static FORCEINLINE int Compare(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
} // namespace AgW4nPartStrLookup

using namespace AgW4nPartStrLookup;

// @decomp va=0x140b51de0 size=262 status=cleaned symbol=Particle_FindNameIndex_140B51DE0 name=sub_140b51de0 subsys=particles
extern "C" DECOMP_NOINLINE int Particle_FindNameIndex_140B51DE0(const char* name)
{
    if (!name || !name[0])
        return 0;
    for (int i = 0; i < 2; ++i)
    {
        if (!Compare(g_Names_14131AF80[i], name))
            return i;
    }
    return 0;
}
} // namespace ag_u2

// --- Merged from particle_ops_5.cpp ---
namespace ag_u3 {
// Data table cell pointer accessor with Squirrel stack index validation.

struct DataTableCol
{
    u8 pad_00[0x08];
    s32 m_nType;            // +0x08
    s32 m_nOffset;          // +0x0c
};
static_assert(sizeof(DataTableCol) == 0x10, "DataTableCol size");

struct DataTable
{
    u32 m_nNumCols;         // +0x00
    u32 m_nNumRows;         // +0x04
    DataTableCol* m_pCols;  // +0x08
    u8* m_pData;            // +0x10
    u8 pad_18[0x08];
    s32 m_nRowStride;       // +0x20
};

struct SQObject
{
    u32 m_Type;
    u32 m_Pad;
    union
    {
        s32 m_Integer;
        f32 m_Float;
        u64 m_Raw;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct HSQUIRRELVM_DT
{
    u8 pad_00[0x58];
    SQObject* m_pStackBase;
};

extern "C" const char* g_DataTableTypeNames_14131B080[];
extern "C" DataTable* DataTable_FromStack_140B75580(HSQUIRRELVM_DT* vm);
extern "C" void Warning_1408DDB70(const char* fmt, ...);

static FORCEINLINE u32 GetSQInt(const SQObject& obj)
{
    return static_cast<u32>((obj.m_Type == 0x05000002u) ? obj.m_Integer : static_cast<s32>(obj.m_Float));
}

// @decomp va=0x140b75810 symbol=DataTable_GetCellPtr_140B75810 status=cleaned name=DataTable_GetCellPtr subsys=particles
extern "C" DECOMP_NOINLINE u8* DataTable_GetCellPtr_140B75810(HSQUIRRELVM_DT* vm, s32 expectedType, s32 altType)
{
    DataTable* dt = DataTable_FromStack_140B75580(vm);
    if (!dt)
        return nullptr;
    u32 row = GetSQInt(vm->m_pStackBase[2]);
    u32 col = GetSQInt(vm->m_pStackBase[3]);
    if (row >= dt->m_nNumRows)
    {
        Warning_1408DDB70("Row index %d is past the end of the data table (%d rows)", row, dt->m_nNumRows);
        return nullptr;
    }
    if (col >= dt->m_nNumCols)
    {
        Warning_1408DDB70("Column index %d is past the end of the data table (%d columns)", col, dt->m_nNumCols);
        return nullptr;
    }
    DataTableCol& colDef = dt->m_pCols[col];
    if (colDef.m_nType != expectedType && colDef.m_nType != altType)
    {
        Warning_1408DDB70("Column index %d is type \"%s\"; can't return requested type \"%s\"",
            col, g_DataTableTypeNames_14131B080[colDef.m_nType], g_DataTableTypeNames_14131B080[expectedType]);
        return nullptr;
    }
    return dt->m_pData + static_cast<u32>(dt->m_nRowStride * row) + colDef.m_nOffset;
}
} // namespace ag_u3

// --- Merged from particle_ops_50.cpp ---
namespace ag_u4 {
// Source Engine particles: collision bounds debug draw and cached vector getter.

namespace AgW4nPartTwinsExact
{
struct Vec3
{
    f32 x, y, z;
};

struct Matrix3x4
{
    f32 m[3][4];
};

struct ConVarInt
{
    u8 pad00[0x6C];
    s32 value;
};

struct DebugOverlay
{
    void** vtbl;
};

struct CollisionProp
{
    u8 pad00[0x10];
    Vec3 mins;          // +0x10
    Vec3 maxs;          // +0x1C
};

struct Entity710
{
    u8 pad00[0x328];
    CollisionProp coll; // +0x328
};

struct EntBE8Sub
{
    u8 pad00[0x18A];
    u8 flag18A;         // +0x18A
    u8 pad18B[0x05];
    Vec3 vec190;        // +0x190
};

struct EntBE8
{
    u8 pad00[0x639C];
    u8 inlineSub[0x6578 - 0x639C]; // +0x639C
    EntBE8Sub* ptrSub;             // +0x6578
};
static_assert(offsetof(EntBE8, ptrSub) == 0x6578, "ptrSub offset");

extern "C"
{
    extern DebugOverlay* g_pDebugOverlay_14D4ECC50;
    extern ConVarInt* g_pCvarOverlay_14234A6C8;
    Vec3* GetRenderOrigin_140B72D70(CollisionProp* coll, Vec3* out);
    void ComputeFallbackVec_140BE1970(EntBE8* self, Vec3* out, bool flag);
}
} // namespace AgW4nPartTwinsExact

using namespace AgW4nPartTwinsExact;

// @decomp va=0x140b76710 size=163 status=cleaned symbol=DebugDraw_EntBounds_140B76710 name=sub_140b76710 subsys=particles
extern "C" DECOMP_NOINLINE void DebugDraw_EntBounds_140B76710(
    Entity710* self, s32 r, s32 g, s32 b, s32 a, f32 duration)
{
    CollisionProp* coll = &self->coll;
    Matrix3x4 xform;
    Vec3* out = GetRenderOrigin_140B72D70(coll, reinterpret_cast<Vec3*>(&xform));
    if (g_pDebugOverlay_14D4ECC50)
    {
        using Fn = void (*)(DebugOverlay*, const Vec3*, const Vec3*, const Vec3*, s32, s32, s32, s32, bool, f32);
        reinterpret_cast<Fn>(g_pDebugOverlay_14D4ECC50->vtbl[1])(
            g_pDebugOverlay_14D4ECC50,
            out,
            &coll->mins,
            &coll->maxs,
            r,
            g,
            b,
            a,
            g_pCvarOverlay_14234A6C8->value == 0,
            duration);
    }
}

// @decomp va=0x140be8440 size=130 status=cleaned symbol=Ent_GetCachedVec_140BE8440 name=sub_140be8440 subsys=particles
extern "C" DECOMP_NOINLINE Vec3* Ent_GetCachedVec_140BE8440(EntBE8* self, Vec3* out)
{
    EntBE8Sub* sub = self->ptrSub ? self->ptrSub : reinterpret_cast<EntBE8Sub*>(self->inlineSub);
    if (sub->flag18A)
    {
        out->x = sub->vec190.x;
        out->y = sub->vec190.y;
        out->z = sub->vec190.z;
        return out;
    }
    Vec3 tmp;
    ComputeFallbackVec_140BE1970(self, &tmp, true);
    out->x = tmp.x;
    out->y = tmp.y;
    out->z = tmp.z;
    return out;
}
} // namespace ag_u4

// --- Merged from particle_ops_6.cpp ---
namespace ag_u5 {
// Entity link-list membership check across paged bucket entities.

struct EntInfoSlot
{
    void* m_pEntity;
    u32 m_nSerialNumber;
    u32 m_nPad;
    u8 m_rest[0x20];
};
static_assert(sizeof(EntInfoSlot) == 0x30, "EntInfoSlot size");

extern "C" EntInfoSlot g_EntList_14241F1A8[];

struct LinkBucketNode
{
    u8 pad_00[0xb14];
    u32 m_nNext[256];       // +0xb14
    u32 m_hEnt[256];        // +0xf14
};

struct LinkManager
{
    u8 pad_00[0xb80];
    u32 m_hBuckets[1];      // +0xb80
};

extern "C" LinkManager* g_pLinkManager_14D4ECEF8;

static FORCEINLINE void* ResolveEnt(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    EntInfoSlot* slot = &g_EntList_14241F1A8[static_cast<u16>(handle)];
    if (slot->m_nSerialNumber != (handle >> 16))
        return nullptr;
    return slot->m_pEntity;
}

// @decomp va=0x140b61670 symbol=Entity_ContainsInLinkList_140B61670 status=cleaned name=Entity_ContainsInLinkList subsys=particles
extern "C" DECOMP_NOINLINE bool Entity_ContainsInLinkList_140B61670(u8* self, void* target)
{
    u32 cur = *reinterpret_cast<u32*>(self + 0xac0);
    while (cur != 0x3fffu)
    {
        u32 slotIdx = cur & 0xffu;
        u32 bucketHandle = g_pLinkManager_14D4ECEF8->m_hBuckets[cur >> 8];
        auto* bucket = static_cast<LinkBucketNode*>(ResolveEnt(bucketHandle));
        void* ent = bucket ? ResolveEnt(bucket->m_hEnt[slotIdx]) : nullptr;
        if (ent == target)
            return true;
        auto* nextBucket = static_cast<LinkBucketNode*>(ResolveEnt(bucketHandle));
        if (!nextBucket)
            break;
        cur = nextBucket->m_nNext[slotIdx];
    }
    return false;
}
} // namespace ag_u5

// --- Merged from particle_ops_7.cpp ---
namespace ag_u6 {
// Push indices of set bits in a 64-bit entity mask into a Squirrel array.

struct SQObjectRefObj
{
    void* vtbl;
    u32 m_nRefCount;
};

struct SQObjectRefVTable
{
    void* pad_00;
    void (*Release)(SQObjectRefObj*);
};

struct SQObject
{
    u32 m_Type;
    u32 m_Pad;
    union
    {
        s32 m_Integer;
        SQObjectRefObj* m_pRef;
        u64 m_Raw;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct HSQUIRRELVM_Arr
{
    u8 pad_00[0x78];
    u32 m_nTop;             // +0x78
    u8 pad_7c[0x88 - 0x7c];
    SQObject* m_pStack;     // +0x88
};

struct MaskSource
{
    u8 pad_00[0xae8];
    u64 m_Mask;             // +0xae8
};

extern "C" void SQ_NewArray_141062040(HSQUIRRELVM_Arr* vm, s32 initialCap);
extern "C" void SQ_ArrayAppend_1410621F0(HSQUIRRELVM_Arr* vm, s32 idx);

// @decomp va=0x140b62430 symbol=MaskSource_PushBitsArray_140B62430 status=cleaned name=MaskSource_PushBitsArray subsys=particles
extern "C" DECOMP_NOINLINE s32 MaskSource_PushBitsArray_140B62430(MaskSource* self, HSQUIRRELVM_Arr* vm)
{
    SQ_NewArray_141062040(vm, 0);
    for (u32 i = 0; i < 64; ++i)
    {
        if ((self->m_Mask & (1ull << i)) != 0)
        {
            SQObject obj;
            obj.m_Type = 0x05000002u;
            obj.m_Pad = 0;
            obj.m_Raw = 0;
            obj.m_Integer = static_cast<s32>(i);

            u32 top = vm->m_nTop;
            vm->m_nTop = top + 1;
            SQObject* dst = &vm->m_pStack[top];
            if (dst->m_Type & 0x08000000u)
            {
                SQObjectRefObj* oldRef = dst->m_pRef;
                *dst = obj;
                if (--oldRef->m_nRefCount == 0)
                    reinterpret_cast<SQObjectRefVTable*>(oldRef->vtbl)->Release(oldRef);
            }
            else
            {
                *dst = obj;
            }
            SQ_ArrayAppend_1410621F0(vm, -2);
        }
    }
    return 1;
}
} // namespace ag_u6

// --- Merged from particle_ops_8.cpp ---
namespace ag_u7 {
// C_OP_RenderRope::vfunc_49 render packet setup.

extern "C" s32 g_nRopeVertOffset_1694B44C0;
extern "C" s32 g_nRopeBatchCount_1694B44C4;
extern "C" void* (*g_pfnAllocRopeBuf_14C1DF350)(s32 size, u8 tag);

struct RopeSysDef
{
    u8 pad_00[0x08];
    union
    {
        u32 m_nFlags08;
        struct { u8 pad_8[3]; u8 m_b0B; };
    };
    union
    {
        u32 m_nFlags0C;
        struct { u8 pad_c[3]; u8 m_b0F; };
    };
    u8 pad_10[0x8c - 0x10];
    u32 m_nRenderMask;      // +0x8c
};

struct RopeSys
{
    u8 pad_00[0x5c];
    s32 m_nParticleCount;   // +0x5c
    u8 pad_60[0x98 - 0x60];
    RopeSysDef* m_pDef;     // +0x98
};

struct RopeRenderItem
{
    u8 pad_00[0x08];
    u8* m_pBuffer;          // +0x08
    u8 pad_10[0x02];
    u16 m_wFlags;           // +0x12
};

struct RopeBatchInfo
{
    u8 pad_00[0x18];
    u64 m_q18;              // +0x18
    s32 m_nStride;          // +0x20
    s32 m_nCount;           // +0x24
    s32 m_nOffset;          // +0x28
    u8 pad_2c[0x04];
    u8 m_bFlags;            // +0x30
};

struct RenderRopeOp
{
    u8 pad_00[0xb0];
    s32 m_nSubdivisions;    // +0xb0
    u8 pad_b4[0xd4 - 0xb4];
    u8 m_Visibility[0x0c];  // +0xd4
    u8 m_bOptE0;            // +0xe0
};

extern "C" bool RenderRope_IsCulled_140AF33D0(void* vis, RopeSys* sys);

// @decomp va=0x140af7570 symbol=COPRenderRope_SetupBatch_140AF7570 status=cleaned name=C_OP_RenderRope::vfunc_49 subsys=particles
extern "C" DECOMP_NOINLINE bool COPRenderRope_SetupBatch_140AF7570(RenderRopeOp* self, RopeRenderItem* item, void*, RopeSys* sys, u32 passMask, RopeBatchInfo* info)
{
    if (RenderRope_IsCulled_140AF33D0(self->m_Visibility, sys))
        return false;
    if ((passMask & sys->m_pDef->m_nRenderMask) == 0)
        return false;

    item->m_wFlags |= 4;
    if ((info->m_bFlags & 8) != 0)
    {
        if (sys->m_nParticleCount <= 1)
            return false;

        info->m_nCount = (sys->m_nParticleCount * 3 - 3) * self->m_nSubdivisions + 3;

        RopeSysDef* def = sys->m_pDef;
        u8 f = info->m_bFlags;
        u8 bit0 = static_cast<u8>(((def->m_nFlags0C >> 21) | (def->m_nFlags08 >> 21)) & 1);
        f = (f & ~1u) | bit0;
        info->m_bFlags = f;
        f = (f & ~0x10u) | ((!(f & 1) && self->m_bOptE0) ? 0x10u : 0u);
        info->m_bFlags = f;
        def = sys->m_pDef;
        f = (f & ~0x20u) | ((!(f & 1) && ((def->m_b0F | def->m_b0B) & 1)) ? 0x20u : 0u);
        info->m_q18 = 0x7000001;
        info->m_nStride = 0x10;
        info->m_bFlags = f;

        s32 add = sys->m_nParticleCount + 2;
        info->m_nOffset = _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&g_nRopeVertOffset_1694B44C0), add);
        _InterlockedIncrement(reinterpret_cast<volatile long*>(&g_nRopeBatchCount_1694B44C4));

        s32 c = info->m_nCount;
        s32 s = info->m_nStride;
        u8* buf = static_cast<u8*>(g_pfnAllocRopeBuf_14C1DF350(c * s + 0x10, 0xf2));
        item->m_pBuffer = buf;
        *reinterpret_cast<u8**>(buf) = buf + 0x10;
        *reinterpret_cast<u32*>(item->m_pBuffer + 8) = 0xFFFFFFFFu;
        return true;
    }
    item->m_pBuffer = nullptr;
    return true;
}
} // namespace ag_u7

// --- Merged from particle_ops_9.cpp ---
namespace ag_u8 {
// Scoped entity state/flag wrapper around dispatch call.

struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct NetGlobals
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

extern "C" NetGlobals* g_pNetGlobals_14D4EC368;

struct ScopedEntVTable
{
    u8 pad_00[0x6f8];
    void (*OnFlagChange)(struct ScopedEnt*, u32* pField);
};

struct NetFlagsVar
{
    u32 m_Value;

    FORCEINLINE void Set(u32 val);
};

struct ScopedEnt
{
    ScopedEntVTable* vtbl;  // +0x00
    u8 pad_08[0x58 - 0x08];
    s16 m_nDirtyIdx;        // +0x58
    u8 pad_5a[0x234 - 0x5a];
    NetFlagsVar m_fFlags;   // +0x234
    u8 pad_238[0x65f0 - 0x238];
    s32 m_nState;           // +0x65f0
};

FORCEINLINE void NetFlagsVar::Set(u32 val)
{
    if (m_Value != val)
    {
        ScopedEnt* outer = reinterpret_cast<ScopedEnt*>(reinterpret_cast<u8*>(this) - 0x234);
        outer->vtbl->OnFlagChange(outer, &m_Value);
        m_Value = val;
    }
}

struct ScopedOwner
{
    u8 pad_00[0x08];
    ScopedEnt* m_pEnt;      // +0x08
    u8 pad_10[0x478 - 0x10];
    void* m_pData;          // +0x478
};

struct DispatchCtx
{
    u8 data[0x60];
};

extern "C" void ScopedDispatch_Init_140BAE8A0(ScopedEnt* ent, void* data, DispatchCtx* outCtx);
extern "C" void ScopedDispatch_Run_140BB20C0(DispatchCtx* ctx, void* a2, void* a3, void* a4);

static FORCEINLINE void SetEntState(ScopedEnt* ent, s32 state)
{
    if (ent->m_nState != state)
    {
        s16 idx = ent->m_nDirtyIdx;
        if (idx != -1)
            _InterlockedOr16(&g_pNetGlobals_14D4EC368->m_pDirtyTbl->m_Flags[idx], 0x200);
        ent->m_nState = state;
    }
}

static FORCEINLINE void SetEntFlags(NetFlagsVar* flags, u32 val)
{
    flags->Set(val);
}

// @decomp va=0x140b88de0 symbol=ScopedOwner_Dispatch_140B88DE0 status=cleaned name=ScopedOwner_Dispatch subsys=particles
extern "C" DECOMP_NOINLINE void ScopedOwner_Dispatch_140B88DE0(ScopedOwner* self, void* a2, void* a3, void* a4)
{
    ScopedEnt* ent = self->m_pEnt;
    s32 oldState = ent->m_nState;
    SetEntState(ent, 2);

    NetFlagsVar* flagVar = &self->m_pEnt->m_fFlags;
    u32 oldFlags = flagVar->m_Value;
    bool hadFlag = (oldFlags & 2u) != 0;
    flagVar->Set(oldFlags | 2u);

    DispatchCtx ctx;
    ScopedDispatch_Init_140BAE8A0(self->m_pEnt, self->m_pData, &ctx);
    ScopedDispatch_Run_140BB20C0(&ctx, a2, a3, a4);

    if (!hadFlag)
    {
        NetFlagsVar* fv = &self->m_pEnt->m_fFlags;
        fv->Set(fv->m_Value & ~2u);
    }

    SetEntState(self->m_pEnt, oldState);
}
} // namespace ag_u8
