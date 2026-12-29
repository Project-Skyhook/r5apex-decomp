// Server trigger bounding box setter.
// @decomp-flags /fp:precise
#include <intrin.h>

namespace
{
struct ChangeList
{
    char pad[64];
    short flags[1];
};
struct Trigger;
struct Collision
{
    void* table;
    Trigger* owner;
    char pad[32];
    bool dirty;
};
struct Trigger
{
    void (**table)(Trigger*, float*);
    char pad8[0x50];
    short index;
    char pad5a[0x230 - 0x5a];
    unsigned flags;
    char pad234[0x328 - 0x234];
    Collision collision;
    char pad360[0xd10 - 0x360];
    float current[3];
    int mode;
    float values[6];
};
}
extern "C" ChangeList** g_ChangeLists_14D4EC368;
extern "C" void UpdateCollision_140B75390(Collision*);

static __forceinline void Set(Trigger* self, float& field, float value)
{
    if (field != value)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_ChangeLists_14D4EC368[15]->flags[self->index], 0x200);
        field = value;
    }
}

template<int Slot>
static __forceinline const float& Assign(Trigger* self, float& field, const float& value)
{
    if (field != value)
    {
        self->table[Slot](self, &field);
        field = value;
    }
    return field;
}

// @decomp va=0x140e36180 symbol=SetTriggerBounds_140E36180 status=cleaned name=SetTriggerBounds subsys=server_and_world
extern "C" void SetTriggerBounds_140E36180(Trigger* self, float a, float b, float c, float d, float e, float f)
{
    Set(self, self->values[1], a);
    Set(self, self->values[0], b);
    Set(self, self->values[3], c);
    Set(self, self->values[2], d);
    Set(self, self->values[4], e);
    Set(self, self->values[5], f);

    Assign<292>(self, self->current[1],
        Assign<295>(self, self->current[2],
            Assign<289>(self, self->current[0], self->values[0])));

    Collision& collision = self->collision;
    Trigger* owner = collision.owner;
    short index = owner->index;
    if (index != -1)
    {
        _ReadWriteBarrier();
        if (index != 0)
            goto dirty;
    }
    {
        unsigned char state = owner->flags >> 9;
        if (!(state & 1))
            return;
    }
dirty:
    collision.dirty = true;
    UpdateCollision_140B75390(&collision);
}
