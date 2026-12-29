// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <cstddef>
#include <string.h>
#include <cstdlib>

// --- Merged from zq2p_animation_events.cpp ---
namespace src_m0 {
namespace ServerAnimation
{
constexpr int NewEvent = 0x400;
constexpr int ServerEvent = 1;
constexpr int EventClient = 5000;
constexpr int Indexed = 0x2000;
constexpr int Looping = 1;

struct StudioEvent
{
    float cycle;
    union { int legacy; struct { u16 clientId, id; }; };
    int type;
    char options[256];
    int nameOffset;
    int Event() const { return type & NewEvent ? id : legacy; }
};

struct AnimEvent
{
    union { int legacy; struct { u16 clientId, id; }; };
    const char* options;
    float cycle, eventTime;
    int type;
    void* source;
};

struct Sequence
{
    byte prefix[12];
    int flags;
    byte padding[8];
    int count, eventOffset;
    byte data[0xb0];
};
struct Header
{
    byte padding[0xc0];
    int count, sequenceOffset;
};
struct SequenceRef
{
    void* data;
    Sequence* sequence;
    void* group;
};
struct VirtualModel
{
    void* reserved;
    SequenceRef* sequences;
    byte data[16];
    int count;
};
struct StudioHdr
{
    void* reserved;
    Header* header;
    VirtualModel* model;

    int Count() const
    {
        if (!model)
            return header->count;
        return model->count;
    }

    Sequence* Get(int index) const
    {
        if (!model)
        {
            int local = unsigned(index) < unsigned(header->count) ? index : 0;
            return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(header) + header->sequenceOffset) + local;
        }
        return model->sequences[index].sequence;
    }
};
struct Globals { byte reserved[16]; float curtime; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void IndexEvents_140B401B0(Sequence*);

// @decomp va=0x140b41750 symbol=GetAnimationEvent_140B41750 status=cleaned name=GetAnimationEvent subsys=particles
extern "C" DECOMP_NOINLINE int GetAnimationEvent_140B41750(StudioHdr* hdr, int sequence, AnimEvent* out, float start, float end, int index)
{
    if (sequence >= hdr->Count() || !out)
        return 0;
    Sequence* desc = hdr->Get(sequence);
    if (!desc->count || index >= desc->count)
        return 0;
    if (!(desc->flags & Indexed))
        IndexEvents_140B401B0(desc);
    StudioEvent* events = reinterpret_cast<StudioEvent*>(reinterpret_cast<byte*>(desc) + desc->eventOffset);
    if (index >= desc->count)
        return 0;
    byte* cursor = reinterpret_cast<byte*>(&events[index].type);
    for (; index < desc->count; ++index, cursor += sizeof(StudioEvent))
    {
        if (*reinterpret_cast<int*>(cursor) & NewEvent)
        {
            if (!(*reinterpret_cast<int*>(cursor) & ServerEvent))
                continue;
        }
        else if (*reinterpret_cast<int*>(cursor - 4) >= EventClient)
            continue;

        const float cycle = *reinterpret_cast<float*>(cursor - 8);
        bool overlap = false;
        if (cycle >= start && cycle < end)
            overlap = true;
        else if ((desc->flags & Looping) && end < start)
        {
            if (cycle >= start || cycle < end)
                overlap = true;
        }
        if (overlap)
        {
            out->source = nullptr;
            out->cycle = events[index].cycle;
            out->eventTime = g_Globals_14D4EC368->curtime;
            out->type = events[index].type;
            int id = events[index].Event();
            if (out->type & NewEvent)
                out->id = u16(id);
            else
                out->legacy = id;
            out->options = events[index].options;
            return index + 1;
        }
    }
    return 0;
}
}
} // namespace src_m0

// --- Merged from zq2p_beam_end.cpp ---
namespace src_m1 {
namespace
{
struct Vector
{
    float x, y, z;
};
struct Beam
{
    byte pad[0x58];
    short index;
    byte pad2[0x230 - 0x5a];
    unsigned flags;
    byte pad3[0x310 - 0x234];
    unsigned parent;
    byte pad4[0x400 - 0x314];
    float transform[3][4];
    byte pad5[0xba8 - 0x430];
    Vector position;
};
struct EntitySlot
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
struct EntitySystem
{
    byte pad[0x78];
    struct
    {
        byte pad[0x40];
        short dirty[1];
    }* table;
};
extern "C" EntitySystem* g_EntitySystem_14D4EC368;
extern "C" EntitySlot g_EntitySlots_14241F1A8[];
extern "C" void UpdateTransform_140D00790(Beam*);
extern "C" void InvertTransform_14042B730(const float (*)[4], float (*)[4]);

static FORCEINLINE void MarkChanged(Beam* self)
{
    const short index = self->index;
    if (index != -1)
        _InterlockedOr16(&g_EntitySystem_14D4EC368->table->dirty[index], 0x200);
}
}

// @decomp va=0x140b6e7c0 symbol=SetBeamEndPosition_140B6E7C0 status=cleaned name=SetBeamEndPosition subsys=particles
extern "C" DECOMP_NOINLINE void SetBeamEndPosition_140B6E7C0(Beam* self, const Vector* point)
{
    const unsigned parent = self->parent;
    const unsigned copy = _mm_cvtsi128_si32(_mm_cvtsi32_si128(parent));
    if (copy != ~0u)
    {
        const auto& slot = g_EntitySlots_14241F1A8[static_cast<u16>(parent)];
        if (slot.serial == (parent >> 16) && slot.entity)
        {
            if (static_cast<byte>(self->flags >> 11) & 1)
                UpdateTransform_140D00790(self);
            float m[3][4];
            InvertTransform_14042B730(self->transform, m);
            const float term22 = point->z * m[2][2];
            const float term11 = point->y * m[1][1];
            const float term01 = point->y * m[0][1];
            const float term21 = point->y * m[2][1];
            const float x = term01 + point->x * m[0][0] + point->z * m[0][2] + m[0][3];
            const float y = term11 + point->x * m[1][0] + point->z * m[1][2] + m[1][3];
            const float z = point->x * m[2][0] + term21 + term22 + m[2][3];
            if (x != self->position.x || y != self->position.y || z != self->position.z)
            {
                MarkChanged(self);
                self->position.x = x;
                self->position.y = y;
                self->position.z = z;
            }
            return;
        }
    }
    if (point->x != self->position.x || point->y != self->position.y || point->z != self->position.z)
    {
        MarkChanged(self);
        self->position.x = point->x;
        self->position.y = point->y;
        self->position.z = point->z;
    }
}
} // namespace src_m1

