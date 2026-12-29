// Titan NPC: registers Titan AI schedule selectors and class metadata.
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
extern "C" Selectors g_Selectors_165E58200;
extern "C" ClassInfo* g_Classes_165DB00D8;
extern "C" int g_TitanClass_14172C0EC;
extern "C" int AddClass_140D855A0();
extern "C" const char* Intern_14047BDA0(Tree*, const char*);
extern "C" void InsertSchedule_1401B4CB0(void*, const char*, const int&);
extern "C" int SelectCore_14102E080(void*);
extern "C" int SelectFlightCore_14102E230(void*);
extern "C" int SelectDefensivePlacement_14102E410(void*);
extern "C" int SelectPhysEntKnock_14102E060(void*);

static DECOMP_NOINLINE int AddSelector_141036730(Selectors*, Selector value)
{
    using namespace ScriptClasses;
    Selectors& list = g_Selectors_165E58200;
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

static FORCEINLINE void Register(ClassInfo& info, const char* name, Schedule method)
{
    Selector value = {method, 0};
    int index = AddSelector_141036730(&g_Selectors_165E58200, value);
    Intern_14047BDA0(&g_StringPool_1657893A8, name);
    int id = index;
    InsertSchedule_1401B4CB0(info.map, name, id);
}
}

// @decomp va=0x14102de50 symbol=RegisterTitanSchedules_14102DE50 status=cleaned name=RegisterTitanSchedules subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RegisterTitanSchedules_14102DE50()
{
    g_Selectors_165E58200.count = 0;
    g_TitanClass_14172C0EC = AddClass_140D855A0();
    ClassInfo& info = g_Classes_165DB00D8[g_TitanClass_14172C0EC];
    Tree& pool = g_StringPool_1657893A8;
    const char* text = Lookup(pool, "CNPC_Titan");
    if (!text || !*text)
        text = nullptr;
    info.name = text;
    if (!text)
    {
        text = Intern_14047BDA0(&pool, "CNPC_Titan");
        info.name = text && *text ? text : nullptr;
    }
    Register(info, "SelectSchedule_TitanCore", SelectCore_14102E080);
    Register(info, "SelectSchedule_TitanFlightCore", SelectFlightCore_14102E230);
    Register(info, "SelectSchedule_GotoDefensivePlacement", SelectDefensivePlacement_14102E410);
    Register(info, "SelectSchedule_PhysEntKnock", SelectPhysEntKnock_14102E060);
}


