// Server player value dispatch helpers.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerPlayerDispatch
{
#define PAD4(n) virtual void n##a() = 0; virtual void n##b() = 0; virtual void n##c() = 0; virtual void n##d() = 0;
#define PAD16(n) PAD4(n##a) PAD4(n##b) PAD4(n##c) PAD4(n##d)
struct Entity
{
    PAD16(slot0_)    PAD16(slot1_)    PAD16(slot2_)
    PAD16(slot3_)    PAD16(slot4_)
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual bool IsPlayer() = 0;
    u8 pad[0x50];
    u16 index;
};
struct Server
{
    PAD16(slot0_)    PAD16(slot1_)    PAD16(slot2_)
    PAD16(slot3_)    PAD16(slot4_)    PAD16(slot5_)
    PAD16(slot6_)    PAD16(slot7_)    PAD16(slot8_)

    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void SendA(int, int) = 0;
    virtual void SendB(int, int) = 0;
    virtual void SendC(int, int) = 0;
};
#undef PAD4
#undef PAD16
extern Server* g_server; // 0x14d4ec388
extern "C" void ReportRange_1408DDB70(const char*, ...);
}
using namespace ServerPlayerDispatch;

// @decomp va=0x140e48220 symbol=DispatchPlayerValue_140E48220 status=cleaned name=DispatchPlayerValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchPlayerValue_140E48220(Entity* entity, int value)
{
    if (entity && entity->IsPlayer())
        g_server->SendA(entity->index, value);
    else
        ReportRange_1408DDB70("Given ent isn't a player.");
}

// @decomp va=0x140e48280 symbol=DispatchPlayerValue_140E48280 status=cleaned name=DispatchPlayerValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchPlayerValue_140E48280(Entity* entity, int value)
{
    if (entity && entity->IsPlayer())
        g_server->SendB(entity->index, value);
    else
        ReportRange_1408DDB70("Given ent isn't a player.");
}

// @decomp va=0x140e482e0 symbol=DispatchPlayerValue_140E482E0 status=cleaned name=DispatchPlayerValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchPlayerValue_140E482E0(Entity* entity, int value)
{
    if (entity && entity->IsPlayer())
        g_server->SendC(entity->index, value);
    else
        ReportRange_1408DDB70("Given ent isn't a player.");
}
