// Source Engine particles, doors, entity attachments, and Squirrel helpers.
#include "tier0/platform.h"
#include <cmath>
#include <cstring>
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
extern EntityEntry g_EntityList[];          // 0x14241f1a8
extern GlobalsBase* g_pGlobals;             // 0x14d4ec368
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
        EntityEntry* e = &g_EntityList[h & 0xffffu];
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
        MarkDirty(ent, g_pGlobals);
        ent->m_particleIndex = particleIndex;
    }

    if (ent->m_controlPtType != 2)
    {
        MarkDirty(ent, g_pGlobals);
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




