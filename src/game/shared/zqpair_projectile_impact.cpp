#include "tier0/platform.h"
namespace
{
struct Vector
{
    float x, y, z;
};
#pragma pack(push, 4)
struct alignas(8) Arg
{
    union {
        Vector vec;
        void* obj;
        int integer;
        bool flag;
    };
    short flags, kind;

    FORCEINLINE Arg(void* v) : flags(0), kind(35)
    {
        obj = v;
    }
    FORCEINLINE Arg(bool v) : flags(0), kind(6)
    {
        flag = v;
    }
    FORCEINLINE Arg(int v) : flags(0), kind(5)
    {
        integer = v;
    }
    FORCEINLINE Arg(const Vector& v) : flags(0), kind(3)
    {
        vec.x = v.x;
        vec.y = v.y;
        vec.z = v.z;
    }
};
#pragma pack(pop)
static_assert(sizeof(Arg) == 16, "Script argument size");
template <int Size> struct Entry
{
    byte* ptr;
    unsigned serial;
    byte pad[Size - 12];
};
template <class T> static FORCEINLINE T& Field(byte* base, int off)
{
    return *reinterpret_cast<T*>(base + off);
}
extern "C" Entry<32> g_Entities_141F33F58[];
extern "C" Entry<48> g_Entities_14241F1A8[];
extern "C" void *g_VM_14D4D9700, *g_VM_14D4EA680;
extern "C" bool IsSpecial_1409C8040(byte*, byte*, int, int, int);
extern "C" bool IsSpecial_140F924A0(byte*, byte*, int, int, int);
extern "C" void* Handle_1407D9330(byte*);
extern "C" void* Handle_140B5EB70(byte*);
extern "C" void Invoke_141055BF0(void*, void*, Arg*, int, void*, void*);
extern "C" byte* Cast_14119FA5C(byte*, int, void*, void*, int);
extern "C" byte g_Base_14288CBF8, g_Base_142895A58, g_Missile_14288ED40, g_Missile_14289EFA0;
extern "C" void MissileTrace_140A04D40(byte*, void*);
extern "C" void Finish_140FC8890(byte*, void*);
} // namespace

// @decomp va=0x1409e4950 symbol=OnImpact_1409E4950 status=matched name=ProjectileImpactClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void OnImpact_1409E4950(byte* self, const Vector* pos, const Vector* normal,
                                                   byte* hit, int part, void* trace)
{
    if (Field<void*>(self, 0x24a0))
    {
        const unsigned& h = Field<unsigned>(self, 0x43c);
        byte* owner;
        if (h != -1u)
        {
            auto& e = g_Entities_141F33F58[h & 65535];
            if (e.serial == h >> 16)
                owner = e.ptr;
            else
                owner = nullptr;
        }
        else
            owner = nullptr;
        int flags = Field<int>(Field<byte*>(self, 0x1330), 0x290);
        bool special = IsSpecial_1409C8040(owner, hit, part, 10, flags);
        Arg isSpecial = special;
        Arg hitPart = part;
        Arg hitEntity = hit ? Handle_1407D9330(hit) : nullptr;
        Arg hitNormal = *normal;
        Arg hitPosition = *pos;

        alignas(8)
            Arg args[] = {Handle_1407D9330(self), hitPosition, hitNormal, hitEntity, hitPart, isSpecial};
        Invoke_141055BF0(g_VM_14D4D9700, Field<void*>(self, 0x24a0), args, 6, nullptr, nullptr);
    }
    int n = Field<int>(self, 0x200c);
    if (n >= 0 && Field<int>(self, 0x24e4) >= n)
    {
        if (auto missile = Cast_14119FA5C(self, 0, &g_Base_14288CBF8, &g_Missile_14288ED40, 0))
            MissileTrace_140A04D40(missile, trace);
    }
}

// @decomp va=0x140fab2c0 symbol=OnImpact_140FAB2C0 status=matched name=ProjectileImpactServer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void OnImpact_140FAB2C0(byte* self, const Vector* pos, const Vector* normal,
                                                   byte* hit, int part, void* trace)
{
    if (Field<void*>(self, 0x2398))
    {
        const unsigned& h = Field<unsigned>(self, 0x3a0);
        byte* owner;
        if (h != -1u)
        {
            auto& e = g_Entities_14241F1A8[h & 65535];
            if (e.serial == h >> 16)
                owner = e.ptr;
            else
                owner = nullptr;
        }
        else
            owner = nullptr;
        int flags = Field<int>(Field<byte*>(self, 0x1228), 0x290);
        bool special = IsSpecial_140F924A0(owner, hit, part, 10, flags);
        Arg isSpecial = special;
        Arg hitPart = part;
        Arg hitEntity = hit ? Handle_140B5EB70(hit) : nullptr;
        Arg hitNormal = *normal;
        Arg hitPosition = *pos;

        alignas(8)
            Arg args[] = {Handle_140B5EB70(self), hitPosition, hitNormal, hitEntity, hitPart, isSpecial};
        Invoke_141055BF0(g_VM_14D4EA680, Field<void*>(self, 0x2398), args, 6, nullptr, nullptr);
    }
    int n = Field<int>(self, 0x1f04);
    if (n >= 0 && Field<int>(self, 0x23dc) >= n)
    {
        if (auto missile = Cast_14119FA5C(self, 0, &g_Base_142895A58, &g_Missile_14289EFA0, 0))
            Finish_140FC8890(missile, trace);
    }
}
