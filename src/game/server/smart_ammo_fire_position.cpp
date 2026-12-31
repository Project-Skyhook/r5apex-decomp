// @decomp-ltcg
// @decomp-flags /fp:precise /d2SSAOptimizerCFG-
#include "vscript/script_instance.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
#include <cstring>

using namespace ScriptBinding;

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
    u8 pad[0x230 - 8];
    u32 flags;
    u8 reserved[0x45c - 0x234];
    Vec3 angles;
    u8 gap[0x5b40 - 0x468];
    int typeIndex;
};
struct Animating
{
    u8 pad[0xf2c];
    int numBones;
};
struct TypeData
{
    u8 pad[0x10dc];
    int type;
    u8 gap[0x1e10 - 0x10e0];
};
extern "C" TypeData* g_ServerTable_165E4B850;
extern "C" void* CBaseEntity_EnsureObjFD8_140B38A40(Animating*);
extern "C" void Entity_UpdateAttachments_ag(Animating*);
extern "C" bool Entity_GetTransformedVec_140CC7ED0(Animating*, int, Vec3*, Vec3*);
extern "C" void CalcAbsolutePosition_140D00790(Target*);
}

// @decomp va=0x140fb8790 linkage=internal size=325 symbol=Server_GetTargetPos_140FB8790 status=cleaned name=Server_GetTargetPos subsys=weapons_and_combat
static DECOMP_NOINLINE void Server_GetTargetPos_140FB8790(Target* self, void* unused, Vec3* outPos, Vec3* outCenter)
{
    outCenter = PointerOps::ThroughCarry(outCenter);

    Animating* hdr = reinterpret_cast<Animating*(*)(void*)>(self->vtbl[0x188 / 8])(self);
    if (hdr && CBaseEntity_EnsureObjFD8_140B38A40(hdr))
    {
        Entity_UpdateAttachments_ag(hdr);
        if (hdr->numBones > 0 && Entity_GetTransformedVec_140CC7ED0(hdr, hdr->numBones, outPos, outCenter))
            return;
    }
    bool tall;
    if (!reinterpret_cast<bool(*)(void*)>(self->vtbl[0x230 / 8])(self))
        tall = false;
    else
    {
        const int32_t t = g_ServerTable_165E4B850[self->typeIndex].type;
        tall = (static_cast<uint32_t>(t) - 9u <= 1u);
    }
    Vec3 tmp;
    auto getPosition = reinterpret_cast<const Vec3*(*)(void*, Vec3*)>(self->vtbl[0x548 / 8]);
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
    if (byte(self->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(self);
    outCenter->Assign(self->angles);
}

namespace
{
extern "C" SQTypeTag g_TargetType_1423A29D0;
extern "C" Vec3 g_Zero_167215060;
extern "C" void DevWarning_8ddb70(const char*, ...);
static FORCEINLINE void Push(VM* vm, const Vec3& point)
{
    struct VectorValue { u32 tag; float x, y, z; };
    VectorValue value = { 0x40000, point.x, point.y, point.z };
    Value slot;
    static_assert(sizeof(slot) == sizeof(value), "Vector slot size");
    std::memcpy(&slot, &value, sizeof(slot));
    PushValue(vm, slot);
}
}

// @decomp va=0x141025930 size=281 symbol=SQ_SmartAmmoGetFirePosition_141025930 status=cleaned name=SmartAmmo_GetFirePosition subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_SmartAmmoGetFirePosition_141025930(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    // Keep the type tag as an explicit argument across the instance lookup.
    Target* target = static_cast<Target*>(CastType(vm, &arg, PointerOps::ThroughCarry(&g_TargetType_1423A29D0)));
    Vec3 position;
    if (!target)
    {
        DevWarning_8ddb70("SmartAmmo_GetFirePosition: No target given");
        position = g_Zero_167215060;
    }
    else
    {
        Vec3 temp;
        Server_GetTargetPos_140FB8790(target, receiver, &temp, &position);
        position = temp;
    }

    Push(vm, position);
    return Finish(vm, 1);
}
