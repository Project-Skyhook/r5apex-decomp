// Weapons and combat: client and server implementations for vertex key value.
#include <string.h>
#include "tier0/platform.h"

namespace CombatVertices
{
struct Vector { float components[3]; };
struct Vertices
{
    Vector* data;
    s64 capacity, grow;
    int count;
};

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" double ParseFloat_1411B2F0C(const char*);
extern "C" int IsSpace_1411BB02C(int);
extern "C" void Grow_140223740(Vertices*, int);
extern "C" bool ClientKeyValue_1407D59C0(byte*, const char*, const char*);
extern "C" bool ServerKeyValue_140B5B2E0(byte*, const char*, const char*);

static FORCEINLINE bool IsVertices(const char* key)
{
    return strcmp(key, "verts") == 0;
}

static FORCEINLINE bool ReadVertices(Vertices& vertices, const char* value)
{
    vertices.count = 0;
    if (vertices.grow >= 0)
    {
        if (vertices.data)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            Vector* data = vertices.data;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                data = vertices.data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->Free(data);
            vertices.data = nullptr;
        }
        vertices.capacity = 0;
    }
    Vector point;
    int axis = 0;
    while (*value)
    {
        point.components[axis] = float(ParseFloat_1411B2F0C(value));
        if (axis == 2)
        {
            int index = vertices.count;
            Grow_140223740(&vertices, 1);
            vertices.data[index] = point;
        }
        axis = (axis + 1) % 3;
        while (*value && !IsSpace_1411BB02C(*value))
            ++value;
        while (*value && IsSpace_1411BB02C(*value))
            ++value;
    }
    return true;
}
}
using namespace CombatVertices;

// @decomp va=0x1409ced70 symbol=ClientVertexKeyValue_1409CED70 status=cleaned name=ClientVertexKeyValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientVertexKeyValue_1409CED70(byte* self, const char* key, const char* value)
{
    if (IsVertices(key))
        return ReadVertices(*reinterpret_cast<Vertices*>(self + 0xa48), value);
    return ClientKeyValue_1407D59C0(self, key, value);
}

// @decomp va=0x140f96350 symbol=ServerVertexKeyValue_140F96350 status=cleaned name=ServerVertexKeyValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerVertexKeyValue_140F96350(byte* self, const char* key, const char* value)
{
    if (IsVertices(key))
        return ReadVertices(*reinterpret_cast<Vertices*>(self + 0xb28), value);
    return ServerKeyValue_140B5B2E0(self, key, value);
}

