// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

// --- Merged from agq3_trigger_push_draw.cpp ---
namespace src_m0 {
namespace TriggerDirection
{
struct Vector
{
    float x, y, z;
    Vector operator+(const Vector& v) const { return {x + v.x, y + v.y, z + v.z}; }
    Vector operator-(const Vector& v) const { return {x - v.x, y - v.y, z - v.z}; }
    Vector operator*(float f) const { return {x * f, y * f, z * f}; }
};

struct Matrix
{
    float m[3][4];
    float Dot(int i, const Vector& v) const
    {
        return m[i][0] * v.x + m[i][1] * v.y + m[i][2] * v.z;
    }
};

struct Overlay
{
    struct Methods
    {
        void* pad[4];
        void (*Triangle)(Overlay*, const Vector&, const Vector&, const Vector&, int, int, int, int, bool, float);
        void (*Line)(Overlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};

extern Overlay* overlay_14D4ECC50;
extern float epsilon_163FEA524;
extern void VectorVectors_14042BA20(const Vector&, Vector&, Vector&);
extern void CalcAbsPosition_140D00790(byte*);

static DECOMP_NOINLINE void VertArrow_140B77620(const Vector& start, const Vector& end, float width,
                                                int r, int g, int b, int a, bool noDepthTest, float duration)
{
    Vector d = end - start;
    float length = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    d = d * (1.f / (length > epsilon_163FEA524 ? length : epsilon_163FEA524));
    Vector right, up;
    VectorVectors_14042BA20(d, right, up);
    Vector base = end - d * width;
    Vector narrow = up * (width * 0.5f);
    Vector wide = up * width;
    Vector p[] = {start - narrow, base - narrow, base - wide, end, base + wide, base + narrow, start + narrow};
    for (int i = 0; i < 6; ++i)
        if (Overlay* o = overlay_14D4ECC50)
            o->methods->Line(o, p[i], p[i + 1], r, g, b, noDepthTest, duration);
    if (a > 0)
    {
        const int faces[][3] = {{4, 3, 2}, {0, 6, 5}, {5, 1, 0}, {2, 3, 4}, {5, 6, 0}, {0, 1, 5}};
        for (const auto& face : faces)
            if (Overlay* o = overlay_14D4ECC50)
                o->methods->Triangle(o, p[face[0]], p[face[1]], p[face[2]], r, g, b, a, noDepthTest, duration);
    }
}

__declspec(dllexport) void DrawTriggerArrow(const Vector& start, const Vector& end, float width,
                                           int r, int g, int b, int a, float duration)
{
    VertArrow_140B77620(start, end, width, r, g, b, a, true, duration);
}
}
using namespace TriggerDirection;

// @decomp va=0x140e2a8b0 symbol=DrawPushDirection_140E2A8B0 status=cleaned name=CTriggerPush::vfunc_34 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DrawPushDirection_140E2A8B0(byte* self)
{
    if (self[0x5e0] & 4)
    {
        if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
            CalcAbsPosition_140D00790(self);
        const Vector& local = *reinterpret_cast<Vector*>(self + 0xce0);
        const Matrix& matrix = *reinterpret_cast<Matrix*>(self + 0x400);
        Vector direction = {matrix.Dot(0, local), matrix.Dot(1, local), matrix.Dot(2, local)};
        using Center = Vector* (*)(byte*, Vector*);
        struct { Vector end, origin, start; } points;
        const Vector& __restrict center = *(*reinterpret_cast<Center**>(self))[168](self, &points.origin);
        points.end.x = center.x + direction.x * 100.f;
        points.end.y = center.y + direction.y * 100.f;
        points.end.z = center.z + direction.z * 100.f;
        VertArrow_140B77620(*(*reinterpret_cast<Center**>(self))[168](self, &points.start), points.end,
                             10.f, 255, 0, 255, 0, true, 0.1f);
    }
}
} // namespace src_m0

// --- Merged from zqnt_clearhull.cpp ---
namespace src_m1 {
namespace ServerCombatTrace
{
struct Entity
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    FORCEINLINE bool IsPlayer() {return (*reinterpret_cast<bool(***)(Entity*)>(this))[0x2e8/8](this);}
};
struct Vector {float x,y,z;};
struct Ray
{
    byte prefix[0x50];
    void* transform;
    byte reserved[8];
    int type;
    int flags;
    byte tail[8];
};
struct Surface { const char* name; int id; int flags; };
struct alignas(16) Trace
{
    byte prefix[0x30];
    float fraction;
    byte reserved[4];
    bool allSolid, startSolid;
    byte padding[6];
    Surface surface;
    int flags;
    byte tail[0x12c];
};
struct Filter
{
    void** table;
    int group;
    void* first;
    void* ignore;
    int flags;
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    s64 count;
    Entity* skip;
    Entity** link;
};
struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
};
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" byte* g_Debug_142394A18;
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);
extern "C" void* g_Methods_1414D92B8;
extern "C" void Destroy_140716530(Filter*);
extern "C" Surface g_Surface_14131BA60;

// @decomp va=0x140fcff30 symbol=ClearHull_140FCFF30 status=cleaned name=ClearHull subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClearHull_140FCFF30(Entity* self, Vector* start, Vector* end)
{
    Entity* player = nullptr;
    if (self->IsPlayer()) player = self;
    auto hull = self->IsPlayer() ? self : nullptr;
    Vector mins = self->Field<Vector>(0x338);
    Vector maxs = self->Field<Vector>(0x344);
    if (hull)
    {
        mins = hull->Field<Vector>(0x65fc);
        maxs = hull->Field<Vector>(0x6608);
    }
    int type = self->Field<byte>(0x354);
    int mask = self->IsPlayer() ? self->Field<int>(0x5a74) : (*reinterpret_cast<int(***)(Entity*)>(self))[0x5d0/8](self);
    int group = player ? 8 : self->Field<int>(0x3a4);
    Trace trace;
    memset(&trace,0,sizeof(trace));
    trace.fraction = 1.f;
    Surface surface = g_Surface_14131BA60;
    trace.flags = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
    void** methods = &g_Methods_1414D92B8;
    alignas(16) Filter filter;
    trace.surface = surface;
    filter.group = 0;
    filter.first = nullptr;
    filter.ignore = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    filter.flags = group;
    filter.entries = filter.local;
    filter.capacity = 16;
    filter.grow = -1;
    filter.reserved = 0;
    filter.count = 0;
    filter.table = methods;
    filter.skip = self;
    filter.link = nullptr;
    Vector up = {0.f,0.f,1.f};
    alignas(16) Ray ray;
    ray.transform = nullptr;
    InitHullRay_140229510(&ray,start,end,&mins,&maxs,&up);
    ray.type = type;
    ray.flags = 0;
    g_EngineTrace_14D4EC380->TraceRay(&ray,mask,&filter,&trace);
    if (*reinterpret_cast<int*>(g_Debug_142394A18+0x6c))
        DrawTrace_140B37D60(&trace,end);
    bool clear = !(trace.fraction < 1.f || trace.allSolid || trace.startSolid);
    filter.table = methods;
    if (filter.link)
        *filter.link = nullptr;
    Destroy_140716530(&filter);
    return clear;
}
}
} // namespace src_m1

