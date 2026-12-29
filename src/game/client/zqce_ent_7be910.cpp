#include "tier0/platform.h"

namespace
{
struct GlobalStateClient
{
    u8 pad[0x16fe];
    u8 m_bFlag;
    u8 pad2[0x3c9];
};
extern "C" GlobalStateClient* g_pGlobalState_16570C5C0;

}

// @decomp va=0x1407be910 symbol=Ent_CheckGlobalFlagClient status=cleaned name=sub_1407be910 subsys=client_entities
extern "C" bool Ent_CheckGlobalFlagClient(u8* pSelf)
{
    s32 nIdx = *reinterpret_cast<s32*>(pSelf + 0x1a34);
    return g_pGlobalState_16570C5C0[nIdx].m_bFlag != 0 && (*reinterpret_cast<u32*>(pSelf + 0x1a0c) & 0x800u) != 0;
}
