// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "game/shared/script_class_registration.h"
#include <emmintrin.h>

// --- Merged from zqwc_server_capture.cpp ---
namespace src_m0 {
namespace ServerWeaponCapture
{
struct Entity
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};
struct Vector
{
    float x,y,z;
    FORCEINLINE void Set(const Vector& v) {x=v.x; y=v.y; z=v.z;}
};
struct Entry {Entity* entity; unsigned serial; byte pad[36];};
struct Profile {byte pad[0x58];};
struct Settings {byte pad[0x9ac]; int index; byte pad2[0x1460];};
struct Sample
{
    Profile* profile;
    Entity* entity;
    Vector pos, localPos, dir, localDir;
    float scale, range, rangeSquared, minSquared, maxSquared;
    Vector origin;
    byte extra[1];
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Profile g_Profiles_169666190[];
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void Update_140D00790(Entity*);
extern "C" float Min_140CB6380(Entity*);
extern "C" float Max_140CB6450(Entity*);
extern "C" Vector* Origin_140EA46A0(Entity*);
extern "C" void Capture_140EA1FD0(Entity*, void*, int, byte*);
extern "C" Vector* Position_140C1C150(Vector*, Entity*, Vector*);
extern "C" Vector* Direction_140C1C240(Vector*, Entity*, Vector*);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle>>16) ? entry.entity : nullptr;
}

// @decomp va=0x140f85db0 symbol=CaptureWeaponSample_140F85DB0 status=cleaned name=CaptureWeaponSample subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CaptureWeaponSample_140F85DB0(Sample* out, Entity* self)
{
    int index = g_Settings_165E4B850[self->Field<int>(0x5b40)].index;
    if (index == -1)
        return false;
    using Get = void*(*)(Entity*);
    using Read = Vector*(*)(Entity*, Vector*);
    using Scalar = float(*)(Entity*);
    auto target = self->Field<Get*>(0)[0x3f8/8](self);
    if (!target)
        return false;
    out->profile = &g_Profiles_169666190[index];
    out->entity = self;
    if (u8(self->Field<u32>(0x230) >> 11) & 1)
        Update_140D00790(self);
    out->pos.Set(self->Field<Vector>(0x450));
    Vector temp;
    out->dir.Set(*self->Field<Read*>(0)[0x9c0/8](self,&temp));
    out->scale = self->Field<Scalar*>(0)[0xb50/8](self);
    out->range = self->Field<Scalar*>(0)[0xb48/8](self);
    out->rangeSquared = out->range * out->range;
    float a = Min_140CB6380(self);
    out->minSquared = a*a;
    float b = Max_140CB6450(self);
    out->maxSquared = b*b;
    out->origin.Set(*Origin_140EA46A0(self));
    Capture_140EA1FD0(self,target,0,out->extra);
    auto* parent = Resolve(self->Field<unsigned>(0x5a50));
    if (parent)
    {
        out->localPos.Set(*Position_140C1C150(&temp,parent,&out->pos));
        out->localDir.Set(*Direction_140C1C240(&temp,parent,&out->dir));
    }
    else
    {
        out->localPos.Set(out->pos);
        out->localDir.Set(out->dir);
    }
    return true;
}
}
} // namespace src_m0

