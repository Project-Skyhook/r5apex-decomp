// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad2[0x30 - 0x14];
    float interval;
};
struct Setting { byte pad[0x68]; float value; };
struct Entity
{
    byte pad[16];
    struct Renderable
    {
        struct Methods
        {
            void* pad[16];
            bool (*SetupBones)(Renderable*, void*, int, int, float);
        }* methods;
    } renderable;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" Setting* g_Setting_1422DECD8;
extern "C" float g_MaxTime_165710408;
extern "C" float g_BaseTime_165710400;
extern "C" void Sample_1405F6D50(Entity*, void*, float);
}

// @decomp va=0x1405dd960 symbol=SampleBoneTransforms_1405DD960 status=cleaned name=SampleBoneTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE void SampleBoneTransforms_1405DD960(Entity* self, void* current, void* next, void* result, float delta)
{
    Sample_1405F6D50(self, next, delta + g_Globals_14171F448->time);
    Sample_1405F6D50(self, current, g_Globals_14171F448->time);
    float limit = g_MaxTime_165710408;
    float adjustment = g_Setting_1422DECD8->value * g_Globals_14171F448->interval + g_BaseTime_165710400;
    float now = g_Globals_14171F448->time;
    float time = now;
    if (adjustment > limit)
        time = now + limit - adjustment;
    if (time == now)
        self->renderable.methods->SetupBones(&self->renderable, result, 256, 0xffff00, 0.0f);
    else
        Sample_1405F6D50(self, result, time);
}