// --- Merged from zq2p_compose_angles.cpp ---
namespace src_m2 {
namespace
{
struct Angles { float x, y, z; };
struct Quaternion { float x, y, z, w; };
struct Matrix { float rows[3][4]; };
struct Entity
{
    struct Methods
    {
        void* reserved[0x4b8 / 8];
        Angles* (*GetAngles)(Entity*, Angles*);
    }* methods;
};
extern "C" void AngleQuaternion_14042EB10(const Angles*, Quaternion*);
extern "C" void QuaternionAlign_14042D7F0(const Quaternion*, const Quaternion*, Quaternion*);
extern "C" void QuaternionMatrix_14042E410(const Quaternion*, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Angles*);
}

// @decomp va=0x140b55800 symbol=ComposeAngles_140B55800 status=cleaned name=ComposeAngles subsys=particles
extern "C" DECOMP_NOINLINE Angles* ComposeAngles_140B55800(Entity* self, Angles* out, const Angles* delta)
{
    struct Scratch
    {
        union { Angles angles; Quaternion t; };
        Quaternion p, r;
        Angles base;
        float padding;
        Quaternion q;
        Matrix matrix;
    } scratch;
    auto& angles = scratch.angles;
    auto& t = scratch.t;
    auto& p = scratch.p;
    auto& r = scratch.r;
    auto& base = scratch.base;
    auto& q = scratch.q;
    auto& matrix = scratch.matrix;

    self->methods->GetAngles(self, &base);
    AngleQuaternion_14042EB10(&base, &p);
    angles.x = delta->x;
    angles.y = delta->y;
    angles.z = delta->z;
    AngleQuaternion_14042EB10(&angles, &q);

    QuaternionAlign_14042D7F0(&p, &q, &t);
    float tw = t.w;
    float pxTx = p.x * t.x;
    float pyTz = p.y * t.z;
    r.x = pyTz + p.x * tw - p.z * t.y + p.w * t.x;
    r.y = p.y * tw - p.x * t.z + p.z * t.x + p.w * t.y;
    r.z = p.x * t.y - p.y * t.x + p.z * tw + p.w * t.z;
    r.w = p.w * tw - (pxTx + p.y * t.y + p.z * t.z);

    QuaternionMatrix_14042E410(&r, &matrix);
    MatrixAngles_14042AAA0(&matrix, &angles);
    out->x = angles.x;
    out->y = angles.y;
    out->z = angles.z;
    return out;
}
} // namespace src_m2

// --- Merged from zq2p_step_trace.cpp ---
namespace src_m3 {
namespace
{
template<class T>
static FORCEINLINE T* TracePointer(T* ptr)
{
    const auto address = reinterpret_cast<s64>(ptr);
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(address)));
}

struct Vector
{
    float x, y, z;
};
struct Trace
{
    byte start[16];
    Vector end;
    float w;
    Vector normal;
    float distance;
    float fraction;
    byte pad[4];
    bool startSolid;
};
struct Query
{
    byte data[0x60];
};
struct Player
{
    byte pad[0x5b00];
    float stepSize;
    byte pad2[0x7b60 - 0x5b04];
    int canStep;
};
struct MoveData
{
    byte pad[0x124];
    Vector origin;
    byte traceState[1];
};
struct Movement
{
    void* methods;
    Player* player;
    MoveData* move;
    byte pad[0x478 - 0x18];
    void* traceFilter;
};
struct GameTrace
{
    struct
    {
        void* pad[4];
        void (*AdjustTrace)(GameTrace*, Trace*, void*);
    }* methods;
};

extern "C" GameTrace g_GameTrace_1423DB5F0;
extern "C" void InitTraceQuery_140BAE8A0(Player*, void*, Query*);
extern "C" void TraceFilteredHull_140BB20C0(Query*, const Vector*, const Vector*, Trace*);
extern "C" void StepTrace_140BB1C00(Query*, const Vector*, const Vector*, float, bool, Vector*);
}

// @decomp va=0x140ba3db0 symbol=TraceMoveWithStep_140BA3DB0 status=cleaned name=TraceMoveWithStep subsys=particles
extern "C" DECOMP_NOINLINE void TraceMoveWithStep_140BA3DB0(Movement* self, const Vector* delta, Trace* trace)
{
    auto* move = self->move;
    Vector end;
    const float end_x = const_cast<volatile float&>(move->origin.x) + delta->x;
    const float end_y = move->origin.y + delta->y;
    end.x = end_x;
    end.z = move->origin.z + delta->z;
    end.y = end_y;
    Query query;
    InitTraceQuery_140BAE8A0(self->player, self->traceFilter, &query);
    const auto* source = TracePointer(move);
    TraceFilteredHull_140BB20C0(&query, &source->origin, TracePointer(&end), TracePointer(trace));

    move = self->move;
    move->origin.x = trace->end.x;
    move->origin.y = trace->end.y;
    move->origin.z = trace->end.z;
    if (!(1.0f > trace->fraction))
        return;
    if (!trace->startSolid)
        g_GameTrace_1423DB5F0.methods->AdjustTrace(&g_GameTrace_1423DB5F0, trace, move->traceState);

    if (!(1.0f > trace->fraction) || !self->player->canStep)
        return;
    InitTraceQuery_140BAE8A0(self->player, nullptr, &query);
    Vector stepped;
    const Vector* pos = &self->move->origin;
    Vector start;
    const __m128d xy = _mm_load_sd(reinterpret_cast<const double*>(pos));
    std::memcpy(&start.z, &pos->z, sizeof(float));
    _mm_store_sd(reinterpret_cast<double*>(&start), xy);
    Player* player = self->player;
    StepTrace_140BB1C00(&query, &start, &end, player->stepSize, false, &stepped);
    const float z = stepped.z;
    if (start.z >= z)
    {
        move = const_cast<MoveData* volatile&>(self->move);
        const float x = const_cast<volatile float&>(stepped.x);
        const float y = stepped.y;
        move->origin.x = x;
        move->origin.y = y;
        move->origin.z = z;
    }
}
} // namespace src_m3

