// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstddef>

// --- Merged from ai_nav_ops.cpp ---
namespace ag_u0 {
// Source Engine: AI child pair lookup helper.

struct AIChildEntry
{
    s16 a;
    s16 b;
};

struct AIChildList
{
    s32 matchVal;         // +0x00
    u8 pad04[0x5c];
    AIChildEntry** items; // +0x60
    u8 pad68[0x10];
    s32 count;            // +0x78
};

// @decomp va=0x140f29800 symbol=AI_FindChildPair status=cleaned name=sub_140f29800 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE AIChildEntry* AI_FindChildPair(const AIChildList* self, s32 target)
{
    for (s32 i = 0; i < self->count; ++i)
    {
        AIChildEntry* e = self->items[i];
        s16 v = (self->matchVal == e->a) ? e->b : e->a;
        if (v == target)
            return e;
    }
    return nullptr;
}
} // namespace ag_u0

// --- Merged from ai_nav_ops_10.cpp ---
namespace ag_u1 {
// Source Engine server AI: entity handle and state predicate helpers.

namespace AgW4nAiPreds
{
struct EntInfo48
{
    u8* entity;
    u32 serial;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");

struct OwnerVtbl
{
    u8 pad00[0x3F0];
    u8* (*GetTarget)(void* self);
    u8 pad3F8[0xA60 - 0x3F8];
    u8* (*GetInventory)(void* self);
};

struct TargetVtbl
{
    u8 pad00[0x470];
    s32 (*GetState)(void* self);
};

struct TaskData
{
    u8 pad00[0xF8];
    s32 fieldF8;
};

struct TaskObj
{
    u8 pad00[0x18];
    s32 type18;
    u8 pad1C[0x24];
    TaskData* data;
};

struct NPC
{
    u8 pad00[0xDC0];
    u8 flagDC0;        // +0xDC0
    u8 padDC1[0x5A4E - 0xDC1];
    u8 flag5A4E;       // +0x5A4E
    u8 pad5A4F[0x5C28 - 0x5A4F];
    TaskObj* task5C28; // +0x5C28
    u8 pad5C30[0x5D7C - 0x5C30];
    u32 handle5D7C;    // +0x5D7C
};

extern "C" EntInfo48 g_EntList_14241F1A8[];

static FORCEINLINE u8* ResolveHandleCheck(u32 handle)
{
    u32 tmp;
    _addcarry_u32(0, handle, 0, &tmp);
    if (handle != 0xFFFFFFFFu)
    {
        EntInfo48& s = g_EntList_14241F1A8[static_cast<u16>(handle)];
        if (s.serial == (handle >> 16))
            return s.entity;
    }
    return nullptr;
}
} // namespace AgW4nAiPreds

using namespace AgW4nAiPreds;

// @decomp va=0x140edb700 size=122 status=cleaned symbol=AI_HasFlaggedSlot0_140EDB700 name=sub_140edb700 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_HasFlaggedSlot0_140EDB700(u8* self)
{
    u8* target = (*reinterpret_cast<OwnerVtbl**>(self))->GetTarget(self);
    if (target && (*reinterpret_cast<TargetVtbl**>(target))->GetState(target) == 1)
    {
        u8* inv = (*reinterpret_cast<OwnerVtbl**>(self))->GetInventory(self);
        u8* ent = ResolveHandleCheck(*reinterpret_cast<u32*>(inv + 0x44));
        if (ent && ent[0x2215])
            return true;
    }
    return false;
}

// @decomp va=0x140ed66e0 size=101 status=cleaned symbol=AI_CanEnterState_140ED66E0 name=sub_140ed66e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CanEnterState_140ED66E0(NPC* self)
{
    if (!self->flag5A4E)
        return false;
    TaskObj* task = self->task5C28;
    if (task->data->fieldF8)
    {
        switch (task->type18)
        {
        case 5:
        case 6:
        case 7:
            return false;
        default:
            break;
        }
    }
    if (self->flagDC0 && ResolveHandleCheck(self->handle5D7C))
        return false;
    return true;
}
} // namespace ag_u1

// --- Merged from ai_nav_ops_3.cpp ---
namespace ag_u2 {
// Source Engine AI and navigation: exact leaf lookup helpers.

namespace
{
struct TableEntry
{
    s32         id;
    u32         pad_04;
    const char* name;
};
static_assert(sizeof(TableEntry) == 0x10, "TableEntry size");
} // namespace

extern "C" {
extern TableEntry g_Table_14172bb20[16];
}

// @decomp va=0x140efc8c0 symbol=sub_140efc8c0 status=cleaned name=sub_140efc8c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* sub_140efc8c0(s32 id)
{
    s32 lo = 0;
    s32 hi = 15;
    while (lo <= hi)
    {
        s32 mid = (hi + lo) / 2;
        s32 val = g_Table_14172bb20[mid].id;
        if (id == val)
            return g_Table_14172bb20[mid].name;
        if (id > val)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return "unsupported";
}
} // namespace ag_u2

// --- Merged from ai_nav_ops_4.cpp ---
namespace ag_u3 {
// Source Engine AI and navigation state helpers (default flags).

namespace
{
struct NavRecord
{
    s32   id;
    u8    pad_04[0x80];
    float validUntil;
};

struct NavRecordList
{
    u8          pad_00[0x1068];
    s32         count;
    NavRecord** records;
};

struct NavigatorRef
{
    u8             pad_00[0x38];
    NavRecordList* list;
};

struct Behavior
{
    struct Methods
    {
        void* slots[18];
        void(__fastcall* Shutdown)(Behavior*);
    }* methods;
};

struct EnemyMemory
{
    u8 pad_00[0x538];
    u8 lock[40];
};

struct BaseNPC
{
    struct Methods
    {
        void* slots[387];
        void(__fastcall* DisableBehavior)(BaseNPC*, bool);
    }* methods;
    u8            pad_08[0x5a08];
    Behavior**    behaviors5a10;
    u8            pad_5a18[0x10];
    s32           behaviorCount5a28;
    u8            pad_5a2c[0x11c];
    EnemyMemory*  enemyMemory5b48;
    u8            pad_5b50[0xd8];
    NavigatorRef* navigator5c28;
    u8            pad_5c30[0x1c4];
    s32           record5df4;
    u8            pad_5df8[0x05];
    bool          shuttingDown5dfd;
};

struct Globals
{
    u8    pad_00[0x10];
    float time;
};
} // namespace

extern "C" {
extern Globals*  g_pGlobals_14d4ec368;
extern NavRecord g_DefaultNavRecord_14d4ec400;

__declspec(dllimport) void EnterCriticalSection(void*);
__declspec(dllimport) void LeaveCriticalSection(void*);
void __fastcall sub_140cd5400(BaseNPC* self);
}

// @decomp va=0x140ede580 symbol=shared_vfunc_ede580 status=cleaned name=shared_vfunc_ede580 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void shared_vfunc_ede580(BaseNPC* self)
{
    if (self->enemyMemory5b48)
    {
        EnterCriticalSection(self->enemyMemory5b48->lock);
        for (s32 i = 0; i < self->behaviorCount5a28; ++i)
        {
            Behavior* behavior = self->behaviors5a10[i];
            behavior->methods->Shutdown(behavior);
        }
        LeaveCriticalSection(self->enemyMemory5b48->lock);
        if (self->enemyMemory5b48)
        {
            EnterCriticalSection(self->enemyMemory5b48->lock);
            if (!self->shuttingDown5dfd)
                self->methods->DisableBehavior(self, false);
            sub_140cd5400(self);
            return LeaveCriticalSection(self->enemyMemory5b48->lock);
        }
    }
    return sub_140cd5400(self);
}
} // namespace ag_u3

// --- Merged from ai_nav_ops_5.cpp ---
namespace ag_u4 {
// Source Engine AI navigation, schedule, pathing, and scripted animation helpers.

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

struct GlobalsBase
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct Vec3
{
    float x, y, z;
};

struct PathTreeNode
{
    u16 left;   // +0x00
    u16 right;  // +0x02
    u16 parent; // +0x04
};

struct PathEntry
{
    u8  pad_00[0x28];
    s32 visited; // +0x28
    u32 pad_2c;
};
static_assert(sizeof(PathEntry) == 0x30, "PathEntry size");

struct NavCtx
{
    struct Vtbl
    {
        void* slots[4];
        bool (__fastcall* SetGoal)(void* self, const void* spec, s32 flags); // +0x20
    }* vtbl;
    u8    pad_08[0x38];
    u8*   goalState; // +0x40
};

struct NavGoalState
{
    u8    pad_00[0x10];
    u8*   pathHead;   // +0x10
    u8    pad_18[0x40];
    float startTime;  // +0x58
    s32   goalFlags;  // +0x5c
    u8    pad_60[0x3c];
    s32   field9c;    // +0x9c
    s32   fieldA0;    // +0xa0
    u8    pad_a4[0x28];
    s32   fieldCC;    // +0xcc
    u8    pad_d0[0x10];
    Vec3  goalPos;    // +0xe0
    u8    pad_ec[0x0c];
    s32   goalState;  // +0xf8
    u32   pad_fc;
    float goalTime;   // +0x100
};

struct NavHint
{
    u8  pad_00[0x14];
    s32 nodeCount; // +0x14
    s32 types[1];  // +0x18 (stride 8)
};

struct NavBehavior
{
    u8            pad_00[0x08];
    u8*           npc;      // +0x08
    u8            pad_10[0x30];
    NavGoalState* state;    // +0x40
    u8            pad_48[0x20];
    u8**          ppPath;   // +0x68
    u8            pad_70[0x04];
    s32           field74;  // +0x74
    s32           field78;  // +0x78
};

struct GoalSpec
{
    s32   type;      // +0x00
    Vec3  pos;       // +0x04
    s32   flags;     // +0x10
    s32   activity;  // +0x14
    s32   field18;   // +0x18
    float field1c;   // +0x1c
    float field20;   // +0x20
    s32   field24;   // +0x24
    u64   mask28;    // +0x28
};
static_assert(sizeof(GoalSpec) == 0x30, "GoalSpec size");

struct NPCVtbl
{
    void* slots[218];
    bool (__fastcall* IsAlive)(void* self);                          // +0x6d0
    void* slots2[34];
    void (__fastcall* OnBoolChanged)(void* self, bool* pField);      // +0x7e8
    void* slots3[133];
    void (__fastcall* SetOwner)(void* self, void* attacker);         // +0xc18
    void* slots4[12];
    s32 (__fastcall* GetActivity)(void* self, s32 act);              // +0xc80
    void* slots5[20];
    void (__fastcall* ClearState)(void* self, s32 arg);              // +0xd28
    void (__fastcall* SetActivity)(void* self, s32 act);             // +0xd30
};
static_assert(offsetof(NPCVtbl, SetOwner) == 0xc18, "SetOwner");
static_assert(offsetof(NPCVtbl, GetActivity) == 0xc80, "GetActivity");
static_assert(offsetof(NPCVtbl, ClearState) == 0xd28, "ClearState");
static_assert(offsetof(NPCVtbl, SetActivity) == 0xd30, "SetActivity");

struct BaseNPC
{
    NPCVtbl* vtbl;
    u8      pad_08[0x78];
    float   fl80;           // +0x80
    u8      pad_84[0x284];
    u8      moveType308;    // +0x308
    u8      pad_309[0x07];
    u32     hParent310;     // +0x310
    u8      pad_314[0x17c];
    u8*     pField490;      // +0x490
    u8      pad_498[0x01];
    bool    bDead499;       // +0x499
    u8      pad_49a[0x54fa];
    s32     i5994;          // +0x5994
    u8      pad_5998[0x9c];
    u32     flags5a34;      // +0x5a34
    u8      pad_5a38[0x4c];
    s32     state5a84;      // +0x5a84
    u8      pad_5a88[0x08];
    s32     i5a90;          // +0x5a90
    u8      pad_5a94[0x03];
    bool    b5a97;          // +0x5a97
    u8      pad_5a98[0xa8];
    s32     typeIdx5b40;    // +0x5b40
    u8      pad_5b44[0xb8];
    u32     flags5bfc;      // +0x5bfc
    u8      pad_5c00[0x28];
    NavCtx* nav5c28;        // +0x5c28
    u8      pad_5c30[0xd8];
    float   lastAlert5d08;  // +0x5d08
    u8      pad_5d0c[0xf6];
    bool    b5e02;          // +0x5e02
    u8      pad_5e03[0x1d];
    u8      aiSched5e20[1]; // +0x5e20
    u8      pad_5e21[0x5d5];
    bool    b63f6;          // +0x63f6
    u8      pad_63f7[0x06];
    bool    b63fd;          // +0x63fd
};

struct AttackerVtbl
{
    void* slots[93];
    bool (__fastcall* IsAlive)(void* self);                // +0x2e8
    void* slots2[214];
    bool (__fastcall* IsAllyOf)(void* self, BaseNPC* npc); // +0x9a0
};

struct AttackerEnt
{
    AttackerVtbl* vtbl;
};

struct PathNode
{
    Vec3      pos;     // +0x00
    u32       pad_0c;
    u32       pad_10;
    u32       pad_14;
    u32       pad_18;
    u32       pad_1c;
    u32       flags;   // +0x20
    s32       type;    // +0x24
    PathNode* next;    // +0x28
};

struct TakeDamageInfo
{
    u8  pad_00[0x2c];
    u32 hAttacker; // +0x2c
    u8  pad_30[0x1c];
    u32 flags;     // +0x4c
};

struct SchedEvent
{
    s32   type;
    float value;
};

struct ConVarInt
{
    u8  pad_00[0x6c];
    s32 val; // +0x6c
};

struct PoolNode
{
    s32       handle; // +0x00
    s32       index;  // +0x04
    u32       pad_08;
    u32       x;      // +0x0c
    u32       y;      // +0x10
    u32       z;      // +0x14
    u64       pad_18;
    u64       pad_20;
    u64       pad_28;
    PoolNode* prev;   // +0x30
    PoolNode* next;   // +0x38
};

struct PoolOwner
{
    struct Vtbl
    {
        void* slots[7];
        u8*   nodeData; // +0x38
    }* vtbl;
    u8        pad_08[0x48];
    u8        pool[0x18]; // +0x50
    PoolNode* head;       // +0x68
    PoolNode* tail;       // +0x70
    u8        pad_78[0x08];
    u64       count;      // +0x80
    u8        pad_88[0x28];
    u32*      bits;       // +0xb0
};

struct PoolRef
{
    PoolOwner* owner;
    PoolNode*  node;
};

struct ActorHandle
{
    u8  pad_00[0x08];
    s32 handle; // +0x08
};

struct NPCTypeInfo
{
    u8  pad_00[0x19ac];
    s32 i19ac;   // +0x19ac
    u8  pad_19b0[0x9f];
    u8  b1a4f;   // +0x1a4f
    u8  pad_1a50[0x3c0];
};
static_assert(sizeof(NPCTypeInfo) == 0x1e10, "NPCTypeInfo size");
} // namespace

extern "C" {
extern EntityEntry g_EntityList[];             // 0x14241f1a8
extern GlobalsBase* g_pServerGlobals_14D4EC368;                // 0x14d4ec368
extern u16 g_pathRoot;                         // 0x1427bf0f0
extern s32 g_pathClearCount;                   // 0x1427c12d8
extern PathEntry* g_pPathEntries;              // 0x1427bf0d8
extern s32 g_navClearA;                        // 0x14d4ecf9c
extern s32 g_navClearB;                        // 0x165db1598
extern u64 g_navClearArr[8];                   // 0x14d4ecf40
extern ConVarInt* g_pAiDebugVar;               // 0x1427c3148
extern u8 g_activityTable[];                   // 0x165c4ef30
extern NPCTypeInfo* g_pNpcTypeInfo;            // 0x165e4b850
extern u64 g_goalDefaultMask;                  // 0x141323818

PathTreeNode* __fastcall sub_140f40580(void* unused, u16 idx);
void __fastcall sub_140ede400(BaseNPC* self, const SchedEvent* ev);
void __fastcall sub_140f0c730(u8* aiSched);
AttackerEnt* __cdecl sub_140ea5420();
void __fastcall sub_140ebae10(BaseNPC* self, float a, float b);
s32 __fastcall sub_140e96610(BaseNPC* self, s32 act, s32 flag);

bool __fastcall sub_140ed66e0(BaseNPC* self);
const char* __fastcall sub_140b4ccf0(BaseNPC* self, s32 idx);
const char* __fastcall sub_140b61e30(BaseNPC* self);
void __cdecl sub_1408ddb70(const char* fmt, ...);
void __fastcall sub_140e8ffc0(BaseNPC* self, void* refA, void* refB, void* outA, void* outB);
void __fastcall sub_140e96d60(BaseNPC* self, s32 a, s32 b, s32 c, s32 d);
void __fastcall sub_140eb9860(BaseNPC* self);
s32 __fastcall sub_140b48740(BaseNPC* self, const char* seq);
void __fastcall sub_140cc9420(BaseNPC* self);
void __fastcall sub_140b455d0(BaseNPC* self, s32 seq, void* outA, void* outB, float blend);

PoolOwner* __fastcall sub_140eeb4a0(void* a, void* b, s32 c);
s32 __fastcall sub_140eeb420(void* a, PoolOwner* owner);
PoolNode* __fastcall sub_140f400a0(u8* pool);
void __fastcall sub_140f40030(u8* pool, PoolNode* node);

bool __fastcall sub_140ce36b0(const char* a, const char* b);
void __fastcall sub_140e8f860(BaseNPC* self, s32 flag);
void __fastcall sub_140ec7720(BaseNPC* self, void* entry);
void __fastcall sub_140d00790(u8* ent);

void __fastcall sub_140f1a070(NavBehavior* self);
void __fastcall sub_140cbcbb0(u8* path);
void __fastcall sub_140c96640(NavGoalState* state, s32 arg);

void __fastcall sub_140b5cec0(BaseNPC* self, float t, s32 flag);
void __fastcall sub_140bb4bc0(void* unused, BaseNPC* self, const TakeDamageInfo* info);
s32 __fastcall sub_140ccebd0(BaseNPC* self, s32 act);
void __fastcall sub_140cced40(BaseNPC* self, s32 idx, float a, float b);
void __fastcall sub_140cd6cf0(BaseNPC* self, const TakeDamageInfo* info);
void __fastcall sub_140d03e70(BaseNPC* self);
}

static FORCEINLINE bool StrEq(const char* a, const char* b)
{
    if (a == b)
        return true;
    if (!a || !b)
        return false;
    return sub_140ce36b0(a, b);
}


// @decomp va=0x140ef3320 symbol=shared_vfunc_ef3320 status=cleaned name=shared_vfunc_ef3320 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void shared_vfunc_ef3320(BaseNPC* self, const SchedEvent* ev)
{
    if (ev->type != 3)
    {
        sub_140ede400(self, ev);
        return;
    }

    if (g_pAiDebugVar->val != 0)
    {
        sub_140f0c730(self->aiSched5e20);
        if (self->i5994 != 4)
            self->i5994 = 3;
        return;
    }

    if (static_cast<s32>(ev->value) == 1)
    {
        AttackerEnt* attacker = sub_140ea5420();
        if (!attacker || !attacker->vtbl->IsAlive(attacker) || attacker->vtbl->IsAllyOf(attacker, self))
        {
            sub_140f0c730(self->aiSched5e20);
            if (self->i5994 != 4)
                self->i5994 = 3;
            return;
        }

        float now = g_pServerGlobals_14D4EC368->curtime;
        if (now - self->lastAlert5d08 > 8.0f)
        {
            self->lastAlert5d08 = now;
            sub_140ebae10(self, 2.0f, 0.0f);
            s32 act = sub_140e96610(self, self->b63fd ? 0x4a : 2, 0);
            self->vtbl->SetActivity(self, act);
            return;
        }
        sub_140f0c730(self->aiSched5e20);
        if (self->i5994 != 4)
            self->i5994 = 3;
        return;
    }

    self->vtbl->SetActivity(self, 2);
    sub_140ebae10(self, 2.0f, 0.0f);
}
} // namespace ag_u4

// --- Merged from ai_nav_ops_6.cpp ---
namespace ag_u5 {
// Source Engine AI schedule bitfield helper.

namespace
{
struct BitsetEnt
{
    u8  pad_00[0x5a34];
    u32 bits[3];
};
} // namespace

// @decomp va=0x140e88240 symbol=AI_ClearScheduleBit_ag status=cleaned name=sub_140e88240 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ClearScheduleBit_ag(BitsetEnt* self, s32 bit)
{
    s32 word = bit >> 5;
    s32 mask = 1 << (bit & 31);
    self->bits[word] &= ~mask;
}
} // namespace ag_u5

// --- Merged from ai_nav_ops_7.cpp ---
namespace ag_u6 {
// Source Engine AI: zero-call 3D plane-projected squared distance helper.

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
};
} // namespace

