#include "tier0/platform.h"

namespace
{
struct ActionEnt
{
    u8 m_pad00[0xB88];
    void* m_pSub;       // +0xB88
    u8 m_padB90[0x4B1];
    u8 m_bDone;         // +0x1041
};

extern "C" bool Action_StepA_1405F5580(ActionEnt* self, void* arg);
extern "C" void Action_SubUpdate_140743C10(void* sub, void* arg);
extern "C" void Action_StepB_1405F5D00(ActionEnt* self);
extern "C" bool Action_CheckDone_14084CE00(ActionEnt* self);
extern "C" void Action_Fallback_1407D73F0(ActionEnt* self, void* arg);
}

// @decomp va=0x1405f5e40 symbol=Action_Update_1405F5E40 status=cleaned name=Action_Update subsys=client_entities
extern "C" DECOMP_NOINLINE void Action_Update_1405F5E40(ActionEnt* self, void* arg)
{
    if (Action_StepA_1405F5580(self, arg))
    {
        Action_SubUpdate_140743C10(self->m_pSub, arg);
        Action_StepB_1405F5D00(self);
        if (Action_CheckDone_14084CE00(self) && !self->m_bDone)
            self->m_bDone = 1;
    }
    else
    {
        Action_Fallback_1407D73F0(self, arg);
    }
}
