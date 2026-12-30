#include "tier0/platform.h"

namespace
{
struct RopeRenderable
{
    byte pad[0xe8c];
    u32 value;
};
struct RopeSystem
{
    struct Methods
    {
        void* pad[2];
        bool (*Register)(RopeSystem*, void*);
    }* methods;
};

extern "C" RopeSystem g_RopeSystem_1422C98C8;
extern "C" bool IsReady_1406C5010(void*);
extern "C" void UpdateRope_1406C3F30(void*);
}

// @decomp va=0x1406c4640 symbol=UpdateRopeValue_1406C4640 status=cleaned name=UpdateRopeValue subsys=client_entities
extern "C" DECOMP_NOINLINE s32 UpdateRopeValue_1406C4640(RopeRenderable* self, void*, void*, const u32* value)
{
    auto* entity = reinterpret_cast<byte*>(self) - 0x10;
    if (!IsReady_1406C5010(entity))
        return 0;
    UpdateRope_1406C3F30(entity);
    if (g_RopeSystem_1422C98C8.methods->Register(&g_RopeSystem_1422C98C8, entity))
        self->value = *value;
    return 1;
}
