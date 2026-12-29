// Server AI get danger weapon, get follow target, set script bounds, and related helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct NPC;
struct Collision
{
    struct Methods
    {
        void* slots[34];
        void (*Changed)(Collision*, byte*);
    }* methods;
    NPC* owner;
    byte pad[0x20];
    bool dirty;
    byte pad2[3];
    byte boundsType;

    __forceinline void Set(byte value)
    {
        if (boundsType != value)
        {
            methods->Changed(this, &boundsType);
            boundsType = value;
        }
    }
};
struct DangerArea
{
    byte pad[0x1e];
    unsigned short weapon;
};
struct NPC
{
    byte pad[0x58];
    short index;
    byte pad2[0x230 - 0x5a];
    unsigned flags;
    byte pad3[0x328 - 0x234];
    Collision collision;
    byte pad4[0x1794 - 0x360];
    int cached[2];
    byte pad5[0x5a34 - 0x179c];
    unsigned conditions;
    byte pad6[0x65f0 - 0x5a38];
    DangerArea* danger;
};
struct Follow
{
    byte pad[0x50];
    unsigned handle;
};
struct Entry
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
struct WeaponInfo
{
    byte pad[16];
    const char* data;
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" WeaponInfo* g_Weapons_142391238;
extern "C" unsigned short InvalidWeapon_140C73030();
extern "C" bool GetFollow_140F36D80(NPC*, Follow**);
extern "C" const char* DebugName_140B61E30(NPC*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void Refresh_140B75390(Collision*);
extern "C" void TeleportBase_140CC7490(NPC*, Vector*, Vector*, Vector*, bool, bool, bool, bool);
}

// @decomp va=0x140ebce00 symbol=GetDangerWeapon_140EBCE00 status=cleaned name=GetDangerWeapon subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* GetDangerWeapon_140EBCE00(NPC* npc)
{
    DangerArea* danger = npc->danger;
    if (danger)
    {
        unsigned short index = danger->weapon;
        if (index == InvalidWeapon_140C73030())
            return "";
        const char* data = g_Weapons_142391238[npc->danger->weapon].data;
        if (data)
            return data + 6;
    }
    return "";
}

// @decomp va=0x140ebd2f0 symbol=GetFollowTarget_140EBD2F0 status=cleaned name=GetFollowTarget subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* GetFollowTarget_140EBD2F0(NPC* npc)
{
    Follow* follow;
    if (!GetFollow_140F36D80(npc, &follow))
    {
        Error_1408DDB70("InitFollowBehavior: AI %s does not support follow behavior\n", DebugName_140B61E30(npc));
        return nullptr;
    }
    unsigned h = follow->handle;
    if (h == ~0u)
        return nullptr;
    unsigned index = static_cast<unsigned short>(h);
    if (g_Entities_14241F1A8[index].serial != (h >> 16))
        return nullptr;
    return g_Entities_14241F1A8[index].entity;
}

// @decomp va=0x140eba430 symbol=SetScriptBounds_140EBA430 status=cleaned name=SetScriptBounds subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetScriptBounds_140EBA430(NPC* npc, bool enabled)
{
    Collision& collision = npc->collision;
    if (enabled)
    {
        _ReadBarrier();
        collision.Set(4);
    }
    else
        collision.Set(0);
    NPC* owner = collision.owner;
    int index = u16(owner->index);
    if ((short(index) != -1 && index != 0) || (byte(owner->flags >> 9) & 1))
    {
        collision.dirty = true;
        Refresh_140B75390(&collision);
    }
}

// @decomp va=0x140eba4c0 symbol=TeleportNPC_140EBA4C0 status=cleaned name=TeleportNPC subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void TeleportNPC_140EBA4C0(NPC* npc, Vector* pos, Vector* angles, Vector* velocity,
    bool moveChildren, bool preserveVelocity, bool updatePhysics, bool notify)
{
    TeleportBase_140CC7490(npc, pos, angles, velocity, moveChildren, preserveVelocity, updatePhysics, notify);
    npc->cached[0] = npc->cached[1] = -1;
    _ReadWriteBarrier();
    npc->conditions |= 2;
}
