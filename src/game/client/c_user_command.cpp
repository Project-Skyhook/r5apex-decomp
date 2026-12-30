#include "game/shared/user_command.h"
using namespace UserCommands;
namespace
{
struct Rotation { float x, y, z, w; };
extern "C" Rotation g_DefaultRotation_141F06DA0;

struct UserCommand : CommandBase
{
    Vector3 direction;
    u32 mode;
    Rotation rotation;
    byte reserved[0x78];
    Vector3 vectors[2];
    bool active;
    Vector3 offset;
    bool enabled;
    u32 state[8];
    u64 context;
};

static_assert(offsetof(UserCommand, entries) == 0x114, "command entry layout");
static_assert(offsetof(UserCommand, state) == 0x254, "command state layout");
}

// @decomp va=0x1408a6910 symbol=ResetUserCommand_1408A6910 status=cleaned name=ResetUserCommand subsys=client_entities
extern "C" DECOMP_NOINLINE int ResetUserCommand_1408A6910(UserCommand* cmd)
{
    ResetCommon(cmd);
    cmd->options[0] = 0;
    cmd->options[1] = 0;
    cmd->options[2] = 0;
    cmd->options[3] = 0;
    cmd->options[4] = 0;
    cmd->options[5] = 0;
    cmd->direction.Set(g_Zero_167215060);
    cmd->mode = 0;
    Rotation rotation;
    std::memcpy(&rotation, &g_DefaultRotation_141F06DA0, sizeof(rotation));
    cmd->context = 0;
    cmd->options[2] = cmd->options[3] = 0;
    cmd->rotation = rotation;
    cmd->vectors[0].Clear();
    cmd->vectors[1].Clear();
    cmd->active = false;
    cmd->offset.Clear();
    cmd->enabled = false;
    for (int i = 0; i < 7; ++i)
        cmd->state[i] = 0;
    std::memset(cmd->auxiliary, 0, sizeof(cmd->auxiliary));
    return 0;
}
