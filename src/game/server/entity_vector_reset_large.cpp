// Server entity transform and state reset helper.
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
    char pad[0x58];
    short index;
    char pad5a[0x120c - 0x5a];
    bool enabled;
    int count;
    int mode;
    float time;
    Vector origin;
    Vector delta;
    int data[10];
    char pad125c[12];
    Vector angles;
    int handle;
};
}
extern "C" ChangeList** g_ChangeLists_14D4EC368;
extern "C" Vector g_Origin_167215060;
extern "C" Vector g_Angles_167215070;
extern "C" void SetMode_140CFA4A0(Entity*, int);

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

// @decomp va=0x140e3d070 symbol=ResetEntity_140E3D070 status=cleaned name=ResetEntity subsys=server_and_world
extern "C" void ResetEntity_140E3D070(Entity* self)
{
    Set(self, self->enabled, true);
    Set(self, self->count, 0);
    Set(self, self->time, 0.0f);
    SetVector(self, self->origin, g_Origin_167215060);
    self->data[0] = self->data[1] = 0;
    self->data[2] = self->data[3] = 0;
    self->data[4] = self->data[5] = 0;
    self->data[6] = self->data[7] = 0;
    self->data[8] = self->data[9] = 0;
    SetVector(self, self->angles, g_Angles_167215070);
    Set(self, self->handle, -1);
    self->delta.x = self->delta.y = 0;
    self->delta.z = 0;
    _ReadWriteBarrier();
    if (self->mode == 2)
        SetMode_140CFA4A0(self, 4);
}
