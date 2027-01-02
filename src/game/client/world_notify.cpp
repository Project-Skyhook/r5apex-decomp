#include "tier0/platform.h"
#include <cstddef>
#include <cstring>

namespace
{
struct World { byte reserved[0xa00]; bool ready; };
struct Msg { u32 a; u32 b; u8 c[2]; };
struct WorldContext
{
    struct Methods
    {
        byte reserved[0x20];
        void (*Send)(WorldContext*, Msg*);
    }* methods;
};

extern "C" void Shared_Vfunc_14061DF10(World*);
extern "C" bool g_bWorldFlag_168160A55;
extern "C" WorldContext g_WorldCtx_1422E3280;
}

// @decomp va=0x1406e6fc0 symbol=C_World_Vfunc7_1406E6FC0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void C_World_Vfunc7_1406E6FC0(World* self) {
    Shared_Vfunc_14061DF10(self);
    if (g_bWorldFlag_168160A55 && self->ready) {
        Msg msg;
        std::memset(&msg, 0, offsetof(Msg, c));
        auto* ctx = &g_WorldCtx_1422E3280;
        msg.c[0] = 0;
        msg.c[1] = 0xff;
        msg.b = 1;
        msg.a = 0x100080;
        ctx->methods->Send(ctx, &msg);
    }
    g_bWorldFlag_168160A55 = false;
}
