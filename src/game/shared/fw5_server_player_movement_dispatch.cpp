// Dispatches server movement simulation step for a player and resets cached move delta globals.
#include "tier0/platform.h"

namespace
{
struct CMoveData
{
    u8 pad_00[0x44];
    int m_n44;           // +0x44
    u8 m_b48;            // +0x48
    u8 pad_49[0x02];
    u8 m_b4B;            // +0x4B
};

struct CBaseEntity
{
    struct VTable
    {
        void* pad0[0x230 / 8];
        bool (*HasSpecialState)(CBaseEntity*);
        void* pad1[(0x2E8 - 0x238) / 8];
        bool (*IsPlayer)(CBaseEntity*);
    }* vtable;
    u8 pad_08[0x59C4];
    float m_flInterval;  // +0x59CC
    u8 pad_59D0[0xDF0];
    u32 m_nZero67C0;     // +0x67C0
};

struct CGlobalVars
{
    u8 pad_00[0x30];
    float m_flFrameTime;
};
} // namespace

extern "C" float g_Global_1427C4E84;
extern "C" float g_Global_1427C4E88;
extern "C" float g_Global_1427C4E8C;
extern "C" float g_Global_1427C4ED0;
extern "C" float g_Global_1427C4ED4;
extern "C" float g_Global_1427C4ED8;
extern "C" CGlobalVars* g_Global_14D4EC368;

extern "C" void sub_140F9A670(CMoveData* md, CBaseEntity* ent);
extern "C" void sub_140F9B090(CMoveData* md, void* a2, CBaseEntity* ent, u64 a4, CBaseEntity* player, float dt);
extern "C" void sub_140F9BCC0(CMoveData* md, void* a2, CBaseEntity* ent, u64 a4, CBaseEntity* player, float dt, u64 a7);
extern "C" void sub_140F9CF50(CMoveData* md, void* a2, CBaseEntity* ent, u64 a4, CBaseEntity* player, float dt, u64 a7);

// @decomp va=0x140f9dcf0 symbol=Func_140F9DCF0 status=cleaned name=sub_140f9dcf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Func_140F9DCF0(CMoveData* md, void* a2, CBaseEntity* ent, u64 a4, u64 a5, u64 a6)
{
    (void)a5;
    sub_140F9A670(md, ent);

    CBaseEntity* player = (ent && ent->vtable->IsPlayer(ent)) ? ent : nullptr;
    float dt = g_Global_14D4EC368->m_flFrameTime;
    if (ent->vtable->HasSpecialState(ent))
    {
        CBaseEntity* target = ent->vtable->HasSpecialState(ent) ? ent : nullptr;
        dt = target->m_flInterval;
    }

    if (md->m_b48)
        sub_140F9B090(md, a2, ent, a4, player, dt);

    if (md->m_b4B || md->m_n44 > 3)
        sub_140F9BCC0(md, a2, ent, a4, player, dt, a6);
    else if (!md->m_b48)
        sub_140F9CF50(md, a2, ent, a4, player, dt, a6);

    if (player)
    {
        float x = g_Global_1427C4ED0;
        float y = g_Global_1427C4ED4;
        g_Global_1427C4E84 = x;
        float z = g_Global_1427C4ED8;
        g_Global_1427C4E8C = z;
        g_Global_1427C4E88 = y;
        player->m_nZero67C0 = 0;
    }

    return md->m_n44 > 0;
}
