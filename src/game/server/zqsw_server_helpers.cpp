// Server: compact linked-list advance, registration, apply, and dispatch helpers.
#include "tier0/platform.h"

namespace ServerHelpers
{
struct Node
{
    byte base[8];
    int id;
    byte gap[0xb88 - 12];
    Node* link;
};
extern Node* g_Current_16981D1A0;
extern int g_CurrentId_141F071EC;
struct Service
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual void Register(bool, void*, int, void*) = 0;
};
extern Service* g_Service_14D4EC4B8;
struct Vector
{
    float x, y, z;
};
extern "C" void Apply_140DB85C0(void*, Vector*);
extern "C" void Forward_140BD6B20(void*, void*, void*, void*, void*, int, int);
extern "C" void Dispatch_140E06BD0(unsigned, void*, int, float, void*, int, void*);
}
using namespace ServerHelpers;

// @decomp va=0x140e06410 symbol=Advance_140E06410 status=cleaned name=Advance subsys=server_and_world
extern "C" DECOMP_NOINLINE void Advance_140E06410()
{
    if (g_Current_16981D1A0->link)
        g_Current_16981D1A0->link->link = g_Current_16981D1A0;
    g_Current_16981D1A0 = g_Current_16981D1A0->link;
    if (g_Current_16981D1A0)
        g_CurrentId_141F071EC = g_Current_16981D1A0->id;
    else
        g_CurrentId_141F071EC = -1;
}

// @decomp va=0x140d5ab80 symbol=Register_140D5AB80 status=cleaned name=Register subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Register_140D5AB80(void* item)
{
    g_Service_14D4EC4B8->Register(true, item, -1, nullptr);
    return true;
}

// @decomp va=0x140db86a0 symbol=Apply_140DB86A0 status=cleaned name=Apply subsys=server_and_world
extern "C" DECOMP_NOINLINE void Apply_140DB86A0(void* self, const Vector* source)
{
    Vector copy = {source->x, source->y, source->z};
    Apply_140DB85C0(self, &copy);
}

// @decomp va=0x140dd9ec0 symbol=Forward_140DD9EC0 status=cleaned name=Forward subsys=server_and_world
extern "C" DECOMP_NOINLINE void Forward_140DD9EC0(void* self, void* a, void* b, void* c, int d, int e)
{
    Forward_140BD6B20(self, self, a, b, c, d, e);
}

// @decomp va=0x140c46f50 symbol=Dispatch_140C46F50 status=cleaned name=Dispatch subsys=server_and_world
extern "C" DECOMP_NOINLINE void Dispatch_140C46F50(void* self, void* data, unsigned a, unsigned b, void* other, float value, float factor)
{
    Dispatch_140E06BD0(a | b, other, int(value), factor, self, 0, data);
}
