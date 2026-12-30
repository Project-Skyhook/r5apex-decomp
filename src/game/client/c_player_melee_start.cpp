#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Player
{
    u8 pad00[0x2604];
    volatile u8 m_b2604;
    u8 pad2605[0x673];
    s32 m_nMeleeSequence;
    u8 m_bMeleeActive;
    u8 m_b2C7D;
    u8 m_b2C7E;
    u8 pad2C7F;
    s32 m_n2C80;
    volatile s32 m_n2C84;
    s32 m_n2C88;
    u32 pad2C8C;
    s32 m_nMeleeState;
    u8 m_b2C94;
    u8 pad2C95[0x2BB];
    void* m_pMove;
};

extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void ResetMelee_140866E00(Player*);
extern "C" void StartMelee_140868F80(Player*);
extern "C" u8* g_ClientGlobals_14171F448;
}

// @decomp va=0x140868280 symbol=PlayerMelee_StartAttack_140868280 name=PlayerMelee_StartAttack status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerMelee_StartAttack_140868280(Player* self, u32 state)
{
    if (!self->m_pMove)
    {
        Warning_1408DDB70("Should only be called while running the player's move\n");
        return;
    }
    if (state <= 8)
    {
        ResetMelee_140866E00(self);
        self->m_bMeleeActive = 1;
        self->m_nMeleeSequence = (self->m_nMeleeSequence + 1) & 0xF;
        self->m_n2C80 = *reinterpret_cast<s32*>(g_ClientGlobals_14171F448 + 0x10);
        self->m_n2C84 = -1;
        self->m_b2C7E = self->m_b2604;
        self->m_n2C88 = 0;
        self->m_b2C7D = 0;
        self->m_b2C94 = 1;
        StartMelee_140868F80(self);
        self->m_nMeleeState = static_cast<s32>(state);
    }
    else
    {
        Warning_1408DDB70("CPlayer::PlayerMelee_StartAttack: State %d is out of allowed range [0, %d]\n", state, 9);
    }
}
