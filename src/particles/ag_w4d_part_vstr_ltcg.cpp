// @decomp-ltcg
// Source Engine particle and entity V_stricmp callers (LTCG callee preservation).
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

struct DirtyFlagTable
{
    u8  pad_00[0x40];
    s16 flags[1];
};

struct GlobalVars
{
    u8  pad_00[0x78];
    u8* world78;
};

struct BaseEnt
{
    u8          pad_00[0x58];
    s16         edictIdx58;
    u8          pad_5a[0x1e];
    const char* className78;
    u8          pad_80[0xa98];
    u8          colorB18[3];
};

struct StudioHdrWrap
{
    void* pad_00;
    u8*   hdr;
};
} // namespace

static volatile u64 g_vstrPartSink;

extern "C" void __fastcall sub_1411bd6d0(void* dst, const void* src, size_t n);

// Match V_stricmp volatile register footprint (preserves r11 under LTCG).
static DECOMP_NOINLINE s32 sub_140466d30(const char* a, const char* b)
{
    const u8* p1 = reinterpret_cast<const u8*>(a);
    const u8* p2 = reinterpret_cast<const u8*>(b);
    for (;;)
    {
        s32 c1 = *p1;
        s32 c2 = *p2;
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
        }
        else
        {
            if (c2 == 0)
                return c1 - c2;
            s32 l1 = (static_cast<u32>(c1 - 'A') <= 25u) ? (c1 + 32) : c1;
            s32 l2 = (static_cast<u32>(c2 - 'A') <= 25u) ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
        ++p1;
        ++p2;
    }
}

// Match color-string parser dead second param and clobbered volatile registers.
static DECOMP_NOINLINE void sub_14047d7f0(u8* outColor, s32 /*unused*/, const char* str)
{
    char buf[0x80];
    sub_1411bd6d0(buf, str, 0x80);
    g_vstrPartSink += static_cast<u64>(buf[0]) + reinterpret_cast<u64>(outColor);
}

extern "C" {
extern GlobalVars* g_pGlobals_14d4ec368;
extern const char* g_Names_1414d9e00[13];
extern const char  g_EmptyStr_141324120[];

void __fastcall sub_140d02300(BaseEnt* ent, const Vec3* angles);
void __fastcall sub_1408ddb70(const char* msg);
bool __fastcall shared_vfunc_b5b2e0(BaseEnt* self, const char* key, const char* val);
}

extern "C" __declspec(dllexport) void __keep_ag_w4d_part_vstr_ltcg(const char* a, const char* b, u8* c, s32 n)
{
    g_vstrPartSink += static_cast<u64>(sub_140466d30(a, b));
    sub_14047d7f0(c, n, a);
}

static FORCEINLINE void MarkDirty(BaseEnt* ent)
{
    s16 idx = ent->edictIdx58;
    if (idx != -1)
        _InterlockedOr16(&reinterpret_cast<DirtyFlagTable*>(g_pGlobals_14d4ec368->world78)->flags[idx], 0x200);
}

// @decomp va=0x140bc1340 symbol=sub_140bc1340 status=cleaned name=sub_140bc1340 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140bc1340(const char* name)
{
    if (name[0] == 0)
        return -1;
    for (s32 i = 0; i < 13; ++i)
    {
        if (sub_140466d30(g_Names_1414d9e00[i], name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x140b41b10 symbol=sub_140b41b10 status=cleaned name=sub_140b41b10 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140b41b10(StudioHdrWrap* wrap, const char* name)
{
    u8* hdr = wrap->hdr;
    s32 count = *reinterpret_cast<s32*>(hdr + 0xec);
    for (s32 i = 0; i < count; ++i)
    {
        u8* entry = hdr + *reinterpret_cast<s32*>(hdr + 0xf0) + i * 0x10;
        if (sub_140466d30(name, reinterpret_cast<const char*>(entry + *reinterpret_cast<s32*>(entry))) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x140b41eb0 symbol=sub_140b41eb0 status=cleaned name=sub_140b41eb0 subsys=particles
extern "C" DECOMP_NOINLINE s32 sub_140b41eb0(StudioHdrWrap* wrap, const char* name)
{
    if (!wrap)
        return -1;
    u8* hdr = wrap->hdr;
    s32 count = *reinterpret_cast<s32*>(hdr + 0xb0);
    for (s32 i = 0; i < count; ++i)
    {
        u8* entry = hdr + *reinterpret_cast<s32*>(hdr + 0xb4) + i * 0x0c;
        if (entry && sub_140466d30(reinterpret_cast<const char*>(entry + *reinterpret_cast<s32*>(entry)), name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x140b82b40 symbol=sub_140b82b40 status=cleaned name=sub_140b82b40 subsys=particles
extern "C" DECOMP_NOINLINE void sub_140b82b40(BaseEnt* ent, s32 cp, const Vec3* angles)
{
    if (!ent || sub_140466d30(ent->className78 ? ent->className78 : g_EmptyStr_141324120, "info_particle_system") != 0)
    {
        sub_1408ddb70("Entity is not a particle system");
        return;
    }
    if (cp == 0)
    {
        Vec3 a;
        a.x = angles->x;
        a.y = angles->y;
        a.z = angles->z;
        sub_140d02300(ent, &a);
        return;
    }
    sub_1408ddb70("Can only set angles for control point 0 for server effects (networking optimization)");
}

// @decomp va=0x140b6fb50 symbol=CBeam_vfunc_27 status=cleaned name=CBeam::vfunc_27 subsys=particles
extern "C" DECOMP_NOINLINE bool CBeam_vfunc_27(BaseEnt* self, const char* key, const char* val)
{
    if (sub_140466d30(key, "rendercolorFriendly") == 0)
    {
        u8 col[16];
        sub_14047d7f0(col, 4, val);
        if (self->colorB18[0] != col[0])
        {
            MarkDirty(self);
            self->colorB18[0] = col[0];
        }
        if (self->colorB18[1] != col[4])
        {
            MarkDirty(self);
            self->colorB18[1] = col[4];
        }
        if (self->colorB18[2] != col[8])
        {
            MarkDirty(self);
            self->colorB18[2] = col[8];
        }
        return true;
    }
    return shared_vfunc_b5b2e0(self, key, val);
}
