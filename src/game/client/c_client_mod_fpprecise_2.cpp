// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
#include <cstring>

// --- Merged from sr7_pm_clip_velocity.cpp ---
namespace src_m0 {
// ClipVelocity implementation.

// @decomp va=0x14084d830 symbol=PM_ClipVelocity status=cleaned name=PM_ClipVelocity subsys=client_entities
extern "C" DECOMP_NOINLINE int PM_ClipVelocity(void* self, const float* in, const float* normal, float* out, float overbounce)
{
    int blocked = 0;
    float angle = normal[2];
    if (angle > 0.0f)
        blocked |= 1;
    if (angle == 0.0f)
        blocked |= 2;

    float backoff = (normal[0] * in[0] + normal[1] * in[1] + normal[2] * in[2]) * overbounce;
    for (int i = 0; i < 3; ++i)
    {
        float change = normal[i] * backoff;
        out[i] = in[i] - change;
        if (out[i] > -0.1 && out[i] < 0.1)
            out[i] = 0.0f;
    }
    return blocked;
}
} // namespace src_m0

// --- Merged from zq2c_animation_events.cpp ---
namespace src_m1 {
namespace ClientAnimation
{
constexpr int NewEvent = 0x400;
constexpr int ServerEvent = 0x10;
constexpr int EventClient = 5000;
constexpr int Indexed = 0x10000;
constexpr int Looping = 1;

struct StudioEvent
{
    float cycle;
    union { int legacy; u16 id; };
    int type;
    char options[256];
    int nameOffset;
    int Event() const { return type & NewEvent ? id : legacy; }
};

struct AnimEvent
{
    union { int legacy; u16 id; };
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
extern "C" Globals* g_Globals_14171F448;
extern "C" void IndexEvents_1407BF310(Sequence*);

// @decomp va=0x1407bf7a0 symbol=GetAnimationEvent_1407BF7A0 status=cleaned name=GetAnimationEvent subsys=client_entities
extern "C" DECOMP_NOINLINE int GetAnimationEvent_1407BF7A0(StudioHdr* hdr, int sequence, AnimEvent* __restrict out, float start, float end, int index)
{
    if (sequence >= hdr->Count() || !out)
        return 0;
    Sequence* desc = hdr->Get(sequence);
    if (!desc->count || index >= desc->count)
        return 0;
    if (!(desc->flags & Indexed))
        IndexEvents_1407BF310(desc);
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
            out->cycle = cycle;
            out->eventTime = g_Globals_14171F448->curtime;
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
} // namespace src_m1

// --- Merged from zq2c_cone_point.cpp ---
namespace src_m2 {
namespace
{
struct Vector
{
    float x, y, z;
};

struct Cone
{
    Vector origin, direction;
    float reserved, distance, cosine;
};

struct Query
{
    Cone* cone;
    byte pad[8];
    int attempts;
    byte gap[0x30c];
    Vector directions[7];
    int count;
    bool found;
};

extern "C" float g_Epsilon_163FEA524;
extern "C" bool TestPoint_1408B8700(Vector*, Query*, int);

static DECOMP_NOINLINE bool InCone_1403190E0(Vector* point, Vector* origin, Vector* direction, float cosine, float limit)
{
    float x = point->x - origin->x;
    float y = point->y - origin->y;
    float z = point->z - origin->z;
    float projection = x * direction->x + y * direction->y + z * direction->z;
    if (projection > limit || projection <= 0.0f)
        return false;
    return projection * projection > (x * x + y * y + z * z) * (cosine * cosine);
}
}

// @decomp va=0x1408b8ad0 symbol=TryConePoint_1408B8AD0 status=cleaned name=TryConePoint subsys=client_entities
extern "C" DECOMP_NOINLINE int TryConePoint_1408B8AD0(Vector* point, Query* query)
{
    Cone* cone = query->cone;
    if (!InCone_1403190E0(point, &cone->origin, &cone->direction, cone->cosine, cone->distance))
        return 0;
    float x = point->x - cone->origin.x;
    float y = point->y - cone->origin.y;
    float z = point->z - cone->origin.z;
    float squared = y * y + x * x + z * z;
    if (float(fabs(double(squared - 0.0f))) <= 0.001f)
        return 0;
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
    float inverse = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(distance), _mm_load_ss(&g_Epsilon_163FEA524)));
    Vector dir = {inverse * x, inverse * y, inverse * z};
    for (int i = 0; i < query->count; ++i)
    {
        Vector& v = query->directions[i];
        float d = dir.y * v.y;
        d += dir.x * v.x;
        d += dir.z * v.z;
        if (d > 0.999762f)
            return 0;
    }
    Vector& out = query->directions[query->count];
    out.x = dir.x;
    out.y = dir.y;
    out.z = dir.z;
    ++query->count;
    if (TestPoint_1408B8700(point, query, 0))
    {
        query->found = true;
        return 1;
    }
    if (query->attempts == 10 || query->count == 7)
        return 2;
    return 0;
}
} // namespace src_m2

// --- Merged from zq2c_status_effects.cpp ---
namespace src_m3 {
// Client status effect registration.

namespace ClientEndlessEffects
{
struct Entity;
struct Methods
{
    void* reserved[118];
    Entity* (*Next)(Entity*);
    void* gap[19];
    const char* (*ClassName)(Entity*);
    void* gap1[12];
    bool (*IsPlayer)(Entity*);
    void* gap2;
    bool (*HasInlineEffects)(Entity*);
    void* gap3[25];
    bool (*IsNPC)(Entity*);
};
struct Entity
{
    Methods* methods;
    byte reserved[0x9d0 - 8];
    Entity* plugin;
};
struct Effect
{
    void* methods;
    u32 id;
};

struct Timed
{
    void* methods;
    u32 id;
    float end, easeOut, remaining;
};

extern "C" void ReportError_1408DDB70(const char*, ...);
struct Effects
{
    Timed* timed;
    Effect* endless;
    size_t timedCount, endlessCount;

