// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <cstring>
#include <emmintrin.h>

// --- Merged from zqpt_basegrenade_map.cpp ---
namespace src_m0 {
// CBaseGrenade entity datamap field registration.

namespace EntityFields_140B62F30
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

extern "C" Map g_Map_141725840;
extern "C" Map g_Map_141725940;
extern "C" Map g_Map_14172C330;
extern "C" void GrenadeDetonate_140B66650();
extern "C" void GrenadeTouch_140B666A0();
extern "C" void GrenadeThink_140B66F90();
}
using namespace EntityFields_140B62F30;

// @decomp va=0x140b62f30 symbol=GetBaseGrenadeDataMap_140B62F30 status=cleaned name=GetBaseGrenadeDataMap subsys=particles
extern "C" DECOMP_NOINLINE Map* GetBaseGrenadeDataMap_140B62F30(char* storage)
{
    static Names names = { "CBaseGrenade", 12, nullptr, 0, 0, 0 };
    g_Map_141725940.parent = &g_Map_14172C330;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasExploded", 0x24a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 6, "m_doesExplode", 0x24a1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 1, "m_DmgRadius", 0x24a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_detonateLifespan", 0x24a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_igniteDuration", 0x24ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 6, "m_hasGrenadeIgnited", 0x24b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 1, "m_grenadeCreationTime", 0x24b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 3, "m_grenadeCreationOrigin", 0x24b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 10, "m_magneticData", 0x24c4, 1, 2, nullptr, nullptr, nullptr, &g_Map_141725840, 8, 0, 4 },
        { 6, "m_inSolid", 0x24cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 6, "m_alreadyImpacted", 0x24cd, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 3, "m_prevPos", 0x24d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_ziplineGrenadeInitialPosition", 0x24dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_ziplineGrenadeInitialVelocity", 0x24e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 5, "m_ziplineGrenadeState", 0x24f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_ziplineGrenadeAgeDelay", 0x24f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 3, "m_ziplineGrenadeAdjustInitialPosition", 0x24fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_ziplineGrenadeAdjustInitialVelocity", 0x2508, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 1, "m_ziplineGrenadeAdjustHitTime", 0x2514, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 3, "m_ziplineGrenadeAdjustHitPosition", 0x2518, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_ziplineGrenadeAdjustHitNormal", 0x2524, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_ziplineGrenadeExpectedEndPosition", 0x2530, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 31, "m_collisionCallbackTrace", 0x2540, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8 },
        { 1, "m_flDamage", 0x2548, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 13, "m_hThrower", 0x254c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 13, "m_hOriginalThrower", 0x2550, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 5, "m_parentAttachmentType", 0x2f8, 1, 4, "parent_attachment_type", nullptr, nullptr, nullptr, 4, 0, 4 },
        { 6, "m_useScriptOnDamaged", 0x2554, 1, 6, "UseScriptOnDamaged", nullptr, nullptr, nullptr, 1, 0, 1 },
        { 13, "m_launcherOwner", 0x2558, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 0, names.Get(storage, "GrenadeDetonate"), 0, 1, 32, nullptr, nullptr, GrenadeDetonate_140B66650 },
        { 0, names.Get(storage, "GrenadeTouch"), 0, 1, 32, nullptr, nullptr, GrenadeTouch_140B666A0 },
        { 0, names.Get(storage, "GrenadeThink"), 0, 1, 32, nullptr, nullptr, GrenadeThink_140B66F90 },
    };
    g_Map_141725940.count = 32;
    g_Map_141725940.fields = fields + 1;
    return &g_Map_141725940;
}
} // namespace src_m0

// --- Merged from zqpt_bullseye_map.cpp ---
namespace src_m1 {
// Server CNPC_Bullseye datamap field registration.

namespace CNPC_BullseyeDataMap
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct Map;
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};


