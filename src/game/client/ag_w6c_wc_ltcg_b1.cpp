// @decomp-ltcg
// Source Engine: Client weapon attachment/origin lookup (LTCG).
#include "tier0/platform.h"

struct Vec3_w6c { f32 x, y, z; };

struct StudioHdr_9f5
{
    u8 pad00[0x2b0];
    const char* names[14]; // +0x2b0
    u32 count;             // +0x320
};

struct WeaponData_9f5
{
    u8 pad00[0x16b8];
    StudioHdr_9f5* hdr; // +0x16b8
};

struct EntityModel_9f5
{
    u8 pad00[0x178c];
    s32 numAttachments;   // +0x178c
    s32 attachments[1];   // +0x1790
};

struct Ent_9f5
{
    void** vtbl;
    u8 pad08[0x1a2c];
    s32 modelIdx; // +0x1a34
};

extern "C" {
    extern u8* g_ModelTable_9f5; // 0x1409f5e43 + 0x24d16776
    void FallbackAngles_Sink(Ent_9f5* ent, Vec3_w6c* out, Vec3_w6c* tmp);
}

static DECOMP_NOINLINE void Ent_GetFallbackAngles_9f5c30(Ent_9f5* ent, s32 /*unused*/, Vec3_w6c* out, Vec3_w6c* tmp)
{
    FallbackAngles_Sink(ent, out, tmp);
}

// @decomp va=0x1409f5d90 symbol=Ent_GetSlotOrigin_9f5d90 status=cleaned name=sub_1409f5d90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3_w6c* Ent_GetSlotOrigin_9f5d90(Vec3_w6c* out, Ent_9f5* ent, WeaponData_9f5* wepData, u64 slotIdx)
{
    Vec3_w6c tmpPos;
    if (((bool (*)(Ent_9f5*))ent->vtbl[0x4c0 / 8])(ent))
    {
        StudioHdr_9f5* hdr = wepData->hdr;
        if (hdr->count > 0)
        {
            u8* model = ((u8* (*)(Ent_9f5*))ent->vtbl[0x110 / 8])(ent);
            u8* sub = model + 0x10;
            s32 idx = ((s32 (*)(u8*, const char*))(*(void***)sub)[0xd0 / 8])(sub, hdr->names[slotIdx]);
            if (((bool (*)(u8*, s32, Vec3_w6c*))(*(void***)model)[0x298 / 8])(model, idx, &tmpPos))
            {
                *out = tmpPos;
                return out;
            }
        }
    }
    if (((bool (*)(Ent_9f5*))ent->vtbl[0x598 / 8])(ent))
    {
        EntityModel_9f5* em = (EntityModel_9f5*)(g_ModelTable_9f5 + (s64)ent->modelIdx * 0x1ac8);
        if (em->numAttachments > 0)
        {
            s32 idx = em->attachments[slotIdx % (u64)(s64)em->numAttachments];
            if (((bool (*)(Ent_9f5*, s32, Vec3_w6c*))ent->vtbl[0x298 / 8])(ent, idx, &tmpPos))
            {
                *out = tmpPos;
                return out;
            }
        }
    }
    Vec3_w6c outPos, outAng;
    Ent_GetFallbackAngles_9f5c30(ent, 0, &outPos, &outAng);
    *out = outPos;
    return out;
}

extern "C" __declspec(dllexport) Vec3_w6c* __keep_Ent_GetSlotOrigin_9f5d90(Vec3_w6c* out, Ent_9f5* ent, WeaponData_9f5* wepData, u64 slotIdx)
{
    return Ent_GetSlotOrigin_9f5d90(out, ent, wepData, slotIdx);
}
extern "C" __declspec(dllexport) void __keep_Ent_GetFallbackAngles_9f5c30(Ent_9f5* ent, s32 unused, Vec3_w6c* out, Vec3_w6c* tmp)
{
    Ent_GetFallbackAngles_9f5c30(ent, unused, out, tmp);
}
