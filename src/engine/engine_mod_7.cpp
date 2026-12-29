// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdarg.h>
#include <string.h>
#include <algorithm>
#include <malloc.h>
#include <cstring>

// --- Merged from zqec_fog.cpp ---
namespace src_m0 {
// Engine renderer: updates fog volume rendering state and bottom material lookup.

struct FogVolume
{
    float height, depth;
    unsigned material;
};

struct FogWorld
{
    byte pad[0x34];
    int volumeCount;
    FogVolume *volumes;
    byte pad2[0x20];
    unsigned *materialOffsets;
    char *materialNames;
};

struct FogSetting
{
    byte pad[0x6c];
    int enabled;
};

struct FogMaterial
{
    struct Methods
    {
        void *pad[99];
        unsigned short (*FindVar)(FogMaterial *, const char *, int, int);
        void *pad2[13];
        const char *(*GetString)(FogMaterial *, unsigned short);
    } *vt;
};

struct FogState
{
    int mode;
    FogMaterial *material;
    float height;
    int useHeightFog;
    byte pad[0x38];
};

struct FogContext
{
    struct Methods
    {
        void *pad;
        void (*Release)(FogContext *);
        void *pad2[64];
        void (*SetFog)(FogContext *, const FogState *);
    } *vt;
};

struct FogMaterialSystem
{
    struct Methods
    {
        void *pad[103];
        FogMaterial *(*FindMaterial)(FogMaterialSystem *, const char *, byte, int, bool, void *);
        void *pad2[22];
        FogContext *(*GetContext)(FogMaterialSystem *);
    } *vt;
};

extern "C" FogMaterialSystem *g_pFogMaterials_14D40B378;
extern "C" FogSetting *g_pDrawFog_14173EC08;
extern "C" FogWorld *g_pFogWorld_141740D58;

// @decomp va=0x140286870 symbol=CVRenderView_SetFogVolumeState_140286870 status=cleaned name=CVRenderView::SetFogVolumeState subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_SetFogVolumeState_140286870(void *, int volume, bool useHeightFog)
{
    auto *context = reinterpret_cast<FogContext*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(g_pFogMaterials_14D40B378->vt->GetContext(g_pFogMaterials_14D40B378)))));
    FogState state;
    _ReadWriteBarrier();
    if (g_pDrawFog_14173EC08->enabled && volume >= 0 && volume <= g_pFogWorld_141740D58->volumeCount)
    {
        unsigned index = g_pFogWorld_141740D58->volumes[volume].material;
        const char *name = g_pFogWorld_141740D58->materialNames + g_pFogWorld_141740D58->materialOffsets[index];
        auto *material = g_pFogMaterials_14D40B378->vt->FindMaterial(g_pFogMaterials_14D40B378, name, 7, 10, true, nullptr);
        if (!useHeightFog)
        {
            auto var = material->vt->FindVar(material, "$bottommaterial", 7, 0);
            if (short(var) != -1)
            {
                const char *bottom = material->vt->GetString(material, var);
                if (bottom)
                    material = g_pFogMaterials_14D40B378->vt->FindMaterial(g_pFogMaterials_14D40B378, bottom, 7, 10, true, nullptr);
            }
        }
        if (material)
        {
            auto *volumes = g_pFogWorld_141740D58->volumes;
            state.mode = 2;
            state.material = material;
            state.height = volumes[volume].height;
            state.useHeightFog = useHeightFog;
            context->vt->SetFog(context, &state);
            goto done;
        }
    }
    context->vt->SetFog(context, nullptr);
done:
    context->vt->Release(context);
}
} // namespace src_m0

// --- Merged from zqec_format.cpp ---
namespace src_m1 {
// Engine core: formats text according to active option flags.

extern "C" u64 *GetOptions_1401B5A00();
extern "C" int Vsnprintf_1411ABF48(u64, char *, size_t, const char *, void *, va_list);

// @decomp va=0x1401dbd00 symbol=FormatText_1401DBD00 status=cleaned name=FormatText subsys=engine_core
extern "C" NOINLINE int FormatText_1401DBD00(char *buffer, const char *format, ...)
{
    const char *message = format;
    va_list args;
    va_start(args, format);
    const auto savedArgs = args;
    const u64 options = *GetOptions_1401B5A00() | 1;
    int count = Vsnprintf_1411ABF48(options, buffer, size_t(-1), message, nullptr, savedArgs);
    va_end(args);
    return count < 0 ? -1 : count;
}
} // namespace src_m1

// --- Merged from zqec_gather38.cpp ---
namespace src_m2 {
// Gathers model LOD draw entries across body parts using skin remap indices and cached materials.

namespace
{
struct Mesh { int material; byte pad[28]; int index; byte rest[56]; };
struct Model { byte pad[76]; int count, offset; byte rest[52]; };
struct Body { int name, count, base, offset; };
struct Header { byte pad[224]; int skinCount, families, skinOffset, count, offset; };
struct Strip { byte pad[48], data[36], flags, rest[43]; };
struct Group { int count; Strip* strips; };
struct Table { Group* groups; void* unknown; };
struct Material
{
    struct Methods { void* pad[18]; int (*Check)(Material*, int); }* methods;
};
struct Cache { void* unknown; Table* tables; byte pad[32]; Material** materials; };
struct Draw { Material* material; void* reserved; Strip* strip; byte* data; };
}

// @decomp va=0x140456430 symbol=GatherDraws_140456430 status=cleaned name=Model_GatherDraws subsys=engine_core
extern "C" unsigned GatherDraws_140456430(void*, Header* header, Cache* cache, int skin, int lod, int flag, Draw* output, unsigned capacity)
{
    unsigned count = 0;
    short* indices = (short*)((byte*)header + header->skinOffset) + skin * header->skinCount;
    Group* groups = cache->tables[lod].groups;
    Material** materials = cache->materials;
    for (int i = 0; i < header->count; ++i)
    {
        Body* body = (Body*)((byte*)header + header->offset) + i;
        Model* model = (Model*)((byte*)body + body->offset);
        for (int j = 0; j < model->count; ++j)
        {
            Mesh* mesh = (Mesh*)((byte*)model + model->offset) + j;
            Group& group = groups[mesh->index];
            Material* material = materials[indices[mesh->material]];
            if (material->methods->Check(material, flag))
            {
                for (int k = 0; k < group.count; ++k)
                {
                    Strip* strip = group.strips + k;
                    if (strip->flags & 16)
                        continue;
                    if (count == capacity)
                        goto done;
                    output[count].strip = strip;
                    output[count].data = strip->data;
                    output[count].material = material;
                    output[count].reserved = nullptr;
                    ++count;
                }
            }
        }
    }
done:
    return count;
}
} // namespace src_m2

