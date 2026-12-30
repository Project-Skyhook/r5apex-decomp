#include "tier0/platform.h"

namespace
{
struct InitNode
{
    u8 m_pad00[0x18];
    InitNode* m_pNext;        // +0x18
    u8 m_pad20[0x40];
    u8 m_bInitialized;        // +0x60
    u8 m_pad61[0x07];
    void (*m_pfnInit)(); // +0x68
    u8 m_pad70[0x08];
    InitNode* m_pSibling;     // +0x78
};

extern "C" InitNode* g_pInitHeadA_1696DAA18;
extern "C" InitNode* g_pInitHeadB_1696CDA70;
extern "C" void InitList_RunAll_140716330(InitNode* node);
extern "C" void InitMgr_Register_141058BA0(void* mgr, InitNode* node);
}

// @decomp va=0x140716360 symbol=RegisterInitializers_140716360 status=cleaned name=RegisterInitializers subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterInitializers_140716360(void* mgr, s32 mode)
{
    InitNode* node = (mode == 1) ? g_pInitHeadB_1696CDA70 : g_pInitHeadA_1696DAA18;
    while (node)
    {
        if (!node->m_bInitialized)
        {
            node->m_pfnInit();
            node->m_bInitialized = 1;
            if (node->m_pNext)
                InitList_RunAll_140716330(node->m_pNext);
        }
        InitMgr_Register_141058BA0(mgr, node);
        node = node->m_pSibling;
    }
}
