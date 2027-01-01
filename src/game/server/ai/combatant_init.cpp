#include "tier0/pointer_bits.h"
#include <stddef.h>
#include "tier0/platform.h"

namespace
{
struct Behavior
{
    void* vtable;
    void* owner;
    void* bridgeVtable;
    void* channels;
    size_t capacity, grow;
    int count;
    byte reserved[12];
    void* backBridge;
    bool allocated;
    byte flags[3];
    int type;

    FORCEINLINE void Init(void* methods, void* bridge, int id) volatile
    {
        owner = nullptr;
        channels = nullptr;
        capacity = 0;
        grow = 0;
        count = 0;
        vtable = methods;
        bridgeVtable = bridge;
        backBridge = nullptr;
        allocated = false;
        type = id;
    }
};

struct Combatant
{
    void* vtable;
    byte base[0x5958];
    void* secondary;
    void* tertiary;
    byte state[0x67a8 - 0x5970];
    alignas(8) byte assault[0x6890 - 0x67a8];
    alignas(8) byte auxiliary[0x69c8 - 0x6890];
    Behavior search;
    Behavior patrol;
};
static_assert(sizeof(Behavior) == 0x50, "Behavior layout");

static_assert(offsetof(Combatant, assault) == 0x67A8, "Assault behavior");
static_assert(offsetof(Combatant, auxiliary) == 0x6890, "Auxiliary behavior");
static_assert(offsetof(Combatant, search) == 0x69C8, "Search behavior");

extern "C" void* BaseInit_140E82410(Combatant*);
extern "C" void* AssaultInit_140EDFC40(void*);
extern "C" void* InitAuxiliary_140EE1C50(void*);
extern "C" byte g_Combatant_141599568[];
extern "C" byte g_Secondary_141599508[];
extern "C" byte g_Tertiary_14159A4B0[];
extern "C" byte g_Search_1415993E0[];
extern "C" byte g_SearchBridge_14159ADB8[];
extern "C" byte g_Patrol_141595950[];
extern "C" byte g_PatrolBridge_1415930F8[];
}

// @decomp va=0x140ef2f20 symbol=CombatantInit_140EF2F20 status=cleaned name=CombatantInit subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Combatant* CombatantInit_140EF2F20(Combatant* npc)
{
    BaseInit_140E82410(npc);
    npc->vtable = g_Combatant_141599568;
    npc->secondary = g_Secondary_141599508;
    npc->tertiary = g_Tertiary_14159A4B0;
    AssaultInit_140EDFC40(npc->assault);
    InitAuxiliary_140EE1C50(npc->auxiliary);
    npc->search.Init(g_Search_1415993E0, g_SearchBridge_14159ADB8, 3);
    npc->patrol.Init(PointerOps::ThroughSimd(g_Patrol_141595950), g_PatrolBridge_1415930F8, 4);
    return PointerOps::ThroughCarry(npc);
}
