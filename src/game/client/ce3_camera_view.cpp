#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CInput::CAM_ToFirstPerson.
// ---------------------------------------------------------------------------

namespace
{
struct Angles
{
    float pitch, yaw, roll;
};

struct Engine
{
    struct Methods
    {
        void* reserved[58];
        void (*GetViewAngles)(Engine*, Angles*);
    }* methods;
};

struct CameraInput
{
    byte reserved0[0x8d];
    bool hasCameraOffset;
    byte reserved1[2];
    Angles cameraOffset;
    byte reserved2[0x190 - 0x9c];
    int cameraTransition;
};

struct Player
{
    byte reserved[0x31a8];
    bool separateCamera;
};

struct Entry
{
    Player* player;
    u32 serial;
    byte reserved[20];
};

union Handle
{
    u32 raw;
    struct { u16 index, serial; };
};

struct Camera
{
    struct Methods
    {
        void* reserved[15];
        void (*SetDistance)(Camera*, float);
    }* methods;
};

struct CameraSettings
{
    byte reserved[0x68];
    float distance;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" Entry g_entries_141F33F58[];
extern "C" volatile Handle g_CameraPlayer_14172E9CC;
extern "C" Camera* g_Camera_1422C5AB8;
extern "C" CameraSettings* g_CameraSettings_1422D5308;
extern "C" void UpdateCameraObjects_140617C30();

static DECOMP_FORCEINLINE Player* GetCameraPlayer()
{
    const u32 handle = g_CameraPlayer_14172E9CC.raw;
    if (handle != 0xffffffff)
    {
        auto* entry = &g_entries_141F33F58[static_cast<u16>(handle)];
        return entry->serial == g_CameraPlayer_14172E9CC.serial ? entry->player : nullptr;
    }
    return nullptr;
}
}

// @decomp va=0x1406fcbf0 symbol=SetClientCameraView status=cleaned name=CInput::CAM_ToFirstPerson subsys=client_entities
extern "C" DECOMP_NOINLINE void SetClientCameraView(CameraInput* input)
{
    Angles view;
    g_Engine_14D415040->methods->GetViewAngles(g_Engine_14D415040, &view);
    if (GetCameraPlayer()->separateCamera)
        g_Camera_1422C5AB8->methods->SetDistance(g_Camera_1422C5AB8, g_CameraSettings_1422D5308->distance);

    if (!input->hasCameraOffset)
    {
        const float yaw = view.yaw;
        const float pitch = view.pitch;
        input->hasCameraOffset = true;
        _ReadWriteBarrier();
        input->cameraOffset.yaw = yaw;
        input->cameraOffset.pitch = pitch;
        input->cameraOffset.roll = 30.0f;
        UpdateCameraObjects_140617C30();
    }
    input->cameraTransition = 0;
}