extern "C" Map g_Map_14172AF80;
extern "C" Map g_Map_14172BF70;
extern "C" byte g_Ops_14238CE08[];
extern "C" void BullseyeThink_140F511C0();
extern "C" void InputTargeted_140F51790();
extern "C" void InputReleased_140F517F0();

static __forceinline void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}

// @decomp va=0x140f4fe00 symbol=GetBullseyeDataMap_140F4FE00 status=cleaned name=GetBullseyeDataMap subsys=particles
extern "C" Map* GetBullseyeDataMap_140F4FE00(char* storage)
{
    static Names names = { "CNPC_Bullseye", 13, nullptr, 0, 0, 0 };
    g_Map_14172BF70.parent = &g_Map_14172AF80;
    static Field fields[] =
    {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hPainPartner", 0x6650, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnTargeted", 0x6658, 1, 22, "OnTargeted", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnReleased", 0x6680, 1, 22, "OnReleased", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMinDistValidEnemy", 0x66a8, 1, 6, "mindist", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPerfectAccuracy", 0x66ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fieldOfViewCos", 0x15f8, 1, 4, "minangle", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAlwaysTransmitToClient", 0x66ad, 1, 6, "alwaystransmit", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "BullseyeThink"), 0, 1, 32, nullptr, nullptr, BullseyeThink_140F511C0 },
        { 0, "InputTargeted", 0, 1, 8, "InputTargeted", nullptr, InputTargeted_140F51790 },
        { 0, "InputReleased", 0, 1, 8, "InputReleased", nullptr, InputReleased_140F517F0 },
    };
    g_Map_14172BF70.count = 10;
    g_Map_14172BF70.fields = fields + 1;
    return &g_Map_14172BF70;
}
}
} // namespace src_m1

// --- Merged from zqpt_collision.cpp ---
namespace src_m2 {
// Particles: finalizes a deferred collision update and updates tree slots.

namespace
{
struct Node
{
    void* links[6];
    int state;
    u16 count, next;
    void* owner;
    Node(void* entity)
    {
        memset(this, 0, 0x34);
        count = 1;
        next = 0xffff;
        owner = entity;
    }
};
struct Tree
{
    byte prefix[0x20];
    Node* nodes;
    byte reserved[0x10];
    int capacity;
    byte pad[0x14];
    void* resizeLock;
};

extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void**);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void**);

struct DirtyList
{
    byte pad[0x18640];
    void* lock;
    byte held[128];
};
struct Collision
{
    void* methods;
    void* owner;
    byte pad[0x21];
    byte deferred;
    byte gap[4];
    u16 handle, group;
};
extern "C" Tree g_Tree_14C01BB10;
extern "C" DirtyList g_Dirty_14234C4A0;
extern "C" __declspec(thread) unsigned g_ThreadIndex;
extern "C" u16 CurrentGroup_140B74E00(Collision*);
extern "C" void SetPartitionGroup_1402EF030(void*, u16, u16);
extern "C" void UpdateCollisionGroup_140B74FF0(Collision*, u16);
extern "C" void InsertCollision_140B75390(Collision*);

static FORCEINLINE u16 AllocateNode(Tree* tree)
{
    unsigned index = AllocateSlot_1404363F0(tree);
    if (index == ~0u)
    {
        const int capacity = tree->capacity + 200;
        AcquireSRWLockExclusive(&tree->resizeLock);
        Resize_1402EE270(tree, capacity, true);
        ReleaseSRWLockExclusive(&tree->resizeLock);
        index = AllocateSlot_1404363F0(tree);
    }
    return static_cast<u16>(index) & 0x7fff;
}

