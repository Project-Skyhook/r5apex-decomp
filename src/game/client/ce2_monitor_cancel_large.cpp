#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_PointCamera::ScriptDequeueMonitorSnapshot.
// ---------------------------------------------------------------------------

namespace
{
struct PointCamera
{
    byte pad[0x520];
    bool clientOnly;
    byte pad1[0xA8C - 0x521];
    int monitorId;
    int snapshotId;
    int pad2;
    int snapshotFrame;
};

struct FrameInfo
{
    byte pad[0x6C];
    int frame;
};

extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" byte g_Monitors_14D40B2A4[];
extern "C" byte g_Snapshots_14D413E58[];
extern "C" FrameInfo* g_Frame_141F119B8;

FORCEINLINE bool IsClientOnly(PointCamera* camera)
{
    if (!camera)
    {
        ScriptError_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return camera->clientOnly;
}
}

// @decomp va=0x14068fa00 symbol=ScriptDequeueMonitorSnapshot status=cleaned name=C_PointCamera::ScriptDequeueMonitorSnapshot subsys=client_entities
extern "C" void ScriptDequeueMonitorSnapshot(PointCamera* camera)
{
    if (!IsClientOnly(camera))
        return ScriptError_1408DDB70("You cannot call DequeueMonitorSnapshot() on a server entity");
    if (camera->snapshotId != -1)
        g_Snapshots_14D413E58[camera->snapshotId] = false;
    camera->snapshotId = -1;
    camera->snapshotFrame = 0;
}
