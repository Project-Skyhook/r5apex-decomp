#include "mathlib/vmatrix.h"
#include "tier0/pointer_bits.h"

extern "C" bool IsRotated_140b75320(void*);
extern "C" void UpdateAbsOrigin_140d00790(void*);
extern "C" matrix3x4_t* GetTransform_140b72d70(void*, matrix3x4_t*);

// @decomp va=0x140b380f0 symbol=CColProp_WorldToLocal_140B380F0 status=cleaned name=CCollisionProperty::WorldToCollisionSpace subsys=particles
extern "C" DECOMP_NOINLINE Vector* CColProp_WorldToLocal_140B380F0(u8* self, const Vector* in, Vector* out)
{
    if (!IsRotated_140b75320(self))
    {
        u8* ent = *reinterpret_cast<u8**>(self + 8);
        u32 flags = *reinterpret_cast<u32*>(ent + 0x230);
        if (static_cast<u8>(flags >> 11) & 1)
            UpdateAbsOrigin_140d00790(ent);
        out->x = in->x - *reinterpret_cast<f32*>(ent + 0x450);
        out->y = in->y - *reinterpret_cast<f32*>(ent + 0x454);
        out->z = in->z - *reinterpret_cast<f32*>(ent + 0x458);
    }
    else
    {
        matrix3x4_t mat;
        const auto* inRef = PointerOps::ThroughSimd(in);
        const matrix3x4_t* p = GetTransform_140b72d70(self, &mat);
        const float dx = in->x - p->m_flMatVal[0][3];
        const float dy = inRef->y - p->m_flMatVal[1][3];
        const float dz = in->z - p->m_flMatVal[2][3];
        out->x = dx * p->m_flMatVal[0][0] + dy * PointerOps::ThroughSimd(p)->m_flMatVal[1][0] + dz * p->m_flMatVal[2][0];
        out->y = dx * PointerOps::ThroughSimd(p)->m_flMatVal[0][1] + dy * p->m_flMatVal[1][1] + dz * p->m_flMatVal[2][1];
        out->z = dx * PointerOps::ThroughCarry(p)->m_flMatVal[0][2] + dy * p->m_flMatVal[1][2] + dz * p->m_flMatVal[2][2];
    }
    return out;
}