// --- Merged from zqwc_titan_schedules.cpp ---
namespace src_m1 {
// Titan NPC: registers Titan AI schedule selectors and class metadata.

namespace StringPoolTree
{
struct Node
{
    u16 left, right, parent, color;
    const char* item;
};
struct Tree
{
    bool (*less)(const char* const&, const char* const&);
    Node* nodes;
    ptrdiff_t capacity, grow;
    u16 root, count, free, last;
    Node* elements;
    u16 invalid, reserved;
};
extern "C" Node* At_140481D30(Tree*, u16);
}
using namespace StringPoolTree;

extern "C" u16 Find_140480FF0(Tree*, const char* const&);


namespace
{
using Schedule = int (*)(void*);
struct Selector
{
    Schedule method;
    int adjustment;
};
struct Selectors
{
    Selector* data;
    s64 capacity;
    s64 grow;
    int count;
};
struct ClassInfo
{
    const char* name;
    void* map;
};

extern "C" Tree g_StringPool_1657893A8;
extern "C" Selectors g_Selectors_165E58200;
extern "C" ClassInfo* g_Classes_165DB00D8;
extern "C" int g_TitanClass_14172C0EC;
extern "C" int AddClass_140D855A0();
extern "C" const char* Intern_14047BDA0(Tree*, const char*);
extern "C" void InsertSchedule_1401B4CB0(void*, const char*, const int&);
extern "C" int SelectCore_14102E080(void*);
extern "C" int SelectFlightCore_14102E230(void*);
extern "C" int SelectDefensivePlacement_14102E410(void*);
extern "C" int SelectPhysEntKnock_14102E060(void*);

static DECOMP_NOINLINE int AddSelector_141036730(Selectors*, Selector value)
{
    using namespace ScriptClasses;
    Selectors& list = g_Selectors_165E58200;
    int index = list.count;
    s64 required = index + 1;
    s64 capacity = list.capacity;
    if (required - capacity > 0 && list.grow >= 0)
    {
        if (list.grow)
            capacity = (1 + (required - 1) / list.grow) * list.grow;
        else
        {
            if (!capacity)
                capacity = 2;
            while (capacity < required)
                capacity *= 2;
        }
        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                    capacity = (capacity + required) / 2;
        }
        list.capacity = capacity;
        if (list.data)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            list.data = static_cast<Selector*>(g_pMemAlloc->Realloc(list.data, list.capacity * sizeof(Selector)));
        }
        else
        {
            size_t bytes = list.capacity * sizeof(Selector);
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            list.data = static_cast<Selector*>(g_pMemAlloc->Alloc(bytes));
        }
    }
    ++list.count;
    list.data[index] = value;
    return index;
}

static FORCEINLINE const char* Lookup(Tree& pool, const char* name)
{
    u16 index = Find_140480FF0(&pool, name);
    if (index < u16(pool.capacity) && index <= pool.last && At_140481D30(&pool, index)->left != index)
        return (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)pool.nodes[index].item));
    return nullptr;
}

static FORCEINLINE void Register(ClassInfo& info, const char* name, Schedule method)
{
    Selector value = {method, 0};
    int index = AddSelector_141036730(&g_Selectors_165E58200, value);
    Intern_14047BDA0(&g_StringPool_1657893A8, name);
    int id = index;
    InsertSchedule_1401B4CB0(info.map, name, id);
}
}

// @decomp va=0x14102de50 symbol=RegisterTitanSchedules_14102DE50 status=cleaned name=RegisterTitanSchedules subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RegisterTitanSchedules_14102DE50()
{
    g_Selectors_165E58200.count = 0;
    g_TitanClass_14172C0EC = AddClass_140D855A0();
    ClassInfo& info = g_Classes_165DB00D8[g_TitanClass_14172C0EC];
    Tree& pool = g_StringPool_1657893A8;
    const char* text = Lookup(pool, "CNPC_Titan");
    if (!text || !*text)
        text = nullptr;
    info.name = text;
    if (!text)
    {
        text = Intern_14047BDA0(&pool, "CNPC_Titan");
        info.name = text && *text ? text : nullptr;
    }
    Register(info, "SelectSchedule_TitanCore", SelectCore_14102E080);
    Register(info, "SelectSchedule_TitanFlightCore", SelectFlightCore_14102E230);
    Register(info, "SelectSchedule_GotoDefensivePlacement", SelectDefensivePlacement_14102E410);
    Register(info, "SelectSchedule_PhysEntKnock", SelectPhysEntKnock_14102E060);
}
} // namespace src_m1

