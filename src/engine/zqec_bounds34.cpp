// Updates transformed world bounding boxes for scene items from model view and hull bounds.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
    Vector() = default;
    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Bounds
{
    Vector low, high;
};
struct Header
{
    byte pad[0x6c];
    Bounds hull, view;
};
struct Models
{
    struct Methods
    {
        void* pad[13];
        Header* (*Get)(Models*, u16, bool);
    }* methods;
};
struct SpatialIndex
{
    struct Methods
    {
        void* pad[20];
        void (*Update)(SpatialIndex*, u16, Vector*, Vector*);
        void (*Refresh)(SpatialIndex*, u16);
        void (*Finish)(SpatialIndex*);
    }* methods;
};
struct Model
{
    u16 handle;
    byte pad[6];
    u32 transform;
    byte reserved[20];
};
struct Item
{
    u16 id, flags;
    u32 index;
    byte reserved[8];
};
struct Matrix
{
    float m[16];
};
struct Scene
{
    byte pad[0x10];
    Model* models;
    byte pad2[0x10];
    Item* items;
    byte pad3[8];
    Matrix* matrices;
    byte pad4[12];
    u32 count;
};
extern "C" Models* g_Models_14D40B328;
extern "C" SpatialIndex g_Index_14173B210;
extern "C" void TransformBounds_14028F170(Vector*, Vector*, Matrix*, const Vector&, const Vector&);

static FORCEINLINE Vector Lower(const Vector& a, const Vector& b)
{
    return Vector(
        _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a.x), _mm_load_ss(&b.x))),
        _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a.y), _mm_load_ss(&b.y))),
        _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a.z), _mm_load_ss(&b.z))));
}
static FORCEINLINE Vector Upper(const Vector& a, const Vector& b)
{
    return Vector(
        _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&a.x), _mm_load_ss(&b.x))),
        _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&a.y), _mm_load_ss(&b.y))),
        _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&a.z), _mm_load_ss(&b.z))));
}
}

// @decomp va=0x1402911d0 symbol=UpdateBounds_1402911D0 status=cleaned name=Scene_UpdateBounds subsys=engine_core
extern "C" void UpdateBounds_1402911D0(Scene* scene)
{
    for (u32 i = 0, count = scene->count; i < count; ++i)
    {
        Item& item = scene->items[i];
        Model& __restrict model = scene->models[item.index];
        Header* __restrict header = g_Models_14D40B328->methods->Get(g_Models_14D40B328, model.handle, false);
        Bounds box;
        box.low = Lower(header->view.low, header->hull.low);
        box.high = Upper(header->view.high, header->hull.high);
        u32 transform = model.transform;
        u32 index = (transform >> 1) + (transform & 1) * 3 * scene->count;
        Bounds out;
        TransformBounds_14028F170(&out.low, &out.high, scene->matrices + index, box.low, box.high);
        g_Index_14173B210.methods->Update(&g_Index_14173B210, item.id, &out.low, &out.high);
        g_Index_14173B210.methods->Refresh(&g_Index_14173B210, item.id);
    }
    g_Index_14173B210.methods->Finish(&g_Index_14173B210);
}
