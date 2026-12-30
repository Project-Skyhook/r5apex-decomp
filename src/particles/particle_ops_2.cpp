// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"
#include <cmath>
#include <cstring>
#include <intrin.h>
#include <string.h>

// --- Merged from particle_ops_28.cpp ---
namespace ag_u0 {
// Source Engine particles, doors, entity attachments, and Squirrel helpers.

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
    u8              pad_00[0x10];
    float           curtime; // +0x10
    u8              pad_14[0x64];
    DirtyFlagTable* dirty;   // +0x78
};

struct Vec3
{
    float x, y, z;
};

struct BaseEntityVtbl
{
    void* slots[174];
    void (__fastcall* OnSlotChanged)(void* self); // +0x570
};

struct BaseEntity
{
    BaseEntityVtbl* vtbl;
    u8    pad_08[0x30];
    void* thinkFn;          // +0x38
    u8    pad_40[0x18];
    s16   m_edictIndex;     // +0x58
    u8    pad_5a[0x84];
    s16   m_modelIndex;     // +0xde
    u8    pad_e0[0x150];
    u32   m_eflags;         // +0x230
    u8    pad_234[0xf4];
    u8    m_bodyData[0x28]; // +0x328
    s32   m_skin;           // +0x350
    u8    m_body;           // +0x354
    u8    pad_355[0x7cf];
    s32   m_controlPtType;  // +0xb24
    s32   m_particleIndex;  // +0xb28
    u8    pad_b2c[0x84c];
    u32   m_hScriptEnt;     // +0x1378
    u8    pad_137c[0x58];
    u32   m_hDoorSound;     // +0x13d4
    u8    pad_13d8[0x2b0];
    u8    m_slotMgr[0x50];  // +0x1688
    u8    m_slotFlags[8];   // +0x16d8
};

struct ItemEntity
{
    struct Vtbl
    {
        void* slots[23];
        void (__fastcall* ActivateOff)(void* self); // +0xb8
        void (__fastcall* ActivateOn)(void* self);  // +0xc0
    }* vtbl;
    u8  pad_08[0x2940];
    u16 m_itemId; // +0x2948
};

struct ItemInfo
{
    u8  pad_00[0x264];
    s32 category; // +0x264
};

struct ItemTableEntry
{
    u64       pad_00;
    u64       pad_08;
    ItemInfo* info; // +0x10
};

struct ParticleAllocResult
{
    void*       pad_00;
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

struct ParticleQueryVtbl
{
    void* slots[4];
    s32 (__fastcall* GetNumEffects)(void* self); // +0x20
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
        s32         intVal;
        float       floatVal;
        u64         u64Val;
    };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQVM
{
    u8     pad_00[0x54];
    s32    stackBaseIdx; // +0x54
    SQVal* stackBase;    // +0x58
    u8     pad_60[0x18];
    u32    top;          // +0x78
    u8     pad_7c[0x0c];
    SQVal* stack;        // +0x88
    u8     pad_90[0x60];
    SQVal  lastErr;      // +0xf0
};

struct GraphOwner
{
    u8  pad_00[0x10];
    u32 count; // +0x10
    u32 count2; // +0x14
};

struct GraphNode
{
    GraphOwner* owner; // +0x00
    GraphNode*  prev;  // +0x08
    GraphNode*  next;  // +0x10
    u8          pad_18[0x18];
    u8          flags; // +0x30
    u8          pad_31[0x07];
    GraphNode*  selfRef; // +0x38
    GraphNode*  edgeA; // +0x40
    GraphNode*  children; // +0x48
    u8          pad_50[0x08];
    GraphNode*  edgeB; // +0x58
};

struct GraphMgr
{
    u8   pad_00[0x2638];
    s32  activeCount;    // +0x2638
    u32  pad_263c;
    GraphNode* active[1]; // +0x2640
};

struct IMemAllocVtbl
{
    void* slots[5];
    void (__fastcall* Free)(void* self, void* ptr); // +0x28
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct ModelWrap
{
    u8    pad_00[0x08];
    u8*   hdr;       // +0x08
    u8*   ext;       // +0x10
    u8    pad_18[0x840];
    void* seqData;   // +0x858
};

struct ExtData
{
    u8  pad_00[0x08];
    u8* entries; // +0x08
    u8  pad_10[0x10];
    s32 count;   // +0x20
};

struct StudioHdrSmall
{
    u8  pad_00[0xc0];
    s32 count;   // +0xc0
    s32 baseOff; // +0xc4
};

FORCEINLINE void MarkDirty(BaseEntity* ent, GlobalsBase* globals)
{
    s16 idx = ent->m_edictIndex;
    if (idx != -1)
        _InterlockedOr16(&globals->dirty->flags[idx], 0x200);
}

FORCEINLINE BaseEntity* GetEntityChecked(u32 h)
{
    if (h != 0xffffffffu)
    {
        EntityEntry* e = &reinterpret_cast<EntityEntry*>(0)[0];
        (void)e;
    }
    return nullptr;
}
} // namespace

extern "C" {
extern EntityEntry g_EntityList_14241F1A8[];          // 0x14241f1a8
extern GlobalsBase* g_pServerGlobals_14D4EC368;             // 0x14d4ec368
extern ParticleQuery* g_pParticleQuery;     // 0x14d4ec378
extern s16 g_spawnTempId;                   // 0x141725748
extern ItemTableEntry* g_pItemTable;        // 0x142391238
extern GraphMgr* g_pGraphMgr;               // 0x14172c018
extern IMemAlloc* g_pMemAlloc;              // 0x14d40b538
extern s32 g_animEpoch;                     // 0x141724334
extern u8 g_animCtx[];                      // 0x14241d000

IMemAlloc* __fastcall CreateGlobalMemAlloc();
ParticleFactory* __cdecl sub_140e36520();
void __fastcall sub_140d37b30(s32 flag, BaseEntity* ent);
void __fastcall sub_140d01340(BaseEntity* ent, const Vec3* origin);
void __fastcall sub_140d018f0(BaseEntity* ent, const Vec3* angles);
void __fastcall sub_140e39180(BaseEntity* ent);
void __fastcall sub_140d743f0(BaseEntity* ent);
void __cdecl sub_1408ddb70(const char* fmt, ...);

float __fastcall sub_140b7a630(BaseEntity* self, float t, s32 a, s32 b);
void __fastcall sub_140b7a1b0(BaseEntity* self, const char* snd, s32 flag);
void __fastcall sub_140b7ac60(BaseEntity* self, float t);
void __fastcall sub_140b7a860(BaseEntity* self, float t, BaseEntity* other);
void __fastcall sub_140ddd200(BaseEntity* soundEnt, BaseEntity* owner);
void __fastcall sub_140b7a5b0(BaseEntity* self);
void __fastcall sub_140b7c160(BaseEntity* self);
void __fastcall sub_140b5cec0(BaseEntity* self, float t, s32 flag);
void __fastcall sub_140b7e6e0(BaseEntity* self, BaseEntity* other, bool flag);

s32 __fastcall sub_140b545f0(u8* slotMgr);
ItemEntity* __fastcall sub_140b53440(BaseEntity* self, s32 slot);
void __fastcall sub_140b53af0(BaseEntity* self, s32 slot);
ItemEntity* __fastcall sub_140b53310(BaseEntity* self, s32 slot);
bool __fastcall sub_140b522d0(BaseEntity* self, ItemEntity* item, bool flag);
ItemEntity* __fastcall sub_140b548e0(BaseEntity* self);
bool __fastcall sub_14101dfa0(ItemEntity* item);
ItemEntity* __fastcall sub_140b536c0(BaseEntity* self, s32 idx);
void __fastcall sub_140b524d0(BaseEntity* self, s32 slot, ItemEntity* item);
void __fastcall sub_141007ad0(ItemEntity* item, s32 flag);

void __fastcall sub_140b72690(u8* bodyData, s32 mode);
void __fastcall sub_140b72a90(u8* bodyData, s32 skin);
void* __fastcall sub_140b38640(BaseEntity* self);
void* __fastcall sub_140b38600(BaseEntity* self);
ItemEntity* __fastcall sub_140bd60b0(BaseEntity* self, s32 modelIdx, void* a, void* b, void* extra);
void __fastcall sub_140b5d5e0(BaseEntity* self, ItemEntity* item);
void __fastcall sub_140cfa4a0(BaseEntity* self, s32 mode, s32 flag);

s32 __fastcall sub_140b1dfa0(SQVM* vm, s32 idx);
void __fastcall sub_1410641b0(SQVM* vm, s32 top);
s32 __fastcall sub_1410651e0(SQVM* vm, const char* msg);

void __fastcall sub_140aa66a0(GraphNode* node);
void __fastcall sub_140f6e480(GraphNode* node);

bool __fastcall sub_14033d9c0(ModelWrap* mdl);
s32 __fastcall sub_14033df50(ModelWrap* mdl);
s32 __fastcall sub_1401d1f60(ModelWrap* mdl);
void __fastcall sub_140b40390(ModelWrap* mdl, s32 idx);
void __fastcall sub_140b401b0(void* entry);
void __fastcall sub_14033e070(ModelWrap* mdl, s32 epoch);
void* __fastcall sub_14033ec70(ModelWrap* mdl);
s32 __fastcall sub_140b40e30(void* seqData, s32 arg2, void* ctx, s32 arg4, ModelWrap* mdl, s32 arg6, void* arg7, s32 arg8, s32 arg9);
}

static FORCEINLINE BaseEntity* EHandleGet(u32 h)
{
    if (h != 0xffffffffu)
    {
        EntityEntry* e = &g_EntityList_14241F1A8[h & 0xffffu];
        u32 ser = h >> 16;
        if (e->serial == ser)
        {
            u8* ent = e->ent;
            if (ent)
                return (e->serial == ser) ? reinterpret_cast<BaseEntity*>(ent) : nullptr;
        }
    }
    return nullptr;
}

static FORCEINLINE float AbsFloat(float v)
{
    double d = static_cast<double>(v);
    u64 bits;
    std::memcpy(&bits, &d, sizeof(bits));
    bits &= 0x7fffffffffffffffull;
    std::memcpy(&d, &bits, sizeof(d));
    return static_cast<float>(d);
}

// @decomp va=0x140b81520 symbol=Particle_CreateAtOrigin_ag status=cleaned name=sub_140b81520 subsys=particles
extern "C" DECOMP_NOINLINE BaseEntity* Particle_CreateAtOrigin_ag(s32 particleIndex, const Vec3* origin, const Vec3* angles)
{
    if (particleIndex < 0 || particleIndex > g_pParticleQuery->vtbl->GetNumEffects(g_pParticleQuery))
    {
        sub_1408ddb70("Invalid particle system index %d", particleIndex);
        return nullptr;
    }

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

    if (ent->m_controlPtType != 2)
    {
        MarkDirty(ent, g_pServerGlobals_14D4EC368);
        ent->m_controlPtType = 2;
    }

    sub_140d01340(ent, origin);
    Vec3 a;
    a.x = angles->x;
    a.y = angles->y;
    a.z = angles->z;
    sub_140d018f0(ent, &a);
    sub_140e39180(ent);
    sub_140d743f0(ent);
    return ent;

fail:
    sub_1408ddb70("Unable to create info_particle_system entity");
    return nullptr;
}





// @decomp va=0x140b5d850 symbol=Entity_ApplyBodyAttachment_ag status=cleaned name=sub_140b5d850 subsys=particles
extern "C" DECOMP_NOINLINE ItemEntity* Entity_ApplyBodyAttachment_ag(BaseEntity* self, s32 mode, s32 skin, bool activateOn, void* extra, bool keepMode)
{
    if (self->m_edictIndex == -1 || (self->m_eflags & 1) != 0)
        return nullptr;

    self->vtbl->OnSlotChanged(self);
    s32 oldBody = self->m_body;
    s32 oldSkin = self->m_skin;
    sub_140b72690(self->m_bodyData, mode);
    sub_140b72a90(self->m_bodyData, skin);
    if ((mode & ~8) != 0)
    {
        s32 mdlIdx = self->m_modelIndex;
        ItemEntity* item = sub_140bd60b0(self, mdlIdx, sub_140b38600(self), sub_140b38640(self), extra);
        if (item)
        {
            sub_140b5d5e0(self, item);
            if (!keepMode)
                sub_140cfa4a0(self, 7, 0);
            if (activateOn)
                item->vtbl->ActivateOn(item);
            else
                item->vtbl->ActivateOff(item);
        }
        else
        {
            sub_140b72690(self->m_bodyData, oldBody);
            sub_140b72a90(self->m_bodyData, oldSkin);
        }
        return item;
    }
    return nullptr;
}
} // namespace ag_u0

