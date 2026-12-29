// Draws a client debug overlay cross oriented to the local player eye angles.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };

struct DebugOverlay
{
    struct Methods
    {
        void* slots[5];
        void (*Line)(DebugOverlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};
extern "C" DebugOverlay* g_Overlay_14D4ECC50;

static FORCEINLINE void Line(const Vector& start, const Vector& end, int r, int g, int b, bool noDepthTest, float duration)
{
    if (g_Overlay_14D4ECC50)
        g_Overlay_14D4ECC50->methods->Line(g_Overlay_14D4ECC50, start, end, r, g, b, noDepthTest, duration);
}
}

extern "C" void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);

namespace
{
struct Engine
{
    struct Methods
    {
        void* reserved[3];
        bool (*IsDedicated)(Engine*);
    }* methods;
};

struct Globals
{
    byte reserved[0x34];
    int maxClients;
    byte reserved38[0x40];
    byte* entities;
};

struct Player
{
    byte reserved[0x6300];
    int state;
};
extern "C" Engine* g_Engine_14D4EC388;
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void EyeAngles_140BE0A20(Player*, Vector*);

static FORCEINLINE Player* LocalPlayer()
{
    if (g_Engine_14D4EC388->methods->IsDedicated(g_Engine_14D4EC388))
        return nullptr;
    Player* player = nullptr;
    if (g_Globals_14D4EC368->maxClients >= 1)
    {
        player = *reinterpret_cast<Player**>(g_Globals_14D4EC368->entities + 0x3c048);
        if (!player || player->state == 2)
            return nullptr;
    }
    return player;
}
}

// @decomp va=0x140b78b90 symbol=ScreenCross_140B78B90 status=cleaned name=NDebugOverlay_Client::Cross3DOriented subsys=particles
extern "C" DECOMP_NOINLINE void ScreenCross_140B78B90(const Vector& origin, float size, int r, int g, int b,
    bool noDepthTest, float duration)
{
    if (g_Engine_14D4EC388->methods->IsDedicated(g_Engine_14D4EC388))
        return;
    const size_t address = reinterpret_cast<size_t>(LocalPlayer());
    Player* player = reinterpret_cast<Player*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(address)));
    if (!player)
        return;

    Vector right;
    Vector forward;
    struct ViewBasis
    {
        __declspec(align(16)) Vector up;
        __declspec(align(16)) Vector angles;
    } basis;
    Vector& up = basis.up;
    Vector& angles = basis.angles;
    EyeAngles_140BE0A20(player, &angles);
    AngleVectors_14042C3A0(angles, &forward, &right, &up);

    // Reuse the basis vectors as the endpoints for each stroke.
    float deltaZ = right.z * size;
    right.x *= size;
    right.y *= size;
    float rightX = origin.x + right.x;
    float leftX = origin.x - right.x;
    float rightY = origin.y + right.y;
    float leftZ = origin.z - deltaZ;
    float rightZ = origin.z + deltaZ;
    float leftY = origin.y - right.y;
    right.x = rightX;
    forward.x = leftX;
    right.y = rightY;
    right.z = rightZ;
    forward.z = leftZ;
    forward.y = leftY;
    Line(forward, right, r, g, b, noDepthTest, duration);

    up.x *= size;
    up.y *= size;
    up.z *= size;
    float topX = origin.x + up.x;
    float topY = origin.y + up.y;
    float topZ = origin.z + up.z;
    float bottomX = origin.x - up.x;
    float bottomY = origin.y - up.y;
    float bottomZ = origin.z - up.z;
    up.x = topX;
    up.y = topY;
    up.z = topZ;
    angles.x = bottomX;
    angles.y = bottomY;
    angles.z = bottomZ;
    Line(angles, up, r, g, b, noDepthTest, duration);
}
