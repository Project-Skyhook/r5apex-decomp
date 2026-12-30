// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Speed { byte pad[0x68]; float value; };
struct Command { byte pad[0x2c]; float upMove; };
extern "C" Speed* volatile g_UpSpeed_1422D5268;
extern "C" s32 g_UpState_168590AE0;
extern "C" s32 g_DownState_1681A1288;

static FORCEINLINE float KeyState(s32& key)
{
    s32 state = key;
    s32 impulseUp = (state >> 2) & 1;
    s32 down = state & 1;
    key = down;
    if (state & 2)
        return static_cast<float>(impulseUp) * 0.25f + static_cast<float>(down) * 0.5f;
    if (!impulseUp && down)
        return 1.0f;
    return 0.0f;
}
}

// @decomp va=0x1407026e0 symbol=ComputeUpMove_1407026E0 status=cleaned name=ComputeUpMove subsys=client_entities
extern "C" DECOMP_NOINLINE void ComputeUpMove_1407026E0(void*, void*, Command* cmd)
{
    float speed = g_UpSpeed_1422D5268->value;
    cmd->upMove += KeyState(g_UpState_168590AE0) * speed;
    speed = g_UpSpeed_1422D5268->value;
    cmd->upMove -= KeyState(g_DownState_1681A1288) * speed;
}
