// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <new>
#include <string.h>
#include <float.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "vscript/script_numeric.h"

// --- Merged from an1_act_modifiers_large.cpp ---
namespace src_u0 {
// Server AI ActiveActModifiersDataOps helper: save act modifiers.

namespace
{
struct Modifiers
{
    short symbols[36];
    long long count;
};
struct Field { Modifiers* modifiers; };
struct Save
{
    struct Methods
    {
        void* slots[12];
        void (*WriteInt)(Save*, int*, int);
        void* pad[22 - 13];
        void (*WriteString)(Save*, const char*);
    }* methods;
};
extern "C" const char* GetName_14033E200(short*);
}

// @decomp va=0x140ea5460 symbol=SaveActModifiers_140EA5460 status=cleaned name=ActiveActModifiersDataOps::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveActModifiers_140EA5460(void*, Field& field, Save* save)
{
    Modifiers* mods = field.modifiers;
    int count = int(mods->count);
    save->methods->WriteInt(save, &count, 1);
    for (int i = 0; i < count; ++i)
    {
        save->methods->WriteString(save, GetName_14033E200(&mods->symbols[i]));
    }
}
} // namespace src_u0

// --- Merged from an1_choose_enemy_large.cpp ---
namespace src_u1 {
// Server AI choose enemy.

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad[0x499 - 8];
    byte lifeState;
};
struct Memory
{
    byte pad[0x51];
    bool lost;
    byte pad2[0x64 - 0x52];
    bool seen;
};
struct Node
{
    void* links;
    void* key;
    Memory* value;
};
struct Enemies
{
    byte pad[0x18];
    void* compare;
    Node* nodes;
    byte pad2[0x64 - 0x28];
    int serial;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions;
    byte pad2[0x5bec - 0x5a38];
    int serial;
    byte pad3[0x5bfc - 0x5bf0];
    unsigned flags;
    byte pad4[0x5cd0 - 0x5c00];
    Enemies* enemies;
    unsigned memory;
};
extern "C" byte Find_140F35900(void*, Entity**);
extern "C" bool ShouldForget_140EA4420(NPC*, Entity*);
extern "C" void Forget_140F02E80(Enemies*, Entity*);
extern "C" bool ShouldChoose_140EA4A90(NPC*);
extern "C" Entity* BestEnemy_140E9A890(NPC*);
extern "C" void EnemyDead_140EA4D80(NPC*, Entity*);
extern "C" void SetEnemy_140EA3E40(NPC*, Entity*, bool);
extern "C" void Stop_140EDD280(NPC*);

FORCEINLINE Memory* Lookup(Enemies* enemies, Entity* enemy)
{
    Entity* key = enemy == reinterpret_cast<Entity*>(1) ? nullptr : enemy;
    byte index = Find_140F35900(&enemies->compare, &key);
    return index == 0xff ? nullptr : enemies->nodes[index].value;
}

FORCEINLINE bool IsLost(NPC* npc, Entity* enemy)
{
    if (!enemy)
        return false;
    Memory* memory = Lookup(npc->enemies, enemy);
    return memory && memory->lost;
}
}

// @decomp va=0x140ea4e20 symbol=ChooseEnemy_140EA4E20 status=cleaned name=ChooseEnemy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ChooseEnemy_140EA4E20(NPC* npc)
{
    Entity* oldEnemy = npc->methods->GetEnemy(npc);
    Entity* enemy = oldEnemy;
    unsigned hadEnemy = npc->memory & 0x18000;
    bool removed = hadEnemy && !oldEnemy;
    bool lost = removed || IsLost(npc, oldEnemy);
    if (ShouldForget_140EA4420(npc, oldEnemy))
    {
        Enemies* enemies = npc->enemies;
        Forget_140F02E80(enemies, npc->methods->GetEnemy(npc));
        enemy = nullptr;
    }
    if (npc->flags & 0x200000)
        enemy = nullptr;
    else if (ShouldChoose_140EA4A90(npc))
    {
        enemy = BestEnemy_140E9A890(npc);
        npc->serial = npc->enemies->serial;
    }
    if (enemy != oldEnemy || removed)
    {
        if (oldEnemy && oldEnemy->lifeState)
            EnemyDead_140EA4D80(npc, oldEnemy);
        if (Memory* memory = Lookup(npc->enemies, oldEnemy))
            memory->seen = false;
        SetEnemy_140EA3E40(npc, enemy, true);
        if (hadEnemy)
        {
            Stop_140EDD280(npc);
            npc->memory &= ~0x20000u;
        }
        if (!enemy)
        {
            if (lost)
                npc->conditions |= 0x200;
        }
        else
            npc->memory |= enemy->methods->IsPlayer(enemy) ? 0x10000 : 0x8000;
    }
    return enemy != nullptr;
}
} // namespace src_u1