    FORCEINLINE bool Get(Entity* entity)
    {
        if (entity->methods->IsPlayer(entity))
        {
            timedCount = 10;
            endlessCount = 10;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x1d20);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0x1e10);
        }
        else if (entity->methods->IsNPC(entity))
        {
            timedCount = 3;
            endlessCount = 6;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x1940);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0x1988);
        }
        else if (entity->methods->HasInlineEffects(entity))
        {
            timedCount = 10;
            endlessCount = 10;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0xa10);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0xb00);
        }
        else
        {
            timedCount = 1;
            endlessCount = 1;
            Entity* plugin = entity->plugin;
            if (!plugin)
                return false;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(plugin) + 0xa00);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(plugin) + 0xa18);
        }
        return true;
    }
};

struct Manager { byte pad[0xa30]; unsigned serial; };
extern "C" Manager* g_Manager_168160A78;
extern "C" int g_Count_14D4D96B4;
extern "C" bool Validate_14089CB30(const char*, Entity*);
extern "C" void Notify_1405BE1D0(byte*, int, byte*);

// @decomp va=0x14089ce50 symbol=StatusEffect_AddEndless_14089CE50 status=cleaned name=StatusEffect_AddEndless subsys=client_entities
extern "C" DECOMP_NOINLINE int StatusEffect_AddEndless_14089CE50(Entity* entity, int type, float severity)
{
    if (!Validate_14089CB30("StatusEffect_AddEndless", entity))
        return -1;
    if (type < 0 || type >= g_Count_14D4D96B4)
    {
        ReportError_1408DDB70("Effect type #%d is not a valid index. Only values from script enum '%s' are valid.\n",
                              type, "eStatusEffect");
        return -1;
    }
    Effects list;
    if (!list.Get(entity))
    {
        ReportError_1408DDB70("Could not get or set up status effects for entity '%s' (this can only be done on the server)",
                              entity->methods->ClassName(entity));
        return -1;
    }
    for (size_t i = 0; i < list.endlessCount; ++i)
    {
        if (!list.endless[i].id)
        {
            if (entity->plugin)
            {
                auto* plugin = reinterpret_cast<byte*>(entity->plugin);
                Notify_1405BE1D0(plugin + 0x18, 2, plugin + 0x8b4);
            }
            unsigned serial = g_Manager_168160A78->serial;
            g_Manager_168160A78->serial = (serial + 1) & 1023;
            auto amount = _mm_min_ss(_mm_max_ss(_mm_set_ss(severity), _mm_setzero_ps()), _mm_set_ss(1.0f));
            u64 offset;
            _addcarry_u64(0, i, i, &offset);
            unsigned id = (((((unsigned(type) << 10) | serial) << 8) | int(_mm_cvtss_f32(amount) * 255.0f)) << 7) | 1;
            auto* entries = reinterpret_cast<byte*>(list.endless);
            reinterpret_cast<Effect*>(entries + offset * sizeof(u64))->id = id;
            return id;
        }
    }
    return -1;
}

}
} // namespace src_m3

