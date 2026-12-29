// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>
#include "vscript/script_numeric.h"
#include <xmmintrin.h>

// --- Merged from pt1_alpha_decay_large.cpp ---
namespace src_u0 {
// Source Engine particles: C_OP_AlphaDecay::vfunc_14 (AlphaDecay_Operate) implementation.

namespace
{
struct AlphaDecay
{
    byte base[0x70];
    float threshold;
};

struct Collection
{
    byte reserved[0x4C];
    int blocks;
    byte storage[0x228 - 0x50];
    const __m128* attributes[25];
    size_t stride[25];
    byte extra[0x72C - 0x3B8];
    int killCount;
    u32* killList;

    void Kill(int i)
    {
        killList[killCount] = i & 0xFFFFFF;
        ++killCount;
    }
};
}

// @decomp va=0x140ad3f00 symbol=AlphaDecay_Operate_140AD3F00 status=cleaned name=C_OP_AlphaDecay::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void AlphaDecay_Operate_140AD3F00(AlphaDecay* op, Collection* particles)
{
    int count = particles->blocks << 2;
    __m128 threshold = _mm_set1_ps(op->threshold + FLT_EPSILON);
    const __m128* alpha = particles->attributes[7];
    const __m128* secondary = particles->attributes[16];
    size_t step = particles->stride[7] / 4;
    size_t secondaryStep = particles->stride[16] / 4;
    for (int i = 0; i < count; i += 4)
    {
        __m128 combined = _mm_mul_ps(_mm_loadu_ps(reinterpret_cast<const float*>(alpha)), *secondary);
        int mask = _mm_movemask_ps(_mm_cmple_ps(combined, threshold));
        if (mask)
        {
            if (mask & 1) particles->Kill(i);
            if (mask & 2) particles->Kill(i + 1);
            if (mask & 4) particles->Kill(i + 2);
            if (mask & 8) particles->Kill(i + 3);
        }
        alpha += step;
        secondary += secondaryStep;
    }
}
} // namespace src_u0

// --- Merged from pt1_array_describe_large.cpp ---
namespace src_u1 {
// Source Engine particles: SQArray::Describe implementation.

namespace
{
using namespace ScriptNumeric;
struct SQArray
{
    byte reserved[0x38];
    SharedState* state;
    int context;
    Value* values;
    u32 count;
};
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" int DescribeValue_140B2BEE0(SharedState*, const Value*, char*, int, int, int);
}

// @decomp va=0x140b1d550 symbol=SQArray_Describe_140B1D550 status=cleaned name=SQArray::Describe subsys=particles
extern "C" DECOMP_NOINLINE int SQArray_Describe_140B1D550(SQArray* array, char* output,
    int size, int maxDepth, int depth)
{
    char* start = output;
    char* end = output + size;
    output += Format_14047CBE0(output, size, "[");
    const int nextDepth = depth + 1;
    if (nextDepth >= maxDepth && array->count)
        output += Format_14047CBE0(output, end - output, " ... /*%i*/]", array->count);
    else
    {
        for (int i = 0; i < int(array->count) && i < 3; ++i)
        {
            if (i > 0)
                output += Format_14047CBE0(output, end - output, ", ");
            output += DescribeValue_140B2BEE0(array->state, &array->values[u32(i)], output, int(end - output), maxDepth, nextDepth);
        }
        if (array->count > 3)
            output += Format_14047CBE0(output, end - output, " ... /*%i more*/]", array->count - 3);
        else
            output += Format_14047CBE0(output, end - output, "]");
    }
    return int(output - start);
}
} // namespace src_u1