// --- Merged from zqec_getters.cpp ---
namespace src_m3 {
// Engine movie playback: CBik and CAvi track, dimension, frame, and rate accessors.

namespace
{
struct Movie
{
    byte pad[0x3c];
    int x, y, width, height;
    byte pad2[0x90];
    int rate, frames;
    byte pad3[0x15];
    bool active;
};

struct Avi
{
    byte pad[0x40];
    int rate, frames;
};

template <typename T>
struct Entry
{
    T *object;
    u64 links;
};

struct MovieSystem
{
    void *vtable;
    Entry<Movie> *entries;
};

struct AviSystem
{
    byte pad[0x40];
    Entry<Avi> *entries;
};
}

struct MovieTrack
{
    byte pad[0x1c0];
    int value;
    byte pad2[0x5ec];
};

// @decomp va=0x1402b1c00 symbol=MovieTrackValue_1402B1C00 status=cleaned name=CBik::GetTrackValue subsys=engine_core
extern "C" NOINLINE int MovieTrackValue_1402B1C00(MovieTrack *tracks, byte index)
{
    return tracks[index].value;
}

// @decomp va=0x1402b1e30 symbol=Read_x_1402B1E30 status=cleaned name=CBik::GetX subsys=engine_core
extern "C" NOINLINE int Read_x_1402B1E30(MovieSystem *self, u16 index)
{
    return self->entries[index].object->x;
}

// @decomp va=0x1402b1e50 symbol=Read_y_1402B1E50 status=cleaned name=CBik::GetY subsys=engine_core
extern "C" NOINLINE int Read_y_1402B1E50(MovieSystem *self, u16 index)
{
    return self->entries[index].object->y;
}

// @decomp va=0x1402b1e70 symbol=Read_width_1402B1E70 status=cleaned name=CBik::GetWidth subsys=engine_core
extern "C" NOINLINE int Read_width_1402B1E70(MovieSystem *self, u16 index)
{
    return self->entries[index].object->width;
}

// @decomp va=0x1402b1e90 symbol=Read_height_1402B1E90 status=cleaned name=CBik::GetHeight subsys=engine_core
extern "C" NOINLINE int Read_height_1402B1E90(MovieSystem *self, u16 index)
{
    return self->entries[index].object->height;
}

// @decomp va=0x1402b1fb0 symbol=Read_rate_1402B1FB0 status=cleaned name=CBik::GetFrameRate subsys=engine_core
extern "C" NOINLINE int Read_rate_1402B1FB0(MovieSystem *self, u16 index)
{
    if (index == 0xffff)
        return -1;
    return self->entries[index].object->rate;
}

// @decomp va=0x1402b1fe0 symbol=Read_frames_1402B1FE0 status=cleaned name=CBik::GetFrameCount subsys=engine_core
extern "C" NOINLINE int Read_frames_1402B1FE0(MovieSystem *self, u16 index)
{
    if (index == 0xffff)
        return -1;
    return self->entries[index].object->frames;
}

// @decomp va=0x1402b2380 symbol=Read_active_1402B2380 status=cleaned name=CBik::IsActive subsys=engine_core
extern "C" NOINLINE bool Read_active_1402B2380(MovieSystem *self, u16 index)
{
    if (index == 0xffff)
        return false;
    return self->entries[index].object->active;
}

// @decomp va=0x1402ac690 symbol=Read_rate_1402AC690 status=cleaned name=CAvi::GetFrameRate subsys=engine_core
extern "C" NOINLINE int Read_rate_1402AC690(AviSystem *self, u16 index)
{
    if (index != 0xffff)
        return self->entries[index].object->rate;
    return 1;
}

// @decomp va=0x1402ac6c0 symbol=Read_frames_1402AC6C0 status=cleaned name=CAvi::GetFrameCount subsys=engine_core
extern "C" NOINLINE int Read_frames_1402AC6C0(AviSystem *self, u16 index)
{
    if (index != 0xffff)
        return self->entries[index].object->frames;
    return 1;
}
} // namespace src_m3

// --- Merged from zqec_group32.cpp ---
namespace src_m4 {
// Emits a PIN party group telemetry event with group ID, status, and member list.

namespace GroupEvents
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void sq_pushinteger(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};
extern "C" ScriptVM* g_Client_14D4151F0;
extern "C" ScriptVM* g_UI_14D4EA680;
extern "C" SQVM* BeginEvent_140275750(const char*, const char*, const char*);
extern "C" void DispatchEvent_141055F90(ScriptVM*, int, bool);
extern "C" void SQ_NewTable(SQVM*);
extern "C" void SQ_NewArray(SQVM*, int);
extern "C" int Miles_SetStackMember_141064490(SQVM*);

static FORCEINLINE void Finish(SQVM* vm)
{
    if (vm == g_Client_14D4151F0->vm)
        DispatchEvent_141055F90(g_Client_14D4151F0, 3, false);
    else
        DispatchEvent_141055F90(g_UI_14D4EA680, 4, false);
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

// @decomp va=0x140275880 symbol=GroupEvent_140275880 status=cleaned name=Telemetry_GroupEvent subsys=engine_core
extern "C" void GroupEvent_140275880(const char* status, const char* group, const char** members, u32 count)
{
    SQVM* vm = BeginEvent_140275750(status, group, "group");
    if (!vm)
        return;
    PushStringInline(vm, "class");
    PushStringInline(vm, "party");
    SQ_NewSlot_141064250(vm, -3);
    PushStringInline(vm, "group_id");
    SQ_PushString(vm, group, -1);
    SQ_NewSlot_141064250(vm, -3);
    PushStringInline(vm, "status");
    SQ_PushString(vm, status, -1);
    SQ_NewSlot_141064250(vm, -3);
    PushStringInline(vm, "type");
    PushStringInline(vm, "loose");
    SQ_NewSlot_141064250(vm, -3);
    PushStringInline(vm, "members");
    SQ_NewArray(vm, count);
    for (u32 i = 0; i < count; ++i)
    {
        PushIntInline(vm, i);
        SQ_NewTable(vm);
        PushStringInline(vm, "pid");
        SQ_PushString(vm, members[i], -1);
        SQ_NewSlot_141064250(vm, -3);
        PushStringInline(vm, "pidt");
        PushStringInline(vm, "persona");
        SQ_NewSlot_141064250(vm, -3);
        Miles_SetStackMember_141064490(vm);
    }
    SQ_NewSlot_141064250(vm, -3);
    Finish(vm);
}
}
} // namespace src_m4

// --- Merged from zqec_group82.cpp ---
namespace src_m5 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    } *methods;
};
struct Resource
{
    u64 first[6], second[4];
    unsigned kind, flags;
    void *payload, *reserved, *vertices, *indices, *storage;
};
struct Group
{
    int count;
    Resource* items;
};
struct Manager
{
    struct Methods
    {
        void* pad[20];
        bool (*Disabled)(Manager*);
        void* gap[153];
        void (*ReleaseFirst)(Manager*, u64*);
        void (*ReleaseSecond)(Manager*, u64*);
    } *methods;
};
extern "C" {
extern Allocator* g_Allocator_14D40B538;
extern Manager* g_Manager_14D40B320;
Allocator* Create_140462930();
void SizedDelete_14117FCF0(void*, size_t);
}
static FORCEINLINE Allocator* GetAllocator()
{
    Allocator* heap = g_Allocator_14D40B538;
    if (!heap)
        g_Allocator_14D40B538 = heap = Create_140462930();
    return heap;
}
static FORCEINLINE void Release(void* data)
{
    Allocator* heap = GetAllocator();
    heap->methods->Free(heap, data);
}
}

