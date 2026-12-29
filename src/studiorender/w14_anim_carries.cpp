// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace HighlightContext
{

struct GlobalVars
{
    u8  pad00[0x10];
    s32 m_nTick;             // +0x10
};

struct HighlightEnt
{
    u8  pad000[0x2D0];
    u64 m_vec2D0[3];         // +0x2D0
    u32 pad2E8;              // +0x2E8
    u32 m_nTick2EC;          // +0x2EC
    u8  pad2F0[0x20];
    s32 m_nContextID;        // +0x310
    u8  pad314[0x08];
    s32 m_nState31C;         // +0x31C
    u8  pad320[0x04];
    u8  m_data324[0x1C];     // +0x324
    u8  m_lock340[0x40];     // +0x340
    u8  m_bFlag380;          // +0x380
};

extern "C"
{
    extern void Warning_1408DDB70(const char* fmt, ...);
    extern void (*__imp_LockA_141296960)(void* lock);
    extern void (*__imp_UnlockA_141296968)(void* lock);
    extern void ResetHighlightData_1408AD630(void* data);
    extern GlobalVars* g_pGlobals_14171F448;
}

} // namespace HighlightContext

// Validates and updates an entity's highlight context ID ([-1, 7]), resetting highlight state under lock.
// @decomp va=0x1407d5150 symbol=C_BaseEntity_SetHighlightContextID status=cleaned name=C_BaseEntity::SetHighlightContextID subsys=animation
extern "C" void C_BaseEntity_SetHighlightContextID(HighlightContext::HighlightEnt* self, s32 ctxId)
{
    using namespace HighlightContext;
    if (static_cast<u32>(ctxId + 1) <= 8u)
    {
        if (self->m_nContextID != ctxId)
        {
            self->m_nContextID = ctxId;
            self->m_nState31C = 0;
            self->m_bFlag380 = 0;
            __imp_LockA_141296960(self->m_lock340);
            ResetHighlightData_1408AD630(self->m_data324);
            __imp_UnlockA_141296968(self->m_lock340);
            self->m_nTick2EC = g_pGlobals_14171F448->m_nTick;
            self->m_vec2D0[0] = 0;
            self->m_vec2D0[1] = 0;
            self->m_vec2D0[2] = 0;
        }
        return;
    }
    Warning_1408DDB70("Highlight: context ID should be >= -1 and < %d. Actual value is %d.\n", 8, ctxId);
}
