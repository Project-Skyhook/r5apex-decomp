// HUD entities: updates a point push state from globals.
#include "tier0/platform.h"
namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
};
struct PointPush
{
    struct Methods
    {
        void* reserved[116];
        void (*SetNextThink)(PointPush*, float);
    }* methods;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" void BaseUpdate_14061DE50(byte*, int);
}

// @decomp va=0x140951c90 symbol=PointPush_Update_140951C90 status=cleaned name=PointPush_Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PointPush_Update_140951C90(byte* networkable, int type)
{
    BaseUpdate_14061DE50(networkable, type);
    if (type == 1)
    {
        auto entity = reinterpret_cast<PointPush*>(networkable - 0x18);
        entity->methods->SetNextThink(entity, g_Globals_14171F448->time + 0.05f);
    }
}