// @decomp va=0x140f05710 symbol=PlaneProjectedDistSq_140F05710 status=cleaned name=sub_140f05710 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float PlaneProjectedDistSq_140F05710(const Vec3* a, const Vec3* b, const Vec3* n)
{
    float da = n->x * a->x + n->y * a->y + n->z * a->z;
    float db = b->x * n->x + b->y * n->y + b->z * n->z;
    float dx = (b->x - n->x * db) - (a->x - n->x * da);
    float dy = (b->y - n->y * db) - (a->y - n->y * da);
    float dz = (b->z - n->z * db) - (a->z - n->z * da);
    return dy * dy + dx * dx + dz * dz;
}
} // namespace ag_u6

// --- Merged from ai_nav_ops_8.cpp ---
namespace ag_u7 {
// Source Engine server AI: handle-validated notification helper.

namespace
{
struct EntSlot_am
{
    void* ent;
    u32   serial;
    u32   pad0c;
    u8    pad10[0x20];
};
static_assert(sizeof(EntSlot_am) == 0x30, "EntSlot_am size");
} // namespace

extern "C" {
extern EntSlot_am g_entList_14241f1a8[];
}

static FORCEINLINE u8* GetEnt_am(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntSlot_am* e = &g_entList_14241f1a8[h & 0xffffu];
    return (e->serial == (h >> 16)) ? static_cast<u8*>(e->ent) : nullptr;
}

// @decomp va=0x140e97910 symbol=shared_vfunc_e97910 status=cleaned name=shared_vfunc_e97910 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void shared_vfunc_e97910(u8* self, u8* other)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x310);
    if (GetEnt_am(h))
    {
        u8* ent = GetEnt_am(h);
        typedef void (__fastcall* NotifyFn)(u8*, u8*);
        reinterpret_cast<NotifyFn>((*reinterpret_cast<void***>(ent))[0x408 / 8])(ent, other);
    }
    if (other[0x308] == 7)
        self[0x63f2] = 1;
}
} // namespace ag_u7

