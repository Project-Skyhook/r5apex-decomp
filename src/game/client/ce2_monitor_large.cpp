#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_PointCamera::ScriptSetMonitorId, C_PointCamera::ScriptQueueMonitorSnapshot.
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

// @decomp va=0x14068f7d0 symbol=ScriptSetMonitorId status=cleaned name=C_PointCamera::ScriptSetMonitorId subsys=client_entities
extern "C" void ScriptSetMonitorId(PointCamera* camera, int id)
{
    if (!IsClientOnly(camera))
        return ScriptError_1408DDB70("You cannot call SetMonitorId() on a server entity");
    if (id < -1 || id > 2)
        return ScriptError_1408DDB70("SetMonitorId: Invalid render texture id %d for point camera. Valid ids are %d through %d.", id, -1, 2);
    if (id > -1 && camera->monitorId != id && g_Monitors_14D40B2A4[id] == 1)
        return ScriptError_1408DDB70("SetMonitorId: Invalid render texture id %d for point camera. This id is already in use.", id);
    if (id == -1 && camera->snapshotId != -1)
        return ScriptError_1408DDB70("SetMonitorId: Cannot disable monitor while a snapshot is queued.");
    if (camera->monitorId == id)
        return;
    if (id == -1)
    {
        g_Monitors_14D40B2A4[camera->monitorId] = false;
        camera->monitorId = id;
    }
    else
    {
        camera->monitorId = id;
        g_Monitors_14D40B2A4[id] = true;
    }
}

// @decomp va=0x14068f8e0 symbol=ScriptQueueMonitorSnapshot status=cleaned name=C_PointCamera::ScriptQueueMonitorSnapshot subsys=client_entities
extern "C" void ScriptQueueMonitorSnapshot(PointCamera* camera, int id)
{
    if (!IsClientOnly(camera))
        return ScriptError_1408DDB70("You cannot call QueueMonitorSnapshot() on a server entity");
    if (camera->monitorId == -1)
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Cannot take snapshot of a camera without setting it's monitor ID first.");
    if (camera->snapshotId != -1)
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Cannot queue snapshot for monitor %i. Monitor already has snapshot queued.", camera->monitorId);
    if (id == camera->monitorId)
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Snapshot target ID (%i) cannot be the same as the monitor ID.", id);
    if (id < 0 || id > 9)
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Snapshot target ID (%i) must be in range 0 - %i.", id, 9);
    if (id < 3 && g_Monitors_14D40B2A4[id])
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Cannot queue snapshot to target %i. Target is in use as a monitor.", id);
    if (g_Snapshots_14D413E58[id] == 1)
        return ScriptError_1408DDB70("QueueMonitorSnapshot: Cannot queue to snapshot target ID (%i). Target already has a snapshot queued.", id);

    g_Snapshots_14D413E58[id] = true;
    camera->snapshotFrame = g_Frame_141F119B8->frame;
    camera->snapshotId = id;
}
