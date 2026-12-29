// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace PlayerReset
{
struct State
{
    virtual void Changed(void* field);
    float origin[3];
    bool flags[7];
    float values[17];

};
struct Player
{
    byte pad[0x6584];
    int mode[3];
    State state;
};
extern float g_Origin_167215060[3];
extern void ResetMode_140E5B730(int*, int);
}
using namespace PlayerReset;

struct Position
{
    float xyz[3];
    FORCEINLINE void Assign(const float* origin)
    {
        float val0 = origin[0];
        if (xyz[0] != val0)
        {
            reinterpret_cast<State*>(reinterpret_cast<byte*>(this) - 8)->Changed(&xyz[0]);
            xyz[0] = val0;
        }
        float val1 = origin[1];
        if (xyz[1] != val1)
        {
            reinterpret_cast<State*>(reinterpret_cast<byte*>(this) - 8)->Changed(&xyz[1]);
            xyz[1] = val1;
        }
        float val2 = origin[2];
        if (xyz[2] != val2)
        {
            reinterpret_cast<State*>(reinterpret_cast<byte*>(this) - 8)->Changed(&xyz[2]);
            xyz[2] = val2;
        }
    }
};

// @decomp va=0x140dc4cc0 symbol=ResetPlayerState_140DC4CC0 status=cleaned name=ResetPlayerState subsys=server_and_world
extern "C" void ResetPlayerState_140DC4CC0(Player* player)
{
    reinterpret_cast<Position*>(player->state.origin)->Assign(g_Origin_167215060);
    ResetMode_140E5B730(player->mode, 0);
    if (player->state.flags[0] != false)
    {
        player->state.Changed(&player->state.flags[0]);
        player->state.flags[0] = false;
    }
    if (player->state.flags[1] != false)
    {
        player->state.Changed(&player->state.flags[1]);
        player->state.flags[1] = false;
    }
    if (player->state.flags[2] != false)
    {
        player->state.Changed(&player->state.flags[2]);
        player->state.flags[2] = false;
    }
    if (player->state.flags[3] != false)
    {
        player->state.Changed(&player->state.flags[3]);
        player->state.flags[3] = false;
    }
    if (player->state.values[0] != 0.0f)
    {
        player->state.Changed(&player->state.values[0]);
        player->state.values[0] = 0.0f;
    }
    if (player->state.values[1] != 0.0f)
    {
        player->state.Changed(&player->state.values[1]);
        player->state.values[1] = 0.0f;
    }
    if (player->state.values[2] != 0.0f)
    {
        player->state.Changed(&player->state.values[2]);
        player->state.values[2] = 0.0f;
    }
    if (player->state.values[3] != 0.0f)
    {
        player->state.Changed(&player->state.values[3]);
        player->state.values[3] = 0.0f;
    }
    if (player->state.values[4] != 0.0f)
    {
        player->state.Changed(&player->state.values[4]);
        player->state.values[4] = 0.0f;
    }
    if (player->state.values[5] != 0.0f)
    {
        player->state.Changed(&player->state.values[5]);
        player->state.values[5] = 0.0f;
    }
    if (player->state.values[6] != 0.0f)
    {
        player->state.Changed(&player->state.values[6]);
        player->state.values[6] = 0.0f;
    }
    if (player->state.values[7] != 0.0f)
    {
        player->state.Changed(&player->state.values[7]);
        player->state.values[7] = 0.0f;
    }
    if (player->state.values[8] != 0.0f)
    {
        player->state.Changed(&player->state.values[8]);
        player->state.values[8] = 0.0f;
    }
    if (player->state.values[9] != 0.0f)
    {
        player->state.Changed(&player->state.values[9]);
        player->state.values[9] = 0.0f;
    }
    if (player->state.values[10] != 0.0f)
    {
        player->state.Changed(&player->state.values[10]);
        player->state.values[10] = 0.0f;
    }
    if (player->state.values[11] != 0.0f)
    {
        player->state.Changed(&player->state.values[11]);
        player->state.values[11] = 0.0f;
    }
    if (player->state.values[12] != 0.0f)
    {
        player->state.Changed(&player->state.values[12]);
        player->state.values[12] = 0.0f;
    }
    if (player->state.values[13] != 0.0f)
    {
        player->state.Changed(&player->state.values[13]);
        player->state.values[13] = 0.0f;
    }
    if (player->state.values[14] != 0.0f)
    {
        player->state.Changed(&player->state.values[14]);
        player->state.values[14] = 0.0f;
    }
    if (player->state.values[15] != 0.0f)
    {
        player->state.Changed(&player->state.values[15]);
        player->state.values[15] = 0.0f;
    }
    if (player->state.values[16] != 0.0f)
    {
        player->state.Changed(&player->state.values[16]);
        player->state.values[16] = 0.0f;
    }
    if (player->state.flags[5] != true)
    {
        player->state.Changed(&player->state.flags[5]);
        player->state.flags[5] = true;
    }
    if (player->state.flags[6] != false)
    {
        player->state.Changed(&player->state.flags[6]);
        player->state.flags[6] = false;
    }
}
