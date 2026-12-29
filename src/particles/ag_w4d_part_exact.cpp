// Source Engine particle, collision, and viewmodel exact helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
};

struct EntHandleEntry
{
    void* entity;
    u32   serial;
    u32   pad_0c;
    u8    pad_10[0x20];
};
static_assert(sizeof(EntHandleEntry) == 0x30, "EntHandleEntry size");

struct BaseEnt
{
    u8  pad_00[0x58];
    s16 edictIdx58;
    u8  pad_5a[0xaca];
    s32 activeSlotB24;
    u8  pad_b28[0x08];
    u32 handlesB30[1];
};

struct GlobalVars
{
    u8    pad_00[0x10];
    float curtime;
    u8    pad_14[0x1c];
    float altTime30;
};

struct RefObj
{
    void*   vtable;
    u32     refCount;
    u8      pad_0c[0x34];
    RefObj* parent;
};

struct RefVtbl
{
    void* pad_00;
    void(__fastcall* Destroy)(RefObj* self);
};
} // namespace

extern "C" {
extern EntHandleEntry g_EntList_14241f1a8[];
extern GlobalVars*    g_pGlobals_14d4ec368;
extern u8             g_UseAltTime_169582eec;

void __fastcall CCollisionProperty__SetCollisionBounds(void* prop, const Vec3& mins, const Vec3& maxs);
void __fastcall sub_140b72690(void* prop, s32 solidType);
}

static FORCEINLINE BaseEnt* ResolveEntHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntHandleEntry* e = &g_EntList_14241f1a8[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return static_cast<BaseEnt*>(e->entity);
}

static FORCEINLINE s32 ClampControlPoint(s32 point)
{
    if (point <= 63)
    {
        if (point < 0)
        {
            _ReadWriteBarrier();
            return 0;
        }
        return point;
    }
    return 63;
}

static FORCEINLINE float ClampFloatExact(float x, float lo, float hi)
{
    float a = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(x), _mm_set_ss(lo)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(hi)));
}

// @decomp va=0x140b6ccd0 symbol=sub_140b6ccd0 status=cleaned name=sub_140b6ccd0 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140b6ccd0(BaseEnt* self)
{
    BaseEnt* ent = ResolveEntHandle(self->handlesB30[self->activeSlotB24]);
    return ent ? (ent->edictIdx58 != -1 ? static_cast<s32>(ent->edictIdx58) : 0) : 0;
}

// @decomp va=0x140b4d220 symbol=sub_140b4d220 status=cleaned name=sub_140b4d220 subsys=particles
extern "C" DECOMP_NOINLINE float sub_140b4d220(u8* self)
{
    if (g_UseAltTime_169582eec)
        return g_pGlobals_14d4ec368->altTime30;
    float dt = g_pGlobals_14d4ec368->curtime - *reinterpret_cast<float*>(self + 0x80);
    return ClampFloatExact(dt, 0.0f, 0.2f);
}

// @decomp va=0x140acbee0 symbol=C_OP_AttractToControlPoint_vfunc_1 status=cleaned name=C_OP_AttractToControlPoint::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_AttractToControlPoint_vfunc_1(u8* self)
{
    *reinterpret_cast<float*>(self + 0x74) = ClampFloatExact(*reinterpret_cast<float*>(self + 0x74), 0.0f, 4.0f);
}

// @decomp va=0x140ad57e0 symbol=shared_vfunc_ad57e0 status=cleaned name=shared_vfunc_ad57e0 subsys=particles
extern "C" DECOMP_NOINLINE void shared_vfunc_ad57e0(u8* self)
{
    *reinterpret_cast<s32*>(self + 0x70) = ClampControlPoint(*reinterpret_cast<s32*>(self + 0x70));
}

// @decomp va=0x140b69990 symbol=CBaseViewModel_vfunc_23 status=cleaned name=CBaseViewModel::vfunc_23 subsys=particles
extern "C" DECOMP_NOINLINE void CBaseViewModel_vfunc_23(u8* self)
{
    CCollisionProperty__SetCollisionBounds(self + 0x328, Vec3{ -8.0f, -4.0f, -2.0f }, Vec3{ 8.0f, 4.0f, 2.0f });
    sub_140b72690(self + 0x328, 0);
}

// @decomp va=0x140b2d760 symbol=sub_140b2d760 status=cleaned name=sub_140b2d760 subsys=particles
extern "C" DECOMP_NOINLINE bool sub_140b2d760(RefObj* self, RefObj* parent)
{
    RefObj* p = parent;
    if (parent == self)
        return false;
    while (p)
    {
        p = p->parent;
        if (p == self)
            return false;
    }
    if (parent)
        ++parent->refCount;
    if (self->parent)
    {
        if (--self->parent->refCount == 0)
            (*reinterpret_cast<RefVtbl**>(self->parent))->Destroy(self->parent);
        self->parent = nullptr;
    }
    self->parent = parent;
    return true;
}