// --- Merged from particle_ops_29.cpp ---
namespace ag_u1 {
// Source Engine particles: prop anim cycle sync, map teardown, physics shape query.

namespace
{
struct IMemAllocVtbl
{
    void* slot0;
    void* (__fastcall* Alloc)(void* self, size_t size);       // +0x08
    void* slot10;
    void* slot18;
    void* slot20;
    void  (__fastcall* Free)(void* self, void* ptr);          // +0x28
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct AnimEntityVtbl
{
    void* slots[49];
    void* (__fastcall* GetBaseAnimating)(void* self); // +0x188
};

struct AnimEntity
{
    AnimEntityVtbl* vtbl;
    u8  pad_08[0xfd8];
    s32 sequenceFe0;    // +0xfe0
    u8  pad_fe4[0x1bc];
    void* syncList[8];  // +0x11a0
    s32 syncCount;      // +0x11e0
};

struct PropSyncEntry
{
    s32   propHandle;  // +0x00
    char  seqName[64]; // +0x04
    s32   sequence;    // +0x44
    float startCycle;  // +0x48
    float rate;        // +0x4c
};
static_assert(sizeof(PropSyncEntry) == 0x50, "PropSyncEntry size");

struct AnimBase
{
    u8  pad_00[0x08];
    s32 handle; // +0x08
};

struct RBTreeGlobal
{
    u8* mem;        // +0x00
    u16 capacity;   // +0x08
    u8  pad_0a[0x06];
    s64 allocSize;  // +0x10
    u32 count;      // +0x18
    u16 head;       // +0x1c
    u16 root;       // +0x1e
};

struct ShapeQueryCtx
{
    u8  pad_00[0x04];
    s32 shapeType;       // +0x04
    u8  pad_08[0x18];
    u8  body[0x1460];    // +0x20
    u64 pGeom;           // +0x1480
    s32 hasHit;          // +0x1488
    u8  pad_148c[0x14];
    u8  flagA;           // +0x14a0
    u8  pad_14a1[0xf7];
    u8  flagB;           // +0x1598
    u8  pad_1599[0xf7];
    u8  tail[0x60];      // +0x1690
};

struct Quat
{
    float x, y, z, w;
};

struct ShapeObj
{
    u8   pad_00[0x2e90];
    Quat rot; // +0x2e90
};
} // namespace

extern "C" {
extern IMemAlloc* g_pMemAlloc;      // 0x14d40b538
extern RBTreeGlobal g_partTree;     // 0x14234c0b8

IMemAlloc* __fastcall CreateGlobalMemAlloc();
void __fastcall sub_1401f9c10(char* dst, const char* src, s32 len);
const char* __fastcall sub_140b61e30(AnimEntity* ent);
const char* __fastcall sub_140b4ccf0(AnimEntity* ent, s32 seq);
void __cdecl sub_1408ddb70(const char* fmt, ...);

u16* __fastcall sub_140bcaae0(void* unused, u16 idx);
void __fastcall sub_140bc21e0(void* entry);

void __fastcall sub_140a7dac0(ShapeQueryCtx* ctx);
s32 __fastcall sub_140a906c0(ShapeQueryCtx* ctx, void* outBuf, void* shapeA);
void __fastcall sub_140a746c0(ShapeQueryCtx* ctx, void* outGeom, float x, float y, float z);
void __fastcall sub_140f57f60(ShapeQueryCtx* ctx, void* outGeom, const float* axis);
s32 __fastcall sub_140a91430(ShapeQueryCtx* ctx, void* outResult, s32 flags);
}

// @decomp va=0x140b518f0 symbol=Anim_InitPropCycleSync_ag status=cleaned name=sub_140b518f0 subsys=particles
extern "C" DECOMP_NOINLINE void Anim_InitPropCycleSync_ag(AnimEntity* self, AnimEntity* prop, float startCycle, float rate, const char* seqName)
{
    if (prop && prop->vtbl->GetBaseAnimating(prop))
    {
        IMemAlloc* pMem = g_pMemAlloc;
        if (!pMem)
        {
            pMem = CreateGlobalMemAlloc();
            g_pMemAlloc = pMem;
        }
        PropSyncEntry* entry = static_cast<PropSyncEntry*>(pMem->vtbl->Alloc(pMem, sizeof(PropSyncEntry)));
        if (entry)
            entry->propHandle = -1;
        else
            entry = nullptr;

        AnimBase* anim = static_cast<AnimBase*>(prop->vtbl->GetBaseAnimating(prop));
        entry->propHandle = anim ? anim->handle : -1;
        sub_1401f9c10(entry->seqName, seqName, 64);
        entry->startCycle = startCycle;
        entry->rate = rate;
        entry->sequence = self->sequenceFe0;
        self->syncList[self->syncCount++] = entry;
        return;
    }

    const char* propName = prop ? sub_140b61e30(prop) : "null";
    const char* seqStr = sub_140b4ccf0(self, self->sequenceFe0);
    sub_1408ddb70(
        "\nInitiating anim cycle sync for prop. The prop entity should be a valid animating entity. Entity: %s; PropEntity: %s; Sequence: %s\n",
        sub_140b61e30(self),
        propName,
        seqStr);
}
} // namespace ag_u1

// --- Merged from particle_ops_30.cpp ---
namespace ag_u2 {
// Source Engine entity, Squirrel VM, and damage-info helpers.

extern "C" short _InterlockedOr16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedOr16)
extern "C" short _InterlockedAnd16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedAnd16)

namespace
{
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
    void* activeVM; // +0x4250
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

struct DataTable
{
    s32          count; // +0x00
    u32          pad_04;
    u8*          names; // +0x08 (stride 0x10)
};

struct IModelInfo
{
    virtual void Slot0() = 0;
    virtual void* GetModel(s32 idx) = 0;
    virtual void Slot2() = 0;
    virtual const char* GetModelName(void* model) = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void GetModelBounds(void* model, void* mins, void* maxs) = 0;
};

struct BaseEntity
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    u8 pad_08[0x50];
    s16 edict;              // +0x58
    u8  pad_5a[0x0e];
    const char* modelName;  // +0x68
    u8  pad_70[0x08];
    const char* className;  // +0x78
    u8  pad_80[0x5e];
    s16 modelIndex;         // +0xde
    u8  pad_e0[0x158];
    const char* signifier;  // +0x238
    u8  pad_240[0x08];
    char targetName[0x10];  // +0x248
    u8  pad_258[0xd0];
    u8  collision[0x100];   // +0x328
};
static_assert(offsetof(BaseEntity, edict) == 0x58, "edict");
static_assert(offsetof(BaseEntity, modelName) == 0x68, "modelName");
static_assert(offsetof(BaseEntity, className) == 0x78, "className");
static_assert(offsetof(BaseEntity, modelIndex) == 0xde, "modelIndex");
static_assert(offsetof(BaseEntity, signifier) == 0x238, "signifier");
static_assert(offsetof(BaseEntity, targetName) == 0x248, "targetName");
static_assert(offsetof(BaseEntity, collision) == 0x328, "collision");

struct PlayerEnt
{
    u8  pad_00[0x15a8];
    u8* classInfo; // +0x15a8
    u8  pad_15b0[0x1398];
    u16 w2948;     // +0x2948
};

struct ScriptDmgObj
{
    u8  pad_00[0x08];
    u8* info; // +0x08
};
} // namespace

