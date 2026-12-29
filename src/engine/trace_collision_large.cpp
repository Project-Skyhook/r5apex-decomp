// @decomp-flags /fp:precise
// Source Engine: CEngineTrace world/static ray trace and model bone collision ray trace routines.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Trace
{
    u8 pad[0x30];
    float fraction;
    int contents;
    bool allSolid, startSolid;
    u8 reserved[6];
    u64 surface[2];
    float leftSolid;
    u8 tail[0x12c];
};
struct Engine
{
    struct Methods
    {
        void* pad[11];
        void* (*world)(Engine*);
        void* reserved[8];
        void (*traceWorld)(Engine*, void*, Trace*);
    }* methods;
};
}

extern "C" void TraceStatic_140317CD0(const void*, int, int, bool, Trace*);
extern "C" const u64 g_surface_141300AA8[2];

static FORCEINLINE void Clear(Trace* out)
{
    memset(out, 0, sizeof(Trace));
    memcpy(out->surface, g_surface_141300AA8, sizeof(out->surface));
    out->fraction = 1.0f;
    out->leftSolid = 0.0f;
}

// @decomp va=0x1402219d0 symbol=EngineTrace_TraceRayWorldAndStatic status=cleaned name=CEngineTrace::TraceRayWorldAndStatic subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineTrace_TraceRayWorldAndStatic(Engine* self, const void* ray, int mask, Trace* out)
{
    Clear(out);
    void* world = self->methods->world(self);
    TraceStatic_140317CD0(ray, 0, mask, true, out);
    self->methods->traceWorld(self, world, out);
    if (!out->startSolid || !out->allSolid)
    {
        float fraction = out->fraction;
        float scale = fraction;
        float left = out->leftSolid;
        if (fraction == 0.0f)
        {
            scale = left;
            left = 1.0f;
        }
        else
            left /= fraction;
        _ReadWriteBarrier();
        out->fraction = fraction;
        left *= scale;
        out->leftSolid = left;
    }
}

namespace
{
struct Bone
{
    u8 pad[0xb4];
    int collision;
};
struct Model
{
    u8 pad[0xa4];
    int boneOffset;
    u8 reserved[0x16c];
    int collisionOffset;
};
struct Shape
{
    int count;
    u32 points, indices, planes;
    float center[3];
    float radius;
};
struct Collision
{
    int offset0, offset1, offset2;
    int reserved;
    Shape shapes[1];
};
struct ShapeData
{
    const u8* buffers[6];
    int count;
    int flags;
    float center[3];
    float radius;
};
}

extern "C" void TraceShape_140221B30(void*, void*, ShapeData*, Trace*);
extern "C" void FinishTrace_140317C70(void*, Trace*);

// @decomp va=0x140221ce0 symbol=EngineTrace_TraceRayAgainstModelBoneCollision status=cleaned name=CEngineTrace::TraceRayAgainstModelBoneCollision subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineTrace_TraceRayAgainstModelBoneCollision(Engine*, void* ray, void* transform, const Model* model, int index, Trace* out)
{
    if (!model->collisionOffset)
        return;
    const u8* base = reinterpret_cast<const u8*>(model);
    const Bone* bones = reinterpret_cast<const Bone*>(base + model->boneOffset);
    int collision = bones[index].collision;
    if (collision < 0)
        return;
    const u8* block = base + model->collisionOffset;
    const Collision* data = reinterpret_cast<const Collision*>(block);
    const Shape& shape = data->shapes[collision];
    ShapeData local;
    local.buffers[0] = block + shape.points;
    local.buffers[1] = block + data->offset1;
    local.buffers[2] = block + shape.planes;
    local.buffers[3] = block + shape.indices;
    local.buffers[4] = block + data->offset0;
    local.buffers[5] = block + data->offset2;
    local.count = shape.count;
    local.flags = 0;
    memcpy(local.center, shape.center, sizeof(local.center));
    local.radius = shape.radius;
    Clear(out);
    TraceShape_140221B30(ray, transform, &local, out);
    FinishTrace_140317C70(ray, out);
}