// @decomp va=0x140457010 symbol=ReleaseGroups_140457010 status=cleaned name=ReleaseGroups_140457010 subsys=engine_core
extern "C" DECOMP_NOINLINE void ReleaseGroups_140457010(void*, int count, Group** groups)
{
    if (!*groups || !g_Manager_14D40B320)
        return;
    for (int i = 0; i < count; ++i)
    {
        Group& group = (*groups)[i];
        for (int j = 0; j < group.count; ++j)
        {
            Resource& item = group.items[j];
            if (item.flags & 4)
            {
                Release(item.storage);
                item.storage = nullptr;
                item.flags &= ~4;
            }
            if (item.flags & 2)
            {
                Release(item.storage);
                item.flags &= ~2;
                item.storage = nullptr;
            }
            if (item.vertices)
            {
                Release(item.vertices);
                item.vertices = nullptr;
            }
            if (item.indices)
            {
                Release(item.indices);
                item.indices = nullptr;
            }
            if (item.first[3])
            {
                if (g_Manager_14D40B320 && !g_Manager_14D40B320->methods->Disabled(g_Manager_14D40B320))
                    g_Manager_14D40B320->methods->ReleaseFirst(g_Manager_14D40B320, item.first);
                memset(item.first, 0, sizeof(item.first));
            }
            if (item.second[1])
            {
                if (g_Manager_14D40B320 && !g_Manager_14D40B320->methods->Disabled(g_Manager_14D40B320))
                    g_Manager_14D40B320->methods->ReleaseSecond(g_Manager_14D40B320, item.second);
                memset(item.second, 0, sizeof(item.second));
            }
            if (item.payload)
            {
                Allocator* heap = g_Allocator_14D40B538;
                void* data = item.payload;
                if (!heap)
                {
                    heap = Create_140462930();
                    data = item.payload;
                    g_Allocator_14D40B538 = heap;
                }
                heap->methods->Free(heap, data);
                item.payload = nullptr;
            }
        }
        if (group.items)
        {
            Release(group.items);
            group.items = nullptr;
        }
    }
    if (*groups)
    {
        SizedDelete_14117FCF0(*groups, sizeof(Group));
        *groups = nullptr;
    }
}
} // namespace src_m5

// --- Merged from zqec_heap41.cpp ---
namespace src_m6 {
namespace
{
struct Record
{
    void* resource;
    u64 key;
};

struct Greater
{
    bool operator()(const Record& a, const Record& b) const
    {
        return a.key > b.key;
    }
};
}

// @decomp va=0x140454440 symbol=SortResourceKeys_140454440 status=cleaned name=sub_140454440 subsys=engine_core
extern "C" void SortResourceKeys_140454440(void*, void*, Record* first, int count)
{
    std::make_heap(first, first + count, Greater());
    std::sort_heap(first, first + count, Greater());
}
} // namespace src_m6

// --- Merged from zqec_indexed.cpp ---
namespace src_m7 {
// Engine model render: applies scaled indexed lighting state.

namespace
{
struct PackedLighting
{
    __m128i coefficients[2];
    __m128 extra;
};
struct LightingState
{
    __m128 coefficients[4];
    __m128 extra;
};
struct RenderData
{
    byte reserved0[0x110];
    const PackedLighting* entries;
    byte reserved1[0x60];
    const void* handles;
};
struct Context
{
    struct Methods
    {
        void* addRef;
        void (*Release)(Context*);
        void (*SetLightingHandle)(Context*, const void*, u16);
        void* reserved[25];
        void (*SetLightingState)(Context*, const LightingState*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[126];
        Context* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};
struct LightingIndex
{
    byte reserved[12];
    unsigned index;
    u16 handle;
};
extern "C" RenderData* g_RenderData_141740D58;
extern "C" MaterialSystem* g_Materials_14D40B320;
extern "C" __m128 g_LightingScale_1415BD210;
extern "C" __m128 g_LightingAdjust_1415BD830;
extern "C" unsigned FindLightingIndex_140256720(const void*, int*, u16*);

static FORCEINLINE void UnpackLighting(const PackedLighting* packed, LightingState& state)
{
    const __m128 scale = g_LightingScale_1415BD210;
    __m128i first = _mm_loadu_si128(&packed->coefficients[0]);
    __m128i second = _mm_loadu_si128(&packed->coefficients[1]);
    state.coefficients[0] = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpacklo_epi16(first, first), 16)), scale);
    state.coefficients[1] = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpackhi_epi16(first, first), 16)), scale);
    state.coefficients[2] = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpacklo_epi16(second, second), 16)), scale);
    state.coefficients[3] = _mm_mul_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpackhi_epi16(second, second), 16)), scale), g_LightingAdjust_1415BD830);
    state.extra = _mm_loadu_ps(reinterpret_cast<const float*>(&packed->extra));
}
}

// @decomp va=0x140243800 symbol=SetIndexedLightingState_140243800 status=cleaned name=CModelRender::SetIndexedLightingState subsys=engine_core
extern "C" DECOMP_NOINLINE void SetIndexedLightingState_140243800(void*, const LightingIndex* lighting)
{
    LightingState state;
    UnpackLighting(g_RenderData_141740D58->entries + lighting->index, state);
    Context* context = g_Materials_14D40B320->methods->GetRenderContext(g_Materials_14D40B320);
    context = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(context))));
    context->methods->SetLightingState(context, &state);
    context = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(context))));
    if (lighting->handle != 0xffff)
        context->methods->SetLightingHandle(context, g_RenderData_141740D58->handles, lighting->handle);
    context->methods->Release(context);
}
} // namespace src_m7

// --- Merged from zqec_insert.cpp ---
namespace src_m8 {
// Engine core: inserts an entry into a 16-bit indexed engine tree.

namespace EngineIndexTree
{
struct Key
{
    int first, second;
    void operator=(const Key &key)
    {
        first = key.first;
        second = key.second;
    }
};
struct Node
{
    u16 left, right, parent, color;
    Key item;
};
struct Tree
{
    bool (*less)(const Key&, const Key&);
    Node* nodes;
    byte capacity;
    byte pad[15];
    u16 root, count, free, last;
};
extern Node* At_1402244B0(Tree*, u16);
extern u16 Allocate_1402242E0(Tree*);
extern void Balance_1402260B0(Tree*, u16);
}
using namespace EngineIndexTree;

// @decomp va=0x1402229d0 symbol=InsertEngineIndex_1402229D0 status=cleaned name=InsertEngineIndex subsys=engine_core
extern "C" DECOMP_NOINLINE u16 InsertEngineIndex_1402229D0(Tree* self, const Key& key)
{
    u16 parent = 0xffff;
    u16 i = self->root;
    bool left = false;
    while (i != 0xffff)
    {
        parent = i;
        if (self->less(key, self->nodes[i].item))
        {
            i = At_1402244B0(self, i)->left;
            left = true;
        }
        else
        {
            i = At_1402244B0(self, i)->right;
            left = false;
        }
    }
    i = Allocate_1402242E0(self);
    auto& node = self->nodes[i];
    node.parent = parent;
    node.left = node.right = 0xffff;
    node.color = 0;
    if (parent != 0xffff)
    {
        if (left)
            self->nodes[parent].left = i;
        else
            self->nodes[parent].right = i;
    }
    else
        self->root = i;
    Balance_1402260B0(self, i);
    ++self->count;
    self->nodes[i].item = key;
    return i;
}
} // namespace src_m8

