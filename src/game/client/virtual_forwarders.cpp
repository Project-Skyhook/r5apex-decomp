#include "tier0/platform.h"

namespace
{
// Forward the three integer argument registers unchanged. The concrete
// method signatures depend on the interface implementation.
struct VirtualObject
{
    using Method = u64 (*)(VirtualObject*, u64, u64, u64);
    const Method* methods;
};
}

// @decomp va=0x1405a9630 symbol=Interface_Forward_1405A9630 status=cleaned name=Interface_Forward_1405A9630 subsys=physics
extern "C" DECOMP_NOINLINE u64 Interface_Forward_1405A9630(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[209](self, arg1, arg2, arg3);
}

// @decomp va=0x14061a370 symbol=Interface_Forward_14061A370 status=cleaned name=Interface_Forward_14061A370 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 Interface_Forward_14061A370(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[19](self, arg1, arg2, arg3);
}

// @decomp va=0x1406ccd30 symbol=C_TempEntsSystem_Forward_1406CCD30 status=cleaned name=C_TempEntsSystem::vfunc_9 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 C_TempEntsSystem_Forward_1406CCD30(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[1](self, arg1, arg2, arg3);
}

// @decomp va=0x1406cd0e0 symbol=C_Team_Forward_1406CD0E0 status=cleaned name=C_Team::vfunc_229 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 C_Team_Forward_1406CD0E0(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[227](self, arg1, arg2, arg3);
}

// @decomp va=0x1406d6700 symbol=CTempEnts_Forward_1406D6700 status=cleaned name=CTempEnts::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 CTempEnts_Forward_1406D6700(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[6](self, arg1, arg2, arg3);
}

// @decomp va=0x1406d6710 symbol=CTempEnts_Forward_1406D6710 status=cleaned name=CTempEnts::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 CTempEnts_Forward_1406D6710(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[4](self, arg1, arg2, arg3);
}

// @decomp va=0x1407d4e10 symbol=Interface_Forward_1407D4E10 status=cleaned name=Interface_Forward_1407D4E10 subsys=animation
extern "C" DECOMP_NOINLINE u64 Interface_Forward_1407D4E10(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[215](self, arg1, arg2, arg3);
}

// @decomp va=0x1407d9650 symbol=Interface_Forward_1407D9650 status=cleaned name=Interface_Forward_1407D9650 subsys=animation
extern "C" DECOMP_NOINLINE u64 Interface_Forward_1407D9650(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[22](self, arg1, arg2, arg3);
}

// @decomp va=0x1406f2290 symbol=CBaseHudChatInputLine_Forward_1406F2290 status=cleaned name=CBaseHudChatInputLine::vfunc_21 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 CBaseHudChatInputLine_Forward_1406F2290(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x288);
    return self->methods[0](self, arg1, arg2, arg3);
}
