#include "tier0/platform.h"

namespace ServerGameDLLV20
{
struct UserMsgEntry
{
    byte pad00[0x10];
    const char* m_pName; // +0x10
    s32* m_pSize;        // +0x18
};

struct UserMsgMap
{
    UserMsgEntry* m_pElements; // +0x00
    s32 m_nAllocationCount;    // +0x08
    byte pad0C[0x10];
    s32 m_nCount;              // +0x1c
    byte pad20[0x04];
    s32 m_nMaxIndex;           // +0x24
};

struct RBNode
{
    s32 left; // +0x00
    s32 right;
};

extern "C" UserMsgMap g_UserMessages_14238CDD8;
extern "C" RBNode* Tree32_Links_C91320(void* unused, s32 idx);
extern "C" void Error_140464C60(const char* fmt, s32 idx);
extern "C" void StrNCpy_1411BD6D0(char* dst, const char* src, s64 maxLen);
} // namespace ServerGameDLLV20

// @decomp va=0x140d58ba0 symbol=CServerGameDLL_GetUserMessageInfo_140D58BA0 status=cleaned name=CServerGameDLL::GetUserMessageInfo subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CServerGameDLL_GetUserMessageInfo_140D58BA0(
    void* self, s32 msg_type, char* name, s32 maxnamelength, s32& size)
{
    using namespace ServerGameDLLV20;
    if (static_cast<u32>(msg_type) >= static_cast<u32>(g_UserMessages_14238CDD8.m_nAllocationCount) ||
        msg_type > g_UserMessages_14238CDD8.m_nMaxIndex)
    {
        return false;
    }
    if (Tree32_Links_C91320(self, msg_type)->left == msg_type)
        return false;

    if (msg_type < 0 || msg_type >= g_UserMessages_14238CDD8.m_nCount)
        Error_140464C60("CUserMessages::GetUserMessageSize( %i ) out of range!!!\n", msg_type);

    const s64 maxLen = maxnamelength;
    StrNCpy_1411BD6D0(name, g_UserMessages_14238CDD8.m_pElements[msg_type].m_pName, maxLen);
    if (maxLen > 0)
        name[maxLen - 1] = '\0';

    if (msg_type < 0 || msg_type >= g_UserMessages_14238CDD8.m_nCount)
        Error_140464C60("CUserMessages::GetUserMessageSize( %i ) out of range!!!\n", msg_type);

    size = *g_UserMessages_14238CDD8.m_pElements[msg_type].m_pSize;
    return true;
}