// --- Merged from zqec_insert32.cpp ---
namespace src_m9 {
// Engine core: inserts an entry into a 32-bit indexed engine tree.

namespace
{
struct Entry
{
    void *data;
    int index;
};

struct Node
{
    int left, right, parent, tag;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};
extern "C" Node* TreeLinks_140226540(Tree*, int);

extern "C" int NewNode_1402262F0(Tree*);
extern "C" void Rebalance_140227E80(Tree*, int);
}

// @decomp va=0x140223970 symbol=EngineInsertEntry_140223970 status=cleaned name=EngineInsertEntry subsys=engine_core
extern "C" DECOMP_NOINLINE int EngineInsertEntry_140223970(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = TreeLinks_140226540(tree, index)->left;
            left = true;
        }
        else
        {
            index = TreeLinks_140226540(tree, index)->right;
            left = false;
        }
    }
    index = NewNode_1402262F0(tree);
    Node& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = -1;
    node.tag = 0;
    if (parent != -1)
    {
        Node& branch = tree->nodes[parent];
        if (left)
            branch.left = index;
        else
            branch.right = index;
    }
    else
        tree->root = index;
    Rebalance_140227E80(tree, index);
    ++tree->count;
    Entry& dest = tree->nodes[index].entry;
    dest.data = entry->data;
    dest.index = entry->index;
    return index;
}
} // namespace src_m9

// --- Merged from zqec_int18.cpp ---
namespace src_m10 {
// Engine networking: decodes a delta-packed integer value from a bitstream.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};


struct Property
{
    int type;
    int bits;
    byte pad[80];
    unsigned flags;
};

// @decomp va=0x140216960 symbol=DecodeInt_140216960 status=cleaned name=DecodeInt subsys=engine_core
extern "C" void DecodeInt_140216960(void*, Property* prop, MessageReader* reader, int* out)
{
    int bits = prop->bits;
    if (prop->flags & 1)
    {
        *out = reader->Read(bits);
    }
    else
    {
        u32 raw = reader->Read(bits);
        int shift = 32 - bits;
        *out = (int)(raw << shift) >> shift;
    }
}
} // namespace src_m10

// --- Merged from zqec_items.cpp ---
namespace src_m11 {
// Engine client: advances or retreats to the next/previous enabled item slot.

namespace
{
struct Item
{
    bool enabled;
    int index;
};

extern "C" u64 g_ItemCount_167105C90;
extern "C" Item *g_Items_167105CA0[];
}

// @decomp va=0x140201330 symbol=NextEnabled_140201330 status=cleaned name=NextEnabled subsys=engine_core
extern "C" NOINLINE int NextEnabled_140201330(void *, int index)
{
    u64 count = g_ItemCount_167105C90;
    u64 i = 0;
    if (count)
    {
        Item **current = g_Items_167105CA0;
        do
        {
            Item *item = *current;
            if (item && item->enabled && item->index > index)
                return item->index;
            ++i;
            ++current;
        } while (i < count);
    }
    return -1;
}

// @decomp va=0x140201370 symbol=PreviousEnabled_140201370 status=cleaned name=PreviousEnabled subsys=engine_core
extern "C" NOINLINE int PreviousEnabled_140201370(void *, int index)
{
    int previous = -1;
    u64 count = g_ItemCount_167105C90;
    if (!count)
        return -1;
    Item **current = g_Items_167105CA0;
    for (u64 i = 0; i < count; ++i, ++current)
    {
        Item *item = *current;
        if (item && item->enabled && item->index < index)
            previous = item->index;
    }
    return previous;
}
} // namespace src_m11

// --- Merged from zqec_json41.cpp ---
namespace src_m12 {
namespace
{
struct Stream { const char* cursor; char* output; const char* start; };
struct Reader { byte pad[48]; int error; size_t offset; };
struct Value { u64 data; union { u64 bits; struct { u32 count; u16 high; u16 type; }; }; };
struct Stack { void* allocator; void* owner; Value* begin; Value* top; Value* end; };
struct Document { byte pad[32]; Stack stack; };
}
extern "C" void Grow_1401F33A0(Stack*);
extern "C" void ParseValue_1401F1EC0(Reader*, Stream*, Document*);
extern "C" bool FrameStack_Push16(Document*, unsigned);

static FORCEINLINE void SkipSpace(Stream& src)
{
    struct Local
    {
        Stream copy;
        Stream& original;
        ~Local() { original = copy; }
    } local = {src, src};
    Stream& copy = local.copy;
    while (*copy.cursor == ' ' || *copy.cursor == '\r' || *copy.cursor == '\n' || *copy.cursor == '\t')
        ++copy.cursor;
}

// @decomp va=0x1401f2620 symbol=ParseArray_1401F2620 status=cleaned name=sub_1401f2620 subsys=engine_core
extern "C" void ParseArray_1401F2620(Reader* reader, Stream* src, Document* doc)
{
    ++src->cursor;
    Stack& stack = doc->stack;
    if (stack.top + 1 > stack.end)
        Grow_1401F33A0(&stack);
    Value* value = stack.top++;
    memset(value, 0, sizeof(*value));
    value->type = 4;
    SkipSpace(*src);
    if (reader->error)
        return;
    if (*src->cursor == ']')
    {
        ++src->cursor;
        Value& result = stack.top[-1];
        result.type = 4;
        result.bits &= 0xffff000000000000ull;
        result.data = 0;
        return;
    }
    unsigned count = 0;
    for (;;)
    {
        ParseValue_1401F1EC0(reader, src, doc);
        if (reader->error)
            return;
        ++count;
        SkipSpace(*src);
        if (reader->error)
            return;
        if (*src->cursor == ',')
        {
            ++src->cursor;
            SkipSpace(*src);
            if (reader->error)
                return;
        }
        else if (*src->cursor == ']')
        {
            ++src->cursor;
            if (!FrameStack_Push16(doc, count))
            {
                size_t offset = src->cursor - src->start;
                reader->error = 16;
                reader->offset = offset;
            }
            return;
        }
        else
        {
            size_t offset = src->cursor - src->start;
            reader->error = 7;
            reader->offset = offset;
            return;
        }
    }
}
} // namespace src_m12

// --- Merged from zqec_key.cpp ---
namespace src_m13 {
// Engine client: resolves the selected name into a KeyValues entry.

namespace
{
struct KeyValues
{
    unsigned symbol : 24;
    unsigned low : 8;
    char* text;
    wchar_t* wide;
    union { s64 value; int number; };
    size_t reserved;
    union
    {
        unsigned flags;
        struct
        {
            byte type, options;
            u16 high;
        };
    };
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    size_t extra;
};
static_assert(sizeof(KeyValues) == 80, "KeyValues layout");
struct KeySystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Alloc)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* slot3;
        const char* (*Name)(KeySystem*, int);
        void* slots[5];
        int (*GetSymbol)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_Keys_141F105C0;
extern "C" void Destroy_140473210(KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);


extern "C" KeyValues *g_Playlists_166EEDFB8;
extern "C" KeyValues *SelectKey_140279730(KeyValues *, bool, bool);
}

// @decomp va=0x1401fe7f0 symbol=GetSelectedName_1401FE7F0 status=cleaned name=GetSelectedName subsys=engine_core
extern "C" NOINLINE const char *GetSelectedName_1401FE7F0(void *, const char *name, bool a, bool b)
{
    if (!name || !*name)
        return nullptr;
    auto *key = FindKey_1404744E0(g_Playlists_166EEDFB8, name, false);
    if (!key)
        return nullptr;
    key = SelectKey_140279730(key, a, b);
    if (!key)
        return nullptr;
    return g_Keys_141F105C0.methods->Name(&g_Keys_141F105C0, (key->high << 8) | key->low);
}
} // namespace src_m13