static FORCEINLINE void Refresh(Collision* collision)
{
    u16 group = CurrentGroup_140B74E00(collision);
    if (collision->group == group)
        return;
    if (!collision->handle)
    {
        bool locked;
        if (g_Dirty_14234C4A0.held[g_ThreadIndex])
            locked = false;
        else
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 1;
            AcquireSRWLockExclusive(&g_Dirty_14234C4A0.lock);
            locked = true;
        }
        void* owner = collision->owner;
        u16 handle = AllocateNode(&g_Tree_14C01BB10);
        new (&g_Tree_14C01BB10.nodes[handle]) Node(owner);
        collision->handle = handle;
        if (locked)
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 0;
            ReleaseSRWLockExclusive(&g_Dirty_14234C4A0.lock);
        }
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        InsertCollision_140B75390(collision);
    }
    else
    {
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        if (!collision->deferred)
            UpdateCollisionGroup_140B74FF0(collision, group);
    }
}
}


// @decomp va=0x140b75120 symbol=EndDeferredCollision_140B75120 status=cleaned name=EndDeferredCollision subsys=particles
extern "C" DECOMP_NOINLINE void EndDeferredCollision_140B75120(Collision* self)
{
    if (--self->deferred)
        return;
    g_Dirty_14234C4A0.held[g_ThreadIndex] = 1;
    AcquireSRWLockExclusive(&g_Dirty_14234C4A0.lock);
    Refresh(self);
    g_Dirty_14234C4A0.held[g_ThreadIndex] = 0;
    ReleaseSRWLockExclusive(&g_Dirty_14234C4A0.lock);
    InsertCollision_140B75390(self);
}
} // namespace src_m2

// --- Merged from zqpt_collisionflags.cpp ---
namespace src_m3 {
// Particles: updates collision flags and allocates a tracking slot if needed.

namespace
{
struct Node
{
    void* links[6];
    int state;
    u16 count, next;
    void* owner;
    Node(void* entity)
    {
        memset(this, 0, 0x34);
        count = 1;
        next = 0xffff;
        owner = entity;
    }
};
struct Tree
{
    byte prefix[0x20];
    Node* nodes;
    byte reserved[0x10];
    int capacity;
    byte pad[0x14];
    void* resizeLock;
};

extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void**);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void**);

struct DirtyList
{
    byte pad[0x18640];
    void* lock;
    byte held[128];
};
static FORCEINLINE bool TestBit(unsigned flags, unsigned bit)
{
    return (_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags >> bit)) & 1) != 0;
}

struct Entity
{
    byte pad[0x58];
    s16 index;
    byte gap[0x22c-0x5a];
    unsigned state, flags;
};
extern "C" void SetEntitySimFlag_140D00470(Entity*, bool);
struct Collision
{
    void (**methods)(Collision*, unsigned*);
    Entity* owner;
    byte pad[0x18];
    unsigned flags;
    byte type;
    byte pad2[3];
    byte changed;
    byte deferred;
    byte gap[4];
    u16 handle, group;
};
extern "C" Tree g_Tree_14C01BB10;
extern "C" DirtyList g_Dirty_14234C4A0;
extern "C" __declspec(thread) unsigned g_ThreadIndex;
extern "C" u16 CurrentGroup_140B74E00(Collision*);
extern "C" void SetPartitionGroup_1402EF030(void*, u16, u16);
extern "C" void UpdateCollisionGroup_140B74FF0(Collision*, u16);
extern "C" void InsertCollision_140B75390(Collision*);

static FORCEINLINE u16 AllocateNode(Tree* tree)
{
    unsigned index = AllocateSlot_1404363F0(tree);
    if (index == ~0u)
    {
        const int capacity = tree->capacity + 200;
        AcquireSRWLockExclusive(&tree->resizeLock);
        Resize_1402EE270(tree, capacity, true);
        ReleaseSRWLockExclusive(&tree->resizeLock);
        index = AllocateSlot_1404363F0(tree);
    }
    return static_cast<u16>(index) & 0x7fff;
}

