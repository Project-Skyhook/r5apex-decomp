// @decomp-flags /fp:precise
// Source Engine networksystem: CVEngineServer::SendViewAngles implementation.
#include "tier0/platform.h"

namespace SendViewAngles
{
struct Client
{
    byte data[0x4a4c0];
};

struct Message
{
    void** vtable;
    int group;
    bool reliable;
    void* channel;
    void* handler;
    float pitch, yaw, roll;
};

extern "C" Client g_Clients_16073B200[128];
extern "C" void* g_Vtable_141345118[];
extern "C" bool SendMessage_140302BC0(Client*, Message*, bool, bool, bool);
}
using namespace SendViewAngles;

// @decomp va=0x140314a50 symbol=SendViewAngles_140314A50 status=cleaned name=CVEngineServer::SendViewAngles subsys=network
extern "C" DECOMP_NOINLINE void SendViewAngles_140314A50(void*, s16 player, float pitch, float yaw)
{
    Client* client;
    if (u16(player - 1) >= 128)
        client = nullptr;
    else
        client = &g_Clients_16073B200[player - 1];
    if (pitch > 180.0f) pitch -= 360.0f;
    if (pitch < -180.0f) pitch += 360.0f;
    if (yaw > 180.0f) yaw -= 360.0f;
    if (yaw < -180.0f) yaw += 360.0f;
    Message msg;
    msg.vtable = g_Vtable_141345118;
    msg.reliable = true;
    msg.group = 0;
    msg.channel = nullptr;
    msg.pitch = pitch;
    msg.yaw = yaw;
    msg.roll = 0.0f;
    SendMessage_140302BC0(client, &msg, false, false, false);
}