// --- Merged from zqec_key19.cpp ---
namespace src_m14 {
// Engine networking: reads a KeyValues payload from a network message reader.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word = bits == 32 ? 0 : word >> bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};


namespace
{
struct KeyValues
{
    unsigned symbol : 24;
    unsigned low : 8;
    char* text;
    wchar_t* wide;
    union { s64 value; int number; };
    size_t reserved;
    union
    {
        unsigned flags;
        struct
        {
            byte type, options;
            u16 high;
        };
    };
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    size_t extra;
};
static_assert(sizeof(KeyValues) == 80, "KeyValues layout");
struct KeySystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Alloc)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* slot3;
        const char* (*Name)(KeySystem*, int);
        void* slots[5];
        int (*GetSymbol)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_Keys_141F105C0;
extern "C" void Destroy_140473210(KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

static FORCEINLINE KeyValues* NewKey(const char* name)
{
    KeyValues* key = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (key)
    {
        key->symbol = 0;
        reinterpret_cast<byte*>(key)[3] = 0;
        key->flags = 0;
        key->child = nullptr;
        key->peer = nullptr;
        key->chain = nullptr;
        key->text = nullptr;
        key->wide = nullptr;
        key->value = 0;
        int symbol = -1;
        int code = g_Keys_141F105C0.methods->GetSymbol(&g_Keys_141F105C0, &symbol, name, true);
        key->symbol = symbol;
        reinterpret_cast<byte*>(key)[3] = byte(code);
        key->high = u16(code >> 8);
    }
    else
        key = nullptr;
    return key;
}


struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;

};
}
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

extern "C" void Clear_1404759D0(KeyValues*);
extern "C" void ReadBits_14047A470(MessageReader*, void*, int);
extern "C" bool ReadBinary_1404773D0(KeyValues*, Buffer*);

struct KeyMessage
{
    byte header[24];
    KeyValues* data;
};

// @decomp va=0x140353430 symbol=ReadKeyMessage_140353430 status=cleaned name=ReadKeyMessage subsys=engine_core
extern "C" bool ReadKeyMessage_140353430(KeyMessage* msg, MessageReader* reader)
{
    KeyValues* key = msg->data;
    if (!key)
        msg->data = key = NewKey("");
    Clear_1404759D0(key);
    int length = reader->Read(32);
    byte* storage = (byte*)_alloca((length + 15) & ~15);
    ReadBits_14047A470(reader, storage, length * 8);
    Buffer b;
    b.data = storage;
    b.capacity = length;
    b.grow = -1;
    b.error = 0;
    b.swap = true;
    b.bigEndian = true;
    b.get = 0;
    b.put = length;
    b.tabs = 0;
    b.offset = 0;
    b.flags = 8;
    b.maxPut = length;
    b.getOverflow = GetOverflow_1401F9930;
    b.putOverflow = PutOverflow_14047F000;
    bool success;
    if (!ReadBinary_1404773D0(msg->data, &b))
        success = false;
    else
        success = !reader->overflow;
    if (b.grow >= 0 && b.data)
        Memory()->Free(b.data);
    return success;
}
} // namespace src_m14

// --- Merged from zqec_large73.cpp ---
namespace src_m15 {
struct Segment
{
    char* base;
    size_t size;
    Segment* next;
    unsigned flags;
};

struct Chunk
{
    size_t prevSize, head;
    Chunk *next, *prev, *child[2], *parent;
    unsigned index;
};

struct Heap
{
    unsigned smallMap, treeMap;
    size_t victimSize, topSize;
    void* least;
    Chunk* victim;
    Chunk* top;
    size_t trim;
    size_t checks, magic;
    Chunk* bins[66];
    Chunk* trees[32];
    size_t footprint;
    char control[40];
    Segment segment;
};
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();

extern "C" const size_t g_Magic_167F4F510;
static FORCEINLINE Chunk* Offset(Chunk* p, size_t bytes)
{
    return reinterpret_cast<Chunk*>(reinterpret_cast<char*>(p) + bytes);
}

// @decomp va=0x14046aac0 symbol=TreeLarge_14046AAC0 status=cleaned name=sub_14046aac0 subsys=engine_core
extern "C" void* TreeLarge_14046AAC0(Heap* heap, size_t size)
{
    Chunk* best = nullptr;
    size_t remainder = -size;
    unsigned bin;
    size_t scaled = size >> 8;
    if (!scaled)
        bin = 0;
    else if (scaled > 65535)
        bin = 31;
    else
    {
        unsigned long bit;
        _BitScanReverse(&bit, unsigned(scaled));
        bin = 2 * bit + ((size >> (bit + 7)) & 1);
    }

    Chunk* node = heap->trees[bin];
    if (node)
    {
        size_t bits = size << (bin == 31 ? 0 : size_t(63) - ((bin >> 1) + 6));
        Chunk* fallback = nullptr;
        for (;;)
        {
            size_t diff = (node->head & ~size_t(7)) - size;
            if (diff < remainder)
            {
                best = node;
                if ((remainder = diff) == 0)
                    break;
            }
            Chunk* right = node->child[1];
            node = node->child[bits >> 63];
            if (right && right != node)
                fallback = right;
            if (!node)
            {
                node = fallback;
                break;
            }
            bits <<= 1;
        }
    }
    if (!node && !best)
    {
        unsigned mask = heap->treeMap & (0xfffffffeu << bin);
        if (mask)
        {
            unsigned long index;
            _BitScanForward(&index, -mask & mask);
            node = heap->trees[index];
        }
    }
    while (node)
    {
        size_t diff = (node->head & ~size_t(7)) - size;
        if (diff < remainder)
        {
            best = node;
            remainder = diff;
        }
        node = node->child[0] ? node->child[0] : node->child[1];
    }
    if (!best || remainder >= heap->victimSize - size)
        return nullptr;
    Chunk* rest;
    if (best >= heap->least && best < (rest = Offset(best, size)))
    {
        // Unlink the best fit from its size class.
        Chunk* parent = best->parent;
        Chunk* replacement = best->prev;
        if (replacement != best)
        {
            Chunk* next = best->next;
            if (next < heap->least)
                Fatal_1411BEAF0();
            next->prev = replacement;
            replacement->next = next;
        }
        else
        {
            Chunk** link;
            if ((replacement = *(link = &best->child[1])) || (replacement = *(link = &best->child[0])))
            {
                Chunk** sub;
                Chunk* leaf;
                while ((leaf = *(sub = &replacement->child[1])) || (leaf = *(sub = &replacement->child[0])))
                {
                    link = sub;
                    replacement = leaf;
                }
                if (link >= heap->least)
                    *link = nullptr;
                else
                    Fatal_1411BEAF0();
            }
        }
        if (parent)
        {
            Chunk** root = &heap->trees[best->index];
            if (best == *root)
            {
                *root = replacement;
                if (!replacement)
                    heap->treeMap &= ~(1u << best->index);
            }
            else if (parent >= heap->least)
            {
                if (parent->child[0] == best)
                    parent->child[0] = replacement;
                else
                    parent->child[1] = replacement;
            }
            else
                Fatal_1411BEAF0();
            if (replacement)
            {
                if (replacement >= heap->least)
                {
                    replacement->parent = parent;
                    if (Chunk* left = best->child[0])
                    {
                        if (left < heap->least)
                            Fatal_1411BEAF0();
                        replacement->child[0] = left;
                        left->parent = replacement;
                    }
                    if (Chunk* right = best->child[1])
                    {
                        if (right < heap->least)
                            Fatal_1411BEAF0();
                        replacement->child[1] = right;
                        right->parent = replacement;
                    }
                }
                else
                    Fatal_1411BEAF0();
            }
        }

        // Return a usable remainder to the appropriate size class.
        if (remainder < 32)
        {
            best->head = (size + remainder) | 3;
            Offset(best, size + remainder)->head |= 1;
            Offset(best, size + remainder)->prevSize = g_Magic_167F4F510 ^ size_t(heap);
        }
        else
        {
            size_t cookie = g_Magic_167F4F510 ^ size_t(heap);
            best->head = size | 3;
            rest->prevSize = cookie;
            rest->head = remainder | 1;
            Offset(rest, remainder)->prevSize = remainder;

            if ((remainder >> 3) < 32)
            {
                unsigned index = unsigned(remainder >> 3);
                Chunk* header = reinterpret_cast<Chunk*>(&heap->bins[index << 1]);
                Chunk* first = header;
                if (!(heap->smallMap & (1u << index)))
                    heap->smallMap |= 1u << index;
                else
                {
                    first = header->next;
                    if (first >= heap->least)
                        goto insert;
                    Fatal_1411BEAF0();
                }
            insert:
                header->next = rest;
                first->prev = rest;
                rest->next = first;
                rest->prev = header;
            }
            else
            {
                unsigned bin;
                size_t scaled = remainder >> 8;
                if (!scaled)
                    bin = 0;
                else if (scaled > 65535)
                    bin = 31;
                else
                {
                    unsigned long bit;
                    _BitScanReverse(&bit, unsigned(scaled));
                    bin = 2 * bit + ((remainder >> (bit + 7)) & 1);
                }
                Chunk** root = &heap->trees[bin];
                rest->index = bin;
                rest->child[0] = rest->child[1] = nullptr;
                if (!(heap->treeMap & (1u << bin)))
                {
                    heap->treeMap |= 1u << bin;
                    *root = rest;
                    rest->parent = reinterpret_cast<Chunk*>(root);
                    rest->next = rest->prev = rest;
                }
                else
                {
                    Chunk* node = *root;
                    size_t bits = remainder << (bin == 31 ? 0 : size_t(63) - ((bin >> 1) + 6));
                    for (;;)
                    {
                        if ((node->head & ~size_t(7)) != remainder)
                        {
                            Chunk** child = &node->child[bits >> 63];
                            bits <<= 1;
                            if (*child)
                                node = *child;
                            else if (child >= heap->least)
                            {
                                *child = rest;
                                rest->parent = node;
                                rest->next = rest->prev = rest;
                                break;
                            }
                            else
                                Fatal_1411BEAF0();
                        }
                        else
                        {
                            if (node >= heap->least && node->next >= heap->least)
                            {
                                Chunk* first = node->next;
                                node->next = first->prev = rest;
                                rest->next = first;
                                rest->prev = node;
                                rest->parent = nullptr;
                                break;
                            }
                            Fatal_1411BEAF0();
                        }
                    }
                }
            }
        }
        return &best->next;
    }
    Fatal_1411BEAF0();
}
} // namespace src_m15

