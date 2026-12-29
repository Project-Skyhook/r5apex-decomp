#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace CockpitInit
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
    u16 capacity;
    byte gap[20];
    u16 last;
};
struct Vector2 { float x, y; };
struct Controller
{
    struct Methods
    {
        void (*init)(Controller*, void*, void*);
    }* methods;
    void* parent;
    void* data;
    void* next;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
struct Cockpit
{
    void* methods;
    byte pad[8];
    void* secondary[4];
    byte base[0x518 - 0x30];
    const char* name;
    byte pad2[0x750 - 0x520];
    int flags;
    byte pad3[0xff0 - 0x754];
    bool enabled;
    byte pad4[0x1340 - 0xff1];
    float transform[12];
    bool active;
    float angles[3];
    bool visible;
    float fov;
    float orientation[12];
    u64 values[4];
    int count;
    float state[15];
    u64 other[6];
    int index;
    byte gap[0x1480 - 0x144c];
    Controller* controller;
    void* attachment;
    float offsets[5], scales[5];
    bool dirty[5];
    int sections[5];
    bool ready[5];
    Vector2 positions[5];
};
static_assert(offsetof(Cockpit, positions) == 0x14dc && offsetof(Cockpit, orientation) == 0x1388, "Cockpit layout");
extern "C" Node* At_140481D30(Tree*, u16);
extern "C" u16 Find_140480FF0(Tree*, const char* const&);
extern "C" const char* Intern_14047BDA0(Tree*, const char*);
extern "C" Tree Pool_1647CCF48;
extern "C" void Construct_1406928A0(Cockpit*);
extern "C" void Activate_1405FB900(Cockpit*);
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" byte Methods_141493030[], Methods_141492698[], Methods_141491C68[], Methods_141492658[], Methods_141491BA8[];
extern "C" Controller::Methods Methods_141492FC8;
extern "C" Vector2 Default_1693C2A40;

static FORCEINLINE const char* Lookup(const char* name)
{
    Tree& pool = Pool_1647CCF48;
    const char* key = name;
    u16 index = Find_140480FF0(&pool, key);
    if (index < pool.capacity && index <= pool.last && At_140481D30(&pool, index)->left != index)
    {
        if (const char* text = pool.nodes[index].item)
            return text;
    }
    return Intern_14047BDA0(&pool, name);
}
static FORCEINLINE void Identity(float* m)
{
    memset(m, 0, sizeof(float)*12);
    m[0] = 1.f;
    m[5] = 1.f;
    m[10] = 1.f;
}
}
using namespace CockpitInit;

// @decomp va=0x14096b250 symbol=ConstructCockpit_14096B250 status=cleaned name=ConstructTitanCockpit subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Cockpit* ConstructCockpit_14096B250(Cockpit* e)
{
    Construct_1406928A0(e);
    e->active = false;
    e->methods = Methods_141493030;
    e->secondary[0] = Methods_141492698;
    e->secondary[1] = Methods_141491C68;
    e->secondary[2] = Methods_141492658;
    e->secondary[3] = Methods_141491BA8;
    *reinterpret_cast<volatile __unaligned u64*>(e->angles) = 0;
    e->angles[2] = 0;
    e->visible = false;
    e->fov = 70.f;
    for (int i = 0; i < 4; ++i)
        e->values[i] = 0;
    e->count = 0;
    for (int i = 0; i < 6; ++i)
        e->other[i] = 0;
    e->index = 0;
    memset(e->state, 0, sizeof(e->state));
    e->attachment = nullptr;
    Identity(e->orientation);
    e->name = Lookup("titan_cockpit");
    _ReadWriteBarrier();
    e->enabled = true;
    Activate_1405FB900(e);

    e->offsets[0] = 0.f;
    e->scales[0] = 1.f;
    e->sections[0] = 0;
    e->positions[0].x = Default_1693C2A40.x;
    e->positions[0].y = Default_1693C2A40.y;
    e->dirty[0] = false;
    e->ready[0] = false;
    e->offsets[1] = 0.f;
    e->scales[1] = 1.f;
    e->sections[1] = 0;
    Allocator* alloc = Memory_14D40B538;
    e->positions[1].x = Default_1693C2A40.x;
    e->positions[1].y = Default_1693C2A40.y;
    e->dirty[1] = false;
    e->ready[1] = false;
    for (int i = 2; i < 5; ++i)
    {
        e->offsets[i] = 0.f;
        e->scales[i] = 1.f;
        e->sections[i] = 0;
        e->positions[i].x = Default_1693C2A40.x;
        e->positions[i].y = Default_1693C2A40.y;
        e->dirty[i] = false;
        e->ready[i] = false;
    }
    if (!alloc)
    {
        alloc = CreateAllocator_140462930();
        Memory_14D40B538 = alloc;
    }
    auto* ctrl = static_cast<Controller*>(alloc->Alloc(sizeof(Controller)));
    if (ctrl)
    {
        ctrl->methods = &Methods_141492FC8;
        ctrl->parent = nullptr;
        ctrl->data = nullptr;
        ctrl->next = nullptr;
    }
    else
        ctrl = nullptr;
    e->controller = ctrl;
    ctrl->methods->init(ctrl, nullptr, nullptr);
    e->flags |= 1;
    Identity(e->transform);
    return e;
}
