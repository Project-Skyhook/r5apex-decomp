// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Vertex {
    float x, y, z;
    union { u32 rgba; byte channels[4]; };
    float u, v;
    FORCEINLINE Vertex& operator=(const Vertex& src) {
        x = src.x;
        y = src.y;
        z = src.z;
        rgba = src.rgba;
        _ReadWriteBarrier();
        u = src.u;
        v = src.v;
        return *this;
    }
};
struct Batch {
    byte pad[0x14];
    u32 size;
    byte spare[0x2d0 - 0x18];
    Vertex* data;
    u64 reserved;
    u32 capacity;
    FORCEINLINE bool append(const Vertex& src) {
        if (size == capacity)
            return false;
        data[size] = src;
        ++size;
        return true;
    }
};
struct Range { u32 start, count; };
}

// @decomp va=0x140540030 symbol=ClipPolygon_140540030 status=cleaned name=ClipPolygon subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClipPolygon_140540030(Batch* batch, float nx, float ny, float plane,
    const Vertex* input, u32 count, Range* out)
{
    // The polygon is nonempty. Start with its closing edge.
    u32 first = batch->size;
    const Vertex* prev = &input[count - 1];
    float d0 = nx * prev->x + ny * prev->y - plane;
    bool in0 = d0 > 0;
    for (u32 i = 0; i != count; ++i) {
        const Vertex* cur = &input[i];
        float d1 = nx * cur->x + ny * cur->y - plane;
        bool in1 = d1 > 0;
        if (in1 != in0) {
            float t = -(d0 / (d1 - d0));
            Vertex v;
            v.x = prev->x + (cur->x - prev->x) * t;
            v.rgba = 0;
            v.y = prev->y + (cur->y - prev->y) * t;
            v.z = prev->z + (cur->z - prev->z) * t;
            v.u = prev->u + (cur->u - prev->u) * t;
            v.v = prev->v + (cur->v - prev->v) * t;
            int a = int(t * 256.0f);
            int b = 256 - a;
            for (int k = 0; k < 4; ++k)
                v.channels[k] = (cur->channels[k] * a + prev->channels[k] * b) >> 8;
            if (!batch->append(v))
                goto overflow;
        }
        if (in1 && !batch->append(*cur))
            goto overflow;
        prev = cur;
        d0 = d1;
        in0 = in1;
    }
    out->start = first;
    out->count = batch->size - first;
    return;
overflow:
    batch->size = first;
    out->start = first;
    out->count = 0;
}
