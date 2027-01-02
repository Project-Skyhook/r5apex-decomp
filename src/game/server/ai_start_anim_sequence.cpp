#include "tier0/platform.h"
#include <xmmintrin.h>

namespace {
struct Vector { float x, y, z; };

struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        void* (*GetModel)(ModelInfo*, s32);
    }* methods;
};

struct StudioHeader
{
    void* reserved;
    void* data;
};

struct AnimEntity
{
    byte pad0000[0x68];
    const char* model;
    byte pad0070[0xde - 0x70];
    s16 modelIndex;
    byte pad00e0[0xd08 - 0xe0];
    byte poseParams[0xfd8 - 0xd08];
    StudioHeader* studioHeader;
    byte pad0fe0[0x6650 - 0xfe0];
    Vector origin;
    byte pad665c[0x666c - 0x665c];
    s32 sequence;
    byte pad6670[0x66a8 - 0x6670];
    bool active;
    byte pad66a9[0x6728 - 0x66a9];
    float distance;
};
static_assert(offsetof(AnimEntity, distance) == 0x6728, "AnimEntity layout");

extern "C" {
    extern const char g_EmptyStr_141324120;
    extern ModelInfo* g_pModelInfo_14D4EC360;
    void Warning_1408DDB70(const char* fmt, ...);
    void AnimReset_140CB12F0(void* self, void* arg);
    s32 LookupSequence_140B48740(void* self, const char* name);
    void LockStudioHdr_140B4F170(void* self);
    void CalcSeqOffset_1401D6F30(void* hdr, s32 seq, float zero, void* poseParams, Vector* out);
}
}

// @decomp va=0x140cb2130 symbol=AI_StartAnimSequence_140CB2130 status=cleaned name=sub_140cb2130 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AI_StartAnimSequence_140CB2130(AnimEntity* self, const Vector* origin, const char* seqName)
{
    self->sequence = -1;
    AnimReset_140CB12F0(self, nullptr);
    self->active = true;
    self->origin.x = origin->x;
    self->origin.y = origin->y;
    self->origin.z = origin->z;
    s32 seq = LookupSequence_140B48740(self, seqName);
    if (seq == -1 || seq == 0)
    {
        const char* model = self->model;
        if (!model)
            model = &g_EmptyStr_141324120;
        Warning_1408DDB70("Anim Sequence '%s' not found for model '%s' (LookupSequence returned %d)", seqName, model, seq);
        return;
    }
    if (!self->studioHeader)
    {
        s16 modelIdx = self->modelIndex;
        ModelInfo* info = g_pModelInfo_14D4EC360;
        if (info->methods->GetModel(info, modelIdx))
            LockStudioHdr_140B4F170(self);
    }
    StudioHeader* hdr = self->studioHeader;
    __m128 result;
    if (hdr && hdr->data)
    {
        Vector delta;
        CalcSeqOffset_1401D6F30(hdr, seq, 0.0f, self->poseParams, &delta);
        result = _mm_sqrt_ss(_mm_set_ss(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z));
    }
    else
    {
        result = _mm_setzero_ps();
    }
    _mm_store_ss(&self->distance, result);
}
