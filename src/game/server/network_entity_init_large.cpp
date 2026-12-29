// Server networked entity baseline constructor and change-list initializer.
#include <xmmintrin.h>
// @decomp-flags /fp:precise
#include <intrin.h>

namespace
{
struct ChangeList
{
    char pad[64];
    short flags[1];
};
struct Vector
{
    float x, y, z;
};
struct Entity
{
    void* table;
    char pad[0x50];
    short index;
    char pad5a[0xd20 - 0x5a];
    float fields[6];
    int state;
    int reserved;
    float time;
    int handles[2];
    Vector position;
    Vector origin;
};
}
extern "C" ChangeList** g_ChangeLists_14D4EC368;
extern "C" Vector g_Origin_167215060;
extern "C" void* g_EntityTable_1415374D0[];
extern "C" void InitBase_140E31A20(Entity*);

static __forceinline void Changed(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(&g_ChangeLists_14D4EC368[15]->flags[self->index], 0x200);
}

template<class T>
static __forceinline void Set(Entity* self, T& field, T value)
{
    if (field != value)
    {
        Changed(self);
        field = value;
    }
}

static __forceinline void SetVector(Entity* self, Vector& field, const Vector& value)
{
    float x = value.x;
    float y = _mm_cvtss_f32(_mm_load_ss(&value.y));
    float z = value.z;
    if (x != field.x || y != field.y || z != field.z)
    {
        Changed(self);
        field.x = x;
        field.y = y;
        field.z = z;
    }
}

// @decomp va=0x140e32f80 symbol=InitNetworkEntity_140E32F80 status=cleaned name=InitNetworkEntity subsys=server_and_world
extern "C" Entity* InitNetworkEntity_140E32F80(Entity* self)
{
    InitBase_140E31A20(self);
    self->table = g_EntityTable_1415374D0;
    self->fields[0] = self->fields[1] = 0;
    self->fields[2] = self->fields[3] = 0;
    self->fields[4] = self->fields[5] = 0;
    self->time = 0;
    self->handles[0] = self->handles[1] = -1;
    self->position.x = self->position.y = self->position.z = 0;
    self->origin.x = self->origin.y = self->origin.z = 0;

    Set(self, self->state, 0);
    Set(self, self->fields[2], 0.0f);
    Set(self, self->fields[0], 0.0f);
    Set(self, self->fields[1], 0.0f);
    Set(self, self->fields[3], 0.0f);
    Set(self, self->fields[4], 0.0f);
    Set(self, self->fields[5], 0.0f);
    Set(self, self->time, -1.0f);
    SetVector(self, self->origin, g_Origin_167215060);
    return self;
}