static FORCEINLINE void Refresh(Collision* collision)
{
    u16 group = CurrentGroup_140B74E00(collision);
    if (collision->group == group)
        return;
    if (!collision->handle)
    {
        bool locked;
        if (g_Dirty_14234C4A0.held[g_ThreadIndex])
            locked = false;
        else
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 1;
            AcquireSRWLockExclusive(&g_Dirty_14234C4A0.lock);
            locked = true;
        }
        void* owner = collision->owner;
        u16 handle = AllocateNode(&g_Tree_14C01BB10);
        new (&g_Tree_14C01BB10.nodes[handle]) Node(owner);
        collision->handle = handle;
        if (locked)
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 0;
            ReleaseSRWLockExclusive(&g_Dirty_14234C4A0.lock);
        }
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        InsertCollision_140B75390(collision);
    }
    else
    {
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        if (!collision->deferred)
            UpdateCollisionGroup_140B74FF0(collision, group);
    }
}
}



// @decomp va=0x140b72a90 symbol=SetCollisionFlags_140B72A90 status=cleaned name=SetCollisionFlags subsys=particles
extern "C" DECOMP_NOINLINE void SetCollisionFlags_140B72A90(Collision* self, unsigned flags)
{
    unsigned old = self->flags;
    if (flags == old)
        return;
    self->methods[34](self, &self->flags);
    self->flags = flags;
    if ((old ^ flags) & 0x80)
    {
        Entity* owner = self->owner;
        s16 index = owner->index;
        if (index == -1)
            goto checkFlags;
        _WriteBarrier();
        if (!index)
        {
        checkFlags:
            if (!TestBit(owner->flags, 9))
                goto checkGroup;
        }
        self->changed = 1;
        InsertCollision_140B75390(self);
    }
checkGroup:
    if ((old ^ self->flags) & 0x4c)
    {
        Refresh(self);
        if ((!self->type || (self->flags & 0x44)) && !TestBit(self->flags, 3)
            && TestBit(self->owner->state, 1))
            SetEntitySimFlag_140D00470(self->owner, true);
    }
}
} // namespace src_m3

// --- Merged from zqpt_freefall_script.cpp ---
namespace src_m4 {
// Particles/script: registers the landing mode script binding.

namespace ServerFreefallScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 0x21;
    Arguments args;
    void (*callback)();
};

extern "C" void* g_Script_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);
extern "C" void Callback_140C8CFB0();

static FORCEINLINE void* Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    void* vm = g_Script_14D4EA680;
    args.memory[index] = value;
    return vm;
}
}


// @decomp va=0x140BFEAB0 symbol=RegisterLandingMode_140BFEAB0 status=cleaned name=RegisterLandingMode subsys=particles
extern "C" DECOMP_NOINLINE void RegisterLandingMode_140BFEAB0()
{
    using namespace ServerFreefallScript;
    static Entry entry;
    entry.help = "";
    entry.args.count = 0;
    entry.name = "Freefall_ShouldBeInLandingMode";
    entry.native = "Freefall_ShouldBeInLandingMode_Script";
    entry.signature = nullptr;
    entry.code = 0;
    entry.optional = 0;
    entry.returnType = nullptr;
    entry.params = nullptr;
    entry.paramCount = 0;
    entry.type = 6;
    entry.args.growth = 1;
    Reserve_140317430(&entry.args, 4);
    Append(entry.args, 13);
    Append(entry.args, 1);
    Append(entry.args, 1);
    void* vm = Append(entry.args, 1);
    entry.callback = Callback_140C8CFB0;
    Register_141058EA0(vm, &entry, nullptr, false, false);
}
} // namespace src_m4

// --- Merged from zqpt_lobby.cpp ---
namespace src_m5 {
// Particles/game: queries match_teamsDisplayAsBalanced and sv_lobbyType ConVars.

namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

using Query = bool (*)(void*);
extern "C" void* g_Engine_14D4EC388;

static __forceinline bool EngineQuery(unsigned offset)
{
    return (*static_cast<Query**>(g_Engine_14D4EC388))[offset / 8](g_Engine_14D4EC388);
}
}