// --- Merged from zqnt_screenpoint.cpp ---
namespace src_m4 {
namespace ParticleScreenSpace
{
struct Vector { union { struct { float x,y,z; }; struct { unsigned xy[2],zBits; }; }; };
struct Matrix;
struct Settings
{
    byte pad[0x70];
    int input, output;
    float limit;
};
struct Control
{
    Vector current, previous, forward, up, right;
    byte pad[0x34];
};
struct Context
{
    byte pad[0x40];
    int flags;
    byte gap[12];
    float time;
    byte pad2[0x18];
    float step;
    byte pad3[0xdc];
    int count;
    Control* volatile controls;
    FORCEINLINE Control& Point(int i)
    {
        i = i < count-1 ? i : count-1;
        return controls[i < 0 ? 0 : i];
    }

};
struct Renderer
{
    struct Methods
    {
        void* pad[28];
        void (*dimensions)(Renderer*, float*, float*);
        Matrix* (*projection)(Renderer*, bool);
    }* methods;
};
struct Manager
{
    byte pad[0x1a0];
    Renderer* renderer;
};
extern "C" Manager* g_Manager_14D4E6D68;
extern "C" bool Project_140F4F6F0(const Vector*, Vector*, const Matrix*);
extern "C" void SetPoint_1405A8B20(Context*, int, const Vector*);

FORCEINLINE float Maximum(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)));
}
FORCEINLINE float Minimum(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));
}

// @decomp va=0x140ae1f90 symbol=ProjectParticlePoint_140AE1F90 status=cleaned name=ProjectParticlePoint subsys=particles
extern "C" DECOMP_NOINLINE void ProjectParticlePoint_140AE1F90(Settings* self, Context* ctx, float, void*)
{
    if (self->output < 0)
        return;
    const Vector& point = ctx->Point(self->input).current;
    bool useView = (ctx->flags >> 25) & 1;
    Vector source;
    __m128d xy = _mm_load_sd((const double*)point.xy);
    source.zBits = point.zBits;
    _mm_store_sd((double*)source.xy,xy);
    Renderer* renderer = g_Manager_14D4E6D68->renderer;
    Vector out;
    Matrix* projection = renderer->methods->projection(renderer, useView);
    bool behind = Project_140F4F6F0(&source,&out,projection);
    float width,height;
    renderer->methods->dimensions(renderer,&width,&height);
    float factor = 100.f / Maximum(Maximum(width,height),1.f);
    width *= factor;
    height *= factor;
    out.x *= width;
    out.y *= height;
    out.z = behind ? -self->limit : 0.f;
    if (self->limit > 0.f)
    {
        out.x = Minimum(Maximum(out.x,-self->limit),self->limit);
        out.y = Minimum(Maximum(out.y,-self->limit),self->limit);
    }
    SetPoint_1405A8B20(ctx,self->output,&out);
}
}
} // namespace src_m4

// --- Merged from zqpt_activity_lookup.cpp ---
namespace src_m5 {
// Particles/animation: resolves an activity index against StudioHdr sequences.

namespace ServerActivity
{
struct Sequence
{
    byte prefix[8];
    int nameOffset;
    int flags;
    int id;
    byte data[0xb0];
    int activity;
    byte tail[8];
};
struct Header
{
    byte padding[0xc0];
    int count, sequenceOffset;
};
struct SequenceRef
{
    void* data;
    Sequence* sequence;
    void* group;
};
struct VirtualModel
{
    void* reserved;
    SequenceRef* sequences;
    byte data[16];
    int count;
};
struct StudioHdr
{
    void* reserved;
    Header* header;
    VirtualModel* model;
    byte data[0x840];
    void* mapping;

    FORCEINLINE bool Valid(int index) const
    {
        if (index < 0)
            return false;
        if (!model)
            return index < header->count;
        if (index >= model->count)
            return false;
        return model->sequences[index].sequence != nullptr;
    }

    int Count() const
    {
        if (!model)
            return header->count;
        return model->count;
    }

    FORCEINLINE Sequence* Get(int index) const
    {
        if (!model)
        {
            int local = unsigned(index) < unsigned(header->count) ? index : 0;
            return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(header) + header->sequenceOffset) + local;
        }
        return model->sequences[index].sequence;
    }
};
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

extern "C" int g_ActivityVersion_141724334;
extern "C" int GetVersion_14033DF50(StudioHdr*);
extern "C" void SetVersion_14033E070(StudioHdr*, int);
extern "C" bool SequencesAvailable_14033D9C0(StudioHdr*);
extern "C" int GetSequenceCount_1401D1F60(StudioHdr*);
extern "C" void SetActivity_140B40390(StudioHdr*, int);
extern "C" void IndexEvents_140B401B0(Sequence*);
extern "C" void* GetMapping_14033EC70(StudioHdr*);

// @decomp va=0x140b41320 symbol=LookupActivity_140B41320 status=cleaned name=LookupActivity subsys=particles
extern "C" DECOMP_NOINLINE int LookupActivity_140B41320(StudioHdr* hdr, const char* name)
{
    if (GetVersion_14033DF50(hdr) < g_ActivityVersion_141724334 && SequencesAvailable_14033D9C0(hdr))
    {
        for (int i = 0; i < GetSequenceCount_1401D1F60(hdr); ++i)
        {
            if (!hdr->Valid(i))
                continue;
            SetActivity_140B40390(hdr, i);
            IndexEvents_140B401B0(hdr->Get(i));
        }
        SetVersion_14033E070(hdr, g_ActivityVersion_141724334);
    }
    if (!hdr->mapping)
        hdr->mapping = GetMapping_14033EC70(hdr);

    int count = hdr->Count();
    for (int i = 0; i < count; ++i)
    {
        if (!hdr->Valid(i))
            continue;
        Sequence* sequence = hdr->Get(i);
        if (!Compare_140466D30(reinterpret_cast<const char*>(sequence) + sequence->nameOffset, name))
            return sequence->id;
    }
    return -1;
}
}
} // namespace src_m5

