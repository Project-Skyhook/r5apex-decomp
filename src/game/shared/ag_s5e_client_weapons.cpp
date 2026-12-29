// @decomp-flags /fp:precise
// Source Engine: Client weapon, combat, and entity helper routines (< 400 B).
#include "tier0/platform.h"

namespace
{
struct PtrWrap_9EEC50
{
    uint8_t pad_0000[0x20];
    int32_t m_val20;
};

struct Outer_9EEC50
{
    PtrWrap_9EEC50* m_p0;
};

struct EventSink_A6BE50
{
    void** vtbl;
};

struct NodeWithOwner_A6BE50
{
    uint8_t pad_0000[0x4];
    int32_t m_type4;
    uint8_t pad_0008[0x410];
    void* m_pData418;
};

struct DataMapDesc_S5E
{
    const char* m_pName;
    const char* m_pName2;
    void* m_p2;
    void* m_p3;
    uint8_t pad_0020[0x50];
    void* m_p70;
};

struct SubList_AA81E0
{
    uint8_t pad_0000[0x10];
    uint16_t* m_pItems;
    uint8_t pad_0018[0x8];
    uint32_t m_count;
    uint8_t pad_0024[0x4];
}; // size 0x28

struct Container_AA81E0
{
    uint8_t pad_0000[0x50];
    void (*m_fn50)(uint16_t*, uint32_t, uint32_t);
    uint8_t pad_0058[0x28];
    SubList_AA81E0* m_pSubLists; // 0x80
    uint8_t pad_0088[0x2c];
    uint16_t m_u16_b4;           // 0xb4
};

struct ClientGlobals_S5E
{
    uint8_t pad_0000[0x28];
    float curtime28;
};

struct WeaponDataFlag_S5E
{
    uint8_t pad_0000[0x277];
    uint8_t m_b277;
};

struct PlayerInput_S5E
{
    uint8_t pad_0000[0x25dc];
    uint32_t m_btn25dc;
    uint8_t pad_25e0[0x4];
    uint32_t m_btn25e4;
};

struct ClientWeaponCharge_S5E
{
    uint8_t pad_0000[0x1310];
    float m_f1310;              // 0x1310
    uint8_t pad_1314[0x8c];
    float m_f13a0;              // 0x13a0
    uint8_t m_b13a4;            // 0x13a4
    uint8_t m_b13a5;            // 0x13a5
    uint8_t pad_13a6[0x86];
    float m_f142c;              // 0x142c
    uint8_t pad_1430[0x23c];
    int32_t m_i166c;            // 0x166c
    int32_t m_i1670;            // 0x1670
    uint8_t pad_1674[0x44];
    WeaponDataFlag_S5E* m_pData16b8; // 0x16b8
    uint8_t pad_16c0[0x1e4];
    int32_t m_i18a4;            // 0x18a4
    uint8_t pad_18a8[0x149];
    uint8_t m_b19f1;            // 0x19f1
    uint8_t pad_19f2[0xfce];
    int32_t m_i29c0;            // 0x29c0
    uint8_t pad_29c4[0x88];
    int32_t m_i2a4c;            // 0x2a4c
};
} // namespace

extern "C"
{
    extern uint8_t g_DataDesc_14233A790;
    extern uint8_t g_DataDesc_14233BFA0;
    extern uint8_t g_ZiplineEndInit_16A2FEEEC;
    extern uint8_t g_Zero_141324120;
    extern uint8_t g_BaseMap_141F30CF0;
    extern EventSink_A6BE50* g_EventSink_1693EF480;
    extern ClientGlobals_S5E* g_pClientGlobals_14171F448;

    void Sub_140AA7B30(void* self);
    float GetTotal_140A58FB0(void* self);
    float GetTime_140A43E70(void* self);
}

// @decomp va=0x1409e7830 symbol=GetDataDesc_1409E7830 status=cleaned name=sub_1409e7830 subsys=weapons_and_combat
extern "C" void* GetDataDesc_1409E7830()
{
    return &g_DataDesc_14233A790;
}