extern "C" {
__declspec(dllimport) u32 __stdcall GetCurrentThreadId(void);

extern GlobalsBase* g_pServerGlobals_14D4EC368;         // 0x14d4ec368
extern IModelInfo*  g_pModelInfo;       // 0x14d4ec360
extern SQVM*        g_pServerVM;        // 0x14d4ea680
extern SQVM*        g_pClientVM;        // 0x14d4d9700
extern u32          g_MainThreadId;     // 0x1641e443c
extern s32          g_VMThreadSlot[];   // 0x14d4ee8b8
extern s32          g_dbgNameIdx;       // 0x16a307ef4
extern char         g_dbgNameBuf[][0x80]; // 0x16a308230
extern const char*  g_deathPkgNames[6]; // 0x14131b050
extern u8           g_dmgTypeTag[];     // 0x142348d70
extern u8           g_modelCache[];     // 0x1657893a8
extern u8           g_vecZero[16];      // 0x167215060

void __fastcall SQVM_PrintObjVal(SQVM* vm, const SQVal* src, SQVal* dst);       // 0x14109aed0
void __fastcall SQVM_RaiseError(SQVM* vm, const char* fmt, ...);                 // 0x1410833a0
void __fastcall sub_1408ddb70(const char* fmt, ...);                             // 0x1408ddb70
s32  __fastcall sub_140c18a70(void* ctx, const char* name, s32 idx, s32 a4, void* a5); // 0x140c18a70
u16  __cdecl    sub_140c73030(void);                                             // 0x140c73030
s32  __cdecl    sub_14047cbe0(char* buf, size_t sz, const char* fmt, ...);       // 0x14047cbe0
void* __fastcall sub_141056980(void* vm, void* obj, void* tag);                  // 0x141056980
s32  __cdecl    sub_140466d30(const char* a, const char* b);                     // 0x140466d30
char* __cdecl   sub_1411c1a80(char* dst, const char* src, size_t n);             // 0x1411c1a80
void __fastcall sub_140d649b0(BaseEntity* ent);                                  // 0x140d649b0
const char* __fastcall sub_14047bda0(void* cache, const char* name);             // 0x14047bda0
void __fastcall CCollisionProperty__SetCollisionBounds(void* col, const void* mins, const void* maxs); // 0x140b73330
DataTable* __fastcall sub_140b75580(SQVM* vm);                                   // 0x140b75580
bool __fastcall sub_140b373c0(void* tbl, const SQVal* key, SQVal* out);          // 0x140b373c0
void __fastcall sub_140b36b60(void* tbl, const SQVal* key);                      // 0x140b36b60
}

static FORCEINLINE SQVM* GetActiveVM()
{
    u32 side = (GetCurrentThreadId() != g_MainThreadId) ? 1 : 0;
    s32 slot = g_VMThreadSlot[side];
    SQVM* vm = nullptr;
    if (slot != 0)
        vm = *reinterpret_cast<SQVM**>(reinterpret_cast<u8*>(g_VMThreadSlot) + (static_cast<size_t>(side) * 0x200 + slot) * 8);
    if (!vm)
        vm = side ? g_pServerVM : g_pClientVM;
    return vm->rootVM->shared->activeVM ? static_cast<SQVM*>(vm->rootVM->shared->activeVM) : nullptr;
}

static FORCEINLINE void ReleaseSQVal(SQVal* v)
{
    if (v->type & 0x08000000u)
    {
        if (--v->ref->refs == 0)
            v->ref->Release();
    }
}

static FORCEINLINE const char* GetSQStringArg(SQVM* vm, const SQVal* val)
{
    if (val->type == 0x08000010u)
        return val->Text();

    SQVal tmp;
    tmp.type = 0x01000001u;
    tmp.pad_04 = 0;
    tmp.ref = nullptr;
    SQVM_PrintObjVal(vm, val, &tmp);
    SQVM_RaiseError(vm, "wrong argument type, expected '%s' got '%.50s'", "string", tmp.Text());
    ReleaseSQVal(&tmp);
    return nullptr;
}




// @decomp va=0x140b61940 symbol=Entity_SetModelIndex_ag status=cleaned name=sub_140b61940 subsys=particles
extern "C" DECOMP_NOINLINE bool Entity_SetModelIndex_ag(BaseEntity* self, s32 idx)
{
    bool changed = (self->modelIndex != idx);
    if (changed)
    {
        self->v38();
        if (self->modelIndex != static_cast<s16>(idx))
        {
            if (self->edict != -1)
                _InterlockedOr16(&g_pServerGlobals_14D4EC368->dirty->flags[self->edict], 0x200);
            self->modelIndex = static_cast<s16>(idx);
        }

        if (self->edict != -1)
        {
            if (idx > 0)
                _InterlockedOr16(&g_pServerGlobals_14D4EC368->dirty->flags[self->edict], 0x80);
            else
                _InterlockedAnd16(&g_pServerGlobals_14D4EC368->dirty->flags[self->edict], static_cast<short>(0xff7f));
            sub_140d649b0(self);
        }

        void* model = g_pModelInfo->GetModel(idx);
        const char* mname;
        const char* p;
        if (model && (mname = g_pModelInfo->GetModelName(model)) != nullptr && mname[0] != '\0' &&
            (p = sub_14047bda0(g_modelCache, mname)) != nullptr && p[0] != '\0')
        {
            self->modelName = p;
        }
        else
        {
            self->modelName = nullptr;
        }

        if (model)
        {
            u8 mins[16], maxs[16];
            g_pModelInfo->GetModelBounds(model, mins, maxs);
            CCollisionProperty__SetCollisionBounds(self->collision, mins, maxs);
        }
        else
        {
            CCollisionProperty__SetCollisionBounds(self->collision, g_vecZero, g_vecZero);
        }

        self->v40();
        self->v48();
    }
    return changed;
}
} // namespace ag_u2

