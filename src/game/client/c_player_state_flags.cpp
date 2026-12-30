#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct StatePlayer
{
    u8  m_pad00[0xAC];
    s32 m_nAC;                  // +0xAC
    u8  m_padB0[0xA14 - 0xB0];
    u8  m_bA14;                 // +0xA14
    u8  m_bA15;                 // +0xA15
    u8  m_bA16;                 // +0xA16
    u8  m_padA17[0xEF4 - 0xA17];
    s32 m_nEF4;                 // +0xEF4
    u8  m_padEF8[0xF14 - 0xEF8];
    s32 m_nF14;                 // +0xF14
    u8  m_padF18[0x101C - 0xF18];
    s32 m_n101C;                // +0x101C
    u8  m_pad1020[0x1028 - 0x1020];
    u8  m_b1028;                // +0x1028
    u8  m_pad1029[0x103C - 0x1029];
    s32 m_n103C;                // +0x103C
    s32 m_n1040;                // +0x1040
    u8  m_pad1044[0x1428 - 0x1044];
    u8  m_b1428;                // +0x1428
    u8  m_pad1429[0x142C - 0x1429];
    s32 m_n142C;                // +0x142C
    u8  m_pad1430[0x14DC - 0x1430];
    s32 m_n14DC;                // +0x14DC
    u8  m_pad14E0[0x151C - 0x14E0];
    u8  m_b151C;                // +0x151C
    u8  m_pad151D[0x1528 - 0x151D];
    u8  m_b1528;                // +0x1528
    u8  m_b1529;                // +0x1529
    u8  m_pad152A[0x152C - 0x152A];
    u8  m_b152C;                // +0x152C
};

extern "C" void RefreshPlayer_14061AAE0(StatePlayer*);
}

// @decomp va=0x140896a80 symbol=Player_UpdateStateFlags_140896A80 status=cleaned name=Player_UpdateStateFlags subsys=client_entities
extern "C" DECOMP_NOINLINE void Player_UpdateStateFlags_140896A80(StatePlayer* self)
{
    self->m_n101C = self->m_nAC;
    self->m_n1040 = self->m_nF14;
    self->m_n103C = self->m_nEF4;
    self->m_b1028 = self->m_bA16;
    self->m_bA15 = self->m_bA14;
    RefreshPlayer_14061AAE0(self);
    if (!self->m_b152C)
        self->m_b1528 = 0;
    else if (self->m_b1428)
        self->m_b1528 = 0;
    else if (self->m_b151C)
        self->m_b1528 = 0;
    else
        self->m_b1528 = static_cast<u32>(self->m_n142C - 1) <= 4u;
    if (!self->m_b152C)
    {
        _ReadWriteBarrier();
        self->m_b1529 = 0;
        return;
    }
    if (!self->m_b1428 && !self->m_b151C)
        self->m_b1529 = static_cast<u32>(self->m_n14DC - 1) <= 3u;
    else
        self->m_b1529 = 0;
}