// --- Merged from zqnt_geoserver.cpp ---
namespace src_m2 {
namespace ServerGeometryCreate
{
template<class T> FORCEINLINE T& Field(byte* p,size_t n)
{
    return *reinterpret_cast<T*>(p+n);
}
struct Allocator
{
    virtual void Reserved();
    virtual byte* Allocate(size_t);
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
FORCEINLINE byte* Allocate(size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538->Allocate(size);
}

extern "C" byte* g_Physics_14172C018;
extern "C" byte g_Registry_142392EE8[];
extern "C" byte* g_Materials_14D4EC360;
extern "C" byte* CreateBody_140AA5BB0(byte*);
extern "C" byte g_ObjectTable_14159C3C0[];
extern "C" byte g_SpaceTable_14159C348[];
extern "C" float g_Time_165DB1CA0;
extern "C" void InitGeom_140F5BE10(byte*,byte*,int);
extern "C" void Attach_140F5BF80(byte*,byte*);
extern "C" byte* g_Bounds_14172BFB0;
extern "C" void Reset_140F6A260(byte*);
extern "C" void FreeNode_140F6C360(byte*,int);

static DECOMP_NOINLINE int Update_140F6AF20(void*,byte* handle)
{
    int index = Field<int>(handle,0);
    byte* bounds = g_Bounds_14172BFB0;
    if (unsigned(index) > 1023 || Field<u16>(bounds,0x3e81e + 2*index)!=0xfffe)
        return -2;
    byte* sweep = bounds + 0x41020;
    byte* node = sweep + 0x2e48 + index*0xb8;
    for (int axis=0; axis<3; ++axis)
    {
        for (int end=0; end<2; ++end)
        {
            byte* edge = node + end*0x50;
            byte*& next = Field<byte*>(edge,0x28+8*axis);
            byte*& prev = Field<byte*>(edge,0x10+8*axis);
            if (prev)
                Field<byte*>(prev,0x28+8*axis) = next;
            else
                Field<byte*>(sweep,0x2d90+8*axis) = next;
            if (!end || next)
                Field<byte*>(next,0x10+8*axis) = prev;
        }
    }
    Reset_140F6A260(node);
    FreeNode_140F6C360(sweep,index);
    index = Field<int>(handle,0);
    Field<u16>(bounds,0x3e81e + 2*index) = Field<u16>(bounds,0x3e81c);
    --Field<int>(bounds,0x3e818);
    Field<u16>(bounds,0x3e81c) = u16(index);
    Field<byte*>(bounds,0x3f020+8*Field<int>(handle,0)) = nullptr;
    Field<int>(handle,0) = -1;
    return 1;
}
extern "C" void InvalidateGeometrySpace_140A816D0(byte*);
extern "C" void Configure_140A889B0(byte*,void*,void*,int,bool);
extern "C" void UnlinkBody_140AA66A0(byte*);
extern "C" void Destroy_140F62BA0(byte*);

FORCEINLINE void SetBits(byte* geometry,size_t off,int bits)
{
    if (Field<int>(geometry,off) != bits)
    {
        Update_140F6AF20(geometry,geometry+0x14);
        InvalidateGeometrySpace_140A816D0(geometry);
        Field<int>(geometry,off) = bits;
    }
}

// @decomp va=0x140f64230 symbol=CreateGeometry_140F64230 status=cleaned name=CreateGeometry subsys=particles
extern "C" DECOMP_NOINLINE byte* CreateGeometry_140F64230(byte* source, void* position, void* angles)
{
    byte* body = CreateBody_140AA5BB0(Field<byte*>(g_Physics_14172C018,0x10));
    if (!body)
        return nullptr;
    byte* object = Allocate(0xa0);
    if (object)
    {
        Field<byte* volatile>(object,0) = g_ObjectTable_14159C3C0;
        Field<byte* volatile>(object,0x70) = nullptr;
        Field<byte* volatile>(object,0x78) = nullptr;
        Field<byte* volatile>(object,0x80) = nullptr;
        Field<volatile int>(object,0x88) = 0;
    }
    else
        object = nullptr;
    Field<byte*>(object,0x10) = nullptr;
    Field<int>(object,0x28) = 0;
    Field<int>(object,0x2c) = 0;
    Field<short>(object,0x24) = 0;
    Field<short>(object,0x20) = 0;
    Field<void(*)(byte*,byte*)>(Field<byte*>(object,0),0x68)(object,source);
    Field<void(*)(byte*,const char*)>(Field<byte*>(object,0),0x78)(object,"");
    Allocator* alloc = g_Allocator_14D40B538;
    Field<short>(object,0x22) = 0;
    Field<int>(object,0x90) = 0;
    Field<int>(object,0x94) = 0;
    _ReadWriteBarrier();
    Field<byte>(object,0x98) = 0;
    Field<byte>(object,0x99) = 0;
    Field<float>(object,0x9c) = g_Time_165DB1CA0 - 1.f/60.f;
    Field<unsigned>(body,0x40) |= 0x800;
    if (!alloc)
    {
        alloc = GetAllocator_140462930();
        g_Allocator_14D40B538 = alloc;
    }
    byte* geometry = alloc->Allocate(0x2e90);
    if (geometry)
    {
        InitGeom_140F5BE10(geometry,Field<byte*>(g_Physics_14172C018,0x18),0);
        Field<int>(geometry,0x10) = 7;
        Field<byte*>(geometry,0) = g_SpaceTable_14159C348;
    }
    else
        geometry = nullptr;
    Field<byte*>(body,0xd0) = Allocate(8);
    Field<byte*>(Field<byte*>(body,0xd0),0) = geometry;
    Field<int>(body,0xd8) = 1;
    Attach_140F5BF80(geometry,body);
    SetBits(geometry,0x114,4);
    SetBits(geometry,0x118,0x10d7);
    Configure_140A889B0(body,position,angles,0,true);
    if (!(Field<int>(body,0x40)&4))
    {
        ++Field<int>(Field<byte*>(body,0),0x48);
        UnlinkBody_140AA66A0(body);
        byte* current = (byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(body)));
        --Field<int>(Field<byte*>(current,0),0x48);
    }
    Field<byte*>(object,8) = body;
    Field<byte*>(body,0x270) = object;
    int index = Field<short>(source,0xde);
    byte* methods = Field<byte*>(g_Materials_14D4EC360,0);
    byte* material = Field<byte*(*)(byte*,int)>(methods,8)(g_Materials_14D4EC360,index);
    if (Field<int(*)(byte*,byte*)>(methods,0x60)(g_Materials_14D4EC360,material)==1)
    {
        int bits = Field<int(*)(byte*,int)>(Field<byte*>(g_Materials_14D4EC360,0),0xf0)(g_Materials_14D4EC360,index);
        if (!bits)
        {
            Destroy_140F62BA0(object);
            return nullptr;
        }
        if (bits&0x30)
            bits |= 1;
        if (bits!=Field<int(*)(byte*)>(Field<byte*>(object,0),0x100)(object))
            Field<void(*)(byte*,int)>(Field<byte*>(object,0),0x108)(object,bits);
    }
    else
        Field<void(*)(byte*,int)>(Field<byte*>(object,0),0x108)(object,1);
    Field<void(*)(byte*,byte*,int)>(Field<byte*>(g_Registry_142392EE8,0),0x18)(g_Registry_142392EE8,object,index);
    return object;
}
}
} // namespace src_m2