// --- Merged from zqec_lighting.cpp ---
namespace src_m16 {
// Engine client: decodes packed lighting vectors.

extern "C" unsigned FindLightingIndex_140256720(const void *, int *, u16 *);
extern "C" void DecodePackedVectors_140256B70(unsigned, float, float *);
extern "C" void ApplyLighting_140201630(const void *, float *);

// @decomp va=0x140201870 symbol=ClientGetLighting_140201870 status=cleaned name=CEngineClient::GetLighting subsys=engine_core
extern "C" NOINLINE void ClientGetLighting_140201870(void *, const void *model, float scale, float *out)
{
    {
        int unusedIndex = -1;
        u16 handle = 0xffff;
        unsigned index = FindLightingIndex_140256720(model, &unusedIndex, &handle);
        DecodePackedVectors_140256B70(index, scale, out);
    }
    model = reinterpret_cast<const void *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(model))));
    ApplyLighting_140201630(model, out);
}
} // namespace src_m16

// --- Merged from zqec_list.cpp ---
namespace src_m17 {
// Engine core: clears and releases entries from a lump list.

namespace
{
struct LumpNode
{
    void* lump;
    u16 preceding, following;
    unsigned flags;
};
struct LumpList
{
    LumpNode* elements;
    byte reserved[16];
    union
    {
        unsigned endpoints;
        struct
        {
            u16 head, tail;
        };
    };
    u16 firstFree, allocated, count, last;
};
extern "C" LumpList g_Lumps_1417314F0;
}

// @decomp va=0x1402236b0 symbol=ClearLumpList_1402236B0 status=cleaned name=ClearLumpList subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearLumpList_1402236B0()
{
    if (g_Lumps_1417314F0.last == 0xffff)
        return;
    u16 current = g_Lumps_1417314F0.head;
    if (current != 0xffff)
    {
        do
        {
            LumpNode& node = g_Lumps_1417314F0.elements[current];
            u16 next = node.following;
            node.preceding = current;
            current = next;
            node.following = next == 0xffff ? g_Lumps_1417314F0.firstFree : next;
        } while (current != 0xffff);
        g_Lumps_1417314F0.firstFree = g_Lumps_1417314F0.head != 0xffff ? g_Lumps_1417314F0.head : g_Lumps_1417314F0.firstFree;
    }
    g_Lumps_1417314F0.endpoints = 0xffffffff;
    g_Lumps_1417314F0.allocated = 0;
}
} // namespace src_m17

