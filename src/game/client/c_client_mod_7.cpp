// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <stddef.h>
#include <new>
#include "vscript/script_numeric.h"

// --- Merged from zq2c_entry_groups.cpp ---
namespace src_m0 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct Storage
{
    void* items;
    s64 capacity;
    s64 growth;
    int count;
};

struct Entry
{
    byte reserved[0x40];
    Storage values;
    byte reserved60[8];
};

struct EntryList
{
    Entry* items;
    s64 capacity;
    s64 growth;
    int count;
};

struct EntryGroups
{
    byte reserved[0x20];
    EntryList primary;
    EntryList secondary;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

template <typename Store>
FORCEINLINE void PurgeStorage(Store& storage)
{
    auto* items = storage.items;
    if (items)
    {
        Allocator* allocator = g_pMemAlloc;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            items = storage.items;
            g_pMemAlloc = allocator;
        }
        allocator->methods->Free(allocator, items);
        storage.items = nullptr;
    }
    storage.capacity = 0;
}

template <typename Store>
FORCEINLINE void DestroyStorage(Store& storage)
{
    storage.count = 0;
    if (storage.growth >= 0)
    {
        PurgeStorage(storage);
        _ReadWriteBarrier();
        if (storage.growth >= 0)
            PurgeStorage(storage);
    }
}
}


// @decomp va=0x1405db820 symbol=PurgeEntryGroups_1405DB820 status=cleaned name=PurgeEntryGroups subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeEntryGroups_1405DB820(EntryGroups* groups)
{
    groups = reinterpret_cast<decltype(groups)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(groups))));
    for (s64 index = groups->secondary.count - 1; index >= 0; --index)
        DestroyStorage(groups->secondary.items[index].values);
    DestroyStorage(groups->secondary);

    for (s64 index = groups->primary.count - 1; index >= 0; --index)
        DestroyStorage(groups->primary.items[index].values);
    DestroyStorage(groups->primary);
}
} // namespace src_m0

// --- Merged from zq2c_field_entity.cpp ---
namespace src_m1 {
namespace ClientField
{
struct FieldEntity
{
    void** methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0xa00 - 0x30];
    struct Entry { int value, aux; } values[64];
    bool dirty;
};
struct Fields
{
    int ids[64];
    int count;
    int reserved[66];
};
struct FieldType { int type; byte reserved[52]; };
struct Image
{
    byte pad[0x285a01ac];
    FieldType vars[250];
    byte gap[0x285ae128 - 0x285a01ac - sizeof(FieldType)*250];
    Fields fields[];
};
extern "C" Image __ImageBase;
extern "C" void* g_Methods_141452ED8[];
extern "C" byte g_Render_14144E068[], g_Network_1414522E8[], g_Think_14144CFD8[], g_Unknown_141456950[];
extern "C" void InitBase_1406161B0(FieldEntity*);
struct FieldEntityList
{
    FieldEntity** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(FieldEntityList& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<FieldEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(FieldEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(FieldEntity*);
        list.entries = static_cast<FieldEntity**>(Memory()->Alloc(bytes));
    }
}


extern "C" FieldEntityList g_Fields_164C68CA0;

// @decomp va=0x140888aa0 symbol=InitFieldEntity_140888AA0 status=cleaned name=InitFieldEntity subsys=client_entities
extern "C" FieldEntity* InitFieldEntity_140888AA0(FieldEntity* self, int group)
{
    InitBase_1406161B0(self);
    self->methods = g_Methods_141452ED8;
    self->renderable = g_Render_14144E068;
    self->networkable = g_Network_1414522E8;
    self->thinkable = g_Think_14144CFD8;
    self->unknown = g_Unknown_141456950;
    s64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(group) * sizeof(Fields)));
    auto* values = self->values;
    memset(values, 0, sizeof(self->values));
    for (int i = 0; i < *reinterpret_cast<int*>(reinterpret_cast<s64>(&__ImageBase) + offset + offsetof(Image, fields) + offsetof(Fields, count)); ++i)
    {
        const auto* fields = reinterpret_cast<Fields*>(reinterpret_cast<s64>(__ImageBase.fields) + offset);
        if (__ImageBase.vars[fields->ids[i]].type == 7)
            values[i].value = -1;
    }
    self->dirty = false;
    auto& list = g_Fields_164C68CA0;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = self;
    return self;
}
}
} // namespace src_m1

