// @decomp-flags /fp:precise /d2SSAOptimizerCFG-
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>

namespace
{
struct Vec3
{
    union { struct { float x, y, z; }; float data[3]; };
    FORCEINLINE void Assign(const Vec3& src)
    {
        x = src.x;
        y = src.y;
        z = src.z;
    }
};
struct Target
{
    void** vtbl;
    u8 gap[0x1a34 - 8];
    int typeIndex;
};
struct Animating
{
    u8 pad[0x10];
    void** renderVtbl;
    u8 pad1[0x10e0 - 0x18];
    void* studio;
    u8 pad2[0x10f8 - 0x10e8];
    int numBones;
};
struct TypeData
{
    u8 pad[0xf8c];
    int type;
    u8 gap[0x1ac8 - 0xf90];
};
extern "C" TypeData* g_ClientTable_16570C5C0;
extern "C" void Entity_UpdateAttachments_1407CA870(Animating*);
extern "C" void Entity_EnsureBoneSetup_1407C89F0(Animating*);
}

// @decomp va=0x1409f5c30 symbol=Client_GetTargetPos_1409F5C30 status=cleaned name=Client_GetTargetPos subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Client_GetTargetPos_1409F5C30(Target* self, void* unused, Vec3* outPos, Vec3* outCenter)
{
    outCenter = PointerOps::ThroughCarry(outCenter);

    Animating* hdr = PointerOps::ThroughCarry(reinterpret_cast<Animating*(*)(void*)>(self->vtbl[0x110 / 8])(self));
    if (hdr)
    {
        if (!hdr->studio && reinterpret_cast<void*(*)(void*)>(hdr->renderVtbl[0x58 / 8])(&hdr->renderVtbl))
            Entity_UpdateAttachments_1407CA870(hdr);
        if (hdr->studio)
        {
            Entity_EnsureBoneSetup_1407C89F0(hdr);
            if (hdr->numBones > 0 &&
                reinterpret_cast<bool(*)(void*, int, Vec3*, Vec3*)>(hdr->renderVtbl[0xd8 / 8])(
                    &hdr->renderVtbl, hdr->numBones, outPos, outCenter))
                return;
        }
    }
    bool tall;
    if (!reinterpret_cast<bool(*)(void*)>(self->vtbl[0x598 / 8])(self))
        tall = false;
    else
    {
        const int32_t t = g_ClientTable_16570C5C0[self->typeIndex].type;
        tall = (static_cast<uint32_t>(t) - 9u <= 1u);
    }
    Vec3 tmp;
    auto getPosition = reinterpret_cast<const Vec3*(*)(void*, Vec3*)>(self->vtbl[0x278 / 8]);
    if (tall)
    {
        const Vec3* base = getPosition(self, &tmp);
        float x = base->x + 0.0f;
        float y = base->y + 0.0f;
        float z = (*PointerOps::ThroughCarry(&base->z)) + 100.0f;
        _ReadBarrier();
        outPos->x = x;
        outPos->y = y;
        outPos->z = z;
    }
    else
    {
        outPos->Assign(*getPosition(self, &tmp));
    }
    outCenter->Assign(*reinterpret_cast<const Vec3*(*)(void*)>(self->vtbl[0x48 / 8])(self));
}
