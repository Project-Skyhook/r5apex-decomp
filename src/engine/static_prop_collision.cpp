// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "mathlib/vmatrix.h"

namespace
{
struct StaticProp
{
    u16 handle;
    byte reserved[6];
    u32 transform;
    byte pad[20];
};
struct Shape
{
    s32 type;
    u32 data, indices, geometry;
    Vector center;
    float radius;
};
struct CollisionData
{
    s32 vertices, planes, edges, count;
    Shape shapes[1];
};
struct ShapeInfo
{
    char *data, *planes, *geometry, *indices, *vertices, *edges;
    s32 type, flags;
    Vector center;
    float radius;
};
struct Studio
{
    byte pad[0x154];
    unsigned flags;
    byte reserved[0x214 - 0x158];
    int collisionOffset;
    s16 models[1];
};
struct ModelCache
{
    struct Methods
    {
        void* pad[13];
        Studio* (*GetStudio)(ModelCache*, u16, int);
    }* methods;
};
struct Query
{
    byte pad[32];
    unsigned mask;
    int level;
    byte reserved[0x90 - 0x28];
    byte selection[1];
};
static_assert(sizeof(Shape) == 32, "Collision shape stride");
static_assert(sizeof(StaticProp) == 32, "Static prop stride");
extern "C" StaticProp* g_StaticProps_141744E80;
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" VMatrix* g_Transforms_141744EA8;
extern "C" unsigned g_TransformCount_141744EBC;
extern "C" int SelectModel_140294E30(int, StaticProp*, u32, void*);
extern "C" void AddShape_1402DCBF0(void*, ShapeInfo*, VMatrix*, void*, int);
}

// @decomp va=0x1402db020 symbol=AddStaticPropShape_1402DB020 status=cleaned name=sub_1402db020 subsys=network
extern "C" DECOMP_NOINLINE void AddStaticPropShape_1402DB020(Query* output, const u32* handle)
{
    u32 id = *handle;
    u32 propIndex = id & 0xffffff;
    StaticProp* prop = g_StaticProps_141744E80 + propIndex;
    Studio* studio = g_ModelCache_14D40B328->methods->GetStudio(g_ModelCache_14D40B328, prop->handle, 0);
    if (!(output->mask & (studio->flags | 0x20)))
        return;

    int slot = SelectModel_140294E30(output->level, prop, id, output->selection);
    s16 index = studio->models[slot];
    if (!studio->collisionOffset || index < 0)
        return;
    char* base = reinterpret_cast<char*>(studio) + studio->collisionOffset;
    CollisionData* collision = reinterpret_cast<CollisionData*>(base);
    Shape& shape = collision->shapes[index];
    ShapeInfo info;
    info.data = base + shape.data;
    info.planes = base + collision->planes;
    info.geometry = base + shape.geometry;
    info.indices = base + shape.indices;
    info.vertices = base + collision->vertices;
    info.edges = base + collision->edges;
    info.type = shape.type;
    info.flags = 0;
    info.center = shape.center;
    info.radius = shape.radius;
    u32 pair = prop->transform;
    u32 offset = (pair >> 1) + (pair & 1) * g_TransformCount_141744EBC * 3;
    AddShape_1402DCBF0(output, &info, g_Transforms_141744EA8 + offset, nullptr, propIndex + 1);
}