// @decomp va=0x140bb6250 symbol=DisplayBalancedTeams_140BB6250 status=cleaned name=DisplayBalancedTeams subsys=particles
extern "C" __declspec(noinline) bool DisplayBalancedTeams_140BB6250()
{
    if (EngineQuery(0x380))
        return true;
    static ConVarRef balanced("match_teamsDisplayAsBalanced");
    return balanced.variable->value != 0;
}

// @decomp va=0x140bb6660 symbol=GetLobbyType_140BB6660 status=cleaned name=GetLobbyType subsys=particles
extern "C" __declspec(noinline) const char* GetLobbyType_140BB6660()
{
    static ConVarRef lobby("sv_lobbyType");
    switch (lobby.variable->value)
    {
    case 0: return "party";
    case 1: return "game";
    default: return "";
    }
}
} // namespace src_m5

// --- Merged from zqpt_playerdecoy_map.cpp ---
namespace src_m6 {
// CPlayerDecoy entity datamap field registration.

namespace EntityFields_140BD9360
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

extern "C" Map g_Map_141726AE0;
extern "C" Map g_Map_141727E50;
extern "C" void Think_1403CC244();
extern "C" void SurfaceTouch_140BDC480();
}
using namespace EntityFields_140BD9360;

// @decomp va=0x140bd9360 symbol=GetPlayerDecoyDataMap_140BD9360 status=cleaned name=GetPlayerDecoyDataMap subsys=particles
extern "C" DECOMP_NOINLINE Map* GetPlayerDecoyDataMap_140BD9360(char* storage)
{
    static Names names = { "CPlayerDecoy", 12, nullptr, 0, 0, 0 };
    g_Map_141726AE0.parent = &g_Map_141727E50;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_currentState", 0x11f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 5, "m_decoyFlags", 0x11f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_lastPulseTime", 0x11f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 29, "m_currentClass", 0x1200, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8 },
        { 29, "m_classModsActive", 0x1208, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8 },
        { 5, "m_previousState", 0x1210, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_deathTime", 0x1214, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_removeTime", 0x1218, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_npcSoundTime", 0x121c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 5, "m_npcSoundIndex", 0x1220, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 13, "m_fakeWeapon", 0x1224, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 13, "m_stowedWeapon", 0x1228, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_runSpeed", 0x122c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_sprintSpeed", 0x1230, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_jumpHeight", 0x1234, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_wallrunJumpStrength", 0x1238, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_jumpTime", 0x123c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_nextFlickerTime", 0x1240, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_flickerRate", 0x1244, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_curSpeed", 0x1248, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_slideEndTime", 0x124c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_decoyAnimEndTime", 0x1250, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_decoyHeight", 0x1254, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_pulseRate", 0x1258, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 16, "m_nextPulseTime", 0x125c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 3, "m_decoyUpDir", 0x1260, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_decoyTargetPos", 0x126c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_decoyLaunchSpeed", 0x1278, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 3, "m_decoyVelocity", 0x1284, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4 },
        { 5, "m_decoyMovePosParam", 0x1290, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 1, "m_mimicYawOffset", 0x1294, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 31, "modifiers", 0x1298, 37, 0, nullptr, nullptr, nullptr, nullptr, 88, 0, 8 },
        { 0, names.Get(storage, "Think"), 0, 1, 32, nullptr, nullptr, Think_1403CC244 },
        { 0, names.Get(storage, "SurfaceTouch"), 0, 1, 32, nullptr, nullptr, SurfaceTouch_140BDC480 },
    };
    g_Map_141726AE0.count = 34;
    g_Map_141726AE0.fields = fields + 1;
    return &g_Map_141726AE0;
}
} // namespace src_m6

// --- Merged from zqpt_training.cpp ---
namespace src_m7 {
// Particles: registers training/matchmaking script helper functions.


namespace TrainingBindings
{
namespace ScriptBindings
{

struct ParamVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;

