#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x10];
    float curtime;                   // 0x10
    uint8_t pad_0014[0x64];
    int16_t* edictFlags; // 0x78
};

struct ServerEntInfo
{
    void* pEntity;
    int32_t serial;
    uint8_t pad_0c[0x24];
}; // size 0x30
struct Inventory
{
    uint8_t pad_0000[0x44];
    uint32_t m_hWeapons[3]; // 0x44
};

struct ServerWepHolster
{
    void** vtbl;
    uint8_t pad_0008[0x50];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x119e];
    float m_f11f8;        // 0x11f8
    uint8_t pad_11fc[0x38];
    int32_t m_state1234;  // 0x1234
    uint8_t pad_1238[0x319];
    uint8_t m_b1551;      // 0x1551
    uint8_t pad_1552[0xd6e];
    float m_f22c0;        // 0x22c0
    float m_f22c4;        // 0x22c4
    uint8_t pad_22c8[0x48c];
    int32_t m_slot2754;   // 0x2754
};

struct ServerPlayerHolster
{
    struct Methods
    {
        void* reserved[0xa58 / 8];
        Inventory* (*GetInventory)(ServerPlayerHolster*);
    }* vtbl;
    uint8_t pad_0008[0x50];
    int16_t m_edictIndex;   // 0x58
    uint8_t pad_005a[0x16b2];
    uint8_t m_mask170c;     // 0x170c
    uint8_t pad_170d[0x44eb];
    uint32_t m_flags5bf8;   // 0x5bf8
    uint8_t pad_5bfc[0x12c];
    uint8_t m_sub5d28[0xd70]; // 0x5d28
    int32_t m_i6a98;        // 0x6a98
    float m_f6a9c;          // 0x6a9c
    float m_holsterTime;     // 0x6aa0
    float m_deployTime;     // 0x6aa4
    float m_f6aa8;          // 0x6aa8
};

struct RandomStream
{
    struct Methods
    {
        void* reserved[2];
        float (*RandomFloat)(RandomStream*, float, float);
    }* methods;
};
static_assert(offsetof(ServerWepHolster, m_slot2754) == 0x2754, "Weapon slot");
static_assert(offsetof(ServerPlayerHolster, m_holsterTime) == 0x6aa0, "Holster time");
extern "C" {
    extern RandomStream g_RandomStream_14241D000;
    extern ServerGlobals* g_Globals_14D4EC368;
    extern ServerEntInfo g_ServerEntList_14241F1A8[];
    bool Sub_140FEAB90(void* wep);
    void Sub_14100F060(void* wep, bool a, bool b);
    void Sub_141020A80(void* wep, float* outMin, float* outMax, void* player);
    bool Sub_140B531B0(void* player, int32_t slot);
    void Sub_140B53D70(void* player, void* wep);
    void Sub_140CB7110(void* sub, int32_t a, int32_t b);
}
}
// @decomp va=0x14102fbb0 symbol=ServerPlayer_HolsterWep_14102FBB0 status=cleaned name=ServerPlayer_HolsterWep subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerPlayer_HolsterWep_14102FBB0(ServerPlayerHolster* self, ServerWepHolster* wep)
{
    int32_t slot = wep->m_slot2754;
    Inventory* arr = self->vtbl->GetInventory(self);
    void* current = [](uint32_t handle) -> void* {
        if (handle == 0xffffffffu) goto invalid;
        {
            const auto* entry = PointerOps::ThroughSimd(&g_ServerEntList_14241F1A8[uint16_t(handle)]);
            if (entry->serial != int32_t(handle >> 16)) goto invalid;
            return entry->pEntity;
        }
    invalid:
        return nullptr;
    }(_mm_cvtsi128_si32(_mm_cvtsi32_si128(arr->m_hWeapons[slot])));
    if (current == wep)
    {
        if ((static_cast<uint32_t>(wep->m_state1234) - 5u) <= 1u || Sub_140FEAB90(wep) || wep->m_b1551)
            Sub_14100F060(wep, true, true);
        float minT, maxT;
        Sub_141020A80(wep, &minT, &maxT, self);
        float delay = g_RandomStream_14241D000.methods->RandomFloat(&g_RandomStream_14241D000, minT, maxT);
        float next = delay + g_Globals_14D4EC368->curtime;
        if (wep->m_f11f8 != next)
        {
            int16_t idx = wep->m_edictIndex;
            if (idx != -1)
                _InterlockedOr16(g_Globals_14D4EC368->edictFlags + idx + 32, 0x200);
            wep->m_f11f8 = next;
        }
        if (Sub_140B531B0(self, slot))
            Sub_140B53D70(self, wep);
        Sub_140CB7110(self->m_sub5d28, 0, 0);
    }
    auto globals = g_Globals_14D4EC368;
    _WriteBarrier();
    self->m_deployTime = 0.0f;
    self->m_holsterTime = PointerOps::ThroughSimd(globals)->curtime;
    self->m_flags5bf8 |= 0x6000u;
}