// --- Merged from zq2c_filtered_hull.cpp ---
namespace src_m2 {
namespace
{
struct Vector { float x, y, z; };
struct alignas(16) Ray
{
    byte pad[0x50];
    void* transform;
    byte pad58[8];
    int flags;
    byte pad64[12];
};
struct Surface { void* name; int data[2]; };
struct Trace
{
    byte pad[0x30];
    float fraction;
    byte pad34[12];
    Surface surface;
    int fractionLeft;
    byte pad54[0x12c];
};
struct Entity;
struct List
{
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    s64 count;
};
struct Filter
{
    struct Methods
    {
        void* reserved[6];
        void (*Ignore)(Filter*, Entity*);
    }* methods;
    int group;
    void* first;
    void* ignore;
    int flags;
    List excluded;
    Entity* owner;
    void** link;
};
struct Engine
{
    struct Methods
    {
        void* pad[3];
        void (*Cast)(Engine*, Ray*, int, Filter*, Trace*);
        void* pad20[3];
        void (*CastList)(Engine*, Ray*, void*, int, Filter*, Trace*);
    }* methods;
};
struct Options
{
    Entity* entity;
    byte pad[12];
    int flags;
    Vector mins, maxs, axis;
    int mask, group;
    Filter* custom;
    void* list;
};
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" Engine* g_Engine_14D413E80;
extern "C" Filter::Methods g_Filter_141446210;
extern "C" Surface g_DefaultSurface_14131BA60;
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" void Add_1408FE730(List*);
extern "C" void DestroyVectorOwner_140716530(Filter*);

static FORCEINLINE void Cast(Ray* ray, int mask, Filter* filter, Trace* result, void* list)
{
    if (list)
        g_Engine_14D413E80->methods->CastList(g_Engine_14D413E80, ray, list, mask, filter, result);
    else
        g_Engine_14D413E80->methods->Cast(g_Engine_14D413E80, ray, mask, filter, result);
}
}

// @decomp va=0x14082a7c0 symbol=TraceFilteredHull_14082A7C0 status=cleaned name=TraceFilteredHull subsys=client_entities
extern "C" DECOMP_NOINLINE void TraceFilteredHull_14082A7C0(Options* self, Vector* start, Vector* end, Trace* result)
{
    int flags = self->flags;
    int group = self->group;
    Entity* entity = self->entity;
    void* list = self->list;
    int mask = self->mask;
    Ray ray;
    ray.transform = nullptr;
    InitHullRay_140229510(&ray, start, end, &self->mins, &self->maxs, &self->axis);
    size_t bytes;
    _addcarry_u64(0, sizeof(Trace), 0, &bytes);
    int fill = 0;
    ray.flags = flags;
    Clear_14119FFD0(result, fill, bytes);
    result->surface = g_DefaultSurface_14131BA60;
    result->fraction = 1.0f;
    result->fractionLeft = 0;
    if (self->custom)
        Cast(&ray, mask, self->custom, result, list);
    else
    {
        alignas(16) Filter filter;
        filter.excluded.entries = filter.excluded.local;
        filter.excluded.capacity = 16;
        filter.excluded.grow = -1;
        filter.methods = &g_Filter_141446210;
        filter.group = 0;
        filter.first = nullptr;
        filter.flags = group;
        filter.ignore = nullptr;
        filter.excluded.reserved = 0;
        filter.excluded.count = 0;
        filter.owner = entity;
        filter.link = nullptr;
        Add_1408FE730(&filter.excluded);
        *filter.excluded.entries = entity;
        filter.methods->Ignore(&filter, entity);
        Cast(&ray, mask, &filter, result, list);
        filter.methods = &g_Filter_141446210;
        if (filter.link)
            *filter.link = nullptr;
        DestroyVectorOwner_140716530(&filter);
    }
}
} // namespace src_m2

// --- Merged from zq2c_footer_scheme.cpp ---
namespace src_m3 {
namespace
{
struct Button;
struct Surface;
struct Scheme;
struct SurfaceMethods
{
    void* pad00[0x130 / 8];
    int (*FindTexture)(Surface*, const char*);
    void* pad138;
    void (*LoadTexture)(Surface*, int, const char*, int, bool);
    void* pad148[(0x1a0 - 0x148) / 8];
    int (*CreateTexture)(Surface*, bool);
};
struct ButtonMethods
{
    void* pad00[0x2e8 / 8];
    uint32* (*GetSchemeColor)(Button*, uint32*, const char*, Scheme*);
};
struct Surface { SurfaceMethods* methods; };
#pragma pack(push, 1)
struct Color
{
    uint32 rgba;
};
struct Button
{
    ButtonMethods* methods;
    byte pad008[0x46b - 8];
    Color defaultColor;
    Color focusColor;
    Color pressColor;
    byte pad477;
    int defaultTexture;
    int focusTexture;
    int pressTexture;
};
#pragma pack(pop)

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void Button_ApplySchemeSettings_1404986D0(Button*, Scheme*);

static FORCEINLINE int LoadTexture(Surface* surface, const char* texture)
{
    int id = surface->methods->FindTexture(surface, texture);
    if (id == -1)
    {
        surface = g_Surface_14D40B3B0;
        id = surface->methods->CreateTexture(surface, false);
        surface = g_Surface_14D40B3B0;
        surface->methods->LoadTexture(surface, id, texture, 1, false);
    }
    return id;
}
}

// @decomp va=0x14093dc50 symbol=FooterBitmapButton_ApplySchemeSettings status=cleaned name=CFooterBitmapButton::ApplySchemeSettings subsys=client_entities
extern "C" void FooterBitmapButton_ApplySchemeSettings(Button* button, Scheme* scheme)
{
    Button_ApplySchemeSettings_1404986D0(button, scheme);
    int normal = LoadTexture(g_Surface_14D40B3B0, "vgui/btn_bg");
    Surface* surface = g_Surface_14D40B3B0;
    const char* focusPath = "vgui/btn_bg_over";
    button->defaultTexture = normal;
    int focus = LoadTexture(surface, focusPath);
    surface = g_Surface_14D40B3B0;
    const char* pressPath = "vgui/btn_bg_click";
    button->focusTexture = focus;
    int press = LoadTexture(surface, pressPath);
    button->pressTexture = press;
    uint32 color;
    new (&button->defaultColor) Color{*button->methods->GetSchemeColor(button, &color, "FooterPanel.BorderColor", scheme)};
    new (&button->focusColor) Color{*button->methods->GetSchemeColor(button, &color, "FooterPanel.BorderArmedColor", scheme)};
    new (&button->pressColor) Color{*button->methods->GetSchemeColor(button, &color, "FooterPanel.BorderDepressedColor", scheme)};
}
} // namespace src_m3