// --- Merged from zq2c_step_trace.cpp ---
namespace src_m4 {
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
    byte pad[0x1a6c];
    float stepSize;
    byte pad2[0x4098 - 0x1a70];
    int canStep;
};
struct MoveData
{
    byte pad[0x118];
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

extern "C" GameTrace g_GameTrace_1422E07E0;
extern "C" void InitTraceQuery_140826FC0(Player*, void*, Query*);
extern "C" void TraceFilteredHull_14082A7C0(Query*, const Vector*, const Vector*, Trace*);
extern "C" void StepTrace_14082A300(Query*, const Vector*, const Vector*, float, bool, Vector*);
}

// @decomp va=0x14081e9c0 symbol=TraceMoveWithStep_14081E9C0 status=cleaned name=TraceMoveWithStep subsys=client_entities
extern "C" DECOMP_NOINLINE void TraceMoveWithStep_14081E9C0(Movement* self, const Vector* delta, Trace* trace)
{
    auto* move = self->move;
    Vector end;
    const float end_x = const_cast<volatile float&>(move->origin.x) + delta->x;
    const float end_y = move->origin.y + delta->y;
    end.x = end_x;
    end.z = move->origin.z + delta->z;
    end.y = end_y;
    Query query;
    InitTraceQuery_140826FC0(self->player, self->traceFilter, &query);
    const auto* source = TracePointer(move);
    TraceFilteredHull_14082A7C0(&query, &source->origin, TracePointer(&end), TracePointer(trace));

    move = self->move;
    move->origin.x = trace->end.x;
    move->origin.y = trace->end.y;
    move->origin.z = trace->end.z;
    if (!(1.0f > trace->fraction))
        return;
    if (!trace->startSolid)
        g_GameTrace_1422E07E0.methods->AdjustTrace(&g_GameTrace_1422E07E0, trace, move->traceState);

    if (!(1.0f > trace->fraction) || !self->player->canStep)
        return;
    InitTraceQuery_140826FC0(self->player, nullptr, &query);
    Vector stepped;
    const Vector* pos = &self->move->origin;
    Vector start;
    const __m128d xy = _mm_load_sd(reinterpret_cast<const double*>(pos));
    std::memcpy(&start.z, &pos->z, sizeof(float));
    _mm_store_sd(reinterpret_cast<double*>(&start), xy);
    Player* player = self->player;
    StepTrace_14082A300(&query, &start, &end, player->stepSize, false, &stepped);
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
} // namespace src_m4

// --- Merged from zq2r_compose_angles.cpp ---
namespace src_m5 {
namespace
{
struct Angles { float x, y, z; };
struct Quaternion { float x, y, z, w; };
struct Matrix { float rows[3][4]; };
struct Entity
{
    struct Methods
    {
        void* reserved[0x648 / 8];
        Angles* (*GetAngles)(Entity*, Angles*);
    }* methods;
};
extern "C" void AngleQuaternion_14042EB10(const Angles*, Quaternion*);
extern "C" void QuaternionAlign_14042D7F0(const Quaternion*, const Quaternion*, Quaternion*);
extern "C" void QuaternionMatrix_14042E410(const Quaternion*, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Angles*);
}

// @decomp va=0x1407d1b70 symbol=ComposeAngles_1407D1B70 status=cleaned name=ComposeAngles subsys=animation
extern "C" DECOMP_NOINLINE Angles* ComposeAngles_1407D1B70(Entity* self, Angles* out, const Angles* delta)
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
} // namespace src_m5