    FORCEINLINE void SetCount(int n) { m_nGrowSize = 1; Reserve(n); }
    void Reserve(int n);
    void Grow(s64 num);
    FORCEINLINE void AddToTail(int v)
    {
        s64 elem = m_Size;
        s64 num = (s64)(s32)(elem + 1) - m_nCapacity;
        if (num > 0) Grow(num);
        m_Size++;
        m_pMemory[elem] = v;
    }
};

struct alignas(16) ScriptFuncBinding
{
    const char* m_pszScriptName;   // +0x00
    const char* m_pszFunction;     // +0x08
    const char* m_pszDescription;  // +0x10
    const char* m_pszReturnType;   // +0x18
    const char* m_pszArgTypes;     // +0x20
    u8          m_b28;             // +0x28
    u8          m_bIsStatic;       // +0x29
    u8          pad_2a[2];
    s32         m_nFlags;          // +0x2c
    const char* m_pParamTypes;     // +0x30
    s32         m_nParamCount;     // +0x38
    s32         m_nReturnType;     // +0x3c
    ParamVec    m_ParamVec;        // +0x40
    void*       m_pAdapter;        // +0x60

    ScriptFuncBinding();
    ~ScriptFuncBinding();
};

struct CSquirrelVM;

} // namespace ScriptBindings

using namespace ScriptBindings;

extern "C"
{
    extern CSquirrelVM* g_pScriptVM_14D4EA680;
    void Reserve_140317430(ParamVec* v, int n);
    void Grow_1401E9C50(ParamVec* v, s64 num);
    void Register_141058EA0(CSquirrelVM* vm, ScriptFuncBinding* b, u32 r8, bool bServerOnly, bool bFlag);
    void SendTrainingStats_140BC75C0();
    void IsMatchmaking_140BC7560();
}

void ParamVec::Reserve(int n) { Reserve_140317430(this, n); }
void ParamVec::Grow(s64 num) { Grow_1401E9C50(this, num); }

ScriptFuncBinding::ScriptFuncBinding()
{
    _mm_store_si128(reinterpret_cast<__m128i*>(&m_ParamVec.m_pMemory), _mm_setzero_si128());
    m_ParamVec.m_nGrowSize = 0;
    m_ParamVec.m_Size = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&m_pszDescription), _mm_setzero_si128());
    m_pszFunction = nullptr;
    m_pszArgTypes = nullptr;
    m_b28 = 1;
    m_bIsStatic = 0;
    m_nReturnType = 0x21;
    m_pParamTypes = nullptr;
    m_nParamCount = 0;
}

// @decomp va=0x140bb9b40 symbol=RegisterTrainingFunctions status=cleaned name=RegisterTrainingFunctions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterTrainingFunctions()
{
    CSquirrelVM* pVM = g_pScriptVM_14D4EA680;
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "";
        s_bind_0.m_pszScriptName = "SendTrainingGauntletStatsToBackend";
        s_bind_0.m_pszFunction = "SendTrainingGauntletStatsToBackend";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_nReturnType = 0;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_ParamVec.SetCount(4);
        s_bind_0.m_ParamVec.AddToTail(13);
        s_bind_0.m_ParamVec.AddToTail(5);
        s_bind_0.m_ParamVec.AddToTail(5);
        s_bind_0.m_ParamVec.AddToTail(1);
        s_bind_0.m_pAdapter = (void*)&SendTrainingStats_140BC75C0;
        Register_141058EA0(pVM, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_pszDescription = "Returns true if this is a matchmaking server";
        s_bind_1.m_pszScriptName = "IsMatchmakingServer";
        s_bind_1.m_pszFunction = "IsMatchmakingServer";
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pAdapter = (void*)&IsMatchmaking_140BC7560;
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 6;
        Register_141058EA0(pVM, &s_bind_1, 0, false, false);
    }
}
}
} // namespace src_m7