// --- Merged from zq2c_hand.cpp ---
namespace src_m4 {
namespace LeftHandIK
{
extern "C" const __m128 g_TranslationMask_14130D920;
struct Matrix
{
    float m[3][4];
    FORCEINLINE __m128 Row(int i) const
    {
        return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(m[i])));
    }

    static FORCEINLINE __m128 Transform(__m128 a, __m128 x, __m128 y, __m128 z, __m128 mask)
    {
        __m128 translation = _mm_and_ps(a, mask);
        __m128 p = _mm_mul_ps(_mm_shuffle_ps(a, a, 0), x);
        __m128 q = _mm_mul_ps(_mm_shuffle_ps(a, a, 0x55), y);
        __m128 r = _mm_mul_ps(_mm_shuffle_ps(a, a, 0xaa), z);
        return _mm_add_ps(_mm_add_ps(_mm_add_ps(r, q), p), translation);
    }

    FORCEINLINE void Concat(const Matrix &a, const Matrix &b)
    {
        __m128 mask = g_TranslationMask_14130D920;
        __m128 a0 = a.Row(0), a1 = a.Row(1), a2 = a.Row(2);
        __m128 b0 = b.Row(0), b1 = b.Row(1), b2 = b.Row(2);
        _mm_storeu_ps(m[0], Transform(a0, b0, b1, b2, mask));
        _mm_storeu_ps(m[1], Transform(a1, b0, b1, b2, mask));
        _mm_storeu_ps(m[2], Transform(a2, b0, b1, b2, mask));
    }
};

struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};

struct ViewModel
{
    byte pad[16];
    Renderable render;
    byte pad2[0x870-24];
    Matrix transform;
    byte pad3[0x10e0-0x8a0];
    void *studio;
    byte pad4[0x4c00-0x10e8];
    bool initialized;
    Matrix hand;
};
extern "C"
{
    void UpdateStudio_1407CA870(ViewModel*);
    int Find_1401D7070(void*, const char*);
    bool Attachment_1407E81D0(Renderable*, int, Matrix&);
    void UpdateOrigin_14061F810(ViewModel*);
    void Inverse_14042B730(const Matrix&, Matrix&);
}

// @decomp va=0x1406271b0 symbol=UpdateHandIK_1406271B0 status=cleaned name=C_BaseViewModel::vfunc_110 subsys=client_entities
extern "C" void UpdateHandIK_1406271B0(ViewModel *self)
{
    self->initialized = true;
    memset(&self->hand, 0, sizeof(self->hand));
    self->hand.m[0][0] = 1;
    self->hand.m[1][1] = 1;
    self->hand.m[2][2] = 1;
    if (!self->studio && self->render.vt->GetModel(&self->render))
        UpdateStudio_1407CA870(self);

    // Attachment indices are one-based. Zero leaves the identity transform in place.
    int attachment = 0;
    if (self->studio)
        attachment = _mm_cvtsi128_si32(_mm_cvtsi32_si128(Find_1401D7070(self->studio, "l_hand_ik"))) + 1;

    Matrix hand;
    if (attachment > 0 && Attachment_1407E81D0(&self->render, attachment, hand))
    {
        UpdateOrigin_14061F810(self);
        Matrix inverse;
        Inverse_14042B730(self->transform, inverse);
        self->hand.Concat(inverse, hand);
    }
}
}
} // namespace src_m4

