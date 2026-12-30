#include "tier0/platform.h"

namespace
{
struct PersistenceMessage
{
    void** vtable;
    int group;
    bool reliable;
    void* channel;
    void* handler;
    s64 index;
    int type;
    union
    {
        byte buffer[272];
        bool flag;
        s64 number;
    };
};

extern "C" void* g_Vtable_141344EB8[];
extern "C" bool SendMessage_140302BC0(void*, PersistenceMessage*, bool, bool, bool);
}

// @decomp va=0x140360fa0 symbol=SendPersistenceBool_140360FA0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SendPersistenceBool_140360FA0(void* client, s64 index, bool flag)
{
    PersistenceMessage msg;
    msg.reliable = true;
    msg.channel = nullptr;
    msg.vtable = g_Vtable_141344EB8;
    msg.group = 2;
    msg.index = index;
    msg.type = 0;
    msg.flag = flag;
    SendMessage_140302BC0(client, &msg, false, true, false);
}