// --- Merged from ai_nav_ops_9.cpp ---
namespace ag_u8 {
// Server AI timed target detach helper.

namespace AgW4mAiDetach
{
struct EntInfo48
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");

struct GlobalVars
{
    u8 pad00[0x10];
    f32 curtime;
};

struct TargetVtbl
{
    u8 pad00[0x230];
    void (*OnDetach)(void* self);
};

struct TargetEnt
{
    TargetVtbl* vtbl;
};

struct TimedEnt
{
    u8 pad00[0xb68];
    u32 m_hTarget;
    f32 m_flNextTime;
};

extern "C" EntInfo48 g_EntList_14241F1A8[];
extern "C" GlobalVars* g_pGlobals_14D4EC368;

static FORCEINLINE TargetEnt* ResolveEntDoor(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfo48* e = &g_EntList_14241F1A8[h & 0xffffu];
    return (e->m_nSerial == (h >> 16)) ? static_cast<TargetEnt*>(e->m_pEntity) : nullptr;
}
} // namespace AgW4mAiDetach

using namespace AgW4mAiDetach;

// @decomp va=0x140efd7e0 symbol=TimedEnt_Detach_140EFD7E0 status=cleaned name=sub_140efd7e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void TimedEnt_Detach_140EFD7E0(TimedEnt* self, f32 delay)
{
    u32 h = self->m_hTarget;
    if (ResolveEntDoor(h))
    {
        TargetEnt* t = ResolveEntDoor(h);
        t->vtbl->OnDetach(t);
    }
    GlobalVars* g = g_pGlobals_14D4EC368;
    self->m_hTarget = 0xffffffffu;
    self->m_flNextTime = delay + g->curtime;
}
} // namespace ag_u8