// --- Merged from zqpt_advance.cpp ---
namespace src_m6 {
// Particles: advances particle collection simulation time.

namespace
{
struct ParticleCollection;
struct Emitter
{
    struct Methods
    {
        void* slots[40];
        void (*Advance)(Emitter*, float, ParticleCollection*, void*);
    }* methods;
};

struct ChildDefinition
{
    byte reserved[0x18];
    float delay;
    int flags;
};
struct ParticleDefinition
{
    byte reserved[0x268];
    Emitter** emitters;
    byte reserved270[0x10];
    int emitterCount;
    byte reserved284[0x44];
    ChildDefinition* children;
    byte reserved2D0[0x98];
    size_t* emitterOffsets;
};
struct ParticleCollection
{
    byte reserved[0x30];
    __m128 simdTime;
    byte reserved40[0x10];
    float time;
    byte reserved54[0x28];
    float firstSimulationTime;
    byte reserved80[0x18];
    ParticleDefinition* definition;
    byte reservedA0[0xc0];
    byte* operatorData;
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
    byte reserved1A8[0x548];
    u32 flags;
};

extern "C" void SaveControlPointPositions_140B15570(ParticleCollection*);
extern "C" void StartParticleSimulation_140B15A30(ParticleCollection*);
}

// @decomp va=0x140b158f0 symbol=AdvanceParticleTime_140B158F0 status=cleaned name=AdvanceParticleTime subsys=particles
extern "C" DECOMP_NOINLINE void AdvanceParticleTime_140B158F0(ParticleCollection* collection, float time)
{
    const float previous = collection->time;
    if (-32000000.f > previous || collection->firstSimulationTime > previous || !(time > previous))
        return;

    SaveControlPointPositions_140B15570(collection);
    const u32 flags = collection->flags;
    collection->simdTime = _mm_set1_ps(time);
    collection->time = time;
    if (flags & 1)
        StartParticleSimulation_140B15A30(collection);
    collection->flags &= ~1u;

    const s64 count = collection->definition->emitterCount;
    if (count > 0)
    {
        s64 index = 0;
        do
        {
            const ParticleDefinition* definition = collection->definition;
            Emitter* emitter = definition->emitters[index];
            emitter->methods->Advance(emitter, time, collection, collection->operatorData + definition->emitterOffsets[index]);
        } while (++index < count);
    }

    size_t index = 0;
    for (ParticleCollection* child = collection->firstChild; child; child = child->nextSibling)
    {
        AdvanceParticleTime_140B158F0(child, time - collection->definition->children[index].delay);
        ++index;
    }
}
} // namespace src_m6

// --- Merged from zqpt_createoperators.cpp ---
namespace src_m7 {
// CUtlMemory / CUtlVector growth and insertion helpers.


namespace ParticleOperators
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};



struct Description
{
    u16 name;
    byte reserved[14];
    byte params[1];
};
struct DescriptionList
{
    Description** data;
    size_t count;
};
struct StringTable
{
    byte reserved[24];
    const char** strings;
};
struct Operator
{
    struct Methods
    {
        void* reserved[48];
        void (*Init)(Operator*, Description*);
    }* methods;
};
struct Factory
{
    virtual const char* Name() = 0;
    virtual Operator* Create(byte*) = 0;
};
struct Category
{
    Factory** factories;
    byte pad[16];
    int last;
};
extern "C" Category* g_Categories_14D4E6D68;
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void SummarizeParticleOperators_140B115A0(void*, int, const RecordVector<8>*);

// @decomp va=0x140b11360 symbol=CreateParticleOperators_140B11360 status=cleaned name=CreateParticleOperators subsys=particles
extern "C" DECOMP_NOINLINE void CreateParticleOperators_140B11360(void* summary, int category,
    StringTable* strings, DescriptionList* list, RecordVector<8>* output)
{
    Category& group = g_Categories_14D4E6D68[category];
    size_t count = list->count;
    for (size_t i = 0; i != count; ++i)
    {
        Description* desc = list->data[i];
        desc = reinterpret_cast<Description*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(desc))));
        const char* name = strings->strings[desc->name];
        size_t last = group.last;
        size_t j = 0;
        for (;;)
        {
            if (!Compare_140466D30(name, group.factories[j]->Name()))
            {
                Operator* op = group.factories[j]->Create(desc->params);
                op->methods->Init(op, desc);
                *reinterpret_cast<Operator**>(output->AddToTail()) = op;
                break;
            }
            if (j == last)
                break;
            ++j;
        }
    }
    SummarizeParticleOperators_140B115A0(summary, category, output);
}
}
} // namespace src_m7

// --- Merged from zqpt_cycle.cpp ---
namespace src_m8 {
// Advances an animation cycle using sequence playback rate, clamping or wrapping as flagged.

namespace
{
struct Sequence
{
    byte prefix[12];
    int flags;
    byte padding[8];
    byte data[0xac];
    int activity;
    byte tail[8];
};
struct Header
{
    byte padding[0xc0];
    int count, sequenceOffset;
};
struct SequenceRef
{
    void* data;
    Sequence* sequence;
    void* group;
};
struct VirtualModel
{
    void* reserved;
    SequenceRef* sequences;
    byte data[16];
    int count;
};
struct StudioHdr
{
    void* reserved;
    Header* header;
    VirtualModel* model;

    int Count() const
    {
        if (!model)
            return header->count;
        return model->count;
    }

    FORCEINLINE Sequence* Get(int index) const
    {
        if (!model)
        {
            int local = unsigned(index) < unsigned(header->count) ? index : 0;
            return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(header) + header->sequenceOffset) + local;
        }
        return model->sequences[index].sequence;
    }
};
extern "C" float CycleRate_1401D6000(StudioHdr*, Sequence*, int, float*);
extern "C" bool ModelMesh_EnsureCached(StudioHdr*);
extern "C" Sequence* GetSequence_1401D1F80(StudioHdr*, int);
extern "C" float Mod_141201D94(float, float);
}