// --- Merged from zq2c_hitboxes.cpp ---
namespace src_m5 {
namespace
{
struct Vec { float x,y,z; };
struct Matrix { float row[3][4]; };
struct HitboxSet { int name,count; };
struct Header { byte pad[0xb4]; int hitboxes; };
struct Studio { void* reserved; Header* header; };
struct Renderable
{
    struct Table
    {
        void* beforeOrigin[2];
        const Vec* (*Origin)(Renderable*);
        void* beforeModel[(0x58-0x18)/8];
        void* (*Model)(Renderable*);
        void* beforePrepare[(0x80-0x60)/8];
        bool (*Prepare)(Renderable*,void*,int,int,float);
    }* table;
};
struct Surface { byte pad[0x18]; void* material; byte padding[8]; };
struct Animating
{
    struct Table
    {
        void* beforeModel[2];
        void* (*Model)(Animating*);
    }* table;
    byte pad0[8];
    Renderable render;
    byte pad1[0x778-24];
    void* hitMaterial;
    byte pad2[0xb88-0x780];
    Surface* surfaces;
    byte pad3[0x1068-0xb90];
    const Matrix* bones;
    byte pad4[16];
    int count;
    byte pad5[0x10e0-0x1084];
    Studio* studio;
};
struct Hit
{
    __m128i origin;
    byte pad0[0xb8-16];
    void* model;
    byte pad1[0xd4-0xc0];
    short surface;
};
struct Trace
{
    byte pad0[0x90];
    __m128 origin;
    byte pad1[0xe0-0xa0];
    __m128i splatted[3];
    byte pad2[0x2d8-0x110];
    Hit* hit;
};
extern "C"
{
    void UpdateStudio_1407CA870(Animating*);
    void TraceHitboxes_1401D5BF0(Trace*,Studio*,const HitboxSet*,const Matrix**,void*);
    bool HasValidTrace_1405F5580(Animating*);
}
static FORCEINLINE void SetOrigin(Trace* trace,Hit* hit,__m128 origin)
{
    const __m128i packed = _mm_castps_si128(origin);
    const __m128i x = _mm_shuffle_epi32(packed,0x00);
    const __m128i y = _mm_shuffle_epi32(packed,0x55);
    const __m128i z = _mm_shuffle_epi32(packed,0xaa);
    _mm_storeu_ps(reinterpret_cast<float*>(&trace->splatted[0]),_mm_castsi128_ps(x));
    _mm_storeu_ps(reinterpret_cast<float*>(&trace->splatted[1]),_mm_castsi128_ps(y));
    _mm_storeu_ps(reinterpret_cast<float*>(&trace->splatted[2]),_mm_castsi128_ps(z));
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&trace->origin),packed);
    _mm_storeu_si128(&hit->origin,packed);
}
}

// @decomp va=0x1405f9600 symbol=TraceAnimatingHitboxes_1405F9600 status=cleaned name=TraceAnimatingHitboxes subsys=client_entities
extern "C" bool TraceAnimatingHitboxes_1405F9600(Animating* self,Trace* trace)
{
    if (!self->studio && self->render.table->Model(&self->render))
        UpdateStudio_1407CA870(self);
    auto* studio = self->studio;
    auto* header = studio->header;
    auto* hitboxes = reinterpret_cast<const HitboxSet*>(reinterpret_cast<byte*>(header)+header->hitboxes);
    if (!hitboxes || !hitboxes->count)
        return false;
    const Matrix* bones[256];
    if (self->render.table->Prepare(&self->render,nullptr,-1,0x100,0.0f))
    {
        for (int i = 0; i < self->count; ++i)
            bones[i] = &self->bones[i];
    }
    auto* model = self->table->Model(self);
    const __m128 original = _mm_loadu_ps(reinterpret_cast<const float*>(&trace->origin));
    const Vec* origin = self->render.table->Origin(&self->render);
    const auto shift = _mm_movelh_ps(_mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(origin))),_mm_load_ss(&origin->z));
    SetOrigin(trace,trace->hit,_mm_sub_ps(original,shift));
    TraceHitboxes_1401D5BF0(trace,studio,hitboxes,bones,model);
    SetOrigin(trace,trace->hit,original);
    if (HasValidTrace_1405F5580(self) && trace->hit->model == model)
    {
        if (void* material = self->surfaces[trace->hit->surface].material)
            self->hitMaterial = material;
    }
    return true;
}
} // namespace src_m5

// --- Merged from zq2c_insertion.cpp ---
namespace src_m6 {
namespace ClientInsertionRecords
{

struct Record
{
    float a[4];
    float m10[4];
    float x, y;
    int key;
    float b[24];
    float z;
    int index;
    unsigned flags;

    FORCEINLINE Record& operator=(const Record& o)
    {
        for (int i = 0; i < 4; ++i)
            a[i] = o.a[i];
        memcpy(m10, o.m10, 16);
        x = o.x;
        y = o.y;
        key = o.key;
        for (int i = 0; i < 24; ++i)
            b[i] = o.b[i];
        z = o.z;
        index = o.index;
        flags = o.flags;
        return *this;
    }
};

using Compare = bool (*)(const Record&, const Record&);

// @decomp va=0x1406b9b00 symbol=InsertionSortRecords status=cleaned name=InsertionSortRecords subsys=client_entities
extern "C" DECOMP_NOINLINE void InsertionSortRecords(Record* first, Record* last, Compare less)
{
    if (first == last)
        return;

    for (Record* next = first; ++next != last;)
    {
        Record* hole = next;
        alignas(16) Record value = *next;
        if (less(value, *first))
        {
            Record* end = next;
            Record* dest = ++hole;
            while (first != end)
                *--dest = *--end;
            *first = value;
        }
        else
        {
            Record* prev = hole - 1;
            while (less(value, *prev))
            {
                *hole = *prev;
                hole = prev--;
            }
            _ReadWriteBarrier();
            *hole = value;
        }
    }
}
}
} // namespace src_m6