// --- Merged from zqwc_traversal_pose.cpp ---
namespace src_m2 {
// Weapons and combat: updates traversal pose parameters from the loaded model header.

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace
{
struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
using Lookup = int(*)(byte*, const char*);
}

extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
extern "C" void OnModelChanged_140CC9790(byte*);
extern "C" bool Valid_14033D9C0(byte*);
extern "C" int PoseCount_14033DD60(byte*);
extern "C" byte* PoseData_14033DD80(byte*, int);
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE byte* GetHeader(byte* self)
{
    if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
        LoadModel_140B4F170(self);
    byte* header = Field<byte*>(self, 0xfd8);
    return header && Field<void*>(header, 8) ? header : nullptr;
}

static DECOMP_NOINLINE int FindPose_140CC6DD0(byte*, byte* header, const char* name)
{
    if (!header || !Valid_14033D9C0(header))
        return 0;
    for (int i = 0; i < PoseCount_14033DD60(header); ++i)
    {
        byte* pose = PoseData_14033DD80(header, i);
        if (!Compare_140466D30(reinterpret_cast<const char*>(pose) + Field<int>(pose, 0), name))
            return i;
    }
    return -1;
}

// @decomp va=0x140f93500 symbol=UpdateTraversalPose_140F93500 status=cleaned name=UpdateTraversalPose subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateTraversalPose_140F93500(byte* self)
{
    OnModelChanged_140CC9790(self);
    if (GetHeader(self))
    {
        Field<int>(self, 0x1200) = Field<Lookup*>(self, 0)[0x1b0 / 8](self, "ref");
        Field<int>(self, 0x1204) = Field<Lookup*>(self, 0)[0x1b0 / 8](self, "camera");
        Field<int>(self, 0x1208) = Field<Lookup*>(self, 0)[0x1b0 / 8](self, "camera_base");
        Field<int>(self, 0x120c) = Field<Lookup*>(self, 0)[0x1b0 / 8](self, "grapple_rope");
        if (Field<int>(self, 0x120c) <= 0)
            Field<int>(self, 0x120c) = Field<Lookup*>(self, 0)[0x1b0 / 8](self, "l_hand");
        Field<int>(self, 0x1210) = FindPose_140CC6DD0(self, GetHeader(self), "traversalPitch");
        Field<int>(self, 0x1214) = FindPose_140CC6DD0(self, GetHeader(self), "traversalYaw");
    }
    else
    {
        Field<int>(self, 0x1200) = 0;
        Field<int>(self, 0x1204) = 0;
        Field<int>(self, 0x1208) = 0;
        Field<int>(self, 0x120c) = 0;
        Field<u64>(self, 0x1210) = ~0ull;
    }
}
} // namespace src_m2

// --- Merged from zqwc_vortex_destroy.cpp ---
namespace src_m3 {
// Server weapons: destroys a CVortexSphere instance.

namespace VortexSphere
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

struct Sphere
{
    void* methods;
    byte data[0xb48 - 8];
    Sphere* prev;
    Sphere* next;
    byte tail[0x18];
};

extern Sphere* head_14D4EDC08;
extern byte methods_1415A6B08[];
extern void DestroyBase_140CE49C0(Sphere*);
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void SizedDelete_1401B3280(void*, size_t);
}
using namespace VortexSphere;

// @decomp va=0x140fbf6c0 symbol=DestroyVortexSphere_140FBF6C0 status=cleaned name=CVortexSphere::Destroy subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Sphere* DestroyVortexSphere_140FBF6C0(Sphere* self, unsigned flags)
{
    Sphere* head = head_14D4EDC08;
    self->methods = methods_1415A6B08;
    if (head == self)
        head_14D4EDC08 = self->next;
    if (self->prev)
        self->prev->next = self->next;
    if (self->next)
        self->next->prev = self->prev;

    DestroyBase_140CE49C0(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!allocator_14D40B538)
                allocator_14D40B538 = Create_140462930();
            allocator_14D40B538->Free(self);
        }
        else
            SizedDelete_1401B3280(self, sizeof(Sphere));
    }
    return self;
}
} // namespace src_m3

// --- Merged from zqwc_weapon_charm.cpp ---
namespace src_m4 {
// Validates a charm model asset and viewmodel attachment before applying a weapon charm.

namespace WeaponCharm
{
struct Context;
struct Models;
struct Cache;
struct Allocator;
struct ModelMethods
{
    void* pad;
    void* (*Find)(Models*, int);
    int (*Index)(Models*, const char*);
    void* pad2;
    const char* (*Name)(Models*, int);
    void* gap[26];
    void* (*Studio)(Models*, void*);
    void* gap3[4];
    u16 (*GetHandle)(Models*, void*);
};
struct Models { ModelMethods* methods; };
struct CacheMethods
{
    void* pad[13];
    void* (*GetHeader)(Cache*, u16, Context*);
    void* gap[30];
    void (*Release)(Cache*, Context*);
};
struct Cache { CacheMethods* methods; };
struct AllocationMethods
{
    void* pad[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocationMethods* methods; };
extern "C" Models* g_models_14D4EC360;
extern "C" Cache* g_cache_14D40B328;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Init_14033D8B0(Context*, int, void*, Cache*);
extern "C" bool Valid_14033D9C0(Context*);
extern "C" void Release_14033F180(int, void*);

struct Header
{
    u8 pad[0xf4];
    int attachmentCount;
    int attachmentOffset;
};
struct Attachment
{
    int name;
    u8 pad[56];
};
struct Memory
{
    void* data;
    u64 count;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->methods->Free(g_allocator_14D40B538, data);
            data = nullptr;
        }
        count = 0;
    }