// --- Merged from an1_create_senses_large.cpp ---
namespace src_u2 {
// Server AI create senses.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" __declspec(dllimport) int InitializeCriticalSectionAndSpinCount(void*, unsigned);

struct EntityList
{
    void* data;
    size_t capacity, grow;
    int count;
    FORCEINLINE EntityList() : data(nullptr), capacity(0), grow(0), count(0) {}
};
struct Senses
{
    struct Methods
    {
        void* slots[2];
        void (*Init)(Senses*, void*);
    }* methods;
    void* owner;
    int flags, first, last;
    float next, start, end, scale;
    int index;
    byte reserved[0x400];
    int current, previous, mask, count;
    byte pad[24];
    EntityList nearby, highPriority, mediumPriority, lowPriority, misc;
    int active;
    bool scanning;
    int state;
    EntityList* lists[3];
    float times[4];
    int iterator;
    u64 lock[5];
};
extern "C" Senses::Methods Methods_14150E470;
static_assert(sizeof(Senses) == 0x560, "Senses layout");
static FORCEINLINE Senses* Construct(Senses* s)
{
    s->owner = nullptr;
    s->methods = &Methods_14150E470;
    s->first = s->last = -1;
    s->current = s->previous = -1;
    s->count = 0;
    new (&s->nearby) EntityList;
    new (&s->highPriority) EntityList;
    new (&s->mediumPriority) EntityList;
    new (&s->lowPriority) EntityList;
    new (&s->misc) EntityList;
    InitializeCriticalSectionAndSpinCount(s->lock, 4000);
    s->start = -1;
    s->end = -1;
    s->scale = 1;
    s->index = -1;
    s->times[0] = -1;
    s->times[1] = -1;
    s->times[2] = -1;
    s->times[3] = -1;
    s->active = -1;
    s->lists[0] = &s->highPriority;
    s->lists[1] = &s->mediumPriority;
    s->lists[2] = &s->lowPriority;
    s->iterator = 0;
    s->flags = 0;
    s->state = 0;
    s->scanning = false;
    s->next = -1;
    return s;
}
}

// @decomp va=0x140eb8c10 symbol=CreateSenses_140EB8C10 status=cleaned name=CreateSenses subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Senses* CreateSenses_140EB8C10(void* npc)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Senses* raw = static_cast<Senses*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, sizeof(Senses)));
    Clear_14119FFD0(raw, 0, sizeof(Senses));
    Senses* s = raw ? Construct(raw) : nullptr;
    s->methods->Init(s, npc);
    return s;
}
} // namespace src_u2

// --- Merged from an1_create_services_large.cpp ---
namespace src_u3 {
// Server AI create move probe and create tactical services.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* ProbeMethods_141595900[];
extern "C" void* TacticalMethods_141593198[];
struct MoveProbe
{
    void** methods;
    void* owner;
    bool active;
    byte reserved[23];
    int mask;
};
struct TacticalServices
{
    void** methods;
    void* owner;
    size_t reserved;
    bool enabled;
    void* context;
    byte pad[40];
};

static FORCEINLINE void* Allocate(size_t bytes)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, bytes);
}
}

// @decomp va=0x140eb8e60 symbol=CreateMoveProbe_140EB8E60 status=cleaned name=CreateMoveProbe subsys=ai_and_nav
extern "C" DECOMP_NOINLINE MoveProbe* CreateMoveProbe_140EB8E60(void* owner)
{
    MoveProbe* p = static_cast<MoveProbe*>(Allocate(sizeof(MoveProbe)));
    memset(p, 0, sizeof(MoveProbe));
    if (p)
    {
        p->owner = owner;
        p->methods = ProbeMethods_141595900;
        p->mask = -1;
        p->active = false;
        return p;
    }
    return nullptr;
}

// @decomp va=0x140eb8f50 symbol=CreateTacticalServices_140EB8F50 status=cleaned name=CreateTacticalServices subsys=ai_and_nav
extern "C" DECOMP_NOINLINE TacticalServices* CreateTacticalServices_140EB8F50(void* owner)
{
    TacticalServices* p = static_cast<TacticalServices*>(Allocate(sizeof(TacticalServices)));
    Clear_14119FFD0(p, 0, sizeof(TacticalServices));
    if (p)
    {
        p->owner = owner;
        p->methods = TacticalMethods_141593198;
        p->context = nullptr;
        p->enabled = true;
        return p;
    }
    return nullptr;
}
} // namespace src_u3

// --- Merged from an1_direction_large.cpp ---
namespace src_u4 {
// Server AI eye direction 2D and head direction 2D.

namespace
{
struct Vector
{
    float x, y, z;
};
struct NPC
{
    struct Methods
    {
        void* slots[314];
        Vector* (*HeadDirection)(NPC*, Vector*);
        void* reserved;
        Vector* (*EyeDirection)(NPC*, Vector*);
    }* methods;
};

__forceinline Vector* Flatten(Vector* v)
{
    v->z = 0;
    float inv = 1.0f / (_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v->x * v->x + v->y * v->y))) + FLT_MIN);
    v->x *= inv;
    v->y *= inv;
    return v;
}
}

// @decomp va=0x140e83e20 symbol=EyeDirection2D_140E83E20 status=cleaned name=EyeDirection2D subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* EyeDirection2D_140E83E20(NPC* npc, Vector* out)
{
    npc->methods->EyeDirection(npc, out);
    return Flatten(out);
}

// @decomp va=0x140e84070 symbol=HeadDirection2D_140E84070 status=cleaned name=HeadDirection2D subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* HeadDirection2D_140E84070(NPC* npc, Vector* out)
{
    npc->methods->HeadDirection(npc, out);
    return Flatten(out);
}
} // namespace src_u4