// --- Merged from zq2c_linked_entities.cpp ---
namespace src_m7 {
namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

struct Entity
{
    void* methods;
    int handle;
    byte pad[0x870 - 12];
    Matrix transform;
};

template<int MatchOffset>
struct LinkedEntity : Entity
{
    byte reserved[MatchOffset - sizeof(Entity)];
    int group;
};

template<int MatchOffset>
struct EntityList
{
    LinkedEntity<MatchOffset>** entities;
    s64 allocation, grow;
    int count;
};

extern "C" EntityList<0xa14> g_Entities_16434DBD8;
extern "C" EntityList<0xaa8> g_Entities_16447CB48;
extern "C" void ComputeOrigin_14061F810(Entity*);

extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" void SetParent_14061AE90(Entity*, Entity*, int, int);
extern "C" void SetOrigin_14061E9A0(Entity*, const Vector*);
extern "C" void SetAngles_14061ECA0(Entity*, const Vector*);

struct Allocator
{
    virtual void v0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct HandleList
{
    int* entries;
    long long capacity;
    long long growSize;
    int size;

    __forceinline void EnsureCapacity(long long requested)
    {
        u64 diff;
        _subborrow_u64(0, requested, capacity, &diff);
        if (s64(diff) <= 0 || growSize < 0)
            return;

        long long newCapacity = capacity;
        if (growSize)
        {
            s64 base = requested - 1;
            newCapacity = growSize - base % growSize + base;
        }
        else
        {
            if (!newCapacity)
                newCapacity = 8;
            if (newCapacity >= requested)
                goto resize;
            do
                newCapacity *= 2;
            while (newCapacity < requested);
        }

        _ReadWriteBarrier();
        if (newCapacity < requested)
        {
            if (newCapacity == 0 && requested < 0)
                newCapacity = -1;
            else
                while (newCapacity < requested)
                    newCapacity = (newCapacity + requested) / 2;
        }

    resize:
        auto* allocator = g_Allocator_14D40B538;
        capacity = newCapacity;
        _ReadWriteBarrier();
        int* data = entries;
        if (data)
        {
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                newCapacity = capacity;
                data = entries;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            entries = static_cast<int*>(allocator->Reallocate(data, newCapacity * sizeof(*entries)));
        }
        else
        {
            const size_t bytes = newCapacity * sizeof(*entries);

            allocator = (Allocator*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)allocator));
            if (!allocator)
                g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
            entries = static_cast<int*>(allocator->Allocate(bytes));
        }
    }
};

template<int Offset>
struct Parent : Entity
{
    byte reserved[Offset - sizeof(Entity)];
    HandleList handles;
};

template<int MatchOffset, int Offset>
static FORCEINLINE void AttachGroup(EntityList<MatchOffset>& list, int group, Parent<Offset>* parent)
{
    s64 count = list.count;
    if (count <= 0) return;
    for (s64 index = 0; index < count; ++index)
    {
        union
        {
            LinkedEntity<MatchOffset>* child;
            u32 handle;
        } current;
        current.child = (decltype(current.child))_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)list.entities[index]));
        if (current.child->group != group)
            continue;
        ComputeOrigin_14061F810(parent);
        ComputeOrigin_14061F810(current.child);
        Vector origin, angles;
        const Matrix& inverse = parent->transform;
        alignas(16) Matrix relative;
        __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
        __m128 i = LoadRow(inverse.rows[0]);
        __m128 j = LoadRow(inverse.rows[1]);
        __m128 k = LoadRow(inverse.rows[2]);
        __m128 b = LoadRow(current.child->transform.rows[1]);
        __m128 a = LoadRow(current.child->transform.rows[0]);
        __m128 c = LoadRow(current.child->transform.rows[2]);
        __m128 row0 = MultiplyRow(i, a, b, c, mask);
        _mm_store_ps(relative.rows[0], row0);
        __m128 row1 = MultiplyRow(j, a, b, c, mask);
        _mm_store_ps(relative.rows[1], row1);
        __m128 row2 = MultiplyRow(k, a, b, c, mask);
        _mm_store_ps(relative.rows[2], row2);
        MatrixAngles_14042AAA0(&relative, &angles);

        origin.x = _mm_cvtss_f32(_mm_shuffle_ps(row0, row0, 255));
        origin.y = _mm_cvtss_f32(_mm_shuffle_ps(row1, row1, 255));
        origin.z = _mm_cvtss_f32(_mm_shuffle_ps(row2, row2, 255));
        SetOrigin_14061E9A0(current.child, &origin);
        SetAngles_14061ECA0(current.child, &angles);
        SetParent_14061AE90(current.child, parent, 0, 0);
        current.handle = current.child->handle;
        const int elem = parent->handles.size;
        parent->handles.EnsureCapacity(elem + 1);
        int* entries = parent->handles.entries;
        ++parent->handles.size;
        u32 handle;
        _addcarry_u32(0, 0, current.handle, &handle);
        entries[elem] = handle;
    }
}
}

// @decomp va=0x1405e2510 symbol=AttachLinkedEntities_1405E2510 status=cleaned name=AttachLinkedEntities subsys=client_entities
extern "C" DECOMP_NOINLINE void AttachLinkedEntities_1405E2510(int group, Parent<0xa08>* parent)
{
    AttachGroup(g_Entities_16434DBD8, group, parent);
}

// @decomp va=0x1406ca000 symbol=AttachLinkedEntities_1406CA000 status=cleaned name=AttachLinkedEntities subsys=client_entities
extern "C" DECOMP_NOINLINE void AttachLinkedEntities_1406CA000(int group, Parent<0xa28>* parent)
{
    AttachGroup(g_Entities_16447CB48, group, parent);
}
} // namespace src_m7