// @decomp va=0x140b42080 symbol=ComputeCycle_140B42080 status=cleaned name=ComputeCycle subsys=particles
extern "C" DECOMP_NOINLINE float ComputeCycle_140B42080(float time, float cycle, float previous, float playback,
    StudioHdr* hdr, int sequence, float* pose, bool* wrapped)
{
    float rate = CycleRate_1401D6000(hdr, hdr->Get(sequence), sequence, pose);
    float value = cycle + rate * ((time - previous) * playback);
    int flags;
    if (ModelMesh_EnsureCached(hdr) && sequence >= 0 && sequence < hdr->Count())
        flags = GetSequence_1401D1F80(hdr, sequence)->flags;
    else
        flags = 0;
    if (flags & 1)
    {
        if (playback >= 0.0f)
        {
            if (value >= 1.0f)
            {
                if (wrapped)
                    *wrapped = true;
                return Mod_141201D94(value, 1.0f);
            }
        }
        else if (value < 0.0f)
        {
            if (wrapped)
                *wrapped = true;
            return Mod_141201D94(value, 1.0f);
        }
    }
    __m128 clamped = _mm_max_ss(_mm_set_ss(value), _mm_setzero_ps());
    return _mm_cvtss_f32(_mm_min_ss(clamped, _mm_set_ss(1.0f)));
}
} // namespace src_m8

// --- Merged from zqpt_heaviest.cpp ---
namespace src_m9 {
// Particles/animation: chooses the heaviest sequence for an activity.

namespace ServerActivity
{
struct Sequence
{
    byte prefix[8];
    int nameOffset;
    int flags;
    int id;
    int weight;
    byte data[0xac];
    int activity;
    byte tail[8];
};
struct Header
{
    byte padding[0xc0];
    int count, sequenceOffset;
};
struct SequenceRef
{
    void* data;
    Sequence* sequence;
    void* group;
};
struct VirtualModel
{
    void* reserved;
    SequenceRef* sequences;
    byte data[16];
    int count;
};
struct StudioHdr
{
    void* reserved;
    Header* header;
    VirtualModel* model;
    byte data[0x840];
    void* mapping;

    FORCEINLINE bool Valid(int index) const
    {
        if (index < 0)
            return false;
        if (!model)
            return index < header->count;
        if (index >= model->count)
            return false;
        return model->sequences[index].sequence != nullptr;
    }

    int Count() const
    {
        if (!model)
            return header->count;
        return model->count;
    }

    FORCEINLINE Sequence* Get(int index) const
    {
        if (!model)
        {
            int local = unsigned(index) < unsigned(header->count) ? index : 0;
            return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(header) + header->sequenceOffset) + local;
        }
        return model->sequences[index].sequence;
    }
};
extern "C" int g_ActivityVersion_141724334;
extern "C" int GetVersion_14033DF50(StudioHdr*);
extern "C" void SetVersion_14033E070(StudioHdr*, int);
extern "C" bool SequencesAvailable_14033D9C0(StudioHdr*);
extern "C" int GetSequenceCount_1401D1F60(StudioHdr*);
extern "C" void SetActivity_140B40390(StudioHdr*, int);
extern "C" void IndexEvents_140B401B0(Sequence*);

// @decomp va=0x140b41100 symbol=SelectHeaviestSequence_140B41100 status=cleaned name=SelectHeaviestSequence subsys=particles
extern "C" DECOMP_NOINLINE int SelectHeaviestSequence_140B41100(StudioHdr* hdr, int activity)
{
    if (!hdr)
        return 0;
    if (GetVersion_14033DF50(hdr) < g_ActivityVersion_141724334 && SequencesAvailable_14033D9C0(hdr))
    {
        for (int i = 0; i < GetSequenceCount_1401D1F60(hdr); ++i)
        {
            if (!hdr->Valid(i))
                continue;
            SetActivity_140B40390(hdr, i);
            IndexEvents_140B401B0(hdr->Get(i));
        }
        SetVersion_14033E070(hdr, g_ActivityVersion_141724334);
    }

    int maxWeight = 0;
    int best = -1;
    for (int i = 0; i < GetSequenceCount_1401D1F60(hdr); ++i)
    {
        if (!hdr->Valid(i))
            continue;
        int id, weight;
        if (SequencesAvailable_14033D9C0(hdr))
        {
            Sequence* seq = hdr->Get(i);
            if (!(seq->flags & 0x1000))
                SetActivity_140B40390(hdr, i);
            id = seq->id;
            weight = seq->weight;
        }
        else
        {
            id = 0;
            weight = 0;
        }
        if (id == activity && abs(weight) > maxWeight)
        {
            maxWeight = abs(weight);
            best = i;
        }
    }
    return best;
}
}
} // namespace src_m9

// --- Merged from zqpt_init_bullseye.cpp ---
namespace src_m10 {
// CUtlMemory / CUtlVector growth and insertion helpers.


namespace BullseyeInit
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            s64 current = nNewSize - 1;
            nAllocationCount = current - current % nGrowSize + nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};



struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x78]; Changes* changes; };
struct Cvar { byte pad[0x68]; float value; };
extern "C" Globals* g_Server_14D4EC368;
extern "C" byte g_Table_14159B2E8[];
extern "C" byte g_First_14159C208[];
extern "C" byte g_Second_14159B208[];
extern "C" byte g_Output_1414DA970[];
extern "C" RecordVector<8> g_Bullseyes_1423A4BC0;
extern "C" Cvar* g_Setting_1427C4F68;

struct Output
{
    void* volatile methods;
    volatile int value;
    byte pad[12];
    volatile int handle, type;
    void* actions;
    FORCEINLINE void Init()
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = g_Output_1414DA970;
    }
};

struct Bullseye
{
    void* volatile methods;
    byte pad08[0x50];
    short index;
    byte pad5a[0x234 - 0x5a];
    unsigned flags;
    byte pad238[0x4a4 - 0x238];
    byte state;
    byte pad4a5[0x15f8 - 0x4a5];
    float fov;
    byte pad15fc[0x5960 - 0x15fc];
    void* volatile first;
    void* volatile second;
    byte pad5970[6];
    bool active;
    byte pad5977[0x6650 - 0x5977];
    volatile int painPartner;
    Output onTargeted, onReleased;
    float minDistance;
    bool perfectAccuracy, alwaysTransmit;
};
extern "C" void InitBase_140EB7120(Bullseye*);
extern "C" void AI_InitIndices_E86BB0(Bullseye*, int);

