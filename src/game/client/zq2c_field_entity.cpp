#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <stddef.h>

namespace ClientField
{
struct FieldEntity
{
    void** methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0xa00 - 0x30];
    struct Entry { int value, aux; } values[64];
    bool dirty;
};
struct Fields
{
    int ids[64];
    int count;
    int reserved[66];
};
struct FieldType { int type; byte reserved[52]; };
struct Image
{
    byte pad[0x285a01ac];
    FieldType vars[250];
    byte gap[0x285ae128 - 0x285a01ac - sizeof(FieldType)*250];
    Fields fields[];
};
extern "C" Image __ImageBase;
extern "C" void* g_Methods_141452ED8[];
extern "C" byte g_Render_14144E068[], g_Network_1414522E8[], g_Think_14144CFD8[], g_Unknown_141456950[];
extern "C" void InitBase_1406161B0(FieldEntity*);
struct FieldEntityList
{
    FieldEntity** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(FieldEntityList& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<FieldEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(FieldEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(FieldEntity*);
        list.entries = static_cast<FieldEntity**>(Memory()->Alloc(bytes));
    }
}


extern "C" FieldEntityList g_Fields_164C68CA0;

// @decomp va=0x140888aa0 symbol=InitFieldEntity_140888AA0 status=cleaned name=InitFieldEntity subsys=client_entities
extern "C" FieldEntity* InitFieldEntity_140888AA0(FieldEntity* self, int group)
{
    InitBase_1406161B0(self);
    self->methods = g_Methods_141452ED8;
    self->renderable = g_Render_14144E068;
    self->networkable = g_Network_1414522E8;
    self->thinkable = g_Think_14144CFD8;
    self->unknown = g_Unknown_141456950;
    s64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(group) * sizeof(Fields)));
    auto* values = self->values;
    memset(values, 0, sizeof(self->values));
    for (int i = 0; i < *reinterpret_cast<int*>(reinterpret_cast<s64>(&__ImageBase) + offset + offsetof(Image, fields) + offsetof(Fields, count)); ++i)
    {
        const auto* fields = reinterpret_cast<Fields*>(reinterpret_cast<s64>(__ImageBase.fields) + offset);
        if (__ImageBase.vars[fields->ids[i]].type == 7)
            values[i].value = -1;
    }
    self->dirty = false;
    auto& list = g_Fields_164C68CA0;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = self;
    return self;
}
}

