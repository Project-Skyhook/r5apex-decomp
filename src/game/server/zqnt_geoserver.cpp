// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "tier0/platform.h"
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