// @decomp va=0x140f503f0 symbol=InitBullseye_140F503F0 status=cleaned name=InitBullseye subsys=particles
extern "C" DECOMP_NOINLINE Bullseye* InitBullseye_140F503F0(Bullseye* self)
{
    InitBase_140EB7120(self);
    self->methods = g_Table_14159B2E8;
    self->first = g_First_14159C208;
    self->second = g_Second_14159B208;
    self->painPartner = -1;
    self->onTargeted.Init();
    self->onReleased.Init();
    if (self->state != 2)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->changes->flags[self->index], 0x200);
        self->state = 2;
    }
    unsigned mask = self->flags | 0x800;
    if (self->flags != mask)
    {
        using Notify = void(*)(Bullseye*, unsigned*);
        (*reinterpret_cast<Notify**>(self))[0x6f8 / 8](self, &self->flags);
        self->flags = mask;
    }
    AI_InitIndices_E86BB0(self, int(g_Setting_1427C4F68->value));
    self->painPartner = -1;
    *reinterpret_cast<Bullseye**>(g_Bullseyes_1423A4BC0.AddToTail()) = self;
    self->minDistance = 0.0f;
    self->alwaysTransmit = false;
    self->active = false;
    self->fov = 360.0f;
    return self;
}
}
} // namespace src_m10

// --- Merged from zqpt_key_string.cpp ---
namespace src_m11 {
extern "C"
{
    extern void Warning_1408DDB70(const char* fmt, ...);
    extern const char g_szEmpty_141324120[];
    extern s32 Strcmp_1411C3A50(const char* a, const char* b);
    extern char g_KeyValBuf_16A30BA30[0x100];
    extern const char* GetEntClassname_140B61E30(void* self);
}

// Reads a keyvalue string into a shared static buffer, rejecting protected keys (model, texture, effect_name).
// @decomp va=0x140b5c210 symbol=ServerEntity_GetKeyValueString_140B5C210 status=cleaned name=sub_140b5c210 subsys=particles
extern "C" const char* ServerEntity_GetKeyValueString_140B5C210(void* self, const char* key)
{
    if (strcmp(key, "model") == 0)
    {
        Warning_1408DDB70("Use \"= GetValueForModelKey()\" instead of \"= kv.model\"\n");
        return g_szEmpty_141324120;
    }
    if (strcmp(key, "texture") == 0)
    {
        Warning_1408DDB70("Use \"= GetValueForTextureKey()\" instead of \"= kv.texture\"\n");
        return g_szEmpty_141324120;
    }
    if (Strcmp_1411C3A50(key, "effect_name") == 0)
    {
        Warning_1408DDB70("Use \"= GetValueForEffectNameKey()\" instead of \"= kv.effect_name\"\n");
        return g_szEmpty_141324120;
    }
    using GetKVFn = bool (*)(void*, const char*, char*, s32);
    if ((*reinterpret_cast<GetKVFn**>(self))[0xE0 / 8](self, key, g_KeyValBuf_16A30BA30, 0x100))
        return g_KeyValBuf_16A30BA30;
    Warning_1408DDB70("Entity %s does not contain kv.%s\n", GetEntClassname_140B61E30(self), key);
    return g_szEmpty_141324120;
}
} // namespace src_m11

// --- Merged from zqpt_polygon.cpp ---
namespace src_m12 {
// Particles: tests whether a point lies inside a 2D polygon.

namespace
{
struct Vector
{
    float x, y, z;
};
}

// @decomp va=0x140f435f0 symbol=PointInPolygon_140F435F0 status=cleaned name=PointInPolygon subsys=particles
extern "C" DECOMP_NOINLINE bool PointInPolygon_140F435F0(const Vector& point, const Vector* vertices, int count)
{
    bool inside = false;
    for (int i = 0, j = count - 1; i < count; j = i++)
    {
        const Vector& a = vertices[i];
        const Vector& b = vertices[j];
        if ((a.y > point.y) != (b.y > point.y) &&
            point.x < (b.x - a.x) * (point.y - a.y) / (b.y - a.y) + a.x)
            inside = !inside;
    }
    return inside;
}
} // namespace src_m12

// --- Merged from zqpt_select.cpp ---
namespace src_m13 {
// CUtlMemory / CUtlVector growth and insertion helpers.


namespace ParticleSelection
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};


struct Globals
{
    byte pad[16];
    float time;
    byte reserved[44];
    int tick;
};
extern "C" Globals* g_Globals_14D4EC368;

struct Entity
{
    byte pad[0x59d0];
    int tick;
    byte pad59d4[0xbc];
    float nextUpdate;
};

struct Selection
{
    byte reserved[0x28];
    RecordVector<8> active;
    RecordVector<8> candidates;
};

// @decomp va=0x140b3d4d0 symbol=SelectForUpdate_140B3D4D0 status=cleaned name=SelectForUpdate subsys=particles
extern "C" DECOMP_NOINLINE void SelectForUpdate_140B3D4D0(Selection* __restrict self)
{
    self->active.m_Size = 0;
    _ReadWriteBarrier();
    int n = self->candidates.m_Size;
    for (int i = 0; i < n; ++i)
    {
        _ReadWriteBarrier();
        Entity* entity = reinterpret_cast<Entity**>(self->candidates.m_Memory.m_pMemory)[i];
        if (entity->tick == g_Globals_14D4EC368->tick || entity->nextUpdate > g_Globals_14D4EC368->time + 0.001f)
            continue;
        *reinterpret_cast<Entity**>(self->active.AddToTail()) = entity;
    }
}
}
} // namespace src_m13