// --- Merged from zqnt_placeweapon.cpp ---
namespace src_m3 {
namespace ServerPlacement
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};


struct Mat { float m[3][4]; };
extern "C" void* Owner_140B618B0(Weapon*);
extern "C" void Matrix_141012CF0(Weapon*, void*, Mat*);
extern "C" byte Test_140FDC450(void*, void*, Mat*, byte*, void*, byte*, Mat*, void*, void*, void*, void*, void*, void*, void*, void*, void*);

// @decomp va=0x141012390 symbol=ServerPlacement_141012390 status=cleaned name=ServerPlacement subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerPlacement_141012390(Weapon** context, byte* trace, byte* out)
{
    Weapon* self = *context;
    if (!trace[0x45])
        return false;
    if ((*reinterpret_cast<unsigned*>(trace + 0x40) & 0x2000800))
        return false;
    if (*reinterpret_cast<float*>(trace + 0x28) < 0.f)
        return false;
    byte* entity = *reinterpret_cast<byte**>(trace + 0x38);
    using Check = bool (*)(byte*);
    if (!entity)
        return false;
    if ((*reinterpret_cast<Check**>(entity))[0x2b8 / 8](entity))
        return false;
    void* player = Owner_140B618B0(self);
    __declspec(align(16)) Mat first, second;
    Matrix_141012CF0(self, player, &first);
    first.m[0][3] = *reinterpret_cast<float*>(trace + 0x10);
    first.m[1][3] = *reinterpret_cast<float*>(trace + 0x14);
    first.m[2][3] = *reinterpret_cast<float*>(trace + 0x18);
    Matrix_141012CF0(self, player, &second);
    byte result = Test_140FDC450(player, &self->Field<byte>(0x17e0), &first, entity, trace + 0x2c, out, &second,
        out + 0x40, out + 0x48, out + 0x50, out + 0x60, out + 0x70, out + 0xa0, out + 0xa8, out + 0xb0, out + 0xbc);
    _mm_storeu_ps(reinterpret_cast<float*>(out + 0x10), _mm_load_ps(second.m[0]));
    memcpy(out + 0x20, second.m[1], 16);
    _mm_storeu_ps(reinterpret_cast<float*>(out + 0x30), _mm_load_ps(second.m[2]));
    return result != 0;
}
}
} // namespace src_m3