// --- Merged from zqec_list18.cpp ---
namespace src_m18 {
// Engine core: allocates and initializes a linked-list node, growing backing memory when needed.

namespace
{
using Index = unsigned;
struct Node
{
    long long value[3];
    Index previous, next;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct List
{
    Node* memory;
    long long capacity;
    long long growSize;
    Index head, tail, firstFree, count, allocated;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(List& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= (Index)-1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    Allocator* allocator = g_Allocator_14D40B538;
    Node* resized;
    if (list.memory)
    {
        Node* memory = list.memory;
        long long size = capacity;
        list.capacity = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        resized = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        list.capacity = capacity;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        resized = allocator->Allocate(size);
    }
    list.memory = resized;
}

extern "C" int g_FailedGrowth_1696A9C74;
extern "C" int g_InvalidNode_1696A9C78;

// @decomp va=0x14026b730 symbol=NewListNode_14026B730 status=cleaned name=NewListNode subsys=engine_core
extern "C" Index NewListNode_14026B730(List* list)
{
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696A9C74 < 10)
                    ++g_FailedGrowth_1696A9C74;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696A9C78 < 10)
                ++g_InvalidNode_1696A9C78;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    Node& node = list->memory[index];
    node.next = index;
    node.previous = index;
    return index;
}
} // namespace src_m18

// --- Merged from zqec_list18b.cpp ---
namespace src_m19 {
// Engine core: allocates and initializes a linked-list node, growing backing memory when needed.

namespace
{
using Index = int;
struct Node
{
    long long value;
    Index previous, next;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct List
{
    Node* memory;
    long long capacity;
    long long growSize;
    Index head, tail, firstFree, count, allocated;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(List& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= (Index)-1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    if (list.memory)
    {
        Node* memory = list.memory;
        long long size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

extern "C" int g_FailedGrowth_1696A9C24;
extern "C" int g_InvalidNode_1696A9BF0;

extern "C" List g_List_141732650;

// @decomp va=0x140224fc0 symbol=NewListNode_140224FC0 status=cleaned name=NewListNode subsys=engine_core
extern "C" Index NewListNode_140224FC0(void)
{
    List* list = &g_List_141732650;
    Index index;
    if (list->firstFree == -1)
    {
        Iterator it = list->Valid(list->last) ? list->Next(list->last) : list->First();
        if (!list->Valid(it))
        {
            Grow(*list);
            list->elements = list->memory;
            it = list->Valid(list->last) ? list->Next(list->last) : list->First();
            if (!list->Valid(it))
            {
                if (g_FailedGrowth_1696A9C24 < 10)
                    ++g_FailedGrowth_1696A9C24;
                return -1;
            }
        }
        if (it.index == -1)
        {
            if (g_InvalidNode_1696A9BF0 < 10)
                ++g_InvalidNode_1696A9BF0;
            return -1;
        }
        ++list->allocated;
        list->last = it;
        index = list->last.index;
    }
    else
    {
        index = list->firstFree;
        list->firstFree = list->memory[list->firstFree].next;
    }
    list->memory[index].next = index;
    list->memory[index].previous = index;
    return index;
}
} // namespace src_m19

// --- Merged from zqec_log58.cpp ---
namespace src_m20 {
namespace
{
struct FS
{
    struct Methods
    {
        void* pad;
        s64 (*Write)(FS*, const char*, size_t, void*);
        void* (*Open)(FS*, const char*, const char*, const char*, int);
        void (*Close)(FS*, void*);
    }* methods;
};
struct Manager { void* pad; FS fs; };
struct Memory
{
    struct Methods
    {
        void* pad[5];
        void (*Free)(Memory*, void*);
    }* methods;
};
struct String
{
    char* data;
    s64 capacity, grow, length;
};
struct Message
{
    void* vtable;
    byte flags;
    char text[256];
    size_t length;
};
struct Node { int left, right, parent, color; String key; };
struct Tree
{
    bool (*less)(const String*, const String*);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
extern "C"
{
extern Manager* g_Manager_14D40B390;
extern Memory* g_Memory_14D40B538;
extern bool g_Enabled_141F06E30;
extern Tree g_Names_141F06F38;
extern String g_Folder_141F06F70, g_Base_141F06F90;
extern char g_Root_167EDD7B0[];
const char* Find_14047C870(const char*, const char*);
void Copy_1411BD6D0(char*, const char*, size_t);
int FindName_140269990(Tree*, String*);
Memory* Init_140462930();
void NormalizeCase_1411C1878(char*);
Message* StudioLog_CtorFormat(Message*, const char*, ...);
void Set_14047FA30(String*, const char*, size_t);
void Insert_140269840(Tree*, String*);
}
template <class T> static FORCEINLINE void Free(T*& data)
{
    if (data)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, data);
    }
}

static FORCEINLINE void InitString(String& key, const char* name)
{
    key.data = nullptr;
    key.capacity = 0;
    key.grow = 0;
    key.length = 0;
    Set_14047FA30(&key, name, name ? strlen(name) + 1 : 0);
}

static FORCEINLINE void FreeString(String& key)
{
    key.length = 0;
    if (key.grow >= 0)
        Free(key.data);
}
}

// @decomp va=0x14044acb0 symbol=LogName_14044ACB0 status=cleaned name=sub_14044acb0 subsys=engine_core
extern "C" DECOMP_NOINLINE void LogName_14044ACB0(const char* path)
{
    if (!g_Enabled_141F06E30)
        return;

    int index;
    {
        String key;
        InitString(key, path);
        index = FindName_140269990(&g_Names_141F06F38, &key);
        FreeString(key);
    }
    if (index != -1)
        return;
    {
        String key;
        InitString(key, path);
        Insert_140269840(&g_Names_141F06F38, &key);
        FreeString(key);
    }

    const char* start = Find_14047C870(path, g_Root_167EDD7B0);
    if (!start)
        return;
    char name[260];
    Copy_1411BD6D0(name, start + strlen(g_Root_167EDD7B0) + 1, sizeof(name));
    name[259] = 0;
    NormalizeCase_1411C1878(name);
    for (char* ptr = name; *ptr; ++ptr)
        if (*ptr == '/' || *ptr == '\\')
            *ptr = '/';
    Message message;
    const char* filename = StudioLog_CtorFormat(&message, "%s\\%s\\%s",
        g_Base_141F06F90.length ? g_Base_141F06F90.data : "",
        g_Folder_141F06F70.length ? g_Folder_141F06F70.data : "", "all.lst")->text;
    FS* fs = (FS*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)&g_Manager_14D40B390->fs));
    void* file = fs->methods->Open(fs, (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)filename)), "at", "GAME", 0);
    if (file)
    {
        g_Manager_14D40B390->fs.methods->Write(&g_Manager_14D40B390->fs, "\"", 1, file);
        g_Manager_14D40B390->fs.methods->Write(&g_Manager_14D40B390->fs, name, strlen(name), file);
        g_Manager_14D40B390->fs.methods->Write(&g_Manager_14D40B390->fs, "\"\n", 2, file);
        g_Manager_14D40B390->fs.methods->Close(&g_Manager_14D40B390->fs, file);
    }
}
} // namespace src_m20

// --- Merged from zqec_log80.cpp ---
namespace src_m21 {
namespace
{
struct Var
{
    byte pad[0x58];
    const char* text;
    byte gap[12];
    int value;
};
struct Files
{
    struct Methods
    {
        void* unused;
        int (*Write)(Files*, const char*, int, void*);
        void* (*Open)(Files*, const char*, const char*, const char*, int);
        void (*Close)(Files*, void*);
    } *methods;
};
struct System { void* vptr; Files io; };
struct Time { int sec, min, hour, day, month, year, weekday, yearday, dst; };
extern "C" {
extern Var *g_Flush_141732378, *g_Name_141874B48, *g_Timestamp_1417325F8;
extern unsigned g_Flags_141874B38;
extern bool g_Prefix_14910575A, g_Engine_1606865E5, g_Line_1427D7A44;
extern char g_Text_160686680[], g_Date_1699256C0[128];
extern void *g_Handle_14B37C4E8, *g_Vars_14D40B348;
extern System* g_Files_14171A598;
extern byte g_LogLock_160676D10[], g_TimeLock_1641E49D8[];
__declspec(dllimport) void EnterCriticalSection(void*);
__declspec(dllimport) void LeaveCriticalSection(void*);
s64 Time_1411BBD44(s64*);
Time* LocalTime_1411BDB50(s64*);
int Format_14047CBE0(char*, int, const char*, ...);
const char* Find_14047C870(const char*, const char*);
}
static FORCEINLINE void Write(const char* text, void* file)
{
    Files* fs = &g_Files_14171A598->io;
    fs->methods->Write(fs, text, int(strlen(text)), file);
}
static FORCEINLINE void Close()
{
    Files* fs = &g_Files_14171A598->io;
    fs->methods->Close(fs, g_Handle_14B37C4E8);
}
static FORCEINLINE const char* GetDate()
{
    s64 now;
    Time_1411BBD44(&now);
    s64 saved = now;
    EnterCriticalSection(g_TimeLock_1641E49D8);
    s64 timestamp = saved;
    Time local;
    if (Time* p = LocalTime_1411BDB50(&timestamp))
        local = *p;
    else
        memset(&local, 0, sizeof(local));
    LeaveCriticalSection(g_TimeLock_1641E49D8);
    Format_14047CBE0(g_Date_1699256C0, 128, "%02i/%02i/%04i - %02i:%02i:%02i",
                     local.month + 1, local.day, local.year + 1900, local.hour, local.min, local.sec);
    return g_Date_1699256C0;
}
}

// @decomp va=0x140211360 symbol=ConsoleLog_140211360 status=cleaned name=ConsoleLog_140211360 subsys=engine_core
extern "C" DECOMP_NOINLINE void ConsoleLog_140211360(const char* text)
{
    bool flush = g_Vars_14D40B348 && g_Flush_141732378->value;
    if (flush)
    {
        EnterCriticalSection(g_LogLock_160676D10);
        if (g_Handle_14B37C4E8)
            Close();
        const char* name;
        if (g_Flags_141874B38 & 0x1000)
            name = "FCVAR_NEVER_AS_STRING";
        else
        {
            name = g_Name_141874B48->text ? g_Name_141874B48->text : "";
            if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(name))))
                goto fallback;
        }
        if (s64(strlen(name)) <= 0)
        {
        fallback:
            name = "console.log";
        }
        Files* fs = &g_Files_14171A598->io;
        g_Handle_14B37C4E8 = fs->methods->Open(fs, name, "a", nullptr, 0);
    }
    if (g_Handle_14B37C4E8)
    {
        if (g_Prefix_14910575A)
            Write(!g_Engine_1606865E5 ? g_Text_160686680 : "engine:  ", g_Handle_14B37C4E8);
        void* handle = g_Handle_14B37C4E8;
        if (g_Vars_14D40B348 && g_Timestamp_1417325F8->value)
        {
            if (g_Line_1427D7A44)
            {
                const char* date = GetDate();
                Write(date, g_Handle_14B37C4E8);
                Write(": ", g_Handle_14B37C4E8);
                handle = g_Handle_14B37C4E8;
            }
            g_Line_1427D7A44 = Find_14047C870(text, "\n") != nullptr;
        }
        Write(text, handle);
        if (flush)
        {
            Close();
            g_Handle_14B37C4E8 = nullptr;
        }
    }
    if (flush)
        LeaveCriticalSection(g_LogLock_160676D10);
}
} // namespace src_m21

