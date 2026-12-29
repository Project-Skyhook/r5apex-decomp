// Exact Vec3-by-value client entity member functions (wave 6H).
#include "tier0/platform.h"

struct Vec3_v3 { f32 x, y, z; };

struct EntObj_87a_v3
{
    u8 pad00[0xA28];
    Vec3_v3 vecs[8];
    DECOMP_NOINLINE Vec3_v3 GetVec(s32 idx);
};

struct EntObj_67b_v3
{
    DECOMP_NOINLINE Vec3_v3 GetPos();
};

struct EntObj_63f_v3
{
    DECOMP_NOINLINE Vec3_v3 GetAimPos();
};

namespace
{
extern "C" {
    extern Vec3_v3 g_vecZero_87a_v3;
    void sub_1408ddb70(const char* fmt, s32 idx, s32 max);

    Vec3_v3* sub_14067b060(void* self);
    extern Vec3_v3 g_vecZero_67b_v3;
}

template <class T> static __forceinline T& F_v3(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<u8*>(p) + off); }
} // namespace

// @decomp va=0x14087a610 size=105 status=cleaned symbol=?GetVec@EntObj_87a_v3@@QEAA?AUVec3_v3@@H@Z
DECOMP_NOINLINE Vec3_v3 EntObj_87a_v3::GetVec(s32 idx)
{
    if (static_cast<u32>(idx) <= 7u)
        return vecs[idx];
    sub_1408ddb70("Given index %d is not in range [0,%d).\n", idx, 8);
    return g_vecZero_87a_v3;
}

// @decomp va=0x14067b360 size=73 status=cleaned symbol=?GetPos@EntObj_67b_v3@@QEAA?AUVec3_v3@@XZ
DECOMP_NOINLINE Vec3_v3 EntObj_67b_v3::GetPos()
{
    Vec3_v3* p = sub_14067b060(this);
    if (!p)
        return g_vecZero_67b_v3;
    return *reinterpret_cast<Vec3_v3*>(reinterpret_cast<u8*>(p) + 0x10);
}

// @decomp va=0x14063fb80 size=98 status=cleaned symbol=?GetAimPos@EntObj_63f_v3@@QEAA?AUVec3_v3@@XZ
DECOMP_NOINLINE Vec3_v3 EntObj_63f_v3::GetAimPos()
{
    u8* self = reinterpret_cast<u8*>(this);
    s32 att = F_v3<s32>(self, 0x1A4C);
    if (att >= 0)
    {
        Vec3_v3 dummy, out;
        using Fn = void (*)(void*, s32, Vec3_v3*, Vec3_v3*);
        u8* sub = self + 0x10;
        reinterpret_cast<Fn>((*reinterpret_cast<void***>(sub))[0xD8 / 8])(sub, att, &dummy, &out);
        return out;
    }
    using Fn = const Vec3_v3* (*)(void*);
    return *reinterpret_cast<Fn>((*reinterpret_cast<void***>(self))[0x48 / 8])(self);
}
