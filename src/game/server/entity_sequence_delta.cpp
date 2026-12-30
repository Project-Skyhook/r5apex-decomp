// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include "mathlib/rotate_z.h"

namespace
{
struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;             // +0x08
    u8 pad0c[0x4c];
    s16 m_edict;            // +0x58
    u8 pad5a[0x1d6];
    u32 m_fFlags;           // +0x230
    u8 pad234[0x21c];
    Vector m_vecAbsOrigin;  // +0x450
    float m_flYaw;          // +0x45c
    float m_flPitch;        // +0x460
};
struct StudioHdr
{
    u8 pad00[0x08];
    u8* pBase;              // +0x08
    u8* pExtra;             // +0x10
};

extern "C" void UpdateAbsOrigin_140D00790(CBaseEntity*);
extern "C" StudioHdr* CBaseEntity_EnsureObjFD8_140B38A40(CBaseEntity*);
extern "C" void GetSequenceMovement_140CC7F40(CBaseEntity*, Vector*, s32, float, float);
extern "C" void DevWarning_8ddb70(const char*, ...);
static DECOMP_NOINLINE void VectorRotate_14042D5B0(const Vector* input, float angle, Vector* output)
{
    Vector copy = *input;
    RotationMath::RotateDistinct(&copy, angle, output);
}
}

// @decomp va=0x140cc8000 size=320 symbol=Entity_GetSeqDeltaWorld_140CC8000 status=cleaned name=sub_140cc8000 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* Entity_GetSeqDeltaWorld_140CC8000(CBaseEntity* self, Vector* out, s32 seq, float a4, float a5)
{
    StudioHdr* hdr = CBaseEntity_EnsureObjFD8_140B38A40(self);
    bool valid = false;
    if (hdr && seq >= 0)
    {
        if (!hdr->pExtra)
            valid = seq < *reinterpret_cast<s32*>(hdr->pBase + 0xc0);
        else if (seq < *reinterpret_cast<s32*>(hdr->pExtra + 0x20))
            valid = *reinterpret_cast<void**>(*reinterpret_cast<u8**>(hdr->pExtra + 8) + static_cast<s64>(seq) * 24 + 8) != nullptr;
    }
    if (!valid)
    {
        DevWarning_8ddb70("Invalid sequence index %i", seq);
        return out;
    }
    Vector delta;
    GetSequenceMovement_140CC7F40(self, &delta, seq, a4, a5);
    if (u8(self->m_fFlags >> 11) & 1)
        UpdateAbsOrigin_140D00790(self);
    VectorRotate_14042D5B0(&delta, self->m_flPitch, &delta);
    if (u8(self->m_fFlags >> 11) & 1)
        UpdateAbsOrigin_140D00790(self);
    delta.x += self->m_vecAbsOrigin.x;
    delta.y += self->m_vecAbsOrigin.y;
    delta.z += self->m_vecAbsOrigin.z;
    *out = delta;
    return out;
}
