#pragma once
#include "tier0/platform.h"

namespace PolygonDraw
{
struct Polygon
{
    u32 count, capacity;
    struct Point { float x, y; } vertices[16];
};

struct IndexBuffer
{
    u8 pad[24];
    void* vertices;
    u32 vertexCount;
    u32 vertexCapacity;
    u8 reserved[16];
    u16* indices;
    u32 indexCount;
    u32 capacity;
};

static_assert(offsetof(IndexBuffer, indices) == 0x38, "Index array");
static_assert(offsetof(IndexBuffer, capacity) == 0x44, "Index limit");

using Project = bool (*)(const Polygon*, IndexBuffer*);
extern "C" bool ProjectFirst_1402FE870(const Polygon*, IndexBuffer*);
extern "C" bool ProjectSecond_1402FEBE0(const Polygon*, IndexBuffer*);
}
