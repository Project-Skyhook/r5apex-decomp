// @decomp-ltcg
#include "game/shared/physics_body_link.h"

namespace
{
struct Vector { float x, y, z; };
struct Parent { u8 reserved[0x48]; u32 refs; };
struct Body { Parent* parent; u8 reserved[0x38]; u32 flags; u8 storage[0x23c - 0x44]; };
struct Object
{
    struct Methods
    {
        void* reserved[40];
        void (*Accumulate)(Object*, Vector*, Vector*);
    }* methods;
    Body* body;
};
struct Entry { u8 reserved[16]; Object* object; u8 tail[16]; };
struct BodyList
{
    int count;
    int reserved;
    Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
};

static DECOMP_NOINLINE void WeaponListNode_UnlinkAndClear(Body* body)
{
    UnlinkPhysicsBody(reinterpret_cast<u8*>(body));
}
}

// @decomp va=0x140744610 symbol=List744_RunAll_140744610 status=cleaned name=List744_RunAll subsys=client_entities
extern "C" DECOMP_NOINLINE void List744_RunAll_140744610(BodyList* list)
{
    Vector a = {0.0f, 0.0f, 0.0f};
    Vector b = {0.0f, 0.0f, 0.0f};
    for (int i = 0; i < list->count; ++i)
    {
        Object* object = list->Entries()[i].object;
        if (object)
        {
            object->methods->Accumulate(object, &a, &b);
            Body* body = list->Entries()[i].object->body;
            if (!(body->flags & 4))
            {
                ++body->parent->refs;
                WeaponListNode_UnlinkAndClear(body);
                --body->parent->refs;
            }
        }
    }
}
