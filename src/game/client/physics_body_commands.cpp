// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

#include "game/shared/physics_body_link.h"

static DECOMP_NOINLINE void WeaponListNode_UnlinkAndClear(u8* self)
{
    UnlinkPhysicsBody(self);
}

namespace
{
struct Vec3 { float x, y, z; };
struct ClientEntInfo
{
    void* pEntity;
    int serial;
    u8 pad[20];
};

struct PhysSub_18
{
    uint8_t pad_0000[0x118];
    uint32_t m_hEnt118;
};

struct PhysSub_270
{
    uint8_t pad_0000[0x18];
    PhysSub_18* m_p18;
};

struct PhysWorld
{
    uint8_t pad_0000[0x48];
    int32_t m_lock48;
};

struct PhysObj
{
    PhysWorld* m_pWorld0;
    uint8_t pad_0008[0x38];
    uint32_t m_flags40;
    uint8_t pad_0044[0xa8];
    float m_fEC;
    uint8_t pad_00f0[0xc0];
    Vec3 m_linVel1b0;
    uint8_t pad_01bc[0x4];
    Vec3 m_angVel1c0;
    uint8_t pad_01cc[0x4];
    Vec3 m_pos1d0;
    uint8_t pad_01dc[0x94];
    PhysSub_270* m_p270;
};

struct PhysEnv
{
    uint8_t pad_0000[0x10];
    PhysWorld* m_pWorld10;
};

struct PhysWrap
{
    void** vtbl;
    PhysObj* m_pObj8;
};

struct PhysEnt
{
    uint8_t pad_0000[0x778];
    PhysWrap* m_pWrap778;
};

struct PhysCmd_A89130
{
    uint32_t m_hEnt0;
    Vec3 m_v4;
    int32_t m_mode10;
    Vec3 m_v14;
};

extern "C" ClientEntInfo g_ClientEntList_141F33F58[];
extern "C" PhysEnv* g_PhysEnv_1417242E8;
extern "C" void Phys_StepBody_w3j(PhysObj* obj);
extern "C" void dBodyAddForceAtPos_140aa6450(PhysObj* obj, float x, float y, float z, float ox, float oy, float oz);

static inline void* ClientLookup(uint32_t handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    ClientEntInfo* p = &g_ClientEntList_141F33F58[static_cast<uint16_t>(handle)];
    if (p->serial != static_cast<int32_t>(handle >> 16))
        return nullptr;
    return p->pEntity;
}
}

// @decomp va=0x140a89130 size=342 symbol=ApplyPhysCommand_140A89130 status=cleaned name=sub_140a89130 subsys=weapons_and_combat
extern "C" void ApplyPhysCommand_140A89130(PhysCmd_A89130* cmd)
{
    u32 handle;
    _addcarry_u32(0, cmd->m_hEnt0, 0, &handle);
    PhysEnt* ent = static_cast<PhysEnt*>(ClientLookup(handle));
    if (!ent)
        return;
    PhysWrap* wrap = ent->m_pWrap778;
    if (!wrap)
        return;
    PhysObj* obj = wrap->m_pObj8;
    PhysWorld* world = obj->m_pWorld0;
    if (world != g_PhysEnv_1417242E8->m_pWorld10)
    {
        if (ClientLookup(obj->m_p270->m_p18->m_hEnt118))
            return;
        Phys_StepBody_w3j(obj);
    }
    else if (!(obj->m_flags40 & 4))
    {
        ++world->m_lock48;
        WeaponListNode_UnlinkAndClear(reinterpret_cast<u8*>(obj));
        --obj->m_pWorld0->m_lock48;
    }

    if (cmd->m_mode10 == 0)
    {
        float z = cmd->m_v4.z;
        float y = cmd->m_v4.y;
        float x = obj->m_pos1d0.x;
        _ReadBarrier();
        x += cmd->m_v4.x;
        y += obj->m_pos1d0.y;
        z += obj->m_pos1d0.z;
        obj->m_pos1d0.x = x;
        obj->m_pos1d0.y = y;
        obj->m_pos1d0.z = z;
        _ReadWriteBarrier();
        obj->m_fEC = 1.0f;
    }
    else
    {
        dBodyAddForceAtPos_140aa6450(obj, cmd->m_v4.x, cmd->m_v4.y, cmd->m_v4.z, cmd->m_v14.x, cmd->m_v14.y, cmd->m_v14.z);
    }
}

// @decomp va=0x140a89300 size=126 status=cleaned symbol=Phys_WakeBodyIfReady_140A89300 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Phys_WakeBodyIfReady_140A89300(u8* self)
{
    if (!self[0x98])
        return;
    PhysObj* obj = *reinterpret_cast<PhysObj**>(self + 8);
    PhysWorld* world = obj->m_pWorld0;
    if (world != g_PhysEnv_1417242E8->m_pWorld10)
    {
        u32 handle;
        _addcarry_u32(0, obj->m_p270->m_p18->m_hEnt118, 0, &handle);
        if (ClientLookup(handle))
            return;
        Phys_StepBody_w3j(obj);
    }
    else if (!(obj->m_flags40 & 4))
    {
        ++world->m_lock48;
        WeaponListNode_UnlinkAndClear(reinterpret_cast<u8*>(obj));
        --obj->m_pWorld0->m_lock48;
    }
}