// --- Merged from an1_enable_behavior_large.cpp ---
namespace src_u5 {
// Server AI enable behavior.

namespace
{
struct Behavior
{
    struct Methods
    {
        void* slots[7];
        const char* (*GetName)(Behavior*);
        bool (*Enable)(Behavior*);
    }* methods;
};
struct NPC
{
    byte reserved[0x5978];
    void* previous;
    void* current;
    void* pending;
    u64 taskTime;
    u64 taskState;
    byte pad[16];
    int task;
    u16 status;
    byte active, completed, failed, interrupted, paused;
    byte pad2[0x5a08 - 0x59bb];
    Behavior* selected;
    Behavior** behaviors;
    size_t capacity, grow;
    int count;
    byte pad3[0x5a6c - 0x5a2c];
    int state;
    byte pad4[0x5bfc - 0x5a70];
    int flags;
    byte pad5[0x63fe - 0x5c00];
    bool moving;
};
struct Message
{
    byte reserved[9];
    char text[0x117];
};
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" Message* Format_140222110(Message*, const char*, ...);
extern "C" void* g_VM_14D4EA680;
extern "C" void RaiseError_141057610(void*, const char*);
extern "C" bool Interruptible_140ED66E0(NPC*);

static FORCEINLINE void ClearSchedule(NPC* npc)
{
    npc->taskState = 0;
    npc->active = 0;
    npc->completed = 0;
    npc->failed = 0;
    npc->interrupted = 1;
    _ReadWriteBarrier();
    npc->previous = npc->current;
    npc->taskTime = 0;
    npc->current = nullptr;
    npc->task = 0;
    npc->status = 0;
    npc->paused = 0;
    npc->moving = false;
}
}

// @decomp va=0x140ebce70 symbol=EnableBehavior_140EBCE70 status=cleaned name=EnableBehavior subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void EnableBehavior_140EBCE70(NPC* npc, const char* name)
{
    for (int i = 0; i < npc->count; ++i)
    {
        Behavior* b = npc->behaviors[i];
        if (!Compare_140466D30(b->methods->GetName(b), name))
        {
            b = npc->behaviors[i];
            if (b == npc->selected)
                return;
            if (!b->methods->Enable(b))
                break;
            if (npc->state < 3 && !(npc->flags & 0xc00) && Interruptible_140ED66E0(npc))
                ClearSchedule(npc);
            return;
        }
    }
    Message msg;
    const char* error = Format_140222110(&msg, "Behavior %s can't be enabled\n", name)->text;
    RaiseError_141057610(g_VM_14D4EA680, error);
}
} // namespace src_u5

// --- Merged from an1_enemy_memory_large.cpp ---
namespace src_u6 {
// Server AI script enemy memory.

using namespace ScriptNumeric;
namespace
{
struct Node
{
    void* links;
    void* key;
    void* value;
};
struct Enemies
{
    byte pad[0x18];
    void* compare;
    Node* nodes;
};
struct NPC
{
    byte pad[0x5cd0];
    Enemies* enemies;
};
extern "C" byte g_EntityType_1423A29D0[];
extern "C" void* GetInstance_141056980(VM*, Value*, void*);
extern "C" byte Find_140F35900(void*, void**);
extern "C" void Error_1408DDB70(const char*, ...);
}
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

// @decomp va=0x140ebfa20 symbol=Script_EnemyMemory_140EBFA20 status=cleaned name=Script_EnemyMemory subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* Script_EnemyMemory_140EBFA20(VM* vm, NPC* npc, int* result)
{
    Value arg = vm->args[1];
    void* entity;
    if (arg.type == 0x01000001 || !(entity = GetInstance_141056980(vm, &arg, g_EntityType_1423A29D0)))
    {
        Error_1408DDB70("Parameter is not an entity");
        *result = 0;
        return nullptr;
    }
    void* key = entity == reinterpret_cast<void*>(1) ? nullptr : entity;
    Enemies* enemies = npc->enemies;
    byte index = Find_140F35900(&enemies->compare, &key);
    void* memory = index == 0xff ? nullptr : enemies->nodes[index].value;
    if (!memory)
    {
        PushNull(vm);
        *result = 1;
        return nullptr;
    }
    *result = 1;
    return memory;
}
} // namespace src_u6

// --- Merged from an1_give_weapon_large.cpp ---
namespace src_u7 {
// Server AI on give weapon.

namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Weapon
{
    byte pad[0x31c];
    bool hidden;
};
struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
struct Inventory
{
    byte pad[0x44];
    unsigned activeWeapon;
};
struct NPC
{
    struct Methods
    {
        void* slots[328];
        void (*SwitchWeapon)(NPC*, int, Weapon*);
        void* pad[2];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0x6300 - 8];
    Output onGiveWeapon;
};
extern "C" void Fire_140D0D140(Output*, Variant, NPC*, NPC*, float);
extern "C" void SetActive_141008170(Weapon*, bool);
extern "C" void Holster_141001550(Weapon*);
extern "C" Entry g_Entities_14241F1A8[];
__forceinline Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    unsigned index = static_cast<unsigned short>(handle);
    Entry& entry = g_Entities_14241F1A8[index];
    unsigned serial = handle >> 16;
    if (entry.serial != serial)
        return nullptr;
    return entry.entity;
}
}

// @decomp va=0x140e93830 symbol=OnGiveWeapon_140E93830 status=cleaned name=OnGiveWeapon subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnGiveWeapon_140E93830(NPC* npc, Weapon* weapon)
{
    if (!weapon)
        return;
    Weapon* active = Resolve(npc->methods->GetInventory(npc)->activeWeapon);
    if (active)
    {
        if (weapon != active)
        {
            SetActive_141008170(weapon, false);
            Holster_141001550(weapon);
        }
    }
    else
    {
        npc->methods->SwitchWeapon(npc, 0, weapon);
        weapon->hidden = true;
    }
    Variant value;
    Fire_140D0D140(&npc->onGiveWeapon, value, npc, npc, 0.0f);
}
} // namespace src_u7

// --- Merged from an1_npc_script_large.cpp ---
namespace src_u8 {
// Server AI get danger weapon, get follow target, set script bounds, and related helpers.

namespace
{
struct Vector { float x, y, z; };
struct NPC;
struct Collision
{
    struct Methods
    {
        void* slots[34];
        void (*Changed)(Collision*, byte*);
    }* methods;
    NPC* owner;
    byte pad[0x20];
    bool dirty;
    byte pad2[3];
    byte boundsType;

