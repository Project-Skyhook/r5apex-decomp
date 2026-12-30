// @decomp-flags /fp:precise /favor:AMD64
#include "game/server/entity_handle_lookup.h"
#include "game/server/weapon_clip_network.h"
#include "mathlib/vector.h"

namespace
{
struct Movement { void* methods; u8* player; u8* move; };
extern "C" float GetPlayerBoundsHeight_140BF7760(u8*);
extern "C" void UpdateHull_140BA4F30(Movement*, int);
}

// @decomp va=0x140ba6fa0 symbol=AdjustMovementHull_140BA6FA0 status=cleaned name=AdjustMovementHull subsys=server_and_world
extern "C" DECOMP_NOINLINE void AdjustMovementHull_140BA6FA0(Movement* movement)
{
    u32* flags = reinterpret_cast<u32*>(movement->player + 0x234);
    u32 updated = *flags & ~2u;
    if (*flags != updated)
    {
        u8* owner = reinterpret_cast<u8*>(flags) - 0x234;
        void** methods = *reinterpret_cast<void***>(owner);
        reinterpret_cast<void (*)(u8*, u32*)>(methods[0x6F8 / 8])(owner, flags);
        *flags = updated;
    }

    u8* entity = movement->player;
    int& state = *reinterpret_cast<int*>(entity + 0x65f0);
    if (state != 3)
    {
        NetworkScript::MarkNetworkChange(entity + 0x58);
        state = 3;
    }

    u8* current = movement->player;
    float height = GetPlayerBoundsHeight_140BF7760(current);
    float& previous = *reinterpret_cast<float*>(current + 0x6b10);
    if (previous != height)
    {
        u8* property = current + 0x6b08;
        void** methods = *reinterpret_cast<void***>(property);
        reinterpret_cast<void (*)(u8*, float*)>(methods[0])(property, &previous);
        previous = height;
        current = movement->player;
    }
    current[0x65f8] = 0;
    u8* player = movement->player;
    u32 handle = *reinterpret_cast<u32*>(player + 0x3c4);
    if (handle != ~0u)
    {
        ServerHandles::Entry& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
        if (slot.serial == handle >> 16 && slot.entity)
            return;
    }
    float fraction = *reinterpret_cast<float*>(player + 0x6940);
    if (!(fraction <= 0.0f))
        return;
    const Vector& low = *reinterpret_cast<Vector*>(player + 0x65fc);
    const Vector& high = *reinterpret_cast<Vector*>(player + 0x6608);
    const Vector& newLow = *reinterpret_cast<Vector*>(player + 0x6614);
    const Vector& newHigh = *reinterpret_cast<Vector*>(player + 0x6620);
    Vector delta;
    delta.x = (newHigh.x - newLow.x) - (high.x - low.x);
    delta.y = (newHigh.y - newLow.y) - (high.y - low.y);
    delta.z = (newHigh.z - newLow.z) - (high.z - low.z);
    if (fraction == 0.0f)
    {
        delta.x *= 0.5f;
        delta.y *= 0.5f;
        delta.z *= 0.5f;
    }
    Vector& position = *reinterpret_cast<Vector*>(movement->move + 0x124);
    position.x += delta.x;
    position.y += delta.y;
    position.z += delta.z;
    player[0x65f8] = 1;
    UpdateHull_140BA4F30(movement, 0);
}
