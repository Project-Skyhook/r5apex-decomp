// Server AI overlay activity selection helper.
#include <intrin.h>
namespace AIOverlayActivity
{
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Header { void* data; void* studio; };
struct NPC
{
    char pad[0xde];
    short modelIndex;
    char pad2[0xfd8 - 0xe0];
    Header* header;
    int sequence;
    char pad3[0x11f0 - 0xfe4];
    int count;
    char pad4[0x13b5 - 0x11f4];
    bool active[16];
};
extern ModelInfo* models_14D4EC360;
extern void LockStudioHdr_140B4F170(NPC*);
extern int Select_140E96A60(NPC*, int, void*);
extern void AddLayer_140CCE370(NPC*, int, int, bool, int);
extern float Duration_140CC5940(NPC*, Header*, int);
extern void SetFade_140B43DC0(NPC*, int, float);
extern int FindLayer_140CCEBD0(NPC*, int);
extern void RemoveLayer_140CCED40(NPC*, int, float, float);
}
using namespace AIOverlayActivity;


// @decomp va=0x140e9c9d0 symbol=AI_OverlayActivity_140E9C9D0 status=cleaned name=AI_OverlayActivity subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_OverlayActivity_140E9C9D0(NPC* self, void* context, int activity, float fade, float, bool loop)
{
    int sequence = Select_140E96A60(self, activity, context);
    if (sequence != -1)
    {
        int existing = FindLayer_140CCEBD0(self, activity);
        if (existing != -1)
            RemoveLayer_140CCED40(self, existing, 0.2f, 0.0f);
        AddLayer_140CCE370(self, activity, sequence, loop, 10);
    }
    int layer = FindLayer_140CCEBD0(self, activity);
    float fraction = 0.2f;
    if (sequence != -1)
    {
        if (!self->header && models_14D4EC360->GetModel(self->modelIndex))
            LockStudioHdr_140B4F170(self);
        Header* header = self->header;
        if (!header || !header->studio)
            header = nullptr;
        float duration = Duration_140CC5940(self, header, sequence);
        if (duration > 0)
        {
            float value = fade / duration;
            fraction = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(value), _mm_setzero_ps()), _mm_set_ss(1.0f)));
        }
    }
    if (layer >= 0 && layer < self->count && self->active[layer])
        SetFade_140B43DC0(self, layer, fraction);
}