// --- Merged from particle_ops_31.cpp ---
namespace ag_u3 {
// Source Engine Squirrel array helpers and entity utility functions.

extern "C" short _InterlockedOr16(short volatile* Destination, short Value);
#pragma intrinsic(_InterlockedOr16)

namespace
{
struct RefObj
{
    virtual void Slot0() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct SQVal
{
    u32     type;
    u32     pad_04;
    RefObj* ref;
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQArray
{
    u8     pad_00[0x48];
    SQVal* data; // +0x48
    s32    size; // +0x50
};

struct SQVM
{
    u8     pad_00[0x54];
    s32    stackBase; // +0x54
    SQVal* stack;     // +0x58
    u8     pad_60[0x18];
    s32    top;       // +0x78
};

struct EntityEntry
{
    u8* ent;
    u32 serial;
    u32 pad_0c;
    u8  pad_10[0x20];
};
static_assert(sizeof(EntityEntry) == 0x30, "EntityEntry size");

struct EdictFlags
{
    u8  pad_00[0x40];
    s16 flags[1]; // +0x40
};

struct GlobalsEdict
{
    u8          pad_00[0x78];
    EdictFlags* edicts; // +0x78
};

struct BaseEnt
{
    virtual void v00();
    u8    pad_08[0x50];
    s16   edict;     // +0x58
    u8    pad_5a[0x1d6];
    u32   flags230;  // +0x230
    u8    pad_234[0xd4];
    u8    moveType;  // +0x308
    u8    pad_309[0x97];
    u32   hOwner;    // +0x3a0
    u8    pad_3a4[0x14];
    void* physObj;   // +0x3b8
    u8    pad_3c0[0xa0];
    u32   d460;      // +0x460
    u8    pad_464[0xdd0];
    u32   d1234;     // +0x1234
    u8    pad_1238[0x378];
    u32   hRider;    // +0x15b0
    u8    pad_15b4[0x3b1];
    u8    b1965;     // +0x1965
    u8    pad_1966[0x412a];
    u8    netObj[0x240]; // +0x5a90
    u8    b5cd0;     // +0x5cd0
    u8    pad_5cd1[8];
    u8    b5cd9;     // +0x5cd9
    u8    pad_5cda[6];
    u8    b5ce0;     // +0x5ce0
    u8    b5ce1;     // +0x5ce1
    u8    pad_5ce2[6];
    u8    b5ce8;     // +0x5ce8
    u8    pad_5ce9[0x7bf];
    u32   flags64a8; // +0x64a8
};
static_assert(offsetof(BaseEnt, edict) == 0x58, "edict");
static_assert(offsetof(BaseEnt, hOwner) == 0x3a0, "hOwner");
static_assert(offsetof(BaseEnt, physObj) == 0x3b8, "physObj");
static_assert(offsetof(BaseEnt, d460) == 0x460, "d460");
static_assert(offsetof(BaseEnt, hRider) == 0x15b0, "hRider");
static_assert(offsetof(BaseEnt, b1965) == 0x1965, "b1965");
static_assert(offsetof(BaseEnt, netObj) == 0x5a90, "netObj");
static_assert(offsetof(BaseEnt, b5cd0) == 0x5cd0, "b5cd0");
static_assert(offsetof(BaseEnt, b5ce8) == 0x5ce8, "b5ce8");
static_assert(offsetof(BaseEnt, flags64a8) == 0x64a8, "flags64a8");

struct SlotCtrl
{
    u8       pad_00[0x7c];
    u32      d7c;    // +0x7c
    u8       pad_80[0xc0];
    u32      d140;   // +0x140
    u8       b144;   // +0x144
    u8       pad_145[0x7b];
    BaseEnt* owner;  // +0x1c0
};
static_assert(offsetof(SlotCtrl, owner) == 0x1c0, "owner");

struct Vec3
{
    float x, y, z;
};
} // namespace

extern "C" {
extern EntityEntry   g_EntityList_14241F1A8[];  // 0x14241f1a8
extern GlobalsEdict* g_pGlobalsEdict; // 0x14d4ec368

s32  __fastcall SQVM_RaiseError(SQVM* v, const char* fmt, ...);                 // 0x1410833a0
void __fastcall SQVM_PrintObjVal(SQVM* v, SQVal* val, SQVal* out);              // 0x14109aed0
void __fastcall sub_140b1d320(SQVM* v, SQVal* val);                             // 0x140b1d320
void __fastcall sub_140b1d8c0(SQArray* arr);                                    // 0x140b1d8c0
s32  __fastcall sub_1410651e0(SQVM* v, const char* msg);                        // 0x1410651e0
bool __fastcall sub_1401f9060(const Vec3* v);                                   // 0x1401f9060
void __cdecl    sub_1408ddb70(const char* fmt, ...);                            // 0x1408ddb70
void __fastcall sub_140d01d90(BaseEnt* ent, const Vec3* vel);                   // 0x140d01d90
void __fastcall sub_140b49c90(void* p);                                         // 0x140b49c90
void __fastcall sub_140dbf710(BaseEnt* ent);                                    // 0x140dbf710
void __fastcall sub_140d00790(BaseEnt* ent);                                    // 0x140d00790
void __fastcall sub_140f7b650(SlotCtrl* self, s32 idx);                         // 0x140f7b650
bool __fastcall sub_141013c30(BaseEnt* ent);                                    // 0x141013c30
bool __fastcall sub_141008170(BaseEnt* ent, s32 a2);                            // 0x141008170
void __fastcall sub_140b52170(BaseEnt* self, BaseEnt* item);                    // 0x140b52170
bool __fastcall sub_141007ad0(BaseEnt* item, u8 flag);                          // 0x141007ad0
}

static FORCEINLINE void ReleaseSQVal(SQVal* v)
{
    if ((v->type & 0x08000000u) && --v->ref->refs == 0)
        v->ref->Release();
}

static FORCEINLINE s32 SqBoolRet(s32 r)
{
    return ((r >> 31) & -2) + 1;
}

static FORCEINLINE BaseEnt* GetEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntityEntry* e = &g_EntityList_14241F1A8[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return reinterpret_cast<BaseEnt*>(e->ent);
}

static FORCEINLINE bool IsPlayer(BaseEnt* e)
{
    typedef bool (__fastcall* IsPlayerFn)(BaseEnt*);
    return reinterpret_cast<IsPlayerFn>((*reinterpret_cast<void***>(e))[0x2e8 / 8])(e);
}

static FORCEINLINE void MarkNetDirty(BaseEnt* e)
{
    if (e->edict != -1)
        _InterlockedOr16(&g_pGlobalsEdict->edicts->flags[e->edict], 0x200);
}

static FORCEINLINE void NotifyByte(SlotCtrl* self, u8* pField)
{
    if (*pField)
    {
        typedef void (__fastcall* NotifyFn)(void*, void*);
        void* net = self->owner->netObj;
        reinterpret_cast<NotifyFn>(**reinterpret_cast<void***>(net))(net, pField);
        *pField = 0;
    }
}




// @decomp va=0x140f7aaa0 symbol=SlotCtrl_Reset_ag status=cleaned name=sub_140f7aaa0 subsys=particles
extern "C" DECOMP_NOINLINE void SlotCtrl_Reset_ag(SlotCtrl* self)
{
    NotifyByte(self, &self->owner->b5cd0);
    NotifyByte(self, &self->owner->b5cd9);
    self->d140 = 0xffffffffu;
    self->b144 = 0;
    NotifyByte(self, &self->owner->b5ce8);
    NotifyByte(self, &self->owner->b5ce0);
    NotifyByte(self, &self->owner->b5ce1);

    BaseEnt* owner = self->owner;
    if (static_cast<u8>(owner->flags230 >> 11) & 1)
        sub_140d00790(owner);

    self->d7c = owner->d460;
    for (s32 i = 0; i < 9; ++i)
        sub_140f7b650(self, i);
}


// @decomp va=0x140b52050 symbol=Entity_EquipSlot_ag status=cleaned name=shared_vfunc_b52050 subsys=particles
extern "C" DECOMP_NOINLINE bool Entity_EquipSlot_ag(BaseEnt* self, s32 slot, BaseEnt* item)
{
    if (!item)
        return false;

    typedef u32* (__fastcall* GetSlotsFn)(BaseEnt*);
    typedef bool (__fastcall* CanEquipFn)(BaseEnt*, BaseEnt*, bool);
    typedef void (__fastcall* SetSlotFn)(BaseEnt*, s32, BaseEnt*);

    u32* slots = reinterpret_cast<GetSlotsFn>((*reinterpret_cast<void***>(self))[0xa58 / 8])(self);
    BaseEnt* cur = GetEnt(slots[slot + 0x44 / 4]);
    if (cur && cur->d1234 == 11)
        return false;

    if (cur == item)
    {
        if (sub_141013c30(item))
            return false;
        return sub_141007ad0(item, 0);
    }

    if (!reinterpret_cast<CanEquipFn>((*reinterpret_cast<void***>(self))[0xa18 / 8])(self, item, false))
        return false;
    if (cur && !sub_141008170(cur, 0))
        return false;
    reinterpret_cast<SetSlotFn>((*reinterpret_cast<void***>(self))[0xa40 / 8])(self, slot, item);
    if (static_cast<u32>(*reinterpret_cast<s32*>(reinterpret_cast<u8*>(item) + 0x2750) - 1) > 4u && slot == 0)
        sub_140b52170(self, item);
    return sub_141007ad0(item, cur ? cur->b1965 : 0);
}
} // namespace ag_u3

// --- Merged from particle_ops_32.cpp ---
namespace ag_u4 {
// Source Engine model sequence lookup and player movement offset helpers.

namespace
{
struct AltHdr
{
    u8  pad_00[0xc0];
    s32 count;
};

struct VirtHdr
{
    u8  pad_00[0x20];
    s32 count;
};

struct StudioHdrWrap
{
    void*    p00;
    AltHdr*  p08;
    VirtHdr* p10;
};

struct SeqRec
{
    s32 pad_00;
    s32 off;
};

struct MoveWrap
{
    u8  pad_00[0x08];
    u8* pl;
};
} // namespace

extern "C"
{
extern u32 g_142388368;
extern u32 g_142387ecc;
extern u32 g_142387cac;

StudioHdrWrap* __fastcall sub_140b38a40(void* s);
SeqRec*        __fastcall sub_1401d1f80(StudioHdrWrap* h, s32 i);
}

// @decomp va=0x140b4ccf0 symbol=StudioHdr_GetSeqName_ag status=cleaned name=sub_140b4ccf0 subsys=particles
extern "C" DECOMP_NOINLINE const char* StudioHdr_GetSeqName_ag(void* self, s32 idx)
{
    if (idx == -1)
        return "Not found!";
    if (!sub_140b38a40(self))
        return "No model!";

    const char* out;
    StudioHdrWrap* h = sub_140b38a40(self);
    if (h && idx >= 0)
    {
        s32 c;
        if (!h->p10)
            c = h->p08->count;
        else
            c = h->p10->count;
        if (idx < c)
        {
            SeqRec* r = sub_1401d1f80(h, idx);
            out = reinterpret_cast<const char*>(r) + r->off;
        }
        else
        {
            out = "Unknown";
        }
    }
    else
    {
        out = "Unknown";
    }
    return out;
}

// @decomp va=0x140b8a320 symbol=CGameMovement_vfunc_7_ag status=cleaned name=CGameMovement::vfunc_7 subsys=particles
extern "C" DECOMP_NOINLINE u8* CGameMovement_vfunc_7_ag(MoveWrap* self, bool bAlt)
{
    u8* data = *reinterpret_cast<u8**>(self->pl + 0x5f08);
    u64 off = bAlt
        ? (static_cast<u64>(g_142387ecc) + g_142388368)
        : (static_cast<u64>(g_142387cac) + g_142388368);
    return data + off;
}
} // namespace ag_u4

// --- Merged from particle_ops_33.cpp ---
namespace ag_u5 {
// Source Engine entity, model attachment, AI setting, and decoy helpers.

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

struct EdictFlags
{
    u8  pad_00[0x40];
    s16 flags[1]; // +0x40
};

struct GlobalsEdict
{
    u8          pad_00[0x78];
    EdictFlags* edicts; // +0x78
};

struct IModelInfo
{
    virtual void Slot0() = 0;
    virtual void* GetModel(s32 idx) = 0; // +0x08
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual s32 GetModelType(void* model) = 0; // +0x60
};

struct AISettingsEntry
{
    u8    pad_00[0x19f0];
    s32   lockAttachValid; // +0x19f0
    s32   lockAttach;      // +0x19f4
    u8    pad_19f8[0x410];
    void* kv;              // +0x1e08
};
static_assert(sizeof(AISettingsEntry) == 0x1e10, "AISettingsEntry size");

struct KVNode
{
    u8 pad_00[0x28];
    u8 type; // +0x28
};

struct BaseEnt
{
    virtual void v00();
    u8    pad_08[0x50];
    s16   edict;       // +0x58
    u8    pad_5a[0x67];
    u8    bC1;         // +0xc1
    u8    pad_c2[0x1c];
    s16   modelIdx;    // +0xde
    u8    pad_e0[0x154];
    u32   flags234;    // +0x234
    u8    pad_238[0xd8];
    u32   hMoveParent; // +0x310
    u8    pad_314[0x185];
    u8    b499;        // +0x499
    u8    pad_49a[0x0a];
    u8    b4a4;        // +0x4a4
    u8    pad_4a5[0x10f];
    u32   flags5b4;    // +0x5b4
    u8    pad_5b8[0x6c];
    s32   d624;        // +0x624
    u8    pad_628[0x14];
    u8    b63c;        // +0x63c
    u8    pad_63d[0x8ef];
    s32   attLock;     // +0xf2c
    s32   attChest;    // +0xf30
    s32   cachedModel; // +0xf34
    u8    pad_f38[0xa8];
    s32   seq;         // +0xfe0
    u8    pad_fe4[0x254];
    u8    b1238;       // +0x1238
    u8    pad_1239[0x36f];
    u8*   weapInfo;    // +0x15a8
    u32   hPlayer;     // +0x15b0
    u8    pad_15b4[2];
    u8    b15b6;       // +0x15b6
    u8    pad_15b7;
    u32   hWeapon;     // +0x15b8
    u8    pad_15bc[0x128];
    u32   activeSlots[3]; // +0x16e4
    u8    pad_16f0[0xd64];
    s32   weapState;   // +0x2454
    u8    pad_2458[0x2f8];
    s32   itemType;    // +0x2750
    u8    pad_2754[0x1fc];
    u8    stateFlags[4]; // +0x2950
    u8    pad_2954[0x310d];
    u8    b5a61;       // +0x5a61
    u8    pad_5a62[0xde];
    s32   aiClassIdx;  // +0x5b40
};
static_assert(offsetof(BaseEnt, edict) == 0x58, "edict");
static_assert(offsetof(BaseEnt, bC1) == 0xc1, "bC1");
static_assert(offsetof(BaseEnt, modelIdx) == 0xde, "modelIdx");
static_assert(offsetof(BaseEnt, flags234) == 0x234, "flags234");
static_assert(offsetof(BaseEnt, hMoveParent) == 0x310, "hMoveParent");
static_assert(offsetof(BaseEnt, b499) == 0x499, "b499");
static_assert(offsetof(BaseEnt, b4a4) == 0x4a4, "b4a4");
static_assert(offsetof(BaseEnt, flags5b4) == 0x5b4, "flags5b4");
static_assert(offsetof(BaseEnt, d624) == 0x624, "d624");
static_assert(offsetof(BaseEnt, b63c) == 0x63c, "b63c");
static_assert(offsetof(BaseEnt, attLock) == 0xf2c, "attLock");
static_assert(offsetof(BaseEnt, seq) == 0xfe0, "seq");
static_assert(offsetof(BaseEnt, b1238) == 0x1238, "b1238");
static_assert(offsetof(BaseEnt, weapInfo) == 0x15a8, "weapInfo");
static_assert(offsetof(BaseEnt, hPlayer) == 0x15b0, "hPlayer");
static_assert(offsetof(BaseEnt, hWeapon) == 0x15b8, "hWeapon");
static_assert(offsetof(BaseEnt, activeSlots) == 0x16e4, "activeSlots");
static_assert(offsetof(BaseEnt, weapState) == 0x2454, "weapState");
static_assert(offsetof(BaseEnt, itemType) == 0x2750, "itemType");
static_assert(offsetof(BaseEnt, stateFlags) == 0x2950, "stateFlags");
static_assert(offsetof(BaseEnt, b5a61) == 0x5a61, "b5a61");
static_assert(offsetof(BaseEnt, aiClassIdx) == 0x5b40, "aiClassIdx");

struct DamageInfo
{
    u8  pad_00[0x2c];
    u32 hAttacker; // +0x2c
};
} // namespace

extern "C" {
extern EntityEntry      g_EntityList_14241F1A8[];     // 0x14241f1a8
extern GlobalsEdict*    g_pGlobalsEdict;    // 0x14d4ec368
extern IModelInfo*      g_pModelInfo;       // 0x14d4ec360
extern AISettingsEntry* g_aiSettingsTable;  // 0x165e4b850
extern const char       g_emptyStr[];       // 0x141324120

s32  __fastcall sub_14101b080(BaseEnt* weap, s32 act);                               // 0x14101b080
s32  __fastcall sub_14101aba0(BaseEnt* weap, s32 act);                               // 0x14101aba0
s32  __fastcall sub_140b4c6f0(BaseEnt* self, s32 act, void* a3, s32 a4);             // 0x140b4c6f0
s32  __fastcall sub_140cc8660(BaseEnt* self, s32 seq, s32 desired);                  // 0x140cc8660
void __fastcall sub_140b488b0(BaseEnt* self, s32 seq);                               // 0x140b488b0
const char* __fastcall sub_140b61e30(BaseEnt* self);                                 // 0x140b61e30
void __cdecl    sub_1408ddb70(const char* fmt, ...);                                 // 0x1408ddb70
const char* __fastcall sub_140474ae0(KVNode* kv, const char* name, const char* def); // 0x140474ae0
void __fastcall sub_140bda150(BaseEnt* self, DamageInfo* info);                      // 0x140bda150
void __fastcall sub_140bb4c90(void* a1, BaseEnt* self, DamageInfo* info);            // 0x140bb4c90
bool __fastcall sub_140b52d20(u32* slots, BaseEnt* item);                            // 0x140b52d20
}

static FORCEINLINE BaseEnt* GetEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntityEntry* e = &g_EntityList_14241F1A8[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return reinterpret_cast<BaseEnt*>(e->ent);
}

static FORCEINLINE bool IsPlayer(BaseEnt* e)
{
    typedef bool (__fastcall* IsPlayerFn)(BaseEnt*);
    return reinterpret_cast<IsPlayerFn>((*reinterpret_cast<void***>(e))[0x2e8 / 8])(e);
}

static FORCEINLINE bool IsNPC(BaseEnt* e)
{
    typedef bool (__fastcall* IsNPCFn)(BaseEnt*);
    return reinterpret_cast<IsNPCFn>((*reinterpret_cast<void***>(e))[0x230 / 8])(e);
}

static FORCEINLINE void MarkNetDirty(BaseEnt* e)
{
    if (e->edict != -1)
        _InterlockedOr16(&g_pGlobalsEdict->edicts->flags[e->edict], 0x200);
}


// @decomp va=0x140b4d110 symbol=Entity_UpdateAttachments_ag status=cleaned name=sub_140b4d110 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_UpdateAttachments_ag(BaseEnt* self)
{
    s32 modelIdx = self->modelIdx;
    if (modelIdx == self->cachedModel)
        return;

    typedef s32  (__fastcall* LookupAttFn)(BaseEnt*, const char*);
    typedef bool (__fastcall* BoolFn)(BaseEnt*);
    s32 chest = reinterpret_cast<LookupAttFn>((*reinterpret_cast<void***>(self))[0x1b0 / 8])(self, "CHESTFOCUS");
    s32 lock = reinterpret_cast<LookupAttFn>((*reinterpret_cast<void***>(self))[0x1b0 / 8])(self, "SMART_AMMO_LOCK");
    if (lock <= 0)
    {
        if (IsNPC(self))
        {
            BaseEnt* npc = IsNPC(self) ? self : nullptr;
            s32 idx = npc->aiClassIdx;
            if (g_aiSettingsTable[idx].lockAttachValid > 0)
                lock = g_aiSettingsTable[idx].lockAttach;
        }
        else if (IsPlayer(self))
        {
            lock = chest;
        }
        else if (reinterpret_cast<BoolFn>((*reinterpret_cast<void***>(self))[0x368 / 8])(self))
        {
            lock = reinterpret_cast<LookupAttFn>((*reinterpret_cast<void***>(self))[0x1b0 / 8])(self, "LIGHT");
        }
    }
    self->attLock = lock;
    self->attChest = chest;
    self->cachedModel = modelIdx;
}


// @decomp va=0x140b6a430 symbol=Entity_SelectWeaponSeq_ag status=cleaned name=sub_140b6a430 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_SelectWeaponSeq_ag(BaseEnt* self, void* mods, s32 modCount)
{
    BaseEnt* player = GetEnt(self->hPlayer);
    if (!player || !IsPlayer(player))
        player = nullptr;

    if (self->modelIdx == 0)
        return;

    u32 hw = self->hWeapon;
    BaseEnt* weap = (hw != 0xffffffffu && g_EntityList_14241F1A8[static_cast<u16>(hw)].serial == (hw >> 16)) ? reinterpret_cast<BaseEnt*>(g_EntityList_14241F1A8[static_cast<u16>(hw)].ent) : nullptr;
    s32 act;
    if (player->b5a61)
    {
        act = sub_14101b080(weap, 0x1cc);
    }
    else
    {
        s32 st = weap->weapState;
        s32 want;
        if (st >= 1 && st <= 3 && weap->stateFlags[st - 1])
            want = st + 0x1d0;
        else
            want = 0x1d0;
        act = sub_14101aba0(weap, want);
    }

    s32 seq = sub_140b4c6f0(self, act, mods, modCount);
    if (seq < 0)
        return;

    s32 prev = sub_140cc8660(self, self->seq, seq);
    if (prev >= 0)
        sub_140b488b0(self, prev);

    u8 diff = (prev != seq) ? 1 : 0;
    if (self->b15b6 != diff)
    {
        MarkNetDirty(self);
        self->b15b6 = diff;
    }
}


// @decomp va=0x140b3da50 symbol=AI_GetAssetSetting_ag status=cleaned name=sub_140b3da50 subsys=particles
extern "C" DECOMP_NOINLINE const char** AI_GetAssetSetting_ag(BaseEnt* self, const char** outVal, const char* key)
{
    void* kv = g_aiSettingsTable[self->aiClassIdx].kv;
    if (!kv)
    {
        s32 entIdx = (self->edict != -1) ? self->edict : 0;
        sub_1408ddb70("AI setting not set for '%s' %d", sub_140b61e30(self), entIdx);
        *outVal = g_emptyStr;
        return outVal;
    }

    KVNode* node = KeyValueTree::FindKey<KVNode>(kv, key, false);
    if (!node)
    {
        *outVal = g_emptyStr;
        return outVal;
    }

    if (node->type != 1)
    {
        s32 entIdx = (self->edict != -1) ? self->edict : 0;
        sub_1408ddb70("AI settings value not valid asset for key %s for '%s' %d", key, sub_140b61e30(self), entIdx);
        *outVal = g_emptyStr;
        return outVal;
    }

    *outVal = sub_140474ae0(node, nullptr, g_emptyStr);
    return outVal;
}
} // namespace ag_u5

// --- Merged from particle_ops_34.cpp ---
namespace ag_u6 {
// Source Engine particles: item list processing and ring buffer helpers.

namespace
{
struct Item250_w4j
{
    void* ptr08;
    s32   res10;
    u32   pad0c;
    u8    data18[0x240];
};
static_assert(sizeof(Item250_w4j) == 0x250, "Item250_w4j size");

struct List250_w4j
{
    s32         count;
    u32         pad04;
    Item250_w4j items[1];
};
} // namespace

extern "C" {
extern u8  g_ringBuf_16A303DF0[];
extern s32 g_ringIdx_16981CFF4;
s32 __fastcall ProcessItem_140f65700(void* ptr, void* data);
void* __fastcall RingInit_140b2bd50(s32 idx);
void __fastcall RingFill_140b2cda0(void* self, void* dst, u32 bytes);
void __fastcall DoorDetach_140ddd200(u8* ent, u8* door, u32 zero);
void __fastcall DoorClear_140d7ad70(u8* member);
void __fastcall DoorPost_140cf7b80(u8* door);
}

namespace
{
struct EntSlot_pm
{
    void* ent;
    u32   serial;
    u32   pad0c;
    u8    pad10[0x20];
};
static_assert(sizeof(EntSlot_pm) == 0x30, "EntSlot_pm size");
} // namespace

extern "C" extern EntSlot_pm g_entList_14241f1a8[];

static FORCEINLINE u8* GetEnt_pm(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntSlot_pm* e = &g_entList_14241f1a8[h & 0xffffu];
    return (e->serial == (h >> 16)) ? static_cast<u8*>(e->ent) : nullptr;
}

// @decomp va=0x140f6d300 symbol=ProcessList250_140F6D300 status=cleaned name=sub_140f6d300 subsys=particles
extern "C" DECOMP_NOINLINE void ProcessList250_140F6D300(void* /*self*/, List250_w4j* list)
{
    for (s32 i = 0; i < list->count; ++i)
    {
        void* p = list->items[i].ptr08;
        list->items[i].res10 = ProcessItem_140f65700(p, &list->items[i].data18);
    }
}

// @decomp va=0x140b2d120 symbol=RingGetSlot_140B2D120 status=cleaned name=sub_140b2d120 subsys=particles
extern "C" DECOMP_NOINLINE void* RingGetSlot_140B2D120(u8* self)
{
    if (*reinterpret_cast<s32*>(self) == 0)
        return RingInit_140b2bd50(*reinterpret_cast<s32*>(self + 8));
    g_ringIdx_16981CFF4 = static_cast<s32>(static_cast<u32>(g_ringIdx_16981CFF4 + 1) % 3u);
    RingFill_140b2cda0(self, g_ringBuf_16A303DF0 + static_cast<s64>(g_ringIdx_16981CFF4) * 0x100, 0x100);
    return g_ringBuf_16A303DF0 + static_cast<s64>(g_ringIdx_16981CFF4) * 0x100;
}

// @decomp va=0x140b7a540 symbol=CPropDoor_vfunc_134 status=cleaned name=CPropDoor::vfunc_134 subsys=particles
extern "C" DECOMP_NOINLINE void CPropDoor_vfunc_134(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x13d4);
    if (GetEnt_pm(h))
        DoorDetach_140ddd200(GetEnt_pm(h), self, 0);
    *reinterpret_cast<u32*>(self + 0x13d4) = 0xffffffffu;
    DoorClear_140d7ad70(self + 0x12f8);
    DoorPost_140cf7b80(self);
}
} // namespace ag_u6