// --- Merged from pt1_array_insert_large.cpp ---
namespace src_u2 {
// Source Engine particles: SQArray_Insert implementation.

namespace
{
using namespace ScriptNumeric;
struct Array
{
    int context;
    Value* data;
    u32 size, capacity;
};
struct SQArray
{
    byte reserved[0x40];
    Array values;
};

extern "C" void Resize_140B241F0(Array*, int, const Value&);

static FORCEINLINE void Assign(Value& dest, const Value& src)
{
    if (src.type & 0x8000000)
        ++src.object->refs;
    if (dest.type & 0x8000000u)
    {
        RefCounted* old = dest.object;
        dest = src;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = src;
}

static FORCEINLINE void Insert(Array& a, u32 index, const Value& value)
{
    Value empty;
    empty.tag = 0x1000001;
    std::memset(&empty.object, 0, sizeof(empty.object));
    Resize_140B241F0(&a, a.size + 1, empty);
    for (u32 i = a.size - 1; i > index; --i)
        Assign(a.data[i], a.data[i - 1]);
    Assign(a.data[index], value);
}
}

// @decomp va=0x140b1d760 symbol=SQArray_Insert_140B1D760 status=cleaned name=SQArray_Insert subsys=particles
extern "C" DECOMP_NOINLINE bool SQArray_Insert_140B1D760(SQArray* array, int index, const Value& src)
{
    if (index < 0 || index > int(array->values.size))
        return false;
    Value copy = src;
    if (copy.type & 0x8000000)
        ++copy.object->refs;
    Insert(array->values, index, copy);
    if ((copy.type & 0x8000000) && --copy.object->refs == 0)
        copy.object->Release();
    return true;
}
} // namespace src_u2

// --- Merged from pt1_array_remove_large.cpp ---
namespace src_u3 {
// Source Engine particles: SQArray_Remove implementation.

namespace
{
using namespace ScriptNumeric;
struct Array
{
    int context;
    Value* data;
    u32 size, capacity;
};
struct SQArray
{
    byte reserved[0x40];
    Array values;
};

}

// @decomp va=0x140b1d920 symbol=SQArray_Remove_140B1D920 status=cleaned name=SQArray_Remove subsys=particles
extern "C" DECOMP_NOINLINE bool SQArray_Remove_140B1D920(SQArray* array, int index)
{
    Array& a = array->values;
    if (index < 0 || index >= int(a.size))
        return false;

    u32 i = index;
    Value& item = a.data[i];
    if ((item.type & 0x8000000u) && --item.object->refs == 0)
        item.object->Release();
    if (i < a.size - 1)
        std::memmove(a.data + i, a.data + (i + 1), sizeof(Value) * (a.size - i - 1));
    --a.size;
    return true;
}
} // namespace src_u3

// --- Merged from pt1_attribute_masks_large.cpp ---
namespace src_u4 {
// Source Engine particles: CParticleOperatorDefinition::vfunc_4 (C_INIT_ColorLitPerParticle_QueryAttributeMask), CParticleOperatorDefinition::vfunc_4 (C_OP_ControlpointLight_QueryAttributeMask), and CParticleOperatorDefinition::vfunc_4 (C_OP_ColorInterpolate_QueryAttributeMask) implementations.

namespace ParticleDefinition
{
struct Operator;
struct Methods
{
    void* slots[7];
    u32 (*AttributeMask)(Operator*);
};

struct Operator
{
    const Methods* methods;
};

static FORCEINLINE u32 InitialMask(u32 value)
{
    u32 mask;
    _addcarry_u32(0, value, 0, &mask);
    return mask;
}

static FORCEINLINE u32 ConvertAttributes(u32 attributes)
{
    u32 mask = InitialMask((attributes & 5) ? 2 : 0);
    if (attributes & 0x102)     mask |= 4;
    if (attributes & 0x101030)  mask |= 0x10;
    if (attributes & 0x1800408) mask |= 0x20;
    if (attributes & 0x100C0)   mask |= 0x40;
    if (attributes & 0x2200)    mask |= 0x80;
    if (attributes & 0xC000)    mask |= 0x100;
    if (attributes & 0x280000)  mask |= 0x200;
    return mask;
}

}

using namespace ParticleDefinition;

extern "C" const Methods C_INIT_ColorLitPerParticle_Methods_1414C2760;

// @decomp va=0x140ac5440 symbol=C_INIT_ColorLitPerParticle_QueryAttributeMask_140AC5440 status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_ColorLitPerParticle_QueryAttributeMask_140AC5440()
{
    struct Instance : Operator { u8 data[0xB0 - sizeof(Operator)]; };
    Instance op;
    op.methods = &C_INIT_ColorLitPerParticle_Methods_1414C2760;
    *reinterpret_cast<u32*>(op.data + 0x90 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x94 - sizeof(Operator)) = 0;
    return ConvertAttributes(C_INIT_ColorLitPerParticle_Methods_1414C2760.AttributeMask(&op));
}

extern "C" const Methods C_OP_ControlpointLight_Methods_1414CFA60;

// @decomp va=0x140ae8360 symbol=C_OP_ControlpointLight_QueryAttributeMask_140AE8360 status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_ControlpointLight_QueryAttributeMask_140AE8360()
{
    struct Instance : Operator { u8 data[0x310 - sizeof(Operator)]; };
    Instance op;
    op.methods = &C_OP_ControlpointLight_Methods_1414CFA60;
    *reinterpret_cast<u32*>(op.data + 0x81 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0xB5 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0xE9 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x11D - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x1A8 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x218 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x288 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x2F8 - sizeof(Operator)) = 0;
    return ConvertAttributes(C_OP_ControlpointLight_Methods_1414CFA60.AttributeMask(&op));
}

extern "C" const Methods C_OP_ColorInterpolate_Methods_1414CD2F0;

// @decomp va=0x140ae88d0 symbol=C_OP_ColorInterpolate_QueryAttributeMask_140AE88D0 status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_ColorInterpolate_QueryAttributeMask_140AE88D0()
{
    struct Instance : Operator { u8 data[0x90 - sizeof(Operator)]; };
    Instance op;
    op.methods = &C_OP_ColorInterpolate_Methods_1414CD2F0;
    *reinterpret_cast<u32*>(op.data + 0x70 - sizeof(Operator)) = 0;
    return ConvertAttributes(C_OP_ColorInterpolate_Methods_1414CD2F0.AttributeMask(&op));
}
} // namespace src_u4

// --- Merged from pt1_collection_count.cpp ---
namespace src_u5 {
// Source Engine particles: GetParticleCollectionCount implementation.

namespace
{
struct ParticleDefinition
{
    byte reserved[0x1d9];
    bool useSharedCount;
};

struct ParticleCollection
{
    byte reserved[0x5c];
    int count;
    byte reserved60[0x38];
    const ParticleDefinition* definition;
    byte reservedA0[0x110];
    u16 sharedCountHandle;
};

struct SharedCount
{
    int count;
    u32 generation;
};

struct ParticleManager
{
    byte reserved[0x88];
    const SharedCount* counts;
};

extern "C" const ParticleManager* g_ParticleManager_14D4E6D50;
}

// @decomp va=0x140b19920 symbol=GetParticleCollectionCount_140B19920 status=cleaned name=GetParticleCollectionCount subsys=particles
extern "C" DECOMP_NOINLINE int GetParticleCollectionCount_140B19920(const ParticleCollection* collection)
{
    if (collection->definition && collection->definition->useSharedCount)
    {
        const u16 handle = collection->sharedCountHandle;
        return handle != 0xffff ? g_ParticleManager_14D4E6D50->counts[handle].count : 0;
    }
    return collection->count;
}
} // namespace src_u5

// --- Merged from pt1_collection_finished.cpp ---
namespace src_u6 {
// Source Engine particles: IsParticleCollectionFinished implementation.

namespace
{
struct ParticleCollection;
struct Emitter
{
    struct Methods
    {
        void* slots[38];
        bool (*IsActive)(Emitter*, const ParticleCollection*, const void*);
    }* methods;
};
struct ChildInfo
{
    byte reserved[0x1c];
    bool optional;
    byte reserved1D[3];
};
struct ParticleDefinition
{
    byte reserved[0x268];
    Emitter** emitters;
    byte reserved270[0x10];
    int emitterCount;
    byte reserved284[0x44];
    const ChildInfo* children;
    byte reserved2D0[0x98];
    const size_t* emitterOffsets;
};
struct ParticleTimeState
{
    byte reserved[0xe];
    bool busy;
};
struct ParticleCollection
{
    byte reserved[0x5c];
    int count;
    byte reserved60[0x38];
    const ParticleDefinition* definition;
    byte reservedA0[8];
    bool paused;
    byte reservedA9[5];
    bool waitForOptionalChildren;
    byte reservedAF[9];
    const ParticleTimeState* timeState;
    byte reservedC0[0x79];
    bool finished;
    byte reserved13A[0x26];
    const byte* operatorData;
    const ParticleCollection* nextSibling;
    byte reserved170[0x30];
    const ParticleCollection* firstChild;
    byte reserved1A8[0x548];
    u32 flags;
};
}

// @decomp va=0x140b18ca0 symbol=IsParticleCollectionFinished_140B18CA0 status=cleaned name=IsParticleCollectionFinished subsys=particles
extern "C" DECOMP_NOINLINE bool IsParticleCollectionFinished_140B18CA0(const ParticleCollection* collection)
{
    if (collection->finished)
        return true;
    if (collection->timeState && collection->timeState->busy)
        return false;
    if (!collection->definition)
        return true;
    if ((collection->flags & 1u) || collection->count || collection->paused)
        return false;

    const s64 count = collection->definition->emitterCount;
    if (count > 0)
    {
        s64 index = 0;
        do
        {
            const auto* definition = collection->definition;
            const byte* operatorData = collection->operatorData;
            Emitter* emitter = definition->emitters[index];
            if (emitter->methods->IsActive(emitter, collection, operatorData + definition->emitterOffsets[index]))
                return false;
        } while (++index < count);
    }

    s64 childIndex = 0;
    for (const ParticleCollection* child = collection->firstChild; child; child = child->nextSibling, ++childIndex)
    {
        if (!IsParticleCollectionFinished_140B18CA0(child) && !collection->definition->children[childIndex].optional)
            return false;

        if (collection->definition->children[childIndex].optional &&
            !IsParticleCollectionFinished_140B18CA0(child) && collection->waitForOptionalChildren)
            return false;
    }
    return true;
}
} // namespace src_u6

// --- Merged from pt1_context_offsets.cpp ---
namespace src_u7 {
// Source Engine particles: BuildParticleContextOffsets implementation.

namespace
{
struct ParticleOperator
{
    struct Methods
    {
        void* reserved[2];
        s64 (*GetFixedContextBytes)(ParticleOperator*);
        s64 (*GetParticleContextBytes)(ParticleOperator*);
    }* methods;
};

template <typename T>
struct ParticleVector
{
    T* data;
    s64 capacity, growSize;
    int count;
};

struct ParticleDefinition
{
    byte reserved[0xc8];
    s64 contextSize;
    byte reservedD0[0x10];
    int maxParticles;
    byte reservedE4[0x124];
    ParticleVector<ParticleOperator*> operators[6];
    byte reserved2C8[0x40];
    ParticleVector<s64> offsets[6];
};

extern "C" void UtlVecAddMult_1401ee690(ParticleVector<s64>*, int);
}

// @decomp va=0x140b12090 symbol=BuildParticleContextOffsets_140B12090 status=cleaned name=BuildParticleContextOffsets subsys=particles
extern "C" DECOMP_NOINLINE void BuildParticleContextOffsets_140B12090(ParticleDefinition* definition)
{
    ParticleVector<ParticleOperator*>* operators[] = {
        &definition->operators[0], &definition->operators[1], &definition->operators[2],
        &definition->operators[3], &definition->operators[4], &definition->operators[5],
    };
    ParticleVector<s64>* offsets[] = {
        &definition->offsets[0], &definition->offsets[1], &definition->offsets[2],
        &definition->offsets[3], &definition->offsets[4], &definition->offsets[5],
    };

    int maxParticles = definition->maxParticles;
    maxParticles = maxParticles > 5000 ? 5000 : maxParticles;
    int paddedCount = ((maxParticles + 3) / 4) * 4 + 4;
    definition->contextSize = 0;

    for (int kind = 0; kind < 6; ++kind)
    {
        auto* ops = operators[kind];
        s64 index = 0;
        const s64 count = ops->count;
        if (count > 0)
        {
            auto* contextOffsets = offsets[kind];
            for (; index < count; ++index)
            {
                const int slot = contextOffsets->count;
                UtlVecAddMult_1401ee690(contextOffsets, 1);
                contextOffsets->data[slot] = definition->contextSize;
                ParticleOperator* op = ops->data[index];
                const s64 fixedBytes = op->methods->GetFixedContextBytes(op);
                definition->contextSize = (definition->contextSize + fixedBytes + 15) & ~15ll;
                op = ops->data[index];
                s64 particleBytes = op->methods->GetParticleContextBytes(op);
                particleBytes *= paddedCount;
                definition->contextSize = (definition->contextSize + particleBytes + 15) & ~15ll;
            }
        }
    }
}
} // namespace src_u7

// --- Merged from pt1_draw_trail_batch.cpp ---
namespace src_u8 {
// Source Engine particles: C_OP_RenderSpritesTrail::vfunc_52 (RenderSpriteTrailBatch) implementation.

namespace
{
struct RenderContext { void* view; };
struct TrailState
{
    byte reserved[0x40];
    void* material;
    u32 format;
    int handle;
};
struct ParticleDefinition
{
    byte reserved[0x328];
    size_t* offsets;
};
struct ParticleCollection
{
    byte reserved[0x5c];
    int count;
    byte reserved60[0x38];
    ParticleDefinition* definition;
    byte reservedA0[0xc0];
    byte* storage;
};
struct RenderEntry
{
    ParticleCollection* collection;
    void* output;
    u16 renderer, group;
    u32 flags;
};

extern "C" void PrepareView_1403FB040(void*);
extern "C" void DrawTrailBatch_140AF6880(RenderEntry*, RenderEntry*, void*, u32, bool, RenderContext*);
}

// @decomp va=0x140af5cd0 symbol=RenderSpriteTrailBatch_140AF5CD0 status=cleaned name=C_OP_RenderSpritesTrail::vfunc_52 subsys=particles
extern "C" DECOMP_NOINLINE void RenderSpriteTrailBatch_140AF5CD0(void*, RenderEntry** current,
    RenderEntry* end, RenderContext* context)
{
    RenderEntry** output = current;
    PrepareView_1403FB040(context->view);
    RenderEntry* entry = *current;
    RenderEntry* first = entry;
    int vertexCount = 0;
    int batchCount = 0;
    void* material = nullptr;
    u32 format = 0;
    bool indexed = false;
    const u16 group = entry->group;
    do
    {
        const ParticleCollection* collection = entry->collection;
        const TrailState* state = reinterpret_cast<const TrailState*>(collection->storage +
            collection->definition->offsets[entry->renderer]);

        if (state->material != material || batchCount == 64)
        {
            if (vertexCount)
                DrawTrailBatch_140AF6880(first, entry, material, format, indexed, context);
            material = state->material;
            format = state->format;
            vertexCount = 0;
            indexed = false;
            batchCount = 0;
            first = entry;
        }

        indexed |= state->handle != -1;
        ++batchCount;
        ++entry;
        vertexCount += collection->count * 4;
    } while (entry != end && entry->group == group);

    if (vertexCount)
        DrawTrailBatch_140AF6880(first, entry, material, format, indexed, context);
    *output = entry;
}
} // namespace src_u8

// --- Merged from pt1_has_collection_flag.cpp ---
namespace src_u9 {
// Source Engine particles: HasParticleCollectionFlag implementation.

namespace
{
struct ParticleCollection
{
    byte reserved[0x40];
    u32 flags;
    byte reserved44[0x18];
    int activeCount;
    byte reserved60[0x108];
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
};
struct ParticleSetting
{
    byte reserved[0x6c];
    int enabled;
};
extern "C" const ParticleSetting* g_ParticleSetting_142348348;
}

// @decomp va=0x140b141c0 symbol=HasParticleCollectionFlag_140B141C0 status=cleaned name=HasParticleCollectionFlag subsys=particles
extern "C" DECOMP_NOINLINE bool HasParticleCollectionFlag_140B141C0(const ParticleCollection* collection, int offset, bool mode)
{
    if (collection->activeCount && reinterpret_cast<const byte*>(collection)[offset])
    {
        int selected = g_ParticleSetting_142348348->enabled && (collection->flags & 0x1000000) ? 1 : 0;
        if (selected == int(mode))
            return true;
    }

    for (ParticleCollection* child = collection->firstChild; child; child = child->nextSibling)
    {
        if (HasParticleCollectionFlag_140B141C0(child, offset, mode))
            return true;
    }
    return false;
}
} // namespace src_u9

// --- Merged from pt1_model_draw_large.cpp ---
namespace src_u10 {
// Source Engine particles: DrawParticleModel implementation.

namespace
{
struct Matrix { float m[3][4]; };
struct RenderData
{
    u16 model;
    float color[3];
    float alpha;
    u16 skin;
    int body;
    int unused;
    byte flags;
};
struct DrawInfo
{
    void* header;
    void* hardware;
    void *renderable, *lighting;
    Matrix transform;
    int lod, body;
    u16 skin, reserved, decal, instance;
    byte flags;
    byte padding[15];
};
struct ModelCache
{
    struct Methods
    {
        void* slots[13];
        void* (*Header)(ModelCache*, u16, int);
        void* unused[4];
        void* (*Hardware)(ModelCache*, u16);
    }* methods;
};
struct Renderer
{
    struct Methods
    {
        void* slots[23];
        void (*Color)(Renderer*, const float*);
        void (*Alpha)(Renderer*, float, int);
        void (*Draw)(Renderer*, void*, DrawInfo*, const Matrix*, int);
    }* methods;
};
extern "C" void* g_RenderContext_14D40B320;
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" Renderer* g_Renderer_14D40B330;
}

// @decomp va=0x140b06ab0 symbol=DrawParticleModel_140B06AB0 status=cleaned name=DrawParticleModel subsys=particles
extern "C" DECOMP_NOINLINE void DrawParticleModel_140B06AB0(const RenderData* data, const Matrix* matrix,
    const Matrix* bones, int flags, u16 instance)
{
    if (!g_RenderContext_14D40B320 || !g_ModelCache_14D40B328 || !g_Renderer_14D40B330 || data->model == 0xffff)
        return;

    g_Renderer_14D40B330->methods->Color(g_Renderer_14D40B330, data->color);
    g_Renderer_14D40B330->methods->Alpha(g_Renderer_14D40B330, data->alpha, 0);
    DrawInfo info;
    info.header = g_ModelCache_14D40B328->methods->Header(g_ModelCache_14D40B328, data->model, 0);
    info.hardware = g_ModelCache_14D40B328->methods->Hardware(g_ModelCache_14D40B328, data->model);
    info.renderable = nullptr;
    info.lod = -1;
    info.body = data->body;
    info.skin = data->skin;
    info.decal = 0;
    info.lighting = nullptr;
    info.transform = *matrix;
    info.instance = instance;
    info.flags = data->flags;
    g_Renderer_14D40B330->methods->Draw(g_Renderer_14D40B330, nullptr, &info, bones, flags);
}
} // namespace src_u10

// --- Merged from pt1_model_load_large.cpp ---
namespace src_u11 {
// Source Engine particles: C_OP_RenderModels::vfunc_43 (RenderModels_LoadModel) implementation.

namespace
{
struct Model;
struct ModelInterface
{
    struct Methods
    {
        void* slots[34];
        int (*LookupSequence)(ModelInterface*, Model*, const char*);
        int (*LookupActivity)(ModelInterface*, Model*, const char*);
        void* unused[7];
        Model* (*LoadModel)(ModelInterface*, const char*);
    }* methods;
};
struct Manager
{
    byte reserved[0x1A0];
    ModelInterface* models;
};
struct ModelRenderer
{
    byte base[0xB0];
    char modelName[0x124];
    char sequence[256];
    char activity[256];
    Model* volatile model;
    int sequenceIndex;
};
extern "C" Manager* g_ParticleManager_14D4E6D68;
extern "C" const char g_EmptyString_141324120[];

static FORCEINLINE ModelInterface* Models()
{
    return g_ParticleManager_14D4E6D68->models;
}
}

// @decomp va=0x140af9490 symbol=RenderModels_LoadModel_140AF9490 status=cleaned name=C_OP_RenderModels::vfunc_43 subsys=particles
extern "C" DECOMP_NOINLINE void RenderModels_LoadModel_140AF9490(ModelRenderer* op)
{
    op->model = Models()->methods->LoadModel(Models(), op->modelName);
    if (*op->sequence != *g_EmptyString_141324120)
        op->sequenceIndex = Models()->methods->LookupSequence(Models(), op->model, op->sequence);
    else if (*op->activity != *g_EmptyString_141324120)
        op->sequenceIndex = Models()->methods->LookupActivity(Models(), op->model, op->activity);
    else
        op->sequenceIndex = -1;
}
} // namespace src_u11

// --- Merged from pt1_new_array_large.cpp ---
namespace src_u12 {
// Source Engine particles: NewArray implementation.

namespace
{
using namespace ScriptNumeric;
struct SQArray;
struct State
{
    byte reserved[0x4288];
    SQArray* head;
    byte pad[0x1a0];
    int context;
};
struct Array
{
    int context;
    void* data;
    u64 count;
};
struct SQArray
{
    void* methods;
    u32 refs;
    void* weakRef;
    int context;
    void* reserved;
    SQArray* next;
    SQArray* previous;
    State* state;
    Array values;
};
static_assert(sizeof(SQArray) == 0x58, "array size");
struct Heap;
struct Methods
{
    void* unused;
    SQArray* (*allocate)(Heap*, size_t);
};
struct Heap { Methods* methods; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void* ArrayMethods_1414D5B90[];
extern "C" void Resize_140B241F0(Array*, int, const Value&);
}

static FORCEINLINE void InitArray(Array* values, int context, int count)
{
    values->context = context;
    values->data = nullptr;
    values->count = 0;
    Value empty;
    empty.tag = 0x1000001;
    empty.object = nullptr;
    Resize_140B241F0(values, count, empty);
}

// @decomp va=0x140b1d460 symbol=NewArray_140B1D460 status=cleaned name=NewArray subsys=particles
extern "C" DECOMP_NOINLINE SQArray* NewArray_140B1D460(State* state, int count)
{
    Bytes_14D4F3900[state->context] += sizeof(SQArray);
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    SQArray* array = Heap_14D40B538->methods->allocate(Heap_14D40B538, sizeof(SQArray));
    int context = state->context;
    Total_14D4F38F8 += sizeof(SQArray);
    array->refs = 0;
    array->weakRef = nullptr;
    array->context = context;
    array->methods = ArrayMethods_1414D5B90;
    InitArray(&array->values, context, count);
    static_cast<volatile SQArray*>(array)->next = nullptr;
    array->previous = nullptr;
    array->state = state;
    array->next = state->head;
    if (state->head)
        state->head->previous = array;
    state->head = array;
    return array;
}
} // namespace src_u12

// --- Merged from pt1_object_length_large.cpp ---
namespace src_u13 {
// Source Engine particles: ObjectLength implementation.

namespace
{
using namespace ScriptNumeric;
extern "C" int sq_aux_invalidtype_w7(VM*, u32);

static FORCEINLINE int Length(VM* vm, const Value& v)
{
    const s32 type = v.type;
    switch (type)
    {
    case 0x8000010:
    case 0x8000400:
        return *reinterpret_cast<const int*>(v.stringObject + 0x30);
    case 0x8000040:
        return *reinterpret_cast<const int*>(v.stringObject + 0x50);
    case 0xA000020:
        return *reinterpret_cast<const int*>(v.stringObject + 0x54);
    case 0xA000080:
        return *reinterpret_cast<const int*>(v.stringObject + 0x48);
    default:
        return sq_aux_invalidtype_w7(vm, type);
    }
}
}

// @decomp va=0x140b1f360 symbol=ObjectLength_140B1F360 status=cleaned name=ObjectLength subsys=particles
extern "C" DECOMP_NOINLINE int ObjectLength_140B1F360(VM* vm)
{
    int length = Length(vm, vm->args[0]);
    Value result;
    result.tag = 0x5000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = length;
    PushValue(vm, result);
    return 1;
}
} // namespace src_u13

// --- Merged from pt1_position_params_large.cpp ---
namespace src_u14 {
// Source Engine particles: C_OP_SetControlPointPositions::vfunc_1 (SetControlPointPositions_InitParams) implementation.

namespace
{
struct Point
{
    int index;
    int parent;
    float offset[3];
};

struct SetControlPointPositions
{
    byte base[0x70];
    Point points[4];
    int flags;
    int reference;
};

static FORCEINLINE int ClampPoint(int point, int minimum)
{
    if (point <= 63)
    {
        if (point < minimum)
        {
            _ReadWriteBarrier();
            return minimum;
        }
        return point;
    }
    return 63;
}

static FORCEINLINE void Clamp(Point& p)
{
    p.index = ClampPoint(p.index, -1);
    p.parent = ClampPoint(p.parent, 0);
}
}

// @decomp va=0x140ad8690 symbol=SetControlPointPositions_InitParams_140AD8690 status=cleaned name=C_OP_SetControlPointPositions::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void SetControlPointPositions_InitParams_140AD8690(SetControlPointPositions* op)
{
    Clamp(op->points[0]);
    Clamp(op->points[1]);
    Clamp(op->points[2]);
    Point& last = op->points[3];
    int index = last.index;
    int clamped = -1;
    if (index <= 63)
    {
        if (index >= -1)
        {
            _ReadWriteBarrier();
            clamped = index;
        }
    }
    else
        clamped = 63;
    last.index = clamped;
    last.parent = ClampPoint(last.parent, 0);
    op->reference = ClampPoint(op->reference, 0);
}
} // namespace src_u14

// --- Merged from pt1_queue_sprite_draw.cpp ---
namespace src_u15 {
// Source Engine particles: QueueSpriteDraw implementation.

namespace
{
struct CommandBuffer
{
    void* reserved;
    byte* data;
    u32 offset;
};
struct SpriteCommand
{
    void (*execute)(void*, u32, void*, u32, u32);
    void* particles;
    union { u32 count; volatile u64 countStorage; };
    void* view;
    union
    {
        struct { u32 start, flags; };
        volatile u64 boundsStorage;
    };
};
static_assert(sizeof(SpriteCommand) == 0x28, "sprite command size");

extern "C" void Play_140B06A30(CommandBuffer*);
extern "C" void DrawParticleSprites_140AF4650(void*, u32, void*, u32, u32);
extern "C" CommandBuffer* (*g_TaskAlloc_14C1DF318)(void (*)(CommandBuffer*), u32, u32);
extern "C" void (*g_TaskSubmit_14C1DF328)(u32);
}

// @decomp va=0x140b00be0 symbol=QueueSpriteDraw_140B00BE0 status=cleaned name=QueueSpriteDraw subsys=particles
extern "C" DECOMP_NOINLINE void QueueSpriteDraw_140B00BE0(void*, void* particles, u32 count, void* view,
    u32 start, u32 flags)
{
    CommandBuffer* buffer = g_TaskAlloc_14C1DF318(Play_140B06A30, sizeof(SpriteCommand), 7);
    auto* command = reinterpret_cast<SpriteCommand*>(buffer->data + buffer->offset);
    command->countStorage = 0;
    command->boundsStorage = 0;
    command->execute = DrawParticleSprites_140AF4650;
    command->start = start;
    command->flags = flags;
    command->particles = particles;
    command->count = count;
    command->view = view;
    g_TaskSubmit_14C1DF328(sizeof(SpriteCommand));
}
} // namespace src_u15

// --- Merged from pt1_release_decal.cpp ---
namespace src_u16 {
// Source Engine particles: C_OP_RenderDecal::~C_OP_RenderDecal and C_OP_RenderDecal::vfunc_45 (ReloadDecalMaterials) implementations.

namespace
{
struct DecalMaterial
{
    struct Methods
    {
        void* reserved[13];
        void (*Release)(DecalMaterial*);
    }* methods;
};

struct DecalMaterialRef
{
    DecalMaterial* material;
    bool borrowed;
};
struct RenderDecal
{
    const void* methods;
    byte reserved08[0xa8];
    byte cachedGeometry[0x88];
    DecalMaterialRef materials[4];
    DecalMaterialRef fallbackMaterials[4];
    int materialCount;
};

extern "C" const void* g_MaterialSystem_14D40B378;
extern "C" const byte RenderBaseMethods_1414BE6F0;
extern "C" void ObjAfcc_Purge4(u8* geometry);

extern "C" void LoadDecalMaterials_140AFA990(RenderDecal*);

FORCEINLINE void ReleaseMaterial(DecalMaterialRef& item)
{
    DecalMaterial* material = item.material;
    if (material && g_MaterialSystem_14D40B378)
    {
        if (!item.borrowed)
            material->methods->Release(material);
        item.material = nullptr;
    }
}

FORCEINLINE void ReleaseMaterials(DecalMaterialRef (&items)[4])
{
    DecalMaterialRef* end = items + 4;
    size_t remaining = 4;
    do
    {
        --end;
        --remaining;
        ReleaseMaterial(*end);
    } while (remaining);
}
}

// @decomp va=0x140afcb40 symbol=Destroy_140AFCB40 status=cleaned name=C_OP_RenderDecal::~C_OP_RenderDecal subsys=particles
extern "C" DECOMP_NOINLINE void Destroy_140AFCB40(void* object)
{
    auto* op = static_cast<RenderDecal*>(object);
    ReleaseMaterials(op->fallbackMaterials);
    ReleaseMaterials(op->materials);
    ObjAfcc_Purge4(reinterpret_cast<u8*>(op->cachedGeometry));
    op->methods = &RenderBaseMethods_1414BE6F0;
}


// @decomp va=0x140afac40 symbol=ReloadDecalMaterials_140AFAC40 status=cleaned name=C_OP_RenderDecal::vfunc_45 subsys=particles
extern "C" DECOMP_NOINLINE void ReloadDecalMaterials_140AFAC40(RenderDecal* op)
{
    for (int i = 0; i != op->materialCount; ++i)
    {
        ReleaseMaterial(op->materials[i]);
        ReleaseMaterial(op->fallbackMaterials[i]);
    }
    LoadDecalMaterials_140AFA990(op);
}
} // namespace src_u16

// --- Merged from pt1_remove_array_entry.cpp ---
namespace src_u17 {
// Source Engine particles: RemoveScriptArrayEntry implementation.

namespace
{
using namespace ScriptNumeric;
struct ScriptArray
{
    byte reserved[0x48];
    Value* values;
    int count;
};
extern "C" bool SQArray_Remove_140B1D920(ScriptArray*, int);
extern "C" int Miles_RaiseError_1410651E0(VM*, const char*);
extern "C" const char g_IndexOutOfRange_1414D5708[];
}

// @decomp va=0x140b1ff10 symbol=RemoveScriptArrayEntry_140B1FF10 status=cleaned name=RemoveScriptArrayEntry subsys=particles
extern "C" DECOMP_NOINLINE int RemoveScriptArrayEntry_140B1FF10(VM* vm)
{
    const volatile Value* args = vm->args;
    int index = args[1].integer;
    auto* array = reinterpret_cast<ScriptArray*>(args[0].object);
    u32 tag = 0x01000001u;
    RefCounted* object = nullptr;
    int code;
    if (index >= 0 && index < array->count)
    {
        const Value& source = array->values[u32(index)];
        if (source.type & 0x08000000u)
            ++source.object->refs;
        Value result = source;
        Value held = result;
        SQArray_Remove_140B1D920(array, index);
        const u32 top = vm->top++;
        Value& slot = vm->stack[top];
        tag = result.type;
        object = static_cast<volatile Value&>(held).object;
        if (tag & 0x08000000u)
            ++object->refs;
        ReplaceSlot(slot, result);
        code = 1;
    }
    else
        code = Miles_RaiseError_1410651E0(vm, g_IndexOutOfRange_1414D5708);

    if ((tag & 0x08000000u) && --object->refs == 0)
        object->Release();
    return code;
}
} // namespace src_u17

// --- Merged from pt1_render_entries_large.cpp ---
namespace src_u18 {
// Source Engine particles: RenderParticleEntries implementation.

namespace
{
struct RenderEntry;
struct Renderer
{
    struct Methods
    {
        void* slots[51];
        void (*Render)(Renderer*, RenderEntry*, void*);
    }* methods;
};
struct Definition
{
    byte reserved[0x228];
    Renderer** renderers;
};
struct Collection
{
    byte reserved[0x98];
    Definition* definition;
};
struct RenderEntry
{
    Collection* collection;
    void* data;
    u16 renderer;
    u16 group;
    u32 flags;
};
struct Batch
{
    u16 id, stride, count;
    byte type;
    int index;
    u32 reserved;
};
struct PendingBatch
{
    u32 count, id;
    Batch* batch;
};
extern "C" PendingBatch g_Pending_1694B44C0;
extern "C" const u32 g_Limits_14131ADB0[];
extern "C" Batch* (*g_Allocate_14C1DF350)(u32, byte);
extern "C" void FinishBatch_140B14B20(RenderEntry*, RenderEntry*, void*);
}

// @decomp va=0x140b1c4a0 symbol=RenderParticleEntries_140B1C4A0 status=cleaned name=RenderParticleEntries subsys=particles
extern "C" DECOMP_NOINLINE void RenderParticleEntries_140B1C4A0(void*, void* context, int pass,
    RenderEntry* begin, RenderEntry* end)
{
    byte type = byte(pass + 2);
    u32 count = g_Pending_1694B44C0.count;
    if (count)
    {
        u32 limit = g_Limits_14131ADB0[type];
        count = limit < count ? limit : count;
        Batch* batch = g_Allocate_14C1DF350(16 + 48 * count, 0x78);
        batch->id = u16(g_Pending_1694B44C0.id);
        batch->stride = 48;
        batch->count = u16(count);
        batch->index = -1;
        batch->type = type;
        g_Pending_1694B44C0.batch = batch;
        g_Pending_1694B44C0.count = 0;
        g_Pending_1694B44C0.id = 0;
    }
    else
        g_Pending_1694B44C0.batch = nullptr;

    for (RenderEntry* entry = begin; entry != end; ++entry)
    {
        Renderer* renderer = entry->collection->definition->renderers[entry->renderer];
        renderer->methods->Render(renderer, entry, context);
    }
    FinishBatch_140B14B20(begin, end, context);
}
} // namespace src_u18

// --- Merged from pt1_resolve_parent_definition.cpp ---
namespace src_u19 {
// Source Engine particles: ResolveParticleParentDefinition implementation.

namespace
{
struct DefinitionLink;
struct DefinitionList
{
    DefinitionLink* head;
};
struct DefinitionLink
{
    DefinitionLink* next;
    DefinitionLink* previous;
    DefinitionList* owner;
};
struct ParticleDefinition
{
    byte reserved[0xa0];
    DefinitionLink link;
    byte reservedB8[0x70];
    const char* parentName;
    byte reserved130[0x10];
    void* lookupState;
    int lookupCount;
};
struct ParticleDict;
struct ParticleManager
{
    byte reserved[0x100];
    ParticleDict* definitions;
};
extern "C" ParticleManager* g_ParticleManager_14D4E6D68;
extern "C" u16 ParticleDict_Find_140b1c900(ParticleDict*, const char*);
extern "C" void* ParticleDict_Get_140b1c8a0(ParticleDict*, u16);

FORCEINLINE void Relink(DefinitionLink* link, DefinitionList* list)
{
    DefinitionList* previous = link->owner;
    if (previous == list)
        return;

    if (previous)
    {
        if (link->previous)
        {
            link->previous->next = link->next;
            if (link->next)
                link->next->previous = link->previous;
        }
        else if (previous->head == link)
        {
            DefinitionLink* next = link->next;
            previous->head = next;
            if (next)
                next->previous = nullptr;
        }

        link->previous = nullptr;
        link->next = nullptr;
        link->owner = nullptr;
    }

    link->owner = list;
    if (list)
    {
        link->next = list->head;
        if (list->head)
            list->head->previous = link;
        link->previous = nullptr;
        list->head = link;
    }
}
}

// @decomp va=0x140b11f70 symbol=ResolveParticleParentDefinition_140B11F70 status=cleaned name=ResolveParticleParentDefinition subsys=particles
extern "C" DECOMP_NOINLINE DefinitionList* ResolveParticleParentDefinition_140B11F70(ParticleDefinition* definition)
{
    if (definition->lookupCount > 0)
    {
        if (!definition->link.owner)
        {
            if (!definition->lookupState)
                return nullptr;
            const char* parentName = definition->parentName;
            if (!*parentName)
                return nullptr;

            ParticleDict* definitions = g_ParticleManager_14D4E6D68->definitions;
            u16 index = ParticleDict_Find_140b1c900(definitions, parentName);
            auto* list = index == 0xffff ? nullptr : static_cast<DefinitionList*>(ParticleDict_Get_140b1c8a0(definitions, index));
            Relink(&definition->link, list);
        }
        return definition->link.owner;
    }
    return nullptr;
}
} // namespace src_u19

// --- Merged from pt1_save_control_points.cpp ---
namespace src_u20 {
// Source Engine particles: SaveControlPointPositions implementation.

namespace
{
struct ControlPoint
{
    int position[3];
    int previousPosition[3];
    byte reserved[0x58];
};

struct ParticleCollection
{
    byte reserved[0x6c];
    float deltaTime;
    byte reserved70[0xdc];
    int count;
    ControlPoint* points;
    byte reserved158[0x90];
    int highestControlPoint;
    byte reserved1ec[0x504];
    int flags;
};

FORCEINLINE int ClampIndex(int index, int last)
{
    return (index >= last ? last : index) < 0 ? 0 : (index < last ? index : last);
}
}

// @decomp va=0x140b15570 symbol=SaveControlPointPositions_140B15570 status=cleaned name=SaveControlPointPositions subsys=particles
extern "C" DECOMP_NOINLINE void SaveControlPointPositions_140B15570(ParticleCollection* collection)
{
    for (int index = 0; index <= collection->highestControlPoint; ++index)
    {
        int last = collection->count - 1;
        const int source = ClampIndex(index, last);
        const int target = ClampIndex(index, last);
        ControlPoint* points = collection->points;
        points[target].previousPosition[0] = points[source].position[0];
        points[target].previousPosition[1] = points[source].position[1];
        points[target].previousPosition[2] = points[source].position[2];
    }
    collection->flags |= 2;
    collection->deltaTime = 0.f;
}
} // namespace src_u20

// --- Merged from pt1_script_set_root_table.cpp ---
namespace src_u21 {
// Source Engine particles: SetRootTableNative implementation.

namespace
{
using namespace ScriptNumeric;
extern "C" int Miles_SetRootTable_1410638A0(VM*);
}

// @decomp va=0x140b1dd80 symbol=SetRootTableNative_140B1DD80 status=cleaned name=SetRootTableNative subsys=particles
extern "C" DECOMP_NOINLINE int SetRootTableNative_140B1DD80(VM* vm)
{
    const Value* args = vm->args;
    if (Miles_SetRootTable_1410638A0(vm) < 0)
        return -1;

    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    const Value& result = args[1];
    if (result.type & 0x08000000u)
        ++result.object->refs;
    ReplaceSlot(*reinterpret_cast<Value*>(address), result);
    return 1;
}
} // namespace src_u21

// --- Merged from pt1_script_type_name.cpp ---
namespace src_u22 {
// Source Engine particles: PushScriptTypeName implementation.

namespace
{
using namespace ScriptNumeric;
struct ScriptString : RefCounted
{
    byte reserved[0x18];
    SharedState* shared;
};

extern "C" const char* SQ_IdType2NameS1(s32 type);
extern "C" ScriptString* CreateScriptString_140B34C60(void* strings, const char* text, int length);
}

// @decomp va=0x140b1ed00 symbol=PushScriptTypeName_140B1ED00 status=cleaned name=PushScriptTypeName subsys=particles
extern "C" DECOMP_NOINLINE int PushScriptTypeName_140B1ED00(VM* vm)
{
    const char* typeName = SQ_IdType2NameS1(vm->args[1].type);
    SharedState* shared = vm->shared;
    void* strings;
    std::memcpy(&strings, reinterpret_cast<byte*>(shared) + 0x4048, sizeof(strings));
    ScriptString* string = CreateScriptString_140B34C60(strings, typeName, -1);

    _ReadWriteBarrier();
    Value result;
    result.object = string;
    result.tag = 0x08000010u;
    // Snapshot the slot before changing the string owner and reference count.
    const __m128 bits = _mm_loadu_ps(reinterpret_cast<const float*>(&result));
    string->shared = shared;
    _ReadWriteBarrier();
    ++string->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    ++string->refs;
    auto& slot = *reinterpret_cast<Value*>(address);
    if (slot.type & 0x8000000u)
    {
        auto* old = slot.object;
        _mm_storeu_ps(reinterpret_cast<float*>(&slot), bits);
        _addcarry_u32(0, old->refs, 0xffffffffu, &old->refs);
        if (!old->refs)
            old->Release();
    }
    else
        _mm_storeu_ps(reinterpret_cast<float*>(&slot), bits);
    if (--string->refs == 0)
        string->Release();
    return 1;
}
} // namespace src_u22

// --- Merged from pt1_set_particle_paused.cpp ---
namespace src_u23 {
// Source Engine particles: SetParticlePaused implementation.

namespace
{
struct ParticleDefinition
{
    byte reserved[0x1a0];
    float startDelay;
};
struct ParticleCollection
{
    byte reserved[0x70];
    float nextStart, lastStart;
    byte reserved78[0x20];
    const ParticleDefinition* definition;
    byte reservedA0[8];
    bool paused;
    byte reservedA9;
    bool stopped;
    byte reservedAB;
    bool restartOnUnpause;
    byte reservedAD[0xbb];
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
};
struct ParticleClock
{
    byte reserved[0x250];
    float time;
};
extern "C" const ParticleClock* g_ParticleClock_14D4E6D68;
extern "C" void StopParticleEmission_140B18DF0(ParticleCollection*, bool, bool, bool, bool);

FORCEINLINE void ResetStartTime(ParticleCollection* collection, const ParticleClock* clock)
{
    const float now = clock->time;
    const float start = now + collection->definition->startDelay;
    collection->lastStart = now;
    collection->nextStart = start;
}
}

// @decomp va=0x140b19220 symbol=SetParticlePaused_140B19220 status=cleaned name=SetParticlePaused subsys=particles
extern "C" DECOMP_NOINLINE void SetParticlePaused_140B19220(ParticleCollection* collection, bool paused)
{
    if (paused && collection->paused)
        return;

    if (collection->stopped)
    {
        if (paused)
            return;
    }
    else if (paused)
    {
        StopParticleEmission_140B18DF0(collection, false, false, false, true);
        collection->restartOnUnpause = false;
        collection->paused = paused;
        return;
    }

    if (collection->paused)
        collection->restartOnUnpause = true;

    const ParticleDefinition* definition = collection->definition;
    _ReadBarrier();
    const ParticleClock* clock = g_ParticleClock_14D4E6D68;
    const float now = clock->time;
    const float start = now + definition->startDelay;
    collection->nextStart = start;
    collection->lastStart = now;
    for (ParticleCollection* child = collection->firstChild; child; child = child->nextSibling)
        ResetStartTime(child, clock);
    collection->paused = paused;
}
} // namespace src_u23
