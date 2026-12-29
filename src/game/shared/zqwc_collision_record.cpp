// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace CollisionRecord
{
struct Vector
{
    float x,y,z;
    FORCEINLINE void Copy(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct Surface
{
    int (**vtable)(Surface*);
    byte pad[0x94];
    float lastTime;
};
struct Record
{
    Surface* surface[2];
    int material[2];
    bool active, processed;
    float elapsed, speed;
    Vector normal, point;
    Vector velocity[2], angular[2];
};
struct Object
{
    byte pad[0x220];
    Vector velocity;
    float w;
    Vector angular;
    byte gap[0x34];
    Surface* surface;
    byte tail[16];
    Record records[2];
};
struct Contact
{
    byte pad[0x30];
    Vector point;
    float w;
    Vector normal;
    byte gap[0x58];
    byte material;
};

extern "C" float g_Time_165710400;
extern "C" Vector g_Zero_167215060;

FORCEINLINE void Capture(Record* record, int index, Object* object)
{
    record->surface[index] = object->surface;
    record->material[index] = object->surface->vtable[0xf8/8](object->surface);
    record->velocity[index].Copy(object->velocity);
    record->angular[index].Copy(object->angular);
}

// @decomp va=0x140a882a0 symbol=RecordCollision_140A882A0 status=cleaned name=RecordCollision subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RecordCollision_140A882A0(Object* self, Object* other, float speed, const Contact& contact)
{
    Record* best = nullptr;
    for (size_t i=0; i<2; ++i)
    {
        Record* record = &self->records[i];
        if (!record->surface[0])
        {
            best = record;
            break;
        }
        if (record->surface[1] == (other ? other->surface : nullptr))
        {
            if (record->speed >= speed)
                return;
            best = record;
            break;
        }
        if (!(record->speed >= speed) && (!best || best->speed > record->speed))
            best = record;
    }
    if (!best)
        return;
    best->elapsed = g_Time_165710400 - self->surface->lastTime;
    self->surface->lastTime = g_Time_165710400;
    Capture(best,0,self);
    if (other)
        Capture(best,1,other);
    else
    {
        best->surface[1] = nullptr;
        best->material[1] = contact.material;
        best->velocity[1].Copy(g_Zero_167215060);
        best->angular[1].Copy(g_Zero_167215060);
    }
    best->speed = speed;
    best->active = true;
    best->processed = false;
    best->point.Copy(contact.point);
    best->normal.Copy({-contact.normal.x,-contact.normal.y,-contact.normal.z});
}
}