// --- Merged from zqec_lump11.cpp ---
namespace src_m22 {
// Engine core: loads map lump data records into the active map structure.

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
struct Allocation
{
    void* data;
    size_t size;
    size_t alignment;
};
extern "C"
{
    extern Allocator* g_Allocator_14D40B538;
    Allocator* CreateAllocator_140462930();
    extern unsigned g_Count_16705B9E8;
    extern Allocation g_Allocations_167043860[];
    void* AllocateAligned_1401CB0B0(size_t, size_t);
}

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Lump
{
    int size;
    byte pad[12];
    void* owned;
    void* data;
    byte pad2[13];
    bool external;
    byte reserved[274];

    ~Lump()
    {
        void* memory = owned;
        if (memory)
            GetAllocator()->Free(memory);
    }
};
extern "C" Lump* InitMapLoadHelper_14024C4A0(Lump*, int);

FORCEINLINE void* Allocate(size_t bytes, size_t alignment, unsigned& cursor)
{
    unsigned index = cursor;
    g_Count_16705B9E8 = index + 1;
    void* data = alignment > 16 ? AllocateAligned_1401CB0B0(bytes, alignment) : GetAllocator()->Alloc(bytes);
    Allocation& entry = g_Allocations_167043860[index];
    cursor = g_Count_16705B9E8;
    entry.size = bytes;
    entry.alignment = alignment;
    entry.data = data;
    return data;
}

struct MapData
{
    void* records;
    void* bytes;
    void* indices;
    unsigned recordCount;
    unsigned indexCount;
};
}

// @decomp va=0x140250d00 symbol=LoadMapData_140250D00 status=cleaned name=LoadMapData subsys=engine_core
extern "C" DECOMP_NOINLINE void LoadMapData_140250D00(MapData* data)
{
    Lump records;
    InitMapLoadHelper_14024C4A0(&records, 99);
    Lump indices;
    InitMapLoadHelper_14024C4A0(&indices, 100);
    Lump bytes;
    InitMapLoadHelper_14024C4A0(&bytes, 38);

    size_t recordBytes = records.size;
    size_t indexBytes = indices.size;
    data->recordCount = size_t(recordBytes) / 32;
    data->indexCount = size_t(indexBytes) / 4;
    if (records.external)
    {
        data->records = records.data;
        data->bytes = bytes.data;
        data->indices = indices.data;
    }
    else
    {
        unsigned cursor = g_Count_16705B9E8;
        data->records = Allocate(size_t(data->recordCount) * 32, 32, cursor);
        size_t payloadBytes = bytes.size;
        data->bytes = Allocate(payloadBytes, 16, cursor);
        data->indices = Allocate(size_t(data->indexCount) * 4, 16, cursor);
        memcpy(data->records, records.data, recordBytes);
        memcpy(data->bytes, bytes.data, payloadBytes);
        memcpy(data->indices, indices.data, indexBytes);
    }
}
} // namespace src_m22

// --- Merged from zqec_lumps.cpp ---
namespace src_m23 {
// Engine core: clears and releases entries from a secondary lump list.

namespace
{
struct LumpNode
{
    void* lump;
    u16 preceding, following;
    unsigned flags;
};
struct LumpList
{
    LumpNode* elements;
    byte reserved[16];
    union
    {
        unsigned endpoints;
        struct
        {
            u16 head, tail;
        };
    };
    u16 firstFree, allocated, count, last;
};
extern "C" LumpList g_Lumps_141732E70;
}

// @decomp va=0x140223b00 symbol=ClearLumpList_140223B00 status=cleaned name=ClearLumpList subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearLumpList_140223B00()
{
    if (g_Lumps_141732E70.last == 0xffff)
        return;
    u16 current = g_Lumps_141732E70.head;
    if (current != 0xffff)
    {
        do
        {
            LumpNode& node = g_Lumps_141732E70.elements[current];
            u16 next = node.following;
            node.preceding = current;
            current = next;
            node.following = next == 0xffff ? g_Lumps_141732E70.firstFree : next;
        } while (current != 0xffff);
        current = g_Lumps_141732E70.head;
    }
    const u16 firstFree = *reinterpret_cast<const volatile u16*>(&g_Lumps_141732E70.firstFree);
    g_Lumps_141732E70.endpoints = 0xffffffff;
    g_Lumps_141732E70.firstFree = current != 0xffff ? current : firstFree;
    g_Lumps_141732E70.allocated = 0;
}
} // namespace src_m23