    __forceinline void Set(byte value)
    {
        if (boundsType != value)
        {
            methods->Changed(this, &boundsType);
            boundsType = value;
        }
    }
};
struct DangerArea
{
    byte pad[0x1e];
    unsigned short weapon;
};
struct NPC
{
    byte pad[0x58];
    short index;
    byte pad2[0x230 - 0x5a];
    unsigned flags;
    byte pad3[0x328 - 0x234];
    Collision collision;
    byte pad4[0x1794 - 0x360];
    int cached[2];
    byte pad5[0x5a34 - 0x179c];
    unsigned conditions;
    byte pad6[0x65f0 - 0x5a38];
    DangerArea* danger;
};
struct Follow
{
    byte pad[0x50];
    unsigned handle;
};
struct Entry
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
struct WeaponInfo
{
    byte pad[16];
    const char* data;
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" WeaponInfo* g_Weapons_142391238;
extern "C" unsigned short InvalidWeapon_140C73030();
extern "C" bool GetFollow_140F36D80(NPC*, Follow**);
extern "C" const char* DebugName_140B61E30(NPC*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void Refresh_140B75390(Collision*);
extern "C" void TeleportBase_140CC7490(NPC*, Vector*, Vector*, Vector*, bool, bool, bool, bool);
}

// @decomp va=0x140ebce00 symbol=GetDangerWeapon_140EBCE00 status=cleaned name=GetDangerWeapon subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* GetDangerWeapon_140EBCE00(NPC* npc)
{
    DangerArea* danger = npc->danger;
    if (danger)
    {
        unsigned short index = danger->weapon;
        if (index == InvalidWeapon_140C73030())
            return "";
        const char* data = g_Weapons_142391238[npc->danger->weapon].data;
        if (data)
            return data + 6;
    }
    return "";
}

// @decomp va=0x140ebd2f0 symbol=GetFollowTarget_140EBD2F0 status=cleaned name=GetFollowTarget subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* GetFollowTarget_140EBD2F0(NPC* npc)
{
    Follow* follow;
    if (!GetFollow_140F36D80(npc, &follow))
    {
        Error_1408DDB70("InitFollowBehavior: AI %s does not support follow behavior\n", DebugName_140B61E30(npc));
        return nullptr;
    }
    unsigned h = follow->handle;
    if (h == ~0u)
        return nullptr;
    unsigned index = static_cast<unsigned short>(h);
    if (g_Entities_14241F1A8[index].serial != (h >> 16))
        return nullptr;
    return g_Entities_14241F1A8[index].entity;
}

// @decomp va=0x140eba430 symbol=SetScriptBounds_140EBA430 status=cleaned name=SetScriptBounds subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetScriptBounds_140EBA430(NPC* npc, bool enabled)
{
    Collision& collision = npc->collision;
    if (enabled)
    {
        _ReadBarrier();
        collision.Set(4);
    }
    else
        collision.Set(0);
    NPC* owner = collision.owner;
    int index = u16(owner->index);
    if ((short(index) != -1 && index != 0) || (byte(owner->flags >> 9) & 1))
    {
        collision.dirty = true;
        Refresh_140B75390(&collision);
    }
}

// @decomp va=0x140eba4c0 symbol=TeleportNPC_140EBA4C0 status=cleaned name=TeleportNPC subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void TeleportNPC_140EBA4C0(NPC* npc, Vector* pos, Vector* angles, Vector* velocity,
    bool moveChildren, bool preserveVelocity, bool updatePhysics, bool notify)
{
    TeleportBase_140CC7490(npc, pos, angles, velocity, moveChildren, preserveVelocity, updatePhysics, notify);
    npc->cached[0] = npc->cached[1] = -1;
    _ReadWriteBarrier();
    npc->conditions |= 2;
}
} // namespace src_u8

// --- Merged from an1_npc_settings_large.cpp ---
namespace src_u9 {
// Server AI get walk activity, get movement activity, and get team name.

namespace
{
struct Settings
{
    byte pad[0x52];
    char name[80], team2[80], team3[80];
    byte pad2[0x818 - 0x142];
    char label[80], label2[80], label3[80];
    byte pad3[0x1a4c - 0x908];
    bool walkIdle;
    byte reserved;
    bool allowWalk;
    byte pad4[0x1e10 - 0x1a4f];
};
struct Navigator
{
    byte pad[0x158];
    unsigned flags;
};
struct NPC
{
    byte pad[0x594];
    int team;
    byte pad2[0x5a6c - 0x598];
    int state;
    byte pad3[0x5b40 - 0x5a70];
    int settings;
    byte pad4[0x5c28 - 0x5b44];
    Navigator* navigator;
};
extern "C" Settings* g_Settings_165E4B850;

__forceinline int WalkActivity(NPC* npc)
{
    if (npc->state == 1 && g_Settings_165E4B850[npc->settings].walkIdle)
        return 10;
    return 11;
}
}

// @decomp va=0x140ebc540 symbol=GetWalkActivity_140EBC540 status=cleaned name=GetWalkActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetWalkActivity_140EBC540(NPC* npc)
{
    return WalkActivity(npc);
}

// @decomp va=0x140ebc580 symbol=GetMovementActivity_140EBC580 status=cleaned name=GetMovementActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetMovementActivity_140EBC580(NPC* npc)
{
    if (g_Settings_165E4B850[npc->settings].allowWalk)
    {
        unsigned flags = npc->navigator->flags;
        if ((flags & 8) || ((flags & 16) && npc->state != 3))
            return WalkActivity(npc);
    }
    return 20;
}

// @decomp va=0x140eb65a0 symbol=GetTeamName_140EB65A0 status=cleaned name=GetTeamName subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char** GetTeamName_140EB65A0(NPC* npc, const char** result)
{
    const Settings& settings = g_Settings_165E4B850[npc->settings];
    const char* name = nullptr;
    if (npc->team == 2)
        name = settings.team2;
    else if (npc->team == 3)
        name = settings.team3;
    *result = name && *name ? name : settings.name;
    return result;
}
} // namespace src_u9

// --- Merged from an1_parse_offset_large.cpp ---
namespace src_u10 {
// Server AI parse NPC offset.

namespace
{
struct Vector { float x, y, z; };
struct NPC
{
    struct Methods
    {
        void* pad[362];
        float (*HullHeight)(NPC*);
    }* methods;
    byte pad[0x5b40 - 8];
    int settings;
};
struct Settings
{
    byte pad[0xaec];
    float offset;
    byte pad2[0xb08 - 0xaf0];
    float alternate;
    byte pad3[0x1e10 - 0xb0c];
};
extern "C" Vector g_Zero_167215060;
extern "C" Settings* g_Settings_165E4B850;
extern "C" double Strtod_1411B2848(const char*, char**);
}

// @decomp va=0x140e9cd90 symbol=ParseNPCOffset_140E9CD90 status=cleaned name=ParseNPCOffset subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* ParseNPCOffset_140E9CD90(Vector* out, NPC* npc, const char* text,
    bool alternate, bool center)
{
    *out = g_Zero_167215060;
    if (center)
        out->z = npc->methods->HullHeight(npc) * 0.5f;
    if (*text)
    {
        char* end;
        out->x = float(Strtod_1411B2848(text, &end));
        if (end && *end)
            out->y = float(Strtod_1411B2848(end, &end));
        if (end && *end)
            out->z = float(Strtod_1411B2848(end, nullptr));
    }
    else
    {
        const Settings& settings = g_Settings_165E4B850[npc->settings];
        out->x = (alternate ? settings.alternate : settings.offset) * 0.5f;
    }
    return out;
}
} // namespace src_u10