// --- Merged from zq2c_loading_disc_panel.cpp ---
namespace src_m8 {
namespace
{
struct Control
{
    struct Methods
    {
        uintptr_t (*GetPanel)(Control*);
        void* slots0[71];
        void (*SetInputEnabled)(Control*, bool, bool);
        void* slots1[4];
        void (*SetPaintEnabled)(Control*, bool);
        void* slots2[12];
        void (*SetScheme)(Control*, int);
    }* methods;
};

struct BuildGroup
{
    struct Methods
    {
        void* slots[4];
        void (*LoadSettings)(BuildGroup*, const char*, const char*, void*, void*);
    }* methods;
};

struct LoadingPanel : Control
{
    byte reserved0[0xec];
    int border;
    byte reserved1[0x188];
    BuildGroup* buildGroup;
    byte reserved2[0x48];
    Control* label;
    Control* progress;
    int screenWidth;
    int screenHeight;
};

struct Surface
{
    struct Methods
    {
        void* slots[53];
        void (*GetScreenSize)(Surface*, int&, int&);
        void* reserved[58];
        void (*SetTopmost)(Surface*, uintptr_t, bool);
    }* methods;
};

struct PanelService
{
    struct Methods
    {
        void* slots[2];
        void (*SetPos)(PanelService*, uintptr_t, int, int);
        void* reserved0[9];
        void (*GetSize)(PanelService*, uintptr_t, int&, int&);
        void* reserved1[17];
        void (*SetInputEnabled)(PanelService*, uintptr_t, bool);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* slots[5];
        int (*GetScheme)(SchemeManager*, const char*);
    }* methods;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" PanelService* g_PanelService_14D40B358;
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" Control::Methods g_LoadingPanelMethods_14142A088;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void EditablePanel_Construct_14049E5B0(LoadingPanel*, Control*, const char*);
extern "C" void Panel_SetParent_1404C49B0(Control*, uintptr_t);
extern "C" void Panel_SetAutoDelete_1404CDFD0(Control*, bool);
extern "C" Control* Label_Construct_1404AAA00(void*, Control*, const char*, const char*);
extern "C" Control* ProgressBar_Construct_1404D7C00(void*, Control*, const char*);
extern "C" void Panel_MakePopup_1404C9710(Control*);
extern "C" void EditablePanel_ApplySettings_1404A06A0(Control*);

static FORCEINLINE void* Allocate(size_t size)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    return allocator->methods->Alloc(allocator, size);
}

static FORCEINLINE void MakeTopmost(Control* control)
{
    Panel_MakePopup_1404C9710(control);
    Surface* surface = g_Surface_14D40B3B0;
    surface->methods->SetTopmost(surface, control->methods->GetPanel(control), true);
}
}

// @decomp va=0x14074dc60 symbol=LoadingPanel_Construct_14074DC60 status=cleaned name=CLoadingDiscPanel::CLoadingDiscPanel subsys=client_entities
extern "C" DECOMP_NOINLINE LoadingPanel* LoadingPanel_Construct_14074DC60(LoadingPanel* panel, uintptr_t parent)
{
    EditablePanel_Construct_14049E5B0(panel, nullptr, "CLoadingDiscPanel");
    Surface* surface = g_Surface_14D40B3B0;
    panel->methods = &g_LoadingPanelMethods_14142A088;
    int screenWidth, unusedHeight;
    surface->methods->GetScreenSize(surface, screenWidth, unusedHeight);
    surface = g_Surface_14D40B3B0;
    const int width = screenWidth;
    int unusedWidth, screenHeight;
    surface->methods->GetScreenSize(surface, unusedWidth, screenHeight);

    Panel_SetParent_1404C49B0(panel, parent);
    Panel_SetAutoDelete_1404CDFD0(panel, true);
    if (g_SchemeManager_14D40B3A8->methods->GetScheme(g_SchemeManager_14D40B3A8, "ClientScheme"))
        panel->methods->SetScheme(panel, g_SchemeManager_14D40B3A8->methods->GetScheme(g_SchemeManager_14D40B3A8, "ClientScheme"));

    PanelService* service = g_PanelService_14D40B358;
    service->methods->SetInputEnabled(service, panel->methods->GetPanel(panel), false);
    panel->border = 0;

    void* labelStorage = Allocate(0x318);
    Control* label = labelStorage ? Label_Construct_1404AAA00(labelStorage, panel, "LoadingLabel", "") : nullptr;
    MakeTopmost(label);
    panel->label = label;
    label->methods->SetPaintEnabled(label, false);

    void* progressStorage = Allocate(0x2a0);
    Control* progress = progressStorage ? ProgressBar_Construct_1404D7C00(progressStorage, panel, "LoadingProgress") : nullptr;
    MakeTopmost(progress);

    BuildGroup* group = panel->buildGroup;
    panel->progress = progress;
    group->methods->LoadSettings(group, "resource/LoadingDiscPanel.res", nullptr, nullptr, nullptr);
    EditablePanel_ApplySettings_1404A06A0(panel);
    panel->methods->SetInputEnabled(panel, false, false);

    int panelWidth, panelHeight;
    service = g_PanelService_14D40B358;
    service->methods->GetSize(service, panel->methods->GetPanel(panel), panelWidth, panelHeight);

    const int height = screenHeight;
    const int y = (height - panelHeight) / 2;
    const int x = (width - panelWidth) / 2;
    service = static_cast<PanelService* volatile&>(g_PanelService_14D40B358);
    const auto methods = service->methods;
    const uintptr_t handle = panel->methods->GetPanel(panel);
    methods->SetPos(service, handle, x, y);

    panel->screenWidth = width;
    panel->screenHeight = height;
    return panel;
}
} // namespace src_m8

