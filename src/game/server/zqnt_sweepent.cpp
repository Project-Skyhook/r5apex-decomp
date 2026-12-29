// @decomp-ltcg
#include <intrin.h>
#include <cstring>

namespace PhysicsSweep
{
struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Collideable
{
    struct Methods { void* pad[0xa8/8]; int (*Group)(Collideable*); };
    Methods* methods;
};
struct Entity
{
    struct Methods
    {
        void* pad[0x368/8];
        bool (*UseFilter)(Entity*);
        void* gap[(0x5d0-0x370)/8];
        int (*SolidMask)(Entity*);
    };
    Methods* methods;
    void* reserved;
    Collideable* collision;
    char gap[0x310-0x18];
    Handle parent;
    char gap2[0x350-0x314];
    unsigned flags;
    unsigned char solid;
    char gap3[0x1208-0x355];
    int group;
    char gap4[0x2408-0x120c];
    Handle* ignored;
    char gap5[0x2468-0x2410];
    __int64 count;
};
inline bool IsTrigger(unsigned flags)
{
    unsigned bits = flags >> 5;
    _ReadWriteBarrier();
    return bits & 1;
}
struct List { Entity** data; char pad[0xa0-8]; __int64 count; };
struct Filter
{
    void* methods;
    char pad[0x20];
    List list;
    char gap[0x18];
    int group;
    int flags;
    void* context;
};
struct Vector { float x, y, z; };
struct Surface { const char* name; int index, flags; };
struct Trace
{
    char pad[0x30];
    float fraction;
    char gap[12];
    Surface surface;
    int hitGroup;
    char gap2[0x180-0x54];
};
struct EngineTrace
{
    struct Methods
    {
        void* pad[8];
        void (*Sweep)(EngineTrace*, Collideable*, const Vector&, const Vector&, int, Filter*, Trace*);
    };
    Methods* methods;
};
extern EngineTrace* g_Trace_14D4EC380;
extern Surface g_Surface_14131BA60;
extern void* g_FilterMethods_1414EB420[];
extern char g_Context_165C55B90;
extern void Init_140C41730(Filter*, Entity*, int);
extern void Grow_1408FE730(List*);
extern bool Test_140C41F70(Entity*, const Vector&, const Vector&, int, Filter*, Trace*);
extern void Copy_140220BF0(Trace*, Trace*);
extern void Destroy_140716530(Filter*);
extern void Sweep_140C421D0(Entity*, const Vector&, const Vector&, int, Trace*);
}
using namespace PhysicsSweep;

// @decomp va=0x140d7d830 symbol=PhysicsSweepEntity status=cleaned name=PhysicsSweepEntity subsys=server_and_world
extern "C" void PhysicsSweepEntity(Entity* self, const Vector& start, const Vector& end, Trace* result)
{
    int mask = self->methods->SolidMask(self);
    if (!self->solid || (self->flags & 0x44) || IsTrigger(self->flags))
    {
        unsigned handle = self->parent.value;
        if (handle != ~0u)
        {
            Entry& entry = g_Entries_14241F1A8[(unsigned short)handle];
            unsigned serial;
            _addcarry_u32(0, 0, handle >> 16, &serial);
            if (entry.serial == serial && entry.entity)
            {
                std::memset(result, 0, sizeof(*result));
                result->surface = g_Surface_14131BA60;
                result->fraction = 1;
                result->hitGroup = 0;
                return;
            }
        }
        mask &= ~0x2000000;
    }
    if (self->methods->UseFilter(self))
    {
        Filter filter;
        Init_140C41730(&filter, self, self->collision->methods->Group(self->collision));
        filter.methods = g_FilterMethods_1414EB420;
        filter.group = self->group;
        for (int i = 0; i < self->count; ++i)
        {
            if (Entity* entity = self->ignored[i].Get())
            {
                auto index = filter.list.count;
                Grow_1408FE730(&filter.list);
                filter.list.data[index] = entity;
            }
        }
        filter.flags = 0;
        filter.context = &g_Context_165C55B90;
        if (!Test_140C41F70(self, start, end, mask, &filter, result))
        {
            Trace trace;
            g_Trace_14D4EC380->methods->Sweep(g_Trace_14D4EC380, self->collision, start, end, mask, &filter, &trace);
            Copy_140220BF0(result, &trace);
        }
        Destroy_140716530(&filter);
    }
    else
        Sweep_140C421D0(self, start, end, mask, result);
}