// --- Merged from an1_play_activity_large.cpp ---
namespace src_u11 {
// Server AI play activity.

namespace
{
enum { Transition = 6, DoNotDisturb = 441, SpecificSequence = 442 };

struct NPC
{
    struct Methods
    {
        void* reserved[422];
        void (*SetActivity)(NPC*, int);
    }* methods;
    byte pad0[0x499 - 8];
    byte lifeState;
    byte pad1[0xcf4 - 0x49a];
    bool finished;
    byte pad2[0xd04 - 0xcf5];
    int activity;
    byte pad3[0xdc0 - 0xd08];
    bool locked;
    byte pad4[0xfe0 - 0xdc1];
    int sequence;
    byte pad5[0x5a6c - 0xfe4];
    int state;
    byte pad6[0x5ab0 - 0x5a70];
    int ideal, idealSequence, translated, weapon;
    bool keepSequence;
};
extern "C" __declspec(noalias) void Select_140E96BC0(NPC*, int, int*, int*, int*);
extern "C" bool HasEvent_140B4C790(NPC*, int, int);
extern "C" float EventCycle_140CC5A90(NPC*, int, int, float);
extern "C" bool Play_140EBE820(NPC*, int, float, float, int, void*);

static FORCEINLINE void Select(NPC* npc, int act, int* sequence, int* translated, int* weapon)
{
    if (act == SpecificSequence)
    {
        *weapon = act;
        *translated = act;
        *sequence = npc->idealSequence;
    }
    else
        Select_140E96BC0(npc, act, sequence, translated, weapon);
}

}

// @decomp va=0x140e96ff0 symbol=PlayActivity_140E96FF0 status=cleaned name=PlayActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool PlayActivity_140E96FF0(NPC* npc, int act, int event, int flags, void* params)
{
    int sequence, translated, weapon;
    Select(npc, act, &sequence, &translated, &weapon);
    if (sequence)
    {
        if ((flags & 4) && HasEvent_140B4C790(npc, sequence, 24))
            event = 24;
        float end = 1.0f;
        if (event != -1)
            end = EventCycle_140CC5A90(npc, sequence, event, 1.0f);
        if (Play_140EBE820(npc, sequence, 0, end, flags, params))
        {
            npc->ideal = act;
            npc->translated = act;
            npc->weapon = act;
            npc->idealSequence = sequence;
            npc->keepSequence = true;
            return true;
        }
    }
    return false;
}
} // namespace src_u11

// --- Merged from an1_selector_large.cpp ---
namespace src_u12 {
// Server AI set behavior selector and get crouch activity.

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[127];
        void* (*GetEnemy)(NPC*);
        void* reserved[426 - 128];
        void* (*GetTarget)(NPC*);
    }* methods;
    byte pad[0x68 - 8];
    const char* model;
    byte pad2[8];
    const char* classname;
    byte pad3[0x5a34 - 0x80];
    unsigned conditions;
    byte pad4[0x5a6c - 0x5a38];
    int state;
    byte pad5[0x5b38 - 0x5a70];
    const char* aiSettings;
    int settingsIndex;
    byte pad6[0x6430 - 0x5b44];
    int behaviorSelector;
};
extern "C" int FindSelector_140CA0660(const char*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" bool Alert_140EC8E30(NPC*);
extern "C" bool CheckTarget_140CB5D20(NPC*, void*);

}

// @decomp va=0x140e98090 symbol=SetBehaviorSelector_140E98090 status=cleaned name=SetBehaviorSelector subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetBehaviorSelector_140E98090(NPC* npc, const char* name)
{
    int selector = FindSelector_140CA0660(name);
    if (selector == -1)
        Error_1408DDB70("No AI behavior selector found with name %s", name);
    else
        npc->behaviorSelector = selector;
}

