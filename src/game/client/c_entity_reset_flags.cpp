// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" float g_Vec3_167215060[3];
extern "C" void NotifyChange_1407D7E40(void*, int);
extern "C" void Refresh_14088E9C0(void*);

// @decomp va=0x14088fc70 symbol=ResetEntity_14088FC70 status=cleaned name=ResetEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetEntity_14088FC70(u8* self)
{
    if (g_Vec3_167215060[0] != *(float*)(self + 0x41C) ||
        g_Vec3_167215060[1] != *(float*)(self + 0x420) ||
        g_Vec3_167215060[2] != *(float*)(self + 0x424))
    {
        NotifyChange_1407D7E40(self, 4);
        *(float*)(self + 0x41C) = g_Vec3_167215060[0];
        *(float*)(self + 0x420) = g_Vec3_167215060[1];
        *(float*)(self + 0x424) = g_Vec3_167215060[2];
    }
    struct FlagEnt
    {
        u8 m_pad00[0x501];
        bool m_b501;
        u8 m_pad502[0xF3E];
        volatile bool m_b1440;
        u8 m_pad1441[3];
        s32 m_n1444;
    };
    FlagEnt* fe = (FlagEnt*)self;
    if (fe->m_b1440)
    {
        fe->m_n1444 = 0;
        Refresh_14088E9C0(self);
        if (fe->m_b1440)
            return;
    }
    fe->m_b501 = false;
}
