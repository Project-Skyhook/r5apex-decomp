#include <intrin.h>
#include "tier0/platform.h"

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
struct NPC;
struct Vector
{
    float x, y, z;
    FORCEINLINE void Set(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
extern "C" Vector g_Invalid_141F06DE0;
extern "C" void* g_Network_14D4ECF30;
extern "C" void* EnemyMethods_1415979A0[];
extern "C" bool Less_1402194D0(const void*, const void*);

struct Enemies
{
    void** methods;
    NPC* owner;
    int flags;
    bool (*less)(const void*, const void*);
    void* memory;
    size_t capacity, grow;
    unsigned state;
    void* nodes;
    float timeout;
    Vector position, lastPosition;
    int serial;
};
static_assert(sizeof(Enemies) == 104, "Enemy memory layout");

static FORCEINLINE Enemies* CreateEnemies(NPC* npc)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Enemies* e = static_cast<Enemies*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, sizeof(Enemies)));
    Clear_14119FFD0(e, 0, sizeof(Enemies));
    if (e)
    {
        unsigned zero = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
        reinterpret_cast<Enemies*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(e))))->owner = npc;
        e->methods = EnemyMethods_1415979A0;
        e->less = nullptr;
        e->memory = nullptr;
        e->capacity = 0;
        e->grow = 0;
        e->state = 0xffff00ff;
        static_cast<volatile Enemies*>(e)->nodes = reinterpret_cast<void*>(u64(zero));
        _WriteBarrier();
        e->timeout = 3;
        e->position.Set(g_Invalid_141F06DE0);
        e->lastPosition.Set(g_Invalid_141F06DE0);
        e->serial = 0;
        e->flags = 0;
        _ReadWriteBarrier();
        if (!e->less)
        {
            _ReadWriteBarrier();
            e->less = Less_1402194D0;
        }
        return e;
    }
    return nullptr;
}

struct Component
{
    struct Methods
    {
        void* slots[2];
        void (*SetOwner)(Component*, NPC*);
        void (*Init)(Component*, void*);
    }* methods;
    NPC* owner;
    void* interfaceTable;
    void* link;
    byte pad[0xf8 - 0x20];
    void* motorProbe;
    byte tail[16];
    void* navigatorProbe;
};

static FORCEINLINE void* ComponentLink(Component* other)
{
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(other), &address);
    Component* peer = reinterpret_cast<Component*>(address);
    return peer ? &peer->interfaceTable : nullptr;
}
struct Pathfinder
{
    byte reserved[0x18];
    int state;
    byte pad[12];
    void* network;
    byte pad2[0x11c - 0x30];
    int start, end;
    byte pad3[0x168 - 0x124];
    void* first;
    void* last;
    int count;
};
struct Tactical
{
    void** methods;
    NPC* owner;
    int hint, node;
    size_t reserved;
    void* network;
    Pathfinder* pathfinder;
    bool searching;
    int flags;
    Vector origin, goal;
};
struct NPC
{
    struct Methods
    {
        void* reserved[388];
        void* (*CreateSenses)(NPC*);
        void* (*CreateMoveProbe)(NPC*);
        Component* (*CreateMotor)(NPC*);
        Component* (*CreateLocalNavigator)(NPC*);
        Component* (*CreateNavigator)(NPC*);
        Pathfinder* (*CreatePathfinder)(NPC*);
        Tactical* (*CreateTactical)(NPC*);
        void* pad[22];
        bool (*CreateBehaviors)(NPC*);
    }* methods;
    byte pad[0x5b48 - 8];
    void* senses;
    byte pad2[0x5c28 - 0x5b50];
    Component* navigator;
    Component* local;
    Pathfinder* pathfinder;
    void* moveProbe;
    Component* motor;
    byte pad3[0x5cd0 - 0x5c50];
    Enemies* enemies;
    byte pad4[0x5e08 - 0x5cd8];
    Tactical* tactical;
    byte pad5[16];
    Component overlay;
};
}

// @decomp va=0x140eb88f0 symbol=CreateComponents_140EB88F0 status=cleaned name=CreateComponents subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CreateComponents_140EB88F0(NPC* npc)
{
    if (!g_Network_14D4ECF30)
        return false;
    npc->enemies = CreateEnemies(npc);
    if (!npc->enemies)
        return false;
    npc->senses = npc->methods->CreateSenses(npc);
    if (!npc->senses)
        return false;
    npc->motor = npc->methods->CreateMotor(npc);
    if (!npc->motor)
        return false;
    npc->local = npc->methods->CreateLocalNavigator(npc);
    if (!npc->local)
        return false;
    npc->moveProbe = npc->methods->CreateMoveProbe(npc);
    if (!npc->moveProbe)
        return false;
    npc->navigator = npc->methods->CreateNavigator(npc);
    if (!npc->navigator)
        return false;
    npc->pathfinder = npc->methods->CreatePathfinder(npc);
    if (!npc->pathfinder)
        return false;
    npc->tactical = npc->methods->CreateTactical(npc);
    if (!npc->tactical)
        return false;
    npc->overlay.methods->SetOwner(&npc->overlay, npc);
    Component* motor = npc->motor;
    motor->link = ComponentLink(npc->local);
    _ReadWriteBarrier();
    motor->motorProbe = motor->owner->moveProbe;
    Component* local = npc->local;
    local->link = ComponentLink(npc->navigator);
    _ReadWriteBarrier();
    local->navigatorProbe = local->owner->moveProbe;
    npc->navigator->methods->Init(npc->navigator, g_Network_14D4ECF30);

    void* network = g_Network_14D4ECF30;
    Pathfinder* path = npc->pathfinder;
    path->network = network;
    path->state = 0;
    path->count = 0;
    path->last = path->first = nullptr;
    path->start = path->end = 0;

    Tactical* tac = npc->tactical;
    tac->network = network;
    tac->pathfinder = tac->owner->pathfinder;
    tac->searching = false;
    tac->flags = 0;
    tac->origin.Set(g_Invalid_141F06DE0);
    tac->goal.Set(g_Invalid_141F06DE0);
    tac->hint = tac->node = -1;
    return npc->methods->CreateBehaviors(npc);
}