// @decomp va=0x140e96590 symbol=GetCrouchActivity_140E96590 status=cleaned name=GetCrouchActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetCrouchActivity_140E96590(NPC* npc)
{
    switch (npc->state)
    {
    case 2:
        return 75;
    case 3:
        if (!(static_cast<byte>(npc->conditions >> 6) & 1) && npc->methods->GetEnemy(npc)
            && (Alert_140EC8E30(npc) || CheckTarget_140CB5D20(npc, npc->methods->GetTarget(npc))))
            return 75;
        return 76;
    default:
        return 74;
    }
}
} // namespace src_u12

// --- Merged from an1_set_activity_large.cpp ---
namespace src_u13 {
// Server AI set activity.

namespace
{
enum { Transition = 6, DoNotDisturb = 441, SpecificSequence = 442 };

struct NPC
{
    struct Methods
    {
        void* reserved[422];
        void (*SetActivity)(NPC*, int);
    }* methods;
    byte pad0[0x499 - 8];
    byte lifeState;
    byte pad1[0xcf4 - 0x49a];
    bool finished;
    byte pad2[0xd04 - 0xcf5];
    int activity;
    byte pad3[0xdc0 - 0xd08];
    bool locked;
    byte pad4[0xfe0 - 0xdc1];
    int sequence;
    byte pad5[0x5a6c - 0xfe4];
    int state;
    byte pad6[0x5ab0 - 0x5a70];
    int ideal, idealSequence, translated, weapon;
    bool keepSequence;
};
extern "C" void* Model_140B38A40(NPC*);
extern "C" void Select_140E96BC0(NPC*, int, int*, int*, int*);
extern "C" void Set_140E96D60(NPC*, int, int, int, int);

static FORCEINLINE void Select(NPC* npc, int act, int* sequence, int* translated, int* weapon)
{
    if (act == SpecificSequence)
    {
        *weapon = act;
        *translated = act;
        *sequence = npc->idealSequence;
    }
    else
        Select_140E96BC0(npc, act, sequence, translated, weapon);
}

}

// @decomp va=0x140e96e60 symbol=SetActivity_140E96E60 status=cleaned name=SetActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetActivity_140E96E60(NPC* npc, int activity)
{
    if (npc->activity == activity)
        return;
    if (activity && npc->activity == Transition && npc->ideal != DoNotDisturb)
        return;
    if (!Model_140B38A40(npc))
        return;
    npc->ideal = activity;
    Select(npc, activity, &npc->idealSequence, &npc->translated, &npc->weapon);
    Set_140E96D60(npc, npc->ideal, npc->idealSequence, npc->translated, npc->weapon);
}
} // namespace src_u13

// --- Merged from an1_sleep_large.cpp ---
namespace src_u14 {
// Server AI sleep.

namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Schedule { byte pad[0xb8]; };
struct NPC
{
    struct Methods
    {
        void* slots[400];
        int (*TranslateSchedule)(NPC*, int);
    }* methods;
    byte pad[0x61e8 - 8];
    Output onSleep;
};
extern "C" void Fire_140D0D140(Output*, Variant, NPC*, NPC*, float);
extern "C" void AddFlag_140B59DB0(NPC*, int);
extern "C" void Stop_140EDD280(NPC*);
extern "C" Schedule g_Schedules_165C4EF30[];
extern "C" void SetSchedule_140EC7720(NPC*, Schedule*);
}

// @decomp va=0x140e8fb80 symbol=Sleep_140E8FB80 status=cleaned name=Sleep subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Sleep_140E8FB80(NPC* npc)
{
    AddFlag_140B59DB0(npc, 0x20);
    Stop_140EDD280(npc);
    Schedule* schedule = &g_Schedules_165C4EF30[npc->methods->TranslateSchedule(npc, 89)];
    if (schedule)
        SetSchedule_140EC7720(npc, schedule);
    Variant value;
    Fire_140D0D140(&npc->onSleep, value, npc, npc, 0.0f);
}
} // namespace src_u14

// --- Merged from an1_state_change_large.cpp ---
namespace src_u15 {
// Server AI set NPC state.

namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct NPC
{
    struct Methods
    {
        void* slots[418];
        void (*OnStateChange)(NPC*, int, int);
    }* methods;
    byte pad[0xdc0 - 8];
    bool scripted;
    byte pad2[0x5a6c - 0xdc1];
    int state, previous;
    byte pad3[8];
    float lastChangeTime;
    byte pad4[4];
    int ideal;
    byte pad5[0x5a97 - 0x5a88];
    bool alwaysAlert;
    byte pad6[0x5c38 - 0x5a98];
    void* pathfinder;
    byte pad7[0x6238 - 0x5c40];
    Output onStateChange;
};
struct Globals
{
    byte pad[0x10];
    float curtime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void Fire_140D0D140(Output*, Variant, NPC*, NPC*, float);
extern "C" void SetEnemy_140EA3E40(NPC*, NPC*, bool);
extern "C" void SetAlert_140F2F960(void*, bool);

__forceinline void SetIdealState(NPC* npc, int state)
{
    if (npc->scripted && npc->ideal == 6 && state != 6)
    {
        _ReadWriteBarrier();
        if (state >= 1 && state <= 3)
            return;
    }
    if (state != npc->ideal && npc->ideal != 7)
    {
        if (npc->alwaysAlert && state == 1)
            state = 2;
        npc->ideal = state;
    }
}
}

// @decomp va=0x140e8f860 symbol=SetNPCState_140E8F860 status=cleaned name=SetNPCState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetNPCState_140E8F860(NPC* npc, int state)
{
    if (npc->alwaysAlert && state == 1)
        state = 2;

    npc->previous = npc->state;
    bool changed = false;
    if (state != npc->state)
    {
        npc->lastChangeTime = gpGlobals_14D4EC368->curtime;
        changed = true;
    }
    if (state == 1)
        SetEnemy_140EA3E40(npc, nullptr, true);

    npc->state = state;
    SetIdealState(npc, state);
    SetAlert_140F2F960(npc->pathfinder, state > 1);
    if (changed)
    {
        npc->methods->OnStateChange(npc, npc->previous, npc->state);
        if (npc->previous > 0)
        {
            Variant value;
            Fire_140D0D140(&npc->onStateChange, value, npc, npc, 0.0f);
        }
    }
}
} // namespace src_u15