// --- Merged from zqpt_support.cpp ---
namespace src_m14 {
namespace
{
struct SweepShape
{
    u8 pad_00[0x10];
    s32 type;
    u8 pad_14[0x2e4c];
    u8 support[0x30];
    f32 dimension[7];
};

struct ShapeCollection
{
    u8 pad_00[0xd0];
    SweepShape** shapes;
    u32 count;
};
}

extern "C" void UpdateShapeSupport_140F68980(SweepShape*, f32, void*);

// @decomp va=0x140f61cf0 symbol=UpdateShapeCollectionSupport_140F61CF0 status=cleaned name=sub_140f61cf0 subsys=particles
extern "C" DECOMP_NOINLINE void UpdateShapeCollectionSupport_140F61CF0(ShapeCollection** collection)
{
    ShapeCollection* shapes = *collection;
    for (u32 i = 0; i < shapes->count; ++i)
    {
        SweepShape* shape = shapes->shapes[i];
        f32 extent = -1.0f;
        switch (shape->type)
        {
        case 1:
        {
            const f32 y = shape->dimension[1];
            const f32 x = shape->dimension[0];
            const f32 z = shape->dimension[2];
            const f32 width = x < y ? x : y;
            extent = (width < z ? width : z) * 0.5f;
            break;
        }
        case 2:
            extent = shape->dimension[0];
            break;
        case 4:
            extent = shape->dimension[6];
            break;
        }
        UpdateShapeSupport_140F68980(shape, extent, shape->support);
    }
}
} // namespace src_m14

// --- Merged from zqpt_weighted.cpp ---
namespace src_m15 {
// Particles/animation: selects a weighted sequence using the activity mapping.

namespace ServerActivity
{
struct Sequence
{
    byte prefix[8];
    int nameOffset;
    int flags;
    int id;
    int weight;
    byte data[0xac];
    int activity;
    byte tail[8];
};
struct Header
{
    byte padding[0xc0];
    int count, sequenceOffset;
};
struct SequenceRef
{
    void* data;
    Sequence* sequence;
    void* group;
};
struct VirtualModel
{
    void* reserved;
    SequenceRef* sequences;
    byte data[16];
    int count;
};
struct StudioHdr
{
    void* reserved;
    Header* header;
    VirtualModel* model;
    byte data[0x840];
    void* mapping;

    FORCEINLINE bool Valid(int index) const
    {
        if (index < 0)
            return false;
        if (!model)
            return index < header->count;
        if (index >= model->count)
            return false;
        return model->sequences[index].sequence != nullptr;
    }

    int Count() const
    {
        if (!model)
            return header->count;
        return model->count;
    }

    FORCEINLINE Sequence* Get(int index) const
    {
        if (!model)
        {
            int local = unsigned(index) < unsigned(header->count) ? index : 0;
            return reinterpret_cast<Sequence*>(reinterpret_cast<byte*>(header) + header->sequenceOffset) + local;
        }
        return model->sequences[index].sequence;
    }
};
extern "C" int g_ActivityVersion_141724334;
extern "C" int GetVersion_14033DF50(StudioHdr*);
extern "C" void SetVersion_14033E070(StudioHdr*, int);
extern "C" bool SequencesAvailable_14033D9C0(StudioHdr*);
extern "C" int GetSequenceCount_1401D1F60(StudioHdr*);
extern "C" void SetActivity_140B40390(StudioHdr*, int);
extern "C" void IndexEvents_140B401B0(Sequence*);


extern "C" int CStudioHdr_GetSeqActivityInfo(StudioHdr*, int, int*);
extern "C" void* GetMapping_14033EC70(StudioHdr*);
extern "C" byte g_Stream_14241D000[];
extern "C" void* g_DefaultStream_14D415020;
extern "C" int SelectWeighted_140B40B50(void*, int, void*, void*, StudioHdr*, int, bool, const void*, int, int);

// @decomp va=0x140b405d0 symbol=SelectWeightedSequence_140B405D0 status=cleaned name=SelectWeightedSequence subsys=particles
extern "C" DECOMP_NOINLINE int SelectWeightedSequence_140B405D0(int seed, void* context, StudioHdr* hdr,
    int activity, bool option, const void* modifiers, int count, int current)
{
    if (!hdr)
        return -1;
    if (!SequencesAvailable_14033D9C0(hdr))
        return -1;
    if (GetVersion_14033DF50(hdr) < g_ActivityVersion_141724334 && SequencesAvailable_14033D9C0(hdr))
    {
        for (int i = 0; i < GetSequenceCount_1401D1F60(hdr); ++i)
        {
            if (!hdr->Valid(i))
                continue;
            SetActivity_140B40390(hdr, i);
            IndexEvents_140B401B0(hdr->Get(i));
        }
        SetVersion_14033E070(hdr, g_ActivityVersion_141724334);
    }

    if (hdr->Count() == 1)
        return CStudioHdr_GetSeqActivityInfo(hdr, 0, nullptr) == activity ? 0 : -1;
    void* stream = !seed ? g_DefaultStream_14D415020 : g_Stream_14241D000;
    if (!hdr->mapping)
        hdr->mapping = GetMapping_14033EC70(hdr);
    return SelectWeighted_140B40B50(hdr->mapping, seed, stream, context, hdr, activity, option, modifiers, count, current);
}
}
} // namespace src_m15

// --- Merged from zqpt_world_local.cpp ---
namespace src_m16 {
// Particles: transforms a world-space point into entity-local coordinates.

namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    byte reserved[0x230];
    u32 flags;
    byte pad234[0x1cc];
    float matrix[3][4];
    byte pad430[32];
    Vector origin, angles;
};
extern "C" Vector g_ZeroAngles_167215070;
extern "C" void CalcAbsPosition_140D00790(Entity*);

static FORCEINLINE void Update(Entity* self)
{
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
}
}

// @decomp va=0x140b38680 symbol=WorldToLocal_140B38680 status=cleaned name=WorldToLocal subsys=particles
extern "C" DECOMP_NOINLINE void WorldToLocal_140B38680(Entity* self, const Vector* in, Vector* out)
{
    Update(self);
    if (g_ZeroAngles_167215070.x == self->angles.x &&
        g_ZeroAngles_167215070.y == self->angles.y &&
        g_ZeroAngles_167215070.z == self->angles.z)
    {
        Update(self);
        out->x = in->x - self->origin.x;
        out->y = in->y - self->origin.y;
        out->z = in->z - self->origin.z;
        return;
    }

    Update(self);
    Vector delta;
    delta.x = in->x - self->matrix[0][3];
    delta.y = in->y - self->matrix[1][3];
    delta.z = in->z - self->matrix[2][3];
    out->x = delta.x * self->matrix[0][0] + delta.y * self->matrix[1][0] + delta.z * self->matrix[2][0];
    out->y = delta.x * self->matrix[0][1] + delta.y * self->matrix[1][1] + delta.z * self->matrix[2][1];
    out->z = delta.x * self->matrix[0][2] + delta.y * self->matrix[1][2] + delta.z * self->matrix[2][2];
}
} // namespace src_m16