// --- Merged from particle_ops_35.cpp ---
namespace ag_u7 {
// Source Engine particles: animation parameter lookup helpers.

namespace AgW4lParticlesAnimParams
{
struct EntInfo_48
{
    void* m_pEntity;
    s32   m_nSerial;
    u32   pad0C;
    u8    pad10[0x20];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

extern "C"
{
    extern EntInfo_48 g_EntList_14241F1A8[];
    s32 sub_140b62790(u8* self, const char* name);
    void sub_140c18ea0(void* ent, const char* name, s32 idx, u32* out);
    bool GetGlobalNetInt_140C19070(const char* name, int id, int* out);
    void sub_140c19110(const char* name, s32 idx, f32* out);
    void sub_140c18f50(void* ent, const char* name, s32 idx, f32* out);
}

static __forceinline void* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
static __forceinline void* ResolveHandleCheck(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgW4lParticlesAnimParams

using namespace AgW4lParticlesAnimParams;

// @decomp va=0x140b62a40 symbol=AnimParam_GetInt_140B62A40 status=cleaned name=sub_140b62a40 subsys=particles
extern "C" DECOMP_NOINLINE u32 AnimParam_GetInt_140B62A40(u8* self, const char* name)
{
    s32 idx = sub_140b62790(self, name);
    if (idx < 0)
        return 0;
    u32 val = 0;
    u32 h = *reinterpret_cast<u32*>(self + 0x49C);
    if (ResolveHandleCheck(h))
        sub_140c18ea0(ResolveHandleCheck(h), name, idx, &val);
    else
        GetGlobalNetInt_140C19070(name, idx, reinterpret_cast<int*>(&val));
    return val;
}

// @decomp va=0x140b62af0 symbol=AnimParam_GetFloat_140B62AF0 status=cleaned name=sub_140b62af0 subsys=particles
extern "C" DECOMP_NOINLINE f32 AnimParam_GetFloat_140B62AF0(u8* self, const char* name)
{
    s32 idx = sub_140b62790(self, name);
    if (idx < 0)
        return 0.0f;
    f32 val = 0.0f;
    u32 h = *reinterpret_cast<u32*>(self + 0x49C);
    if (ResolveHandleCheck(h))
        sub_140c18f50(ResolveHandleCheck(h), name, idx, &val);
    else
        sub_140c19110(name, idx, &val);
    return val;
}
} // namespace ag_u7

// --- Merged from particle_ops_36.cpp ---
namespace ag_u8 {
// Particle animating entity visibility flag check.

namespace AgW4mAnimVis
{
struct EntInfo48
{
    void* ptr;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");
extern "C" EntInfo48 g_EntList_14241F1A8[];

struct AnimVisEnt
{
    u8 pad00[0x310];
    u32 parent310;
    u8 pad314[0xaa8];
    u32 flagsDBC;
    u8 bDC0;
    u8 padDC1[3];
    u8 bDC4;
};
} // namespace AgW4mAnimVis

using namespace AgW4mAnimVis;

// @decomp va=0x140b46cb0 symbol=CheckAnimVisFlags_140B46CB0 status=cleaned name=sub_140b46cb0 subsys=particles
extern "C" DECOMP_NOINLINE bool CheckAnimVisFlags_140B46CB0(AnimVisEnt* self)
{
    if (!self->bDC0)
        return false;
    if (self->bDC4)
        return false;
    u32 f = self->flagsDBC;
    u32 m = f & 0x408u;
    if (m == 0x408u)
        return true;
    if (m == 0)
        return false;
    u32 h = self->parent310;
    u32 tmp;
    _addcarry_u32(0, h, 0, &tmp);
    if (h != 0xffffffffu)
    {
        EntInfo48* e = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (e->serial == (h >> 16) && e->ptr)
            return ((f >> 10) & 1u) != 0;
    }
    return ((f >> 3) & 1u) != 0;
}
} // namespace ag_u8

// --- Merged from particle_ops_37.cpp ---
namespace ag_u9 {
// Particle entity handle predicate helpers.

namespace
{
struct EntInfo48
{
    void* entity;
    u32 serial;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");

struct PredVtbl310
{
    u8 pad[0x310];
    bool (*Check310)(void* self);
};

struct PredVtbl230
{
    u8 pad[0x230];
    bool (*Check230)(void* self);
};

struct PredVtbl5E8
{
    u8 pad[0x5e8];
    bool (*Check5E8)(void* self);
};
} // namespace

extern "C" EntInfo48 g_EntList_14241F1A8[];

static FORCEINLINE void* ResolveHandleCheck(u32 handle)
{
    u32 tmp;
    _addcarry_u32(0, handle, 0, &tmp);
    if (handle != 0xffffffffu)
    {
        EntInfo48& s = g_EntList_14241F1A8[static_cast<u16>(handle)];
        if (s.serial == (handle >> 16))
            return s.entity;
    }
    return nullptr;
}

// @decomp va=0x140b5e520 symbol=ParticleEnt_CheckParent5E8_140B5E520 status=cleaned name=shared_vfunc_b5e520 subsys=particles
extern "C" DECOMP_NOINLINE bool ParticleEnt_CheckParent5E8_140B5E520(u8* self)
{
    u8* ent = static_cast<u8*>(ResolveHandleCheck(*reinterpret_cast<u32*>(self + 0x310)));
    return ent && (*reinterpret_cast<PredVtbl5E8**>(ent))->Check5E8(ent);
}

// @decomp va=0x140bf54d0 symbol=ParticleEnt_CheckHandle67D4_140BF54D0 status=cleaned name=sub_140bf54d0 subsys=particles
extern "C" DECOMP_NOINLINE bool ParticleEnt_CheckHandle67D4_140BF54D0(u8* self)
{
    u8* ent = static_cast<u8*>(ResolveHandleCheck(*reinterpret_cast<u32*>(self + 0x67d4)));
    if (ent && (*reinterpret_cast<PredVtbl310**>(ent))->Check310(ent))
        return *reinterpret_cast<s32*>(ent + 0xb1c) == 2;
    return false;
}

// @decomp va=0x140bf4690 symbol=ParticleEnt_CheckHandle6EF8_140BF4690 status=cleaned name=sub_140bf4690 subsys=particles
extern "C" DECOMP_NOINLINE bool ParticleEnt_CheckHandle6EF8_140BF4690(u8* self)
{
    u8* ent = static_cast<u8*>(ResolveHandleCheck(*reinterpret_cast<u32*>(self + 0x6ef8)));
    return ent && (*reinterpret_cast<PredVtbl230**>(ent))->Check230(ent) && (static_cast<u8>(*reinterpret_cast<u32*>(ent + 0x64a8) >> 11) & 1u);
}
} // namespace ag_u9

// --- Merged from particle_ops_38.cpp ---
namespace ag_u10 {
// Particle object initializer constructor.

namespace AgW4mPartInit
{
#pragma pack(push, 4)
struct InitObj
{
    void* vtbl;
    u32 handle;
    u64 q0c;
    u32 d14;
    u8 pad18[0x28];
    u64 q40;
};
#pragma pack(pop)
static_assert(offsetof(InitObj, q40) == 0x40, "q40 offset");
extern "C" void* g_Vtbl_1414F5C30[];
} // namespace AgW4mPartInit

using namespace AgW4mPartInit;

// @decomp va=0x140bde5f0 symbol=ParticleInit_Ctor_140BDE5F0 status=cleaned name=sub_140bde5f0 subsys=particles
extern "C" DECOMP_NOINLINE InitObj* ParticleInit_Ctor_140BDE5F0(InitObj* self)
{
    volatile InitObj* v = self;
    v->vtbl = g_Vtbl_1414F5C30;
    v->handle = 0xffffffffu;
    v->q0c = 0;
    v->d14 = 0;
    v->q40 = 0;
    return self;
}
} // namespace ag_u10

// --- Merged from particle_ops_39.cpp ---
namespace ag_u11 {
// Particle entity helpers: weapon switch check, name table lookup, playlist float var, and active sub-object lookup.

namespace
{
struct EntInfo48
{
    void* entity;
    u32 serial;
    u8 reserved[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");

struct NameRecord
{
    char name[0x100];
};

struct ConVarInt
{
    u8 pad_00[0x6c];
    s32 value;
};

struct IPlaylistMgr
{
    void** vtbl;
};

struct SubObjVtbl38
{
    u8 pad[0x38];
    bool (*Check38)(void* self);
};

static FORCEINLINE int CompareNoCase(const char* left, const char* right)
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
} // namespace

extern "C" EntInfo48 g_EntInfos_14241F1A8[];
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" NameRecord g_ParticleNames_1694FE7C0[];
extern "C" int g_ParticleNameCount_14D4E6F40;
extern "C" ConVarInt* g_PlaylistWarnCvar_14236eb08;
extern "C" IPlaylistMgr* g_pPlaylistMgr_14d4ec388;
extern "C" float ParseFloat_1411b2850(const char* str, const char** endPtr);

static FORCEINLINE void* ResolveEnt48(u32 handle)
{
    if (handle != ~0u)
    {
        EntInfo48& entry = g_EntInfos_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x140b52400 symbol=ParticleEnt_IsSwitchingWeapon_140B52400 status=cleaned name=IsSwitchingWeapon subsys=particles
extern "C" DECOMP_NOINLINE bool ParticleEnt_IsSwitchingWeapon_140B52400(u8* self, s32 slot)
{
    if (static_cast<u32>(slot) >= 3u)
    {
        Warning_1408DDB70("IsSwitching: Invalid weapon slot specified: %d", slot);
        return false;
    }
    return static_cast<u32>(slot) < 2u && self[0x16d8 + slot] != 0xffu;
}

// @decomp va=0x140bb4e40 symbol=FindParticleName_140BB4E40 status=cleaned name=FindParticleName subsys=particles
extern "C" DECOMP_NOINLINE int FindParticleName_140BB4E40(void*, const char* name)
{
    if (name && *name)
    {
        for (int i = 0; i < g_ParticleNameCount_14D4E6F40; ++i)
        {
            if (!CompareNoCase(g_ParticleNames_1694FE7C0[i].name, name))
                return i;
        }
    }
    return -1;
}

// @decomp va=0x140bb5f90 symbol=GetCurrentPlaylistVarFloat_140BB5F90 status=cleaned name=GetCurrentPlaylistVarFloat subsys=particles
extern "C" DECOMP_NOINLINE float GetCurrentPlaylistVarFloat_140BB5F90(const char* varName, float defaultVal)
{
    using GetVarFn = const char* (*)(void*, const char*);
    using GetCurFn = const char* (*)(void*);
    IPlaylistMgr* mgr = g_pPlaylistMgr_14d4ec388;
    const char* str = reinterpret_cast<GetVarFn>(mgr->vtbl[0x2e0 / 8])(mgr, varName);
    mgr = g_pPlaylistMgr_14d4ec388;
    const char* cur = reinterpret_cast<GetCurFn>(mgr->vtbl[0x2d8 / 8])(mgr);
    (void)cur;
    if (str)
    {
        const char* endPtr;
        float result = ParseFloat_1411b2850(str, &endPtr);
        if (!g_PlaylistWarnCvar_14236eb08->value || *endPtr == '\0')
            return result;
        Warning_1408DDB70(
            "%s( %s, %f ) - Playlist value is not a float - Received (%s)",
            "GetCurrentPlaylistVarFloat",
            varName,
            static_cast<double>(defaultVal),
            str);
    }
    return defaultVal;
}

// @decomp va=0x140bf0530 symbol=ParticleEnt_GetActiveSub3B8_140BF0530 status=cleaned name=sub_140bf0530 subsys=particles
extern "C" DECOMP_NOINLINE void* ParticleEnt_GetActiveSub3B8_140BF0530(u8* self)
{
    u8* ent = static_cast<u8*>(ResolveEnt48(*reinterpret_cast<u32*>(self + 0x3c4)));
    if (ent && ent[0x308] == 7)
    {
        void* sub = *reinterpret_cast<void**>(ent + 0x3b8);
        if (sub && (*reinterpret_cast<SubObjVtbl38**>(sub))->Check38(sub))
            return sub;
    }
    return nullptr;
}
} // namespace ag_u11

// --- Merged from particle_ops_4.cpp ---
namespace ag_u12 {
// Console command handler operating on local player and target entity index.

struct EntInfoSlot
{
    void* m_pEntity;
    u32 m_nSerialNumber;
    u8 pad_0c[0x30 - 0x0c];
};
static_assert(sizeof(EntInfoSlot) == 0x30, "EntInfoSlot size");

struct PlayerObj
{
    u8 pad_00[0x6300];
    s32 m_nState;           // +0x6300
};

struct NetClientList
{
    u8 pad_00[0x3c040];
    PlayerObj* m_Players[1];
};

struct NetGlobals
{
    u8 pad_00[0x34];
    s32 m_nMaxClients;      // +0x34
    u8 pad_38[0x78 - 0x38];
    NetClientList* m_pClients; // +0x78
};

struct CCommand
{
    u8 pad_00[0x04];
    s32 m_nArgc;            // +0x04
    u8 pad_08[0x410 - 0x08];
    const char* m_ppArgv[64]; // +0x410
};

extern "C" s32 g_nLocalPlayerSlot_14D4ECBF4;
extern "C" NetGlobals* g_pNetGlobals_14D4EC368;
extern "C" EntInfoSlot g_EntList_14241F1A8[];
extern "C" const char g_EmptyStr_141324120[];
extern "C" s32 atoi_1411ADD80(const char* s);
extern "C" bool Player_HasTarget_140BF45D0(PlayerObj* player);
extern "C" void Player_ClearTarget_140BF3F80(PlayerObj* player);
extern "C" void Player_SetTarget_140BF3490(PlayerObj* player, void* ent);
extern "C" void Player_OnTargetChanged_140BF4380(PlayerObj* player);

static FORCEINLINE PlayerObj* GetPlayer(s32 index)
{
    if (index > 0)
    {
        PlayerObj* p = nullptr;
        NetGlobals* g = g_pNetGlobals_14D4EC368;
        if (index <= g->m_nMaxClients)
        {
            s16 idx = static_cast<s16>(index);
            if (idx == -1)
                return nullptr;
            p = g->m_pClients->m_Players[idx];
            if (!p || p->m_nState == 2)
                return nullptr;
        }
        return p;
    }
    return nullptr;
}

static FORCEINLINE const char* GetArg(const CCommand* args, s32 idx)
{
    if (idx >= args->m_nArgc)
        return g_EmptyStr_141324120;
    return args->m_ppArgv[idx];
}

// @decomp va=0x140bacc50 symbol=ConCmd_SetTarget_140BACC50 status=cleaned name=ConCmd_SetTarget subsys=particles
extern "C" DECOMP_NOINLINE void ConCmd_SetTarget_140BACC50(const CCommand* args)
{
    PlayerObj* player = GetPlayer(g_nLocalPlayerSlot_14D4ECBF4 + 1);
    s32 entIdx = atoi_1411ADD80(GetArg(args, 1));
    bool hasTarget = Player_HasTarget_140BF45D0(player);
    if (entIdx <= 0)
    {
        if (hasTarget)
            Player_ClearTarget_140BF3F80(player);
    }
    else if (!hasTarget)
    {
        EntInfoSlot* slot = &g_EntList_14241F1A8[static_cast<s64>(entIdx)];
        if (slot && slot->m_pEntity)
        {
            Player_SetTarget_140BF3490(player, slot->m_pEntity);
            Player_OnTargetChanged_140BF4380(player);
        }
    }
}
} // namespace ag_u12

// --- Merged from particle_ops_40.cpp ---
namespace ag_u13 {
// Particle script object allocation helper.

namespace AgW4mPartObjA0
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct SQObjA0;
struct SQStateA0
{
    byte pad00[0x4010];
    void* obj4010;
    byte pad4018[0x270];
    SQObjA0* head;
    byte pad4290[0x1a0];
    int context;
};
struct SQObjA0
{
    void* methods;
    u32 refs;
    u32 pad0c;
    void* weakRef;
    int context;
    u32 pad1c;
    u64 pad20;
    SQObjA0* next;
    SQObjA0* previous;
    SQStateA0* state;
    byte flag40;
    byte pad41[7];
    int ctx48;
    u32 pad4c;
    u64 p50;
    u64 p58;
    int ctx60;
    u32 pad64;
    u64 p68;
    u64 p70;
    void* arg78;
    u64 tag80;
    u64 val88;
    void* ref90;
    u64 z98;
};
static_assert(sizeof(SQObjA0) == 0xa0, "SQObjA0 size");

extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void* ObjA0Methods_1414D6160[];
} // namespace AgW4mPartObjA0

using namespace AgW4mPartObjA0;

// @decomp va=0x140b2eb20 symbol=SQ_NewObjA0_140B2EB20 status=cleaned name=sub_140b2eb20 subsys=particles
extern "C" DECOMP_NOINLINE SQObjA0* SQ_NewObjA0_140B2EB20(SQStateA0* state, void* arg)
{
    Bytes_14D4F3900[state->context] += sizeof(SQObjA0);
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    SQObjA0* obj = static_cast<SQObjA0*>(g_Allocator_14D40B538->Alloc(sizeof(SQObjA0)));
    int context = state->context;
    Total_14D4F38F8 += sizeof(SQObjA0);
    obj->refs = 0;
    obj->weakRef = nullptr;
    obj->context = context;
    obj->methods = ObjA0Methods_1414D6160;
    obj->ctx48 = context;
    obj->p50 = 0;
    obj->p58 = 0;
    obj->ctx60 = context;
    obj->p68 = 0;
    obj->p70 = 0;
    obj->tag80 = 0x1000001;
    obj->val88 = 0;
    static_cast<volatile SQObjA0*>(obj)->next = nullptr;
    obj->arg78 = arg;
    obj->previous = nullptr;
    obj->state = state;
    obj->next = state->head;
    if (state->head)
        state->head->previous = obj;
    state->head = obj;
    _ReadWriteBarrier();
    obj->ref90 = state->obj4010;
    obj->flag40 = 1;
    obj->z98 = 0;
    return obj;
}
} // namespace ag_u13

// --- Merged from particle_ops_41.cpp ---
namespace ag_u14 {
// Particle entity skin lookup and ordered list removal helpers.

namespace AgW4mPartB
{
struct Models { void** methods; };
extern "C" Models* models_14D4EC360;

struct Header
{
    byte pad[0xe0];
    int numSkinRefs, numSkinFamilies, skinOffset;

