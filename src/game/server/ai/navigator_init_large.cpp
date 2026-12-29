// Server AI navigator component allocation and initialization.
#include "tier1/utl_buffer_purge.h"
#include <float.h>

namespace NavigatorConstruction
{
using namespace BufferCleanup;
extern void* Clear_14119FFD0(void*, int, size_t);
static FORCEINLINE void* Allocate(IMemAlloc* allocator, size_t bytes)
{
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc();
        g_pMemAlloc = allocator;
    }
    using Alloc = void* (*)(IMemAlloc*, size_t);
    return (*reinterpret_cast<Alloc**>(allocator))[1](allocator, bytes);
}
struct Vector
{
    float x, y, z;
    void Copy(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};
struct Component
{
    const char* table;
    void* npc;
    u64 state;
    int count;
    byte pad[12];
    u64 data[2];
    int index;
    byte pad2[12];
    u64 extra[2];
    byte pad3[12];
    int current, previous;
    float duration;
    byte pad4[0x5c];
    int target;
    u32 flags;
    int links[2];
    byte pad5[0x2c];
};
struct Timer
{
    float start, duration;
    void Set(float value)
    {
        duration = value;
        start = -1;
    }
};
struct Navigator
{
    const char* table;
    void* npc;
    const char* secondary;
    int state;
    u16 flags;
    void* interfaces[4];
    Component* component;
    int count;
    byte pad[12];
    u64 data[2];
    void** storage;
    float lastTime;
    byte pad2[8];
    int mode;
    byte pad3[0x3c];
    bool active, pending;
    bool moving;
    int current;
    float interval;
    float update;
    byte pad4[16];
    int links[2];
    u32 options[2];
    u16 status;
    bool valid;
    u32 reserved;
    int id;
    Timer timers[3];
    u64 target;
    int lastTarget;
    u32 reserved2;
    Vector point;
    float distance;
    byte pad5[0x1c];
    int limit;
    float times[2];
    int position;
};
static_assert(sizeof(Component) == 0x108, "Component allocation size");
static_assert(sizeof(Navigator) == 0x160, "Navigator allocation size");
extern const char table_141597900[];
extern const char secondary_14159AE08[];
extern const char component_141510488[];
extern Vector invalid_141F06DE0;
extern void InitComponent_140C96A90(Component*);
extern void SetMode_140F11590(Navigator*, int);
}
using namespace NavigatorConstruction;

// @decomp va=0x140f0d520 symbol=AI_InitNavigator_140F0D520 status=cleaned name=AI_InitNavigator subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Navigator* AI_InitNavigator_140F0D520(Navigator* self, void* npc)
{
    self->npc = npc;
    self->table = table_141597900;
    self->secondary = secondary_14159AE08;
    auto allocator = g_pMemAlloc;
    self->count = 0;
    self->data[0] = 0;
    self->data[1] = 0;
    self->links[0] = self->links[1] = -1;
    self->id = -1;
    self->timers[0].Set(0);
    self->timers[1].Set(0);
    self->timers[2].Set(0);
    self->target = ~u64(0);
    self->lastTarget = -1;
    auto component = static_cast<Component*>(Allocate(allocator, sizeof(Component)));
    Clear_14119FFD0(component, 0, sizeof(Component));
    if (component)
    {
        component->npc = npc;
        component->table = component_141510488;
        component->state = 0;
        component->count = 0;
        component->data[0] = 0;
        component->data[1] = 0;
        component->index = 0;
        component->extra[0] = 0;
        component->extra[1] = 0;
        component->previous = -1;
        component->links[0] = component->links[1] = -1;
        InitComponent_140C96A90(component);
        component->duration = 0.1f;
        component->current = -1;
        component->target = -1;
    }
    else
        component = nullptr;
    allocator = g_pMemAlloc;
    self->component = component;
    self->interfaces[3] = nullptr;
    self->current = 0;
    self->interval = -1;
    auto storage = static_cast<void**>(Allocate(allocator, sizeof(void*)));
    if (storage)
        *storage = nullptr;
    else
        storage = nullptr;
    self->storage = storage;
    self->lastTime = -1;
    self->active = true;
    self->pending = false;
    self->mode = 0;
    self->moving = false;
    SetMode_140F11590(self, 0);
    self->flags = 0;
    self->timers[0].Set(0.25f);
    self->timers[1].Set(3);
    self->timers[2].Set(5);
    self->point.Copy(invalid_141F06DE0);
    self->distance = FLT_MAX;
    self->update = -1;
    self->links[0] = self->links[1] = -1;
    self->status = 0;
    self->valid = false;
    self->interfaces[0] = nullptr;
    self->interfaces[1] = nullptr;
    self->interfaces[2] = nullptr;
    self->limit = 0;
    self->position = 0;
    self->options[0] = 0x10100;
    self->options[1] = 0;
    self->times[0] = -1;
    self->times[1] = -1;
    return self;
}
