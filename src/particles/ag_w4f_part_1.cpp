// Source Engine particles, activity ops, entity hierarchy, and Squirrel callback helpers.
#include "tier0/platform.h"
#include <intrin.h>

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
extern EntityEntry g_EntityList[];             // 0x14241f1a8
extern GlobalsBase* g_pGlobals;                // 0x14d4ec368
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
        MarkDirty(ent, g_pGlobals);
        ent->m_particleIndex = particleIndex;
    }

    if (ent->m_controlPointType != 2)
    {
        MarkDirty(ent, g_pGlobals);
        ent->m_controlPointType = 2;
    }

    ent->vtbl->SpawnOrInit(ent, owner, spawnFlags);

    if (ent->m_attachmentIndex != attachment)
    {
        MarkDirty(ent, g_pGlobals);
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
        EntityEntry* e = &g_EntityList[value & 0xffffu];
        return (e->serial == (value >> 16)) ? reinterpret_cast<BaseEntity*>(e->ent) : nullptr;
    }
    FORCEINLINE BaseEntity* GetChecked() const
    {
        if (value == 0xffffffffu)
            return nullptr;
        EntityEntry* e = &g_EntityList[GetEntryIndex()];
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
        EntityEntry* entry = &g_EntityList[h & 0xffffu];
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