// --- Merged from zq2c_network_callbacks.cpp ---
namespace src_m9 {
namespace
{
using namespace ScriptNumeric;
struct Var
{
    byte pad[8];
    int category, type;
    byte gap[16];
    Value callback;
    int slot;
    int flags;
};
struct Category
{
    byte pad[0x108];
    int vars[64];
    int count;
};
struct Ref { Value value; int count; };
extern "C"
{
    struct Image
    {
        byte pad[0x131a440];
        const char* names[8];
        byte gap[0x285a01a0 - 0x131a480];
        Var vars[];
    };
    extern Image __ImageBase;
    extern int Phase_1656057D8;
    extern Category Categories_1685AE020[];
    void Warn_1408DDB70(const char*, ...);
    void TypeName_14109AED0(VM*, Value*, Value*);
    void Error_1410833A0(VM*, const char*, ...);
    int Find_1408894E0(const char*, u64, int, int, void*);
    Ref* Retain_140B34650(void*, Value*, void**, void**, bool);
}
static FORCEINLINE bool ReadName(VM* vm, Value* slot)
{
    if (slot->type == 0x08000010)
        return true;
    Value type;
    type.tag = 0x01000001;
    type.object = nullptr;
    TypeName_14109AED0(vm, slot, &type);
    Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
    if ((type.type & 0x08000000) && --type.object->refs == 0)
        type.object->Release();
    return false;
}

}

#define REGISTER_CHANGE(Expected, Index) \
{ \
    if (Phase_1656057D8 < 1) \
        goto notStarted; \
    if (Phase_1656057D8 > 1 && Phase_1656057D8 != 3) \
    { \
        Warn_1408DDB70("Can't register script network variables - Already called EndRegisteringFunctions()."); \
        return -1; \
    } \
    { \
        u64 hash; \
        u64 zero; \
        _addcarry_u64(0, 0, 0, &zero); \
        const char* name = reinterpret_cast<const char*>(zero); \
        Value* arg = vm->args + 1; \
        if (ReadName(vm, arg)) \
            name = arg->stringObject + 0x40; \
        arg = vm->args + 1; \
        if (ReadName(vm, arg)) \
            hash = *reinterpret_cast<const u64*>(arg->stringObject + 0x38); \
        Index i = Find_1408894E0(name, hash, -1, -1, reinterpret_cast<void*>(zero)); \
        if (i < 0) \
            return -1; \
        int type = __ImageBase.vars[i].type; \
        if (Expected == 1 ? (unsigned(type) - 1u) > 2 : type != Expected) \
        { \
            const char* error = "This is the wrong function for registering callbacks on variables of this type. (expected %d, found %d)"; \
            if (type == 5) \
                error = "Change callbacks may not be registered on variables of type SNVT_FLOAT_RANGE_OVER_TIME"; \
            Warn_1408DDB70(error, Expected, type); \
            return -1; \
        } \
        Value* callback = &__ImageBase.vars[i].callback; \
        if (callback->type) \
        { \
            Warn_1408DDB70("Only one callback may be registered per network variable."); \
            return -1; \
        } \
        auto& category = Categories_1685AE020[__ImageBase.vars[i].category]; \
        int count = category.count; \
        if (count >= 64) \
        { \
            auto names = __ImageBase.names; \
            Warn_1408DDB70("Too many networked variables with change callbacks in category \"%s\"! (Increase MAX_VARS_WITH_CALLBACKS_PER_CATEGORY)", names[__ImageBase.vars[i].category]); \
            return -1; \
        } \
        __ImageBase.vars[i].slot = count; \
        category.vars[count] = int(i); \
        ++category.count; \
        *callback = vm->args[2]; \
        if (callback->type & 0x08000000) \
        { \
            void* node; \
            void* previous; \
            ++Retain_140B34650(vm->shared->pad + 0x4050, callback, &node, &previous, true)->count; \
        } \
        return 0; \
    } \
notStarted: \
    { \
        Warn_1408DDB70("Can't register script network variables - Haven't called BeginRegisteringFunctions()."); \
        return -1; \
    } \
}


// @decomp va=0x1408ebc50 symbol=RegisterBoolChange_1408EBC50 status=cleaned name=RegisterNetworkedVariableChangeCallback_bool subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterBoolChange_1408EBC50(VM* vm)
REGISTER_CHANGE(0, int)

// @decomp va=0x1408ebf00 symbol=RegisterIntChange_1408EBF00 status=cleaned name=RegisterNetworkedVariableChangeCallback_int subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterIntChange_1408EBF00(VM* vm)
REGISTER_CHANGE(1, s64)

// @decomp va=0x1408ec1c0 symbol=RegisterFloatChange_1408EC1C0 status=cleaned name=RegisterNetworkedVariableChangeCallback_float subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterFloatChange_1408EC1C0(VM* vm)
REGISTER_CHANGE(4, int)

// @decomp va=0x1408ec480 symbol=RegisterTimeChange_1408EC480 status=cleaned name=RegisterNetworkedVariableChangeCallback_time subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterTimeChange_1408EC480(VM* vm)
REGISTER_CHANGE(6, int)

// @decomp va=0x1408ec740 symbol=RegisterEntChange_1408EC740 status=cleaned name=RegisterNetworkedVariableChangeCallback_ent subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterEntChange_1408EC740(VM* vm)
REGISTER_CHANGE(7, int)

#undef REGISTER_CHANGE
} // namespace src_m9