// @decomp va=0x140a6de60 symbol=GetOffset30A_140A6DE60 status=cleaned name=sub_140a6de60 subsys=weapons_and_combat
extern "C" void* GetOffset30A_140A6DE60(uint8_t* self)
{
    return self + 0x30a;
}

// @decomp va=0x1409eec50 symbol=EqWrappedVal_1409EEC50 status=cleaned name=sub_1409eec50 subsys=weapons_and_combat
extern "C" bool EqWrappedVal_1409EEC50(Outer_9EEC50* a, Outer_9EEC50* b)
{
    return a->m_p0->m_val20 == b->m_p0->m_val20;
}

// @decomp va=0x140a6be50 symbol=NotifySinkFalse_140A6BE50 status=cleaned name=sub_140a6be50 subsys=weapons_and_combat
extern "C" void NotifySinkFalse_140A6BE50(NodeWithOwner_A6BE50* self)
{
    if (g_EventSink_1693EF480 && self->m_type4 == 2)
    {
        reinterpret_cast<void (*)(void*, void*, bool)>(g_EventSink_1693EF480->vtbl[2])(
            g_EventSink_1693EF480, self->m_pData418, false);
    }
}

// @decomp va=0x140a0bc90 symbol=C_ZiplineEnd_InitDataMap_140A0BC90 status=cleaned name=sub_140a0bc90 subsys=weapons_and_combat
extern "C" void C_ZiplineEnd_InitDataMap_140A0BC90()
{
    if (!g_ZiplineEndInit_16A2FEEEC)
    {
        DataMapDesc_S5E* desc = reinterpret_cast<DataMapDesc_S5E*>(&g_DataDesc_14233BFA0);
        g_ZiplineEndInit_16A2FEEEC = 1;
        desc->m_p2 = &g_Zero_141324120;
        const char* name = "C_ZiplineEnd";
        desc->m_pName = name;
        desc->m_pName2 = name;
        desc->m_p3 = &g_BaseMap_141F30CF0;
        desc->m_p70 = nullptr;
    }
}

// @decomp va=0x140aa81e0 symbol=GatherSubItems_140AA81E0 status=cleaned name=sub_140aa81e0 subsys=weapons_and_combat
extern "C" void GatherSubItems_140AA81E0(Container_AA81E0* self, const uint16_t* indices, uint32_t count)
{
    uint16_t buf[2048];
    Sub_140AA7B30(self);
    uint32_t total = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        SubList_AA81E0* entry = &self->m_pSubLists[indices[i]];
        for (uint32_t j = 0; j < entry->m_count; ++j)
        {
            buf[total++] = entry->m_pItems[j];
        }
    }
    self->m_fn50(buf, total, self->m_u16_b4);
}

// @decomp va=0x140a43320 symbol=UpdateWeaponChargeInput_140A43320 status=cleaned name=sub_140a43320 subsys=weapons_and_combat
extern "C" void UpdateWeaponChargeInput_140A43320(ClientWeaponCharge_S5E* self, PlayerInput_S5E* input)
{
    if (!self->m_b19f1)
        return;

    float cur = g_pClientGlobals_14171F448->curtime28;
    if (self->m_i18a4 > 0 && self->m_i2a4c > 0)
        cur = self->m_f1310;

    uint32_t btn = (self->m_i29c0 == 1) ? 0x30000u : 1u;
    if (input->m_btn25e4 & btn)
    {
        if (!self->m_pData16b8->m_b277 && (input->m_btn25dc & btn))
        {
            float rem;
            if (self->m_i18a4 != 0)
            {
                int32_t left = self->m_i166c - self->m_i1670;
                rem = GetTotal_140A58FB0(self) * static_cast<float>(left);
            }
            else
            {
                rem = GetTime_140A43E70(self);
            }
            if (0.25f - rem >= 0.0f)
            {
                self->m_b13a5 = 1;
                self->m_f142c = (rem + cur) + 0.1f;
            }
        }
        if (self->m_f13a0 == 0.0f)
            self->m_f13a0 = cur;
        return;
    }

    if (self->m_b13a4)
        self->m_b13a4 = 0;
    if (self->m_f13a0 != 0.0f)
        self->m_f13a0 = 0.0f;
}
