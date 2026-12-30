#include "mathlib/vector.h"

namespace
{
struct Globals { u8 reserved[16]; float time; };
extern "C" Globals* g_Globals_14171F448;
extern "C" u32 g_ScaleOffset_142386238;
extern "C" u8* GetViewEntity_14066CF20(u8*);
extern "C" void UpdatePosition_140679680(u8*, Vector*, float);
extern "C" void UpdateAngles_140679E50(u8*, Vector*, float);
extern "C" float BaseFov_140860F40();
extern "C" float Floor_141201848(float);
}

// @decomp va=0x140673cf0 symbol=ComputeClientView_140673CF0 status=cleaned name=ComputeClientView subsys=client_entities
extern "C" DECOMP_NOINLINE void ComputeClientView_140673CF0(u8* self, Vector* position, Vector* angles, float* fov)
{
    u8* entity = GetViewEntity_14066CF20(self);
    *reinterpret_cast<int*>(self + 0x2ff0) = 0;
    if (!entity)
        entity = self;
    using Query = const Vector* (*)(u8*, Vector*);
    Vector temp;
    const Vector* p = (*reinterpret_cast<Query**>(entity))[0x638 / 8](entity, &temp);
    position->x = p->x;
    position->y = p->y;
    position->z = p->z;
    const Vector* a = (*reinterpret_cast<Query**>(entity))[0x648 / 8](entity, &temp);
    angles->x = a->x;
    angles->y = a->y;
    angles->z = a->z;
    UpdatePosition_140679680(self, position, g_Globals_14171F448->time);
    UpdateAngles_140679E50(self, angles, g_Globals_14171F448->time);
    float base = BaseFov_140860F40();
    u32 offset = g_ScaleOffset_142386238;
    float rounded = float(int(Floor_141201848(base * *reinterpret_cast<float*>(*reinterpret_cast<u8**>(self + 0x2240) + offset) + 0.5f)));
    *fov = float(int(rounded));
}