// --- Merged from zqsw_directdamage.cpp ---
namespace src_m4 {
// Apply radial damage from a server damage definition.
namespace DirectDamage
{
struct Vector { float x, y, z; };
struct Damage
{
    float force, scale;
    float extra, other;
    Vector origin;
    byte gap[0x48 - 0x1c];
    float fraction;
    byte gap2[0x5c - 0x4c];
    int flags, definition;
    byte gap3[4];
    float value;
    byte tail[0x80 - 0x6c];
};
extern "C" int flags_14D4E6F6C;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void InitDamage_140C37940(Damage*, void*, void*, float, int);
extern "C" void Radius_140CDCCB0(Damage*, const Vector&, float, float, void*, void*, int, int, s64);
// The callee does not read argument eight. Retain the slot for the realm mask.
static DECOMP_NOINLINE void Apply(Damage* info, const Vector& origin, float radius, float falloff, void* ignore, void* exclude, int mask, int, s64 realms)
{
    Radius_140CDCCB0(info, origin, radius, falloff, ignore, exclude, mask, 0, realms);
}
}
using namespace DirectDamage;


extern "C" char nearWarning_141511A10[];
extern "C" char farWarning_141511A40[];
extern "C" char rangeWarning_141511A68[];
// @decomp va=0x140d49f00 symbol=DirectDamage_140D49F00 status=cleaned name=RadiusDamage_Direct subsys=server_and_world
extern "C" DECOMP_NOINLINE void DirectDamage_140D49F00(const Vector& origin, void* attacker, void* inflictor, float amount, float minimum, float falloff, float radius, int flags, float value, float force, int damageFlags, int id)
{
    if (0.f > falloff)
    {
        Warning_1408DDB70(nearWarning_141511A10);
        return;
    }
    if (0.f >= radius)
    {
        Warning_1408DDB70(farWarning_141511A40);
        return;
    }
    if (falloff > radius)
    {
        Warning_1408DDB70(rangeWarning_141511A68);
        return;
    }
    if (0.f >= amount)
        return;
    int type = 0x20;
    if (flags & 16)
        type |= 0x40;
    if (flags & 32)
        type |= 0x80;
    Damage info;
    InitDamage_140C37940(&info, inflictor, attacker, amount, type);

    info.definition = id;
    info.value = value;
    if (minimum >= 0.f && amount > 0.f)
        info.fraction = minimum / amount;
    info.flags = damageFlags | flags_14D4E6F6C;
    info.origin.x = origin.x;
    info.origin.y = origin.y;
    info.origin.z = origin.z;
    info.force = force;
    info.scale = 1.0f;
    info.extra = info.other = 0.f;
    int mask = !(flags & 2) ? 0x6404013 : 0x420b;
    Apply(&info, origin, radius, falloff, nullptr, (flags & 1) ? attacker : nullptr, mask, 0, -1);
}
extern "C" __declspec(dllexport) void ApplyDirectRadius(Damage* info, const Vector& origin, float radius, float falloff, void* ignore, void* exclude, int mask, s64 realms)
{
    Apply(info, origin, radius, falloff, ignore, exclude, mask, 0, realms);
}
} // namespace src_m4

