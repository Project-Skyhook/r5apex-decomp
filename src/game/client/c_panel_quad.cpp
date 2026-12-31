#include "mathlib/vector.h"
#include <cstring>

namespace SurfaceMesh
{
static FORCEINLINE void CopyVector(Vector& dest, const Vector& src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

struct UV { float u, v; };
struct Vertex
{
    Vector position, normal;
    unsigned color;
    UV texCoord, lightMap, detail;
    Vector tangent;
    float sign;
};
struct Surface
{
    byte pad[0xa18];
    Vector normal, up, tangent;
};
struct Mapper
{
    struct Functions
    {
        void (*Detail)(Mapper*, const Vector&, UV&);
        void (*LightMap)(Mapper*, const Vector&, UV&);
    } *vt;
};
static const UV coords[] = { {0,1}, {0,0}, {1,0}, {1,1} };

// @decomp va=0x14063a9a0 symbol=BuildPanelQuad_14063A9A0 status=cleaned name=BuildPanelQuad subsys=client_entities
extern "C" void BuildPanelQuad_14063A9A0(Surface *surface, Mapper *mapper, Vertex *vertices,
                                        const Vector& origin, const Vector& width, const Vector& height)
{
    Vector corners[4] = {origin, origin.Add(width), origin.Add(width).Add(height), origin.Add(height)};
    for (int i = 0; i < 4; ++vertices, ++i)
    {
        auto* point = &corners[i];
        Vertex& v = *vertices;
        CopyVector(v.position, *point);
        CopyVector(v.normal, surface->normal);
        u32 uBits;
        std::memcpy(&uBits, &coords[i].u, sizeof(uBits));
        v.color = 0xffffffff;
        std::memcpy(&v.texCoord.u, &uBits, sizeof(uBits));
        v.texCoord.v = coords[i].v;
        mapper->vt->LightMap(mapper, *point, v.lightMap);
        mapper->vt->Detail(mapper, *point, v.detail);
        float z = surface->tangent.z;
        float y = surface->tangent.y;
        v.tangent.x = surface->tangent.x;
        v.tangent.y = y;
        v.tangent.z = z;
        v.sign = -1.0f;
    }
}
}