// --- Merged from zq2c_npc.cpp ---
namespace src_m10 {
// Squirrel binding collecting client NPCs matching a class name.

namespace
{
using namespace ScriptNumeric;
struct Npc
{
    byte fields[0x518];
    const char* name;
    byte pad[0x730 - 0x520];
    bool hidden;
};
struct List
{
    Npc** entries;
    s64 capacity, grow;
    int count;
};
extern "C" List g_Npcs_14231EB30;
extern "C" byte names_1647CCF48[];
extern "C" const char* Intern_14047BD30(void*, const char*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(Npc*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        TypeName_14109AED0(vm, arg, &type);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}
}

// @decomp va=0x1408cd110 symbol=GetNPCArrayByClass_1408CD110 status=cleaned name=GetNPCArrayByClass subsys=client_entities
extern "C" DECOMP_NOINLINE int GetNPCArrayByClass_1408CD110(VM* vm)
{
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    NewArray_141062040(vm, 0);
    int available = g_Npcs_14231EB30.count;
    auto** cursor = available > _mm_cvtsi128_si32(_mm_cvtsi32_si128(0)) ? g_Npcs_14231EB30.entries : nullptr;
    auto key = Intern_14047BD30(names_1647CCF48, name);
    for (int i = 0; i < g_Npcs_14231EB30.count; ++i, ++cursor)
    {
        if ((*cursor)->hidden || key != (*cursor)->name)
            continue;
        auto* entity = *cursor;
        if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(entity))))
            continue;
        Value* instance = GetInstance_1407D9330(entity);
        if (!instance)
            continue;
        auto* active = reinterpret_cast<VM*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(vm))));
        Value value = *instance;
        RefCounted* object = value.object;
        u32 refs = value.type & 0x08000000;
        if (refs)
            ++object->refs;
        const u32 index = active->top++;
        Value* slot = active->stack + index;
        if (refs)
            ++object->refs;
        ReplaceSlot(*slot, value);
        if (refs && !--object->refs)
            object->Release();
        Append_1410621F0(vm, -2);
    }
    return 1;
}
} // namespace src_m10

// --- Merged from zq2c_panel.cpp ---
namespace src_m11 {
namespace
{
struct Surface
{
    struct Methods
    {
        void* reserved[13];
        void (*SetDrawColor)(Surface*, unsigned);
        void* reserved1[2];
        void (*FillRect)(Surface*, int, int, int, int);
        void* reserved2[7];
        void (*SetTextColor)(Surface*, unsigned);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
static const int kCornerOffsets[8] = { 0, 1, 2, 3, 4, 6, 9, 10 };

static FORCEINLINE int Min(int a, int b) { return a >= b ? b : a; }
static FORCEINLINE int Max(int a, int b) { return a <= b ? b : a; }

template<bool right, bool bottom>
static FORCEINLINE void DrawCorner(int width, int height)
{
    // Read the same curve from opposite ends for the x and y bounds.
    size_t yAddress = reinterpret_cast<size_t>(kCornerOffsets + 6);
    const int* xs = kCornerOffsets;
    for (int i = 0; i < 7; ++i, ++xs, yAddress -= sizeof(int))
    {
        const int* ys = reinterpret_cast<const int*>(yAddress);
        int x1 = right ? width - xs[1] : xs[1];
        int x0 = right ? width - xs[0] : xs[0];
        int y1 = bottom ? height - ys[1] : ys[1];
        int y0 = bottom ? height - ys[0] : ys[0];
        g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, Min(x0, x1),
            bottom ? height - 10 : Max(y0, y1), Max(x0, x1), bottom ? Min(y0, y1) : 10);
    }
}
}

// @decomp va=0x14074d740 symbol=DrawRoundedPanel_14074D740 status=cleaned name=DrawRoundedPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawRoundedPanel_14074D740(unsigned color, int width, int height)
{
    g_Surface_14D40B3B0->methods->SetDrawColor(g_Surface_14D40B3B0, color);
    g_Surface_14D40B3B0->methods->SetTextColor(g_Surface_14D40B3B0, color);
    DrawCorner<false, false>(width, height);
    DrawCorner<true, false>(width, height);
    DrawCorner<true, true>(width, height);
    DrawCorner<false, true>(width, height);
    g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, 0, 10, 10, height - 10);
    g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, 10, 0, width - 10, height);
    g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, width - 10, 10, width, height - 10);
}
} // namespace src_m11
