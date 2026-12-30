// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct HudMessage
{
    u8 m_pad00[0x2D8];
    u8 m_buf[0x180];  // +0x2D8
    u8 m_pad458[0x58];
    s32 m_nCount;     // +0x4B0
    u8 m_pad4B4[0x04];
    void* m_pPtr;     // +0x4B8
    u8 m_bFlag;       // +0x4C0
};

extern "C" void RegisterHudMessage(const char*, void (*)());
extern "C" void HudText_MsgFunc_140725850();
extern "C" void HudMsg_MsgFunc_1407258C0();
extern "C" void* memset_14119FFD0(void*, int, size_t);

static DECOMP_NOINLINE void RegisterHudCmd_1408ACA20(void*, const char* name, void (*callback)())
{
    RegisterHudMessage(name, callback);
}
}

// @decomp va=0x140725cc0 symbol=InitializeHudMessages_140725CC0 status=cleaned name=InitializeHudMessages subsys=client_entities
extern "C" DECOMP_NOINLINE void InitializeHudMessages_140725CC0(HudMessage* self)
{
    RegisterHudCmd_1408ACA20(self, "HudText", &HudText_MsgFunc_140725850);
    RegisterHudCmd_1408ACA20(self, "HudMsg", &HudMsg_MsgFunc_1407258C0);
    memset_14119FFD0(self->m_buf, 0, 0x180);
    self->m_nCount = 0;
    self->m_pPtr = nullptr;
    self->m_bFlag = 0;
}
