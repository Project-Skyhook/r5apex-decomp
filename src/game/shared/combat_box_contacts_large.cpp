// Source Engine: Dispatches box-vs-box contact generation for shared combat collision.
#include "tier0/platform.h"

namespace
{
struct Box
{
    byte pad[0x78];
    float* rotation;
    float* position;
    byte pad2[0x2E90 - 0x88];
    float sides[4];
};

struct Contact
{
    float position[4];
    float normal[4];
};

extern "C" int BoxBox_140F5C970(float*, float*, float*, float*, float*, float*,
                                float*, float*, int*, int, Contact*, int);
}

// @decomp va=0x140a82150 symbol=CollideBoxes_140A82150 status=cleaned name=CollideBoxes subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int CollideBoxes_140A82150(Box* a, Box* b, int flags, Contact* contacts, int stride)
{
    float normal[4], depth;
    int code;
    int count = BoxBox_140F5C970(a->position, a->rotation, a->sides,
                                 b->position, b->rotation, b->sides,
                                 normal, &depth, &code, flags & 0xFFFF, contacts, stride);
    for (int i = 0; i < count; ++i)
    {
        auto hit = reinterpret_cast<Contact*>(reinterpret_cast<byte*>(contacts) + i * stride);
        hit->normal[0] = -normal[0];
        hit->normal[1] = -normal[1];
        hit->normal[2] = -normal[2];
    }
    return count;
}