    const int* SkinNames() const
    {
        const byte* data = reinterpret_cast<const byte*>(this) + skinOffset;
        size_t count = size_t(numSkinRefs) * numSkinFamilies;
        return reinterpret_cast<const int*>((uintptr_t(data) + 2 * count + 3) & ~uintptr_t(3));
    }
};
struct Studio { void* reserved; Header* header; };
struct AnimEnt
{
    byte pad[0xde];
    short model;
    byte pad2[0xfd8 - 0xe0];
    Studio* studio;
};
extern "C" void LockHeader_140B4F170(AnimEnt*);

static FORCEINLINE Studio* GetStudio(AnimEnt* self)
{
    if (!self->studio)
    {
        int idx = self->model;
        if (reinterpret_cast<void* (*)(Models*, int)>(models_14D4EC360->methods[1])(models_14D4EC360, idx))
            LockHeader_140B4F170(self);
    }
    return self->studio;
}

struct EntPtrList
{
    void** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(void* item)
    {
        int index = 0;
        if (index >= count)
            return -1;
        void** iter = entries;
        for (; index < count; ++index, ++iter)
            if (*iter == item)
                return index;
        return -1;
    }
};

struct DelItem { void (**vtbl)(DelItem*, int); };
extern "C" EntPtrList g_Items_165DB2540;
extern "C" void* Move_14119E100(void*, const void*, size_t);
} // namespace AgW4mPartB

using namespace AgW4mPartB;

// @decomp va=0x140b51c60 symbol=Particle_LookupSkin_140B51C60 status=cleaned name=sub_140b51c60 subsys=particles
extern "C" DECOMP_NOINLINE int Particle_LookupSkin_140B51C60(AnimEnt* self, const char* name)
{
    Studio* studio = GetStudio(self);
    if (!studio || !studio->header)
        return -1;
    Header* h = studio->header;
    if (!*name)
        return 0;
    const int* names = h->SkinNames();
    for (int i = 1; i < h->numSkinFamilies; ++i)
    {
        if (!strcmp(reinterpret_cast<const char*>(h) + names[i - 1], name))
            return i;
    }
    return -1;
}

// @decomp va=0x140f63c90 symbol=Particle_RemoveAndDelete_140F63C90 status=cleaned name=sub_140f63c90 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_RemoveAndDelete_140F63C90(DelItem* self)
{
    int index = g_Items_165DB2540.Find(self);
    if (index != -1)
    {
        s64 remaining = g_Items_165DB2540.count - index - 1;
        if (remaining > 0)
            Move_14119E100(&g_Items_165DB2540.entries[index], &g_Items_165DB2540.entries[index + 1], remaining * sizeof(void*));
        --g_Items_165DB2540.count;
    }
    if (self)
        (*self->vtbl)(self, 1);
}
} // namespace ag_u14

// --- Merged from particle_ops_42.cpp ---
namespace ag_u15 {
// Particle entity target handle validation helper.

namespace AgW4mTargetValid
{
struct EntInfo48
{
    void* ptr;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");
extern "C" EntInfo48 g_EntList_14241F1A8[];

struct TargetHolder
{
    u8 pad00[0x67d4];
    u32 target;
};
extern "C" void* TargetCheck_140FD89F0(void* ent);

struct ArrEntVtbl
{
    u8 pad00[0xa60];
    u8* (*GetArr)(void* self);
};
struct ArrEnt { ArrEntVtbl* vtbl; };
} // namespace AgW4mTargetValid

using namespace AgW4mTargetValid;

// @decomp va=0x140bf5480 symbol=Target_IsValid_140BF5480 status=cleaned name=sub_140bf5480 subsys=particles
extern "C" DECOMP_NOINLINE bool Target_IsValid_140BF5480(TargetHolder* self)
{
    u32 h = self->target;
    u32 tmp;
    _addcarry_u32(0, h, 0, &tmp);
    if (h != 0xffffffffu)
    {
        EntInfo48* e = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (e->serial == (h >> 16) && e->ptr)
            return TargetCheck_140FD89F0(e->ptr) != nullptr;
    }
    return false;
}

// @decomp va=0x140b531b0 symbol=ArrEnt_CheckRange_140B531B0 status=cleaned name=sub_140b531b0 subsys=particles
extern "C" DECOMP_NOINLINE bool ArrEnt_CheckRange_140B531B0(ArrEnt* self, s32 idx)
{
    u8* arr = self->vtbl->GetArr(self);
    u32 h = *reinterpret_cast<u32*>(arr + 0x44 + static_cast<s64>(idx) * 4);
    u32 tmp;
    _addcarry_u32(0, h, 0, &tmp);
    if (h != 0xffffffffu)
    {
        EntInfo48* slot = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (slot->serial == (h >> 16) && slot->ptr)
        {
            u32 v = *reinterpret_cast<u32*>(static_cast<u8*>(slot->ptr) + 0x2750);
            if (v >= 1u && v <= 5u)
                return true;
        }
    }
    return false;
}
} // namespace ag_u15

// --- Merged from particle_ops_43.cpp ---
namespace ag_u16 {
// Source Engine particles: fixed-width (32-char) name lookup in 0x20-stride table.

namespace AgW4nPartB5CCB0
{
struct Entry32
{
    u8 pad00[0x10];
    const char* name;
    u8 pad18[0x08];
};
static_assert(sizeof(Entry32) == 0x20, "Entry32 size");

struct Table
{
    u8 pad00[0x98];
    Entry32* entries;
    u8 padA0[0x10];
    int count;
};
} // namespace AgW4nPartB5CCB0

using namespace AgW4nPartB5CCB0;

// @decomp va=0x140b5ccb0 size=149 status=cleaned symbol=ParticleTable_FindName_140B5CCB0 name=sub_140b5ccb0 subsys=particles
extern "C" DECOMP_NOINLINE int ParticleTable_FindName_140B5CCB0(Table* self, const char* target)
{
    int count = self->count;
    for (int i = 0; i < count; ++i)
    {
        const char* rawName = self->entries[i].name;
        const char* name = rawName ? rawName : "";
        s64 rem = 32;
        const char* p = name;
        bool eq = true;
        while (rem > 0)
        {
            u8 c1 = static_cast<u8>(*p);
            --rem;
            if (c1 != static_cast<u8>(target[p - name]))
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
} // namespace ag_u16

// --- Merged from particle_ops_44.cpp ---
namespace ag_u17 {
// Source Engine particles: attribute float getter with handle target lookup.

namespace AgW4nPartBFA710
{
struct HandleEntry
{
    void* ent;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(HandleEntry) == 0x30, "HandleEntry size");

struct OwnerBFA
{
    u8 pad00[0x7A80];
    u32 hTargetA;       // +0x7A80
    u32 hTargetB;       // +0x7A84
};

extern "C"
{
    extern HandleEntry g_EntityList_14241F1A8[];
    s32 FindAttr_140BFA410(void* ctx, bool* outUseB);
    void ReadAttrEnt_140C18F50(void* ent, void* ctx, s32 idx, f32* out);
    void ReadAttrDefault_140C19110(void* ctx, s32 idx, f32* out);
}

static FORCEINLINE void* Resolve(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        HandleEntry* e = &g_EntityList_14241F1A8[static_cast<u16>(h)];
        if (e->serial == (h >> 16))
            return e->ent;
    }
    return nullptr;
}
} // namespace AgW4nPartBFA710

using namespace AgW4nPartBFA710;

// @decomp va=0x140bfa710 size=176 status=cleaned symbol=Owner_GetAttrFloat_140BFA710 name=sub_140bfa710 subsys=particles
extern "C" DECOMP_NOINLINE f32 Owner_GetAttrFloat_140BFA710(OwnerBFA* self, void* ctx)
{
    bool useB;
    s32 idx = FindAttr_140BFA410(ctx, &useB);
    if (idx < 0)
        return 0.0f;
    f32 result = 0.0f;
    void* ent = useB ? Resolve(self->hTargetB) : Resolve(self->hTargetA);
    if (ent)
        ReadAttrEnt_140C18F50(ent, ctx, idx, &result);
    else
        ReadAttrDefault_140C19110(ctx, idx, &result);
    return result;
}
} // namespace ag_u17

// --- Merged from particle_ops_45.cpp ---
namespace ag_u18 {
// Source Engine particles: CEntityBlocker collision predicate.

namespace AgW4nPartBlocker
{
struct Entry { byte* entity; u32 serial; byte reserved[0x24]; };
static_assert(sizeof(Entry) == 0x30, "Entry size");
extern "C" Entry g_Entities_14241F1A8[];

static FORCEINLINE byte* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry* entry = &g_Entities_14241F1A8[u16(handle)];
    if (entry->serial == (handle >> 16))
        return entry->entity;
    return nullptr;
}
} // namespace AgW4nPartBlocker

using namespace AgW4nPartBlocker;

// @decomp va=0x140b86c90 size=183 status=cleaned symbol=CEntityBlocker_ShouldCollide_140B86C90 name=CEntityBlocker::vfunc_18 subsys=particles
extern "C" DECOMP_NOINLINE bool CEntityBlocker_ShouldCollide_140B86C90(byte* entity, byte* other, int group, int mask)
{
    using Query = bool (*)(byte*);
    if ((other && ((*reinterpret_cast<Query**>(other))[0x368 / 8](other)
        || Resolve(*reinterpret_cast<u32*>(entity + 0x3a0)) == other))
        || ((mask & 0xeb0000) && !(*reinterpret_cast<int*>(entity + 0x3a8) & mask)))
        return false;
    if (*reinterpret_cast<int*>(entity + 0x3a4) == 1 && !(mask & 0x4000000))
        return false;
    if (other && !(*reinterpret_cast<volatile u64*>(other + 0xae8) & *reinterpret_cast<u64*>(entity + 0xae8)))
        return false;
    return true;
}
} // namespace ag_u18

// --- Merged from particle_ops_46.cpp ---
namespace ag_u19 {
// Source Engine particles: find first rejecting entity in handle list.

namespace AgW4nPartFindRej
{
struct EntInfo48
{
    u8* entity;
    u32 serial;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");

struct HandleList
{
    u8 pad00[0x08];
    u32 handles[9];
};

extern "C" EntInfo48 g_EntList_14241F1A8[];
extern "C" bool CheckEnt_140B52D20(HandleList* self, u8* ent);

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (handle != 0xFFFFFFFFu)
    {
        EntInfo48& s = g_EntList_14241F1A8[static_cast<u16>(handle)];
        if (s.serial == (handle >> 16))
            return s.entity;
    }
    return nullptr;
}
} // namespace AgW4nPartFindRej

using namespace AgW4nPartFindRej;

// @decomp va=0x140b52db0 size=146 status=cleaned symbol=HandleList_FindRejected_140B52DB0 name=sub_140b52db0 subsys=particles
extern "C" DECOMP_NOINLINE u8* HandleList_FindRejected_140B52DB0(HandleList* self, signed char count)
{
    s64 n = count;
    for (s64 i = 0; i < n; ++i)
    {
        u8* ent = ResolveHandle(self->handles[static_cast<s32>(i)]);
        if (ent && !CheckEnt_140B52D20(self, ent))
            return ent;
    }
    return nullptr;
}
} // namespace ag_u19
