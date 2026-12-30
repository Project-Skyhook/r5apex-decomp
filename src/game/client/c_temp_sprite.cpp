// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientTempEnts
{
struct Vector { float x, y, z; };
struct Globals { byte pad[0x10]; float time; byte gap[0x1C]; float frameTime; };
struct Models
{
    struct Methods
    {
        void* pad;
        void* (*GetModel)(Models*, int);
        void* reserved[9];
        int (*FrameCount)(Models*, void*);
        int (*Type)(Models*, void*);
    }* methods;
};
struct TempEnt
{
    byte data[0x1320];
    u32 flags;
    float dieTime, frame;
    byte pad[0x44];
    float scale;
    int reserved;
    float rate;
    int mode;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" Models* g_Models_14D413E20;
extern "C" TempEnt* Create_1406D6020(void*, const Vector*, int);
extern "C" void SetOrigin_14061F270(TempEnt*, const Vector*);

// @decomp va=0x1406d5e20 symbol=CreateTempSprite_1406D5E20 status=cleaned name=CreateTempSprite subsys=client_entities
extern "C" DECOMP_NOINLINE TempEnt* CreateTempSprite_1406D5E20(void* self, const Vector* pos, int index, float fps)
{
    if (g_Globals_14171F448->frameTime == 0.0f)
        return nullptr;
    void* model = g_Models_14D413E20->methods->GetModel(g_Models_14D413E20, index);
    if (!index || !model || g_Models_14D413E20->methods->Type(g_Models_14D413E20, model) != 2)
        return nullptr;
    int frames = g_Models_14D413E20->methods->FrameCount(g_Models_14D413E20, model);
    TempEnt* entity;
    if (index <= 0 || !(entity = Create_1406D6020(self, pos, index)))
        return nullptr;

    entity->flags |= 0x100;
    entity->scale = 1.0f;
    entity->frame = float(frames - 1);
    if (fps == 0.0f)
        fps = 10.0f;
    entity->rate = fps;
    entity->dieTime = g_Globals_14171F448->time + float(frames) / fps;
    entity->mode = 0;
    SetOrigin_14061F270(entity, pos);
    return entity;
}
}