    FORCEINLINE ~Memory() { Purge(); }
};
struct alignas(16) Context
{
    void* pad;
    Header* header;
    void* aux;
    Memory items;
    int size;
    int gap;
    int local;
    int gap2;
    int* storage;
    u8 pad3[0x800];
    void* extra;
    void* pad4;
    void* block;
    u8 pad5[16];
    Cache* cache;
    void* cacheData;
    void* link;
    u16 handle;
    u16 gap6;
    int type;

    FORCEINLINE Context()
    {
        items.data = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&items.count), _mm_setzero_si128());
        size = 0;
        local = 0;
        storage = &local;
        cache = nullptr;
        cacheData = nullptr;
        link = nullptr;
        handle = 0xffff;
        extra = nullptr;
    }

    FORCEINLINE ~Context()
    {
        Release_14033F180(type, block);
        block = nullptr;
        if (cache)
            ((CacheMethods*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)cache->methods)))->Release(cache, this);
        size = 0;
        items.Purge();
    }
};

extern "C" int FindAttachment_1401D7070(Context*, const char*);


extern "C" const char* WeaponName_140B61E30(byte*);
extern "C" void Warning_1408DDB70(const char*, ...);

static DECOMP_NOINLINE const char* ViewName_141013A20(byte* self)
{
    int index = *reinterpret_cast<int*>(self + 0x1324);
    const char* info = *reinterpret_cast<const char**>(self + 0x15a8);
    if (index >= 0)
    {
        const char* name = info + ((s64)index << 8) + 0x570a4;
        if (*name)
            return name;
    }
    return info + *reinterpret_cast<u16*>(self + 0x2774) + 0x6f8;
}

static FORCEINLINE void Set(byte* self, int offset, int value)
{
    int& old = *reinterpret_cast<int*>(self + offset);
    if (old != value)
    {
        using Change = void (*)(void*, void*);
        auto* field = reinterpret_cast<Change**>(self + 0x1258);
        (*field)[0](field, &old);
        old = value;
    }
}

// @decomp va=0x141002560 symbol=SetWeaponCharm_141002560 status=cleaned name=SetWeaponCharm subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponCharm_141002560(byte* self, const char* model, const char* attachment)
{
    if (!model || !*model)
    {
        Warning_1408DDB70("\nInvalid model asset. Trying to set weapon charm for weapon %s\n", WeaponName_140B61E30(self));
        return;
    }
    int index = g_models_14D4EC360->methods->Index(g_models_14D4EC360, model);
    if (index < 0)
    {
        Warning_1408DDB70("\nCould not find model index for weapon charm model %s. Model should be precached.\n", model);
        return;
    }
    int view = g_models_14D4EC360->methods->Index(g_models_14D4EC360, ViewName_141013A20(self));
    if (view < 0)
    {
        Warning_1408DDB70("\nCould not find viewmodel index for weapon %s; trying to set weapon charm %s. Model should be precached.\n", WeaponName_140B61E30(self), model);
        return;
    }
    int slot = 0;
    bool found = false;
    void* asset = g_models_14D4EC360->methods->Find(g_models_14D4EC360, view);
    if (asset)
    {
        Cache* cache = g_cache_14D40B328;
        void* header = g_models_14D4EC360->methods->Studio(g_models_14D4EC360, asset);
        Context context;
        Init_14033D8B0(&context, 1, header, cache);
        if (context.header)
        {
            slot = FindAttachment_1401D7070(&context, attachment) + 1;
            found = true;
        }
    }
    if (!found)
    {
        Warning_1408DDB70("\nCould not find viewmodel for weapon. Setting weapon charm for %s\n", WeaponName_140B61E30(self));
        return;
    }
    if (slot <= 0)
    {
        Warning_1408DDB70("\nCould not find attachment %s for weapon %s.\n", attachment, WeaponName_140B61E30(self));
        return;
    }
    Set(self, 0x1328, index);
    Set(self, 0x132c, slot);
}
}
} // namespace src_m4
