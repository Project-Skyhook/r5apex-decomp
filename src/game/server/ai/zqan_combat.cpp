// @decomp-ltcg
#include <intrin.h>

#include "tier0/platform.h"
namespace StringPoolTree
{
struct Node
{
    u16 left, right, parent, color;
    const char* item;
};
struct Tree
{
    bool (*less)(const char* const&, const char* const&);
    Node* nodes;
    ptrdiff_t capacity, grow;
    u16 root, count, free, last;
    Node* elements;
    u16 invalid, reserved;
};
extern "C" Node* At_140481D30(Tree*, u16);
}
using namespace StringPoolTree;

extern "C" u16 Find_140480FF0(Tree*, const char* const&);

#include "game/shared/script_class_registration.h"

namespace
{
using Schedule = int (*)(void*);
struct Selector
{
    Schedule method;
    int adjustment;
};
struct Selectors
{
    Selector* data;
    s64 capacity;
    s64 grow;
    int count;
};
struct ClassInfo
{
    const char* name;
    void* map;
};

extern "C" Tree g_StringPool_1657893A8;
extern "C" Selectors g_Selectors_165DB1718;
extern "C" ClassInfo* g_Classes_165DB00D8;
extern "C" int g_CombatantClass_14172B818;
extern "C" int AddClass_140D855A0();
extern "C" const char* Intern_14047BDA0(Tree*, const char*);
extern "C" void InsertSchedule_1401B4CB0(void*, const char*, const int&);
extern "C" byte g_ScheduleNames_165DB15C0[];
extern "C" void AddName_1401E97E0(void*, const char* const&);
extern "C" int Snipe_140EF3FA0(void*);
extern "C" int MoveToSquadAssignedNode_140EF3D40(void*);
extern "C" int CombatNewEnemy_140EF3B50(void*);
extern "C" int CombatOccludedEnemy_140EF3E40(void*);
extern "C" int EnemyNotAttackable_140EF40E0(void*);

static DECOMP_NOINLINE int AddSelector_140F36E20(Selectors*, Selector value)
{
    using namespace ScriptClasses;
    Selectors& list = g_Selectors_165DB1718;
    int index = list.count;
    s64 required = index + 1;
    s64 capacity = list.capacity;
    if (required - capacity > 0 && list.grow >= 0)
    {
        if (list.grow)
            capacity = (1 + (required - 1) / list.grow) * list.grow;
        else
        {
            if (!capacity)
                capacity = 2;
            while (capacity < required)
                capacity *= 2;
        }
        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                    capacity = (capacity + required) / 2;
        }
        list.capacity = capacity;
        if (list.data)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            list.data = static_cast<Selector*>(g_pMemAlloc->Realloc(list.data, list.capacity * sizeof(Selector)));
        }
        else
        {
            size_t bytes = list.capacity * sizeof(Selector);
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            list.data = static_cast<Selector*>(g_pMemAlloc->Alloc(bytes));
        }
    }
    ++list.count;
    list.data[index] = value;
    return index;
}

static FORCEINLINE const char* Lookup(Tree& pool, const char* name)
{
    u16 index = Find_140480FF0(&pool, name);
    if (index < u16(pool.capacity) && index <= pool.last && At_140481D30(&pool, index)->left != index)
        return (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)pool.nodes[index].item));
    return nullptr;
}

static FORCEINLINE void AddName(const char* name)
{
    const char* text = Lookup(g_StringPool_1657893A8, name);
    const char* value = text && *text ? text : nullptr;
    AddName_1401E97E0(g_ScheduleNames_165DB15C0, value);
}

static FORCEINLINE void Register(ClassInfo& info, const char* name, Schedule method)
{
    Selector value = {method, 0};
    int index = AddSelector_140F36E20(&g_Selectors_165DB1718, value);
    Intern_14047BDA0(&g_StringPool_1657893A8, name);
    int id = index;
    InsertSchedule_1401B4CB0(info.map, name, id);
}
}

// @decomp va=0x140ef2b20 symbol=RegisterCombatSchedules_140EF2B20 status=cleaned name=RegisterCombatSchedules subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RegisterCombatSchedules_140EF2B20()
{
    g_Selectors_165DB1718.count = 0;
    g_CombatantClass_14172B818 = AddClass_140D855A0();
    ClassInfo& info = g_Classes_165DB00D8[g_CombatantClass_14172B818];
    Tree& pool = g_StringPool_1657893A8;
    const char* text = Lookup(pool, "CAI_Combatant");
    if (!text || !*text)
        text = nullptr;
    info.name = text;
    if (!text)
    {
        text = Intern_14047BDA0(&pool, "CAI_Combatant");
        info.name = text && *text ? text : nullptr;
    }
    Register(info, "SelectSchedule_Snipe", Snipe_140EF3FA0);
    AddName("SelectSchedule_Snipe");
    Register(info, "SelectSchedule_MoveToSquadAssignedNode", MoveToSquadAssignedNode_140EF3D40);
    AddName("SelectSchedule_MoveToSquadAssignedNode");
    Register(info, "SelectSchedule_CombatNewEnemy", CombatNewEnemy_140EF3B50);
    Register(info, "SelectSchedule_CombatOccludedEnemy", CombatOccludedEnemy_140EF3E40);
    Register(info, "SelectSchedule_EnemyNotAttackable", EnemyNotAttackable_140EF40E0);
}