// --- Merged from zqsl_particlebatch.cpp ---
namespace src_m17 {
namespace
{
struct Vec3 { float x, y, z; };
struct Item
{
    byte pad[0x38];
    byte flags;
    byte pad1[0x47];
    Vec3* position;
};

struct Group
{
    byte pad[0x38];
    void* owner;
    byte flags;
    byte pad1[0x4f];
    Vec3 previous;
    byte pad2[4];
    Vec3 current;
    byte pad3[0x24];
    Item** items;
    unsigned count;
    byte pad4[0xd4];
    Vec3 direction;
    byte pad5[4];
    Vec3 velocity;
};

struct Record
{
    Item* item;
    float distance;
};

struct Entry
{
    Item* item;
    byte data[0x248];
};

struct Batch
{
    int count;
    Entry entries[1];
};

extern "C" bool Phys_CmpZ_140aa5900(const Record&, const Record&);
extern "C" void SortRecords_140AA6F10(Record*, Record*, ptrdiff_t, bool (*)(const Record&, const Record&));
extern "C" byte g_BatchData_169587E80[];
extern "C" long g_BatchOffset_14D4ED1D4;
extern "C" void ProcessBatch_140F6D6D0(Batch*, void*);
}

// @decomp va=0x140f6e1e0 symbol=BuildBatches_140F6E1E0 status=cleaned name=BuildBatches subsys=particles
extern "C" DECOMP_NOINLINE void BuildBatches_140F6E1E0(Group** groups, size_t count, void* context)
{
    for (size_t i = 0; i < count; ++i)
    {
        Group* group = groups[i];
        if (group->flags & 4)
            continue;
        if (group->current.x == group->previous.x &&
            group->current.y == group->previous.y &&
            group->current.z == group->previous.z &&
            group->velocity.x == 0 && group->velocity.y == 0 && group->velocity.z == 0 &&
            group->owner)
            continue;

        float x = group->direction.x;
        float y = group->direction.y;
        float z = group->direction.z;
        Record sorted[4096];
        int n = 0;
        for (unsigned j = 0; j < group->count; ++j)
        {
            Item* item = group->items[j];
            if (item->flags & 8)
            {
                Record& record = sorted[n++];
                record.item = item;
                const Vec3& p = *item->position;
                record.distance = x * p.x + y * p.y + z * p.z;
            }
        }
        SortRecords_140AA6F10(sorted, sorted + n, n, Phys_CmpZ_140aa5900);
        long offset = _InterlockedExchangeAdd(&g_BatchOffset_14D4ED1D4, 8 + n * sizeof(Entry));
        Batch* batch = reinterpret_cast<Batch*>(g_BatchData_169587E80 + offset);
        batch->count = n;
        for (int j = 0; j < n; ++j)
            batch->entries[j].item = sorted[j].item;
        ProcessBatch_140F6D6D0(batch, context);
    }
}
} // namespace src_m17

// --- Merged from zqsparticles_endcap_vector.cpp ---
namespace src_m18 {
namespace
{
struct ParticleCollection
{
    byte reserved[0x50];
    float time;
    byte reserved54[8];
    int count;
    byte reserved60[0x4e];
    bool endCap;
    byte reservedAF[0x179];
    float* attributes[25];
    size_t strides[25];
};

struct LerpEndCapVector
{
    struct Methods
    {
        void* reserved[2];
        size_t (*FixedContextBytes)(const LerpEndCapVector*);
        size_t (*PerParticleContextBytes)(const LerpEndCapVector*);
    }* methods;
    byte reserved08[0x68];
    float duration;
    int field;
    float x, y, z;
};

struct Vec3 { float x, y, z; };

FORCEINLINE float* Attribute(const ParticleCollection* particles, int field, int i)
{
    const size_t offset = (i / 4) * particles->strides[field] + (i & 3);
    return particles->attributes[field] + offset;
}
}

// @decomp va=0x140ad1c80 symbol=LerpEndCapVector_140AD1C80 status=cleaned name=C_OP_LerpEndCapVector::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void LerpEndCapVector_140AD1C80(const LerpEndCapVector* op, ParticleCollection* particles,
    float strength, float* context)
{
    if (!particles->endCap)
        return;

    const size_t base = reinterpret_cast<size_t>(context);
    auto* initial = reinterpret_cast<Vec3*>((base + 15 + op->methods->FixedContextBytes(op)) & ~size_t(15));
    op->methods->PerParticleContextBytes(op);

    if (*context < 0.0f)
    {
        *context = particles->time;
        Vec3* snapshot = initial;
        for (int i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0)); i < particles->count; ++i)
        {
            const float* value = Attribute(particles, op->field, i);
            Vec3 point = {value[0], value[4], value[8]};
            snapshot->x = point.x;
            snapshot->y = point.y;
            snapshot->z = point.z;
            ++snapshot;
        }
    }

    if (particles->count <= 0)
        return;
    const float* snapshot = &initial->z;
    for (int i = 0; i < particles->count; ++i, snapshot += 3)
    {
        const float elapsed = (particles->time - *context) / (op->duration + 1.1920928955078125e-7f);
        if (elapsed > 1.0f)
            continue;

        const float dx = op->x - snapshot[-2];
        const float dy = op->y - snapshot[-1];
        const float dz = op->z - snapshot[0];
        const float fraction = elapsed * strength;
        const float x = dx * fraction + snapshot[-2];
        const float y = dy * fraction + snapshot[-1];
        const float z = dz * fraction + snapshot[0];
        float* value = Attribute(particles, op->field, i);
        value[8] = z;
        value[0] = x;
        value[4] = y;
    }
}
} // namespace src_m18