// --- Merged from zqsw_nameddamage.cpp ---
namespace src_m5 {
// Apply radial damage from a server damage definition.
namespace DamageRadius
{
struct Vector { float x, y, z; };
struct Definition
{
    byte pad[0xf8];
    float amount, minimum, falloff, radius, force;
    int flags, damageFlags;
    byte tail[12];
};
extern "C" Definition* Lookup_140C38C30(int);
struct Damage
{
    float force, scale;
    float extra, other;
    Vector origin;
    byte gap[0x48 - 0x1c];
    float fraction;
    byte gap2[0x5c - 0x4c];
    int flags, definition;
    byte gap3[4];
    float value;
    byte tail[0x80 - 0x6c];
};
extern "C" int flags_14D4E6F6C;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void InitDamage_140C37940(Damage*, void*, void*, float, int);
extern "C" void Radius_140CDCCB0(Damage*, const Vector&, float, float, void*, void*, int, int, s64);
// The callee does not read argument eight. Retain the slot for the realm mask.
static DECOMP_NOINLINE void Apply(Damage* info, const Vector& origin, float radius, float falloff, void* ignore, void* exclude, int mask, int, s64 realms)
{
    Radius_140CDCCB0(info, origin, radius, falloff, ignore, exclude, mask, 0, realms);
}
}
using namespace DamageRadius;


extern "C" char nearWarning_141511A10[];
extern "C" char farWarning_141511A40[];
extern "C" char rangeWarning_141511A68[];
// @decomp va=0x140d4a0e0 symbol=DamageRadius_140D4A0E0 status=cleaned name=RadiusDamage_Named subsys=server_and_world
extern "C" DECOMP_NOINLINE void DamageRadius_140D4A0E0(int id, const Vector& origin, void* attacker, void* inflictor, float amount, float minimum, float falloff, float radius, float value)
{
    if (0.f > falloff)
    {
        Warning_1408DDB70(nearWarning_141511A10);
        return;
    }
    if (0.f >= radius)
    {
        Warning_1408DDB70(farWarning_141511A40);
        return;
    }
    if (falloff > radius)
    {
        Warning_1408DDB70(rangeWarning_141511A68);
        return;
    }
    Definition* def = Lookup_140C38C30(id);
    if (0.f >= amount)
        return;
    int type = 0x20;
    if (def->flags & 16)
        type |= 0x40;
    if (def->flags & 32)
        type |= 0x80;
    Damage info;
    InitDamage_140C37940(&info, inflictor, attacker, amount, type);

    int damageFlags = def->damageFlags;
    float force = def->force;
    int flags = def->flags;
    info.value = value;
    info.definition = id;
    if (minimum >= 0.f && amount > 0.f)
        info.fraction = minimum / amount;
    // Keep the definition flags in a register for the global mask merge.
    info.flags = _mm_cvtsi128_si32(_mm_cvtsi32_si128(damageFlags)) | flags_14D4E6F6C;
    info.origin.x = origin.x;
    info.origin.y = origin.y;
    info.origin.z = origin.z;
    info.force = force;
    info.scale = 1.0f;
    info.extra = info.other = 0.f;
    int mask = !(flags & 2) ? 0x6404013 : 0x420b;
    Apply(&info, origin, radius, falloff, nullptr, (flags & 1) ? attacker : nullptr, mask, 0, -1);
}
extern "C" __declspec(dllexport) void ApplyNamedRadius(Damage* info, const Vector& origin, float radius, float falloff, void* ignore, void* exclude, int mask, s64 realms)
{
    Apply(info, origin, radius, falloff, ignore, exclude, mask, 0, realms);
}
} // namespace src_m5