// --- Merged from an1_valid_enemy_large.cpp ---
namespace src_u16 {
// Server AI is valid enemy.

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[61];
        int (*Category)(Entity*);
        void* slots2[8];
        bool (*IsNPC)(Entity*);
        void* slots3[358];
        bool (*CanBeEnemyOf)(Entity*, Entity*);
    }* methods;
    byte pad[0x594 - 8];
    int team;
    byte pad2[0x638 - 0x598];
    bool targetable;
};
extern "C" bool Friendly_140BB6A40(int, int);
extern "C" bool Hostile_140BB6920(int, int);
}

// @decomp va=0x140e9a500 symbol=IsValidEnemy_140E9A500 status=cleaned name=IsValidEnemy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsValidEnemy_140E9A500(Entity* self, Entity* target)
{
    if (!target->targetable)
        return false;
    Entity* npc = target->methods->IsNPC(target) ? target : nullptr;
    if (self->team < 2 || target->team < 2 || Friendly_140BB6A40(target->team, self->team))
        return false;
    if (npc && !npc->methods->CanBeEnemyOf(npc, self))
        return false;
    if (target->methods->Category(target) != 3 && target->team >= 2 && !Hostile_140BB6920(self->team, target->team))
        return false;
    return true;
}
} // namespace src_u16

// --- Merged from an2_active_navigation_area.cpp ---
namespace src_u17 {
// Server AI find active navigation area.

namespace
{
struct Position
{
    float x, y, z;
};
struct NavigationWorld
{
    byte prefix[0x30];
    byte mesh[0x60];
    byte query[1];
};
struct NPC
{
    byte base[0x15f4];
    int navigationIndex;
    byte state[0x5c38 - 0x15f8];
    NavigationWorld* world;
};
}
extern "C" const Position* GetNavigationStart_140E900E0(NPC*, Position*);
extern "C" unsigned FindNavigationArea_140EF9380(void*, void*, int, int, const Position*, Position*, unsigned*);

// @decomp va=0x140ef9530 symbol=FindActiveNavigationArea status=cleaned name=FindActiveNavigationArea subsys=ai_and_nav
extern "C" DECOMP_NOINLINE unsigned FindActiveNavigationArea(NPC* self, int options, Position* end)
{
    Position start;
    const Position* position = GetNavigationStart_140E900E0(self, &start);
    NavigationWorld* world = self->world;
    const int navigationIndex = self->navigationIndex;
    unsigned result = 0;
    const unsigned status = FindNavigationArea_140EF9380(world->mesh, world->query, navigationIndex, options, position, end, &result);
    return status & 0x80ffffffu ? 0 : result;
}
} // namespace src_u17

// --- Merged from an2_activity_overlay.cpp ---
namespace src_u18 {
// Server AI start activity overlay.

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[468];
        int (*SelectLayerActivity)(NPC*, int, bool);
    }* methods;
    byte base[0x5ad0 - 8];
    byte modifiers[0x48];
    int modifierCount;
    byte pad[0x5b40 - 0x5b1c];
    int settings;
    byte state[0x5bfc - 0x5b44];
    unsigned flags;
    byte overlay[0x5cf4 - 0x5c00];
    float layerStartTime;
};
struct Settings
{
    byte pad[0x1a55];
    bool overlayEnabled;
    byte reserved[0x1e10 - 0x1a56];
};
struct Globals
{
    byte pad[0x10];
    float time;
};
}
extern "C" Settings* g_AI_ActivitySettings;
extern "C" Globals* g_AI_ActivityGlobals;
extern "C" int SelectSequence_140B4C6F0(NPC*, int, void*, int);
extern "C" int FindLayer_140CCEBD0(NPC*, int);
extern "C" void RemoveLayer_140CCED40(NPC*, int, float, float);
extern "C" void AddLayer_140CCE370(NPC*, int, int, bool, int);

// @decomp va=0x140edc250 symbol=StartActivityOverlay status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void StartActivityOverlay(NPC* self, int context)
{
    if (g_AI_ActivitySettings[self->settings].overlayEnabled && !(self->flags & 0x100000))
    {
        const int activity = self->methods->SelectLayerActivity(self, context, true);
        const int sequence = SelectSequence_140B4C6F0(self, activity, self->modifiers, self->modifierCount);
        if (sequence != -1)
        {
            const int previous = FindLayer_140CCEBD0(self, activity);
            if (previous != -1)
                RemoveLayer_140CCED40(self, previous, 0.2f, 0.0f);
            AddLayer_140CCE370(self, activity, sequence, true, 0);
            self->layerStartTime = g_AI_ActivityGlobals->time;
        }
    }
}
} // namespace src_u18

// --- Merged from an2_choose_activity.cpp ---
namespace src_u19 {
// Server AI choose navigation activity.

namespace
{
struct Path
{
    byte base[0x5c];
    int mode;
};
struct Navigator
{
    byte pad[0x40];
    Path* path;
};
struct NPC
{
    byte base[0x5a6c];
    int state;
    byte settingsPad[0x5b40 - 0x5a70];
    int settings;
    byte navigationState[0x5c28 - 0x5b44];
    Navigator* navigation;
    byte activityState[0x63fd - 0x5c30];
    bool activityOverride;
};
struct Settings
{
    byte pad[0x1a4c];
    bool useAlternateActivity;
    byte rest[0x1e10 - 0x1a4d];
};
}
extern "C" Settings* g_AI_NavigationAnimSettings;

// @decomp va=0x140ec57a0 symbol=ChooseNavigationActivity status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int ChooseNavigationActivity(NPC* self)
{
    if (self->activityOverride)
        return 323;

    switch (self->navigation->path->mode)
    {
    case 10:
        if (self->state == 1 && g_AI_NavigationAnimSettings[self->settings].useAlternateActivity)
            return 308;
        return 299;
    case 11:
    case 272:
    case 273:
        return 299;
    default:
        return 290;
    }
}
} // namespace src_u19

