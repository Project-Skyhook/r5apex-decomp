// @decomp-flags /fp:precise
// @decomp-ltcg
// LTCG server entity converted abs/local angle setters.

#include "tier0/platform.h"

namespace AgW2BWorldLtcg
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct OriginEnt
{
    void** vftable;             // +0x00
    u8 pad08[0x630];
    u8 m_bUseAdvancedOrigin;    // +0x638
};

extern "C"
{
    void SetAbsAnglesSimple_140D018F0(OriginEnt* self, const Vector* ang);
    void SetLocalAnglesSimple_140D02300(OriginEnt* self, const Vector* ang);
}

static DECOMP_NOINLINE void ConvertVecA_Stub(const Vector* in, Vector* out)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static DECOMP_NOINLINE void ConvertVecB_Stub(const Vector* in, const void* extra, Vector* out)
{
    const Vector* b = static_cast<const Vector*>(extra);
    out->x = in->y * b->z - in->z * b->y;
    out->y = in->z * b->x - in->x * b->z;
    out->z = in->x * b->y - in->y * b->x;
}

typedef void (*FnSetOrigin)(void*, const Vector*, void*, void*, u8, u8, u8, u8);

// @decomp va=0x140d05cf0 size=95 symbol=SetAbsAnglesConvertA_140D05CF0 status=cleaned name=sub_140d05cf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAbsAnglesConvertA_140D05CF0(OriginEnt* self, const Vector* in)
{
    Vector ang;
    ConvertVecA_Stub(in, &ang);
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, nullptr, &ang, nullptr, 1, 0, 0, 1);
    else
        SetAbsAnglesSimple_140D018F0(self, &ang);
}

// @decomp va=0x140d05d50 size=95 symbol=SetLocalAnglesConvertA_140D05D50 status=cleaned name=sub_140d05d50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLocalAnglesConvertA_140D05D50(OriginEnt* self, const Vector* in)
{
    Vector ang;
    ConvertVecA_Stub(in, &ang);
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, nullptr, &ang, nullptr, 1, 1, 0, 1);
    else
        SetLocalAnglesSimple_140D02300(self, &ang);
}

// @decomp va=0x140d05db0 size=101 symbol=SetAbsAnglesConvertB_140D05DB0 status=cleaned name=sub_140d05db0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAbsAnglesConvertB_140D05DB0(OriginEnt* self, const Vector* in, const void* extra)
{
    Vector ang;
    ConvertVecB_Stub(in, extra, &ang);
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, nullptr, &ang, nullptr, 1, 0, 0, 1);
    else
        SetAbsAnglesSimple_140D018F0(self, &ang);
}

// @decomp va=0x140d05e20 size=101 symbol=SetLocalAnglesConvertB_140D05E20 status=cleaned name=sub_140d05e20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLocalAnglesConvertB_140D05E20(OriginEnt* self, const Vector* in, const void* extra)
{
    Vector ang;
    ConvertVecB_Stub(in, extra, &ang);
    if (self->m_bUseAdvancedOrigin != 0)
        reinterpret_cast<FnSetOrigin>(self->vftable[0x438 / 8])(self, nullptr, &ang, nullptr, 1, 1, 0, 1);
    else
        SetLocalAnglesSimple_140D02300(self, &ang);
}

extern "C" __declspec(dllexport) void _keep_ltcg_angles(OriginEnt* oe, const Vector* v, const void* x)
{
    SetAbsAnglesConvertA_140D05CF0(oe, v);
    SetLocalAnglesConvertA_140D05D50(oe, v);
    SetAbsAnglesConvertB_140D05DB0(oe, v, x);
    SetLocalAnglesConvertB_140D05E20(oe, v, x);
}

} // namespace AgW2BWorldLtcg
