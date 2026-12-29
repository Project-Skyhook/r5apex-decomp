// Server CAI_BaseNPC task failure handler.
namespace
{
struct Path
{
    char pad[0xcc];
    int goal;
};
struct Navigator
{
    char pad[0x40];
    Path* path;
    char pad48[0xef - 0x48];
    bool active;
    bool failed;
};
struct NPC
{
    char pad[0x1794];
    int target[2];
    char pad179c[0x5980 - 0x179c];
    int* schedule;
    char pad5988[12];
    int taskStatus;
    char pad5998[8];
    int failedSchedule;
    long long failure;
    char pad59b0[0x5c28 - 0x59b0];
    Navigator* navigator;
    char pad5c30[0x5cd8 - 0x5c30];
    unsigned flags;
    char pad5cdc[0x5e20 - 0x5cdc];
    char task[1];
};
}
extern "C" void RecordFailure_140F0C730(void*, long long);

// @decomp va=0x140e9a0d0 symbol=TaskFail_140E9A0D0 status=cleaned name=CAI_BaseNPC::TaskFail subsys=server_and_world
extern "C" void TaskFail_140E9A0D0(NPC* npc, long long reason)
{
    RecordFailure_140F0C730(npc->task, reason);
    if (reason == 14)
    {
        npc->target[0] = npc->target[1] = -1;
        npc->navigator->path->goal = -1;
        if (npc->navigator->active)
            npc->navigator->failed = true;
    }
    npc->failedSchedule = npc->schedule ? *npc->schedule : 0;
    npc->failure = reason;
    npc->taskStatus = 4;
    npc->flags &= ~0x2000;
}
