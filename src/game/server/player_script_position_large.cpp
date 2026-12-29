// Server script helper to set player position.
#include <intrin.h>
namespace
{
struct Player
{
    char pad[0x6d54];
    bool enabled;
    float position[3];
};
struct Shared
{
    char pad[0x4428];
    void* handler;
    char pad4430[8];
    int error;
};
struct VM
{
    char pad[0x58];
    float* stack;
    Shared* shared;
};
}
extern "C" bool GetPlayer_1410586E0(VM*, Player**);
extern "C" void SetEnabled_140DD4800(Player*, bool);
extern "C" void ReportError_141055B50(void*, VM*);

// @decomp va=0x140e786a0 symbol=SetPlayerPosition_140E786A0 status=cleaned name=SetPlayerPosition subsys=server_and_world
extern "C" int SetPlayerPosition_140E786A0(VM* vm)
{
    Player* player;
    if (!GetPlayer_1410586E0(vm, &player))
        return -1;

    float* position = vm->stack + 5;
    Player* owner = player;
    owner->enabled = true;
    SetEnabled_140DD4800(owner, true);
    float x = position[0], y = position[1], z = position[2];
    _ReadWriteBarrier();
    owner->position[0] = x;
    owner->position[1] = y;
    owner->position[2] = z;

    if (!vm->shared->error)
        return 0;
    ReportError_141055B50(vm->shared->handler, vm);
    return -1;
}