// --- Merged from an2_clear_state_symbols_large.cpp ---
namespace src_u20 {
// Server AI clear state symbols.

namespace
{
struct SymbolList
{
    u16 symbols[36];
    ptrdiff_t count;

    ptrdiff_t Find(const u16& symbol) const
    {
        ptrdiff_t size = count;
        for (ptrdiff_t i = 0; i < size; ++i)
            if (symbols[i] == symbol)
                return i;
        return -1;
    }

    void FastRemove(const u16& symbol)
    {
        ptrdiff_t i = Find(symbol);
        if (i != -1 && count > 0)
        {
            if (i != count - 1)
                symbols[i] = symbols[count - 1];
            --count;
        }
    }
};

struct NPC
{
    byte pad[0x5ad0];
    SymbolList list;
    byte state[0x5f3c - 0x5b20];
    int mode;
    int reserved;
    bool active;
};

extern "C" u16 g_Symbol_142371A58;
extern "C" u16 g_Symbol_142371A5A;
extern "C" u16 g_Symbol_142371A60;
}

// @decomp va=0x140ec0830 symbol=ClearStateSymbols_140EC0830 status=cleaned name=ClearStateSymbols subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearStateSymbols_140EC0830(NPC* npc)
{
    npc->mode = 0;
    npc->active = false;
    npc->list.FastRemove(g_Symbol_142371A58);
    npc->list.FastRemove(g_Symbol_142371A5A);
    npc->list.FastRemove(g_Symbol_142371A60);
}
} // namespace src_u20

// --- Merged from an2_delete_assault_task.cpp ---
namespace src_u21 {
// Server AI delete assault task.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct AssaultTask
{
    byte pad[0x50];
    byte task[0x5a];
    unsigned short capacity;
    byte reserved[4];
    void* buffer;
};
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void ResetAssaultTask_140F37000(void*);
extern "C" void DestroyAssaultTask_1402DA030(void*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
static Allocator* g_Allocator;
}

// @decomp va=0x140ee1700 symbol=DeleteAssaultTask status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE AssaultTask* DeleteAssaultTask(AssaultTask* self)
{
    if (self->capacity > 1)
    {
        Allocator* allocator = g_Allocator;
        if (!allocator)
            g_Allocator = allocator = CreateGlobalMemAlloc_140462930();
        allocator->methods->Free(allocator, self->buffer);
    }
    self->buffer = nullptr;
    ResetAssaultTask_140F37000(self->task);
    DestroyAssaultTask_1402DA030(self->task);
    SizedDelete_14117FCF0(self, 0xc0);
    return self;
}
} // namespace src_u21

// --- Merged from an2_fallback_schedule.cpp ---
namespace src_u22 {
// Server AI get active or fallback schedule.

namespace
{
struct ScheduleState
{
    byte base[0x64];
    int schedule;
};
struct Navigator
{
    byte base[0x40];
    ScheduleState* state;
};
struct NPC
{
    byte base[0x5a6c];
    int mode;
    byte modeState[0x5ad0 - 0x5a70];
    byte scheduleData[0x5b18 - 0x5ad0];
    int scheduleFlags;
    byte scheduleState[0x5b40 - 0x5b1c];
    int navigationIndex;
    byte navigationState[0x5c28 - 0x5b44];
    Navigator* navigator;
};
struct NavigationEntry
{
    byte base[0x1a4c];
    bool alternate;
    byte tail[0x1e10 - 0x1a4d];
};
}

extern NavigationEntry* g_navigationEntries;
extern "C" int ResolveFallbackSchedule_140B4C6F0(const NPC*, int, const byte*, int);

// @decomp va=0x140ed6560 symbol=GetActiveOrFallbackSchedule status=cleaned name=GetActiveOrFallbackSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetActiveOrFallbackSchedule(const NPC* self)
{
    const int schedule = self->navigator->state->schedule;
    if (schedule == -1)
    {
        const int fallback = self->mode == 1 && g_navigationEntries[self->navigationIndex].alternate ? 10 : 11;
        return ResolveFallbackSchedule_140B4C6F0(self, fallback, self->scheduleData, self->scheduleFlags);
    }
    return schedule;
}
} // namespace src_u22

// --- Merged from an2_flyer_get_velocity.cpp ---
namespace src_u23 {
// Server AI CNPC_Flyer helper: get flyer velocity.

namespace
{
struct Position
{
    float x, y, z;
};
struct Flyer
{
    byte base[0x3e8];
    Position angles;
    byte state[0x6650 - 0x3f4];
    Position velocity;
};
}

// @decomp va=0x140ec1f10 symbol=GetFlyerVelocity status=cleaned name=CNPC_Flyer::vfunc_158 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void GetFlyerVelocity(const Flyer* self, Position* linear, Position* angular)
{
    if (linear)
    {
        linear->x = self->velocity.x;
        linear->y = self->velocity.y;
        linear->z = self->velocity.z;
    }
    if (angular)
    {
        const Position angles = self->angles;
        angular->x = angles.z;
        angular->y = angles.x;
        angular->z = angles.y;
    }
}
} // namespace src_u23
