// @decomp-flags /d2SSAOptimizer-
#include "game/server/player_lookup.h"
#include <intrin.h>

namespace SetNPCFlag
{
struct SettingsEntry
{
    byte pad00[0x1b7c];
    char m_szOff[0x50]; // +0x1b7c
    char m_szOn[0x50];  // +0x1bcc
    byte pad1C1C[0x1f4];
};
static_assert(sizeof(SettingsEntry) == 0x1e10, "SettingsEntry size");

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x50];
    s16 m_iEdict;       // +0x58
    byte pad5A[0x5ae6];
    s32 m_iSettingIdx;  // +0x5b40
    byte pad5B44[0xeac];
    u8 m_bFlag69F0;     // +0x69f0
};

extern "C" SettingsEntry* g_pSettings_165E4B850;
extern "C" void RemoveEffect_14103F630(BaseEntity* self, const char* name);
extern "C" void AddEffect_14103EAB0(BaseEntity* self, const char* name);

using CheckFn = void* (*)(BaseEntity*);
} // namespace SetNPCFlag

// @decomp va=0x140d6f800 symbol=SetNPCStateFlag_140D6F800 status=cleaned name=SetNPCStateFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNPCStateFlag_140D6F800(SetNPCFlag::BaseEntity* self, bool enabled)
{
    using namespace SetNPCFlag;
    u8 state = self->m_bFlag69F0;
    if (state != enabled)
    {
        const s16 edict = self->m_iEdict;
        if (edict != -1)
        {
            s64 idx = edict;
            _ReadWriteBarrier();
            _InterlockedOr16(reinterpret_cast<volatile short*>(ServerPlayers::gpGlobals_14D4EC368->pEdicts + 0x40 + idx * 2), 0x200);
        }
        self->m_bFlag69F0 = enabled;
        state = enabled;
    }

    SettingsEntry* entry = &g_pSettings_165E4B850[self->m_iSettingIdx];
    if (!state)
    {
        if (entry->m_szOff[0])
            RemoveEffect_14103F630(self, entry->m_szOff);
        if (entry->m_szOn[0])
            RemoveEffect_14103F630(self, entry->m_szOn);
        return;
    }

    const char* name = reinterpret_cast<CheckFn>(self->vtbl[0x3f8 / 8])(self) ? entry->m_szOn : entry->m_szOff;
    if (name[0])
        AddEffect_14103EAB0(self, name);
}
