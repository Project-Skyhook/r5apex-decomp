// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace TrainNode
{
struct EntInfo
{
    u8* m_pEntity;
    u32 m_SerialNumber;
    u8 pad[0x24];
};

extern "C"
{
    extern EntInfo g_EntList_14241F1A8[];
    void Warning_1408DDB70(const char* fmt, ...);
    void FollowPath_140C24510(u8* self, u8* node, float distance, float speed, float accel, float decel);
}

static inline u8* ResolveHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfo* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
    if (info->m_SerialNumber != (h >> 16))
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x140c24060 symbol=ScriptMover_MoveToTrainNode_140C24060 status=cleaned name=CScriptMover::MoveToTrainNode subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_MoveToTrainNode_140C24060(u8* self, u8* nodeEnt, float speed, float accel)
{
    if (ResolveHandle(*reinterpret_cast<u32*>(self + 0x310)))
    {
        Warning_1408DDB70("Moving to a train node while parented is not supported\n");
        return;
    }
    if (self[0x15cc])
    {
        Warning_1408DDB70("This function is not valid with physics-movement script movers.\n");
        return;
    }
    if (!nodeEnt)
    {
        Warning_1408DDB70("No train node entity given.\n");
        return;
    }
    u8* node = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(nodeEnt) + 0x270))(nodeEnt);
    if (!node)
    {
        Warning_1408DDB70("Given entity is not a script_mover_train_node entity.\n");
        return;
    }
    if (accel <= 0.0f)
    {
        Warning_1408DDB70("Acceleration must be greater than zero.\n");
        return;
    }
    FollowPath_140C24510(self, node, 0.0f, speed, speed, accel);
}
}
