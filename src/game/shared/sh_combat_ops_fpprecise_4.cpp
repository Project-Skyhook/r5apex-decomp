// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// --- Merged from sh_combat_ops_fpprecise_16.cpp ---
namespace ag_u0 {
// Source Engine: Client weapon, combat, and entity helper routines (< 400 B).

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

// @decomp va=0x140a6be20 symbol=ShowViewportPanel_140A6BE20 status=cleaned name=ShowViewportPanel subsys=weapons_and_combat
extern "C" void ShowViewportPanel_140A6BE20(NodeWithOwner_A6BE50* self)
{
    if (g_EventSink_1693EF480 && self->m_type4 == 2)
    {
        reinterpret_cast<void (*)(void*, void*, bool)>(g_EventSink_1693EF480->vtbl[2])(
            g_EventSink_1693EF480, self->m_pData418, true);
    }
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
} // namespace ag_u0

// --- Merged from sh_combat_ops_fpprecise_17.cpp ---
namespace ag_u1 {
// Source Engine: Server weapon, combat, and entity helper routines (< 400 B).

namespace
{
struct EdictTable_S5E
{
    uint8_t pad_0000[0x40];
    int16_t flags[1];
};

struct ServerGlobals_S5E
{
    uint8_t pad_0000[0x10];
    float curtime;
    uint8_t pad_0014[0x64];
    EdictTable_S5E* edictFlags;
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

struct FloatPair_F85340
{
    uint8_t pad_0000[0x8];
    float m_f08;
};

struct FloatArg_F85340
{
    uint8_t pad_0000[0xc];
    float m_f0c;
};

struct ScaleEnt_F85340
{
    FloatPair_F85340* m_p0;
};

struct RangeEnt_F85440
{
    uint8_t pad_0000[0x4c];
    float m_minSq4c;
    float m_maxSq50;
    float m_x54;
    float m_y58;
    float m_z5c;
};

struct PosArg_F85440
{
    uint8_t pad_0000[0x8];
    float m_x08;
    float m_y0c;
    float m_z10;
};

struct ServerEnt_S5E
{
    void** vtbl;
    uint8_t pad_0008[0x30];
    void* m_pThink38;          // 0x38
    uint8_t pad_0040[0x18];
    int16_t m_entIdx;          // 0x58
    uint8_t pad_005a[0xab6];
    uint8_t m_bB10;            // 0xb10
    uint8_t pad_0b11[0xf];
    int32_t m_iB20;            // 0xb20
    uint8_t pad_0b24[0x34];
    float m_fB58;              // 0xb58
    uint8_t pad_0b5c[0x1a];
    uint8_t m_bB76;            // 0xb76
    uint8_t pad_0b77[0xa09];
    int32_t m_energyCost1580;  // 0x1580
    uint8_t pad_1584[0x5c4];
    int32_t m_i1b48;           // 0x1b48
};
} // namespace

extern "C"
{
    extern ServerGlobals_S5E* g_pGlobals_14D4EC368;
    extern uint8_t g_DataDesc_1427CF320;
    extern uint8_t g_ZiplineEndInit_16A358719;
    extern uint8_t g_Zero_141324120;
    extern uint8_t g_BaseMapA_1423A29D0;
    extern uint8_t g_BaseMapB_1423A31D8;

    void Error_1408DDB70(const char* fmt, ...);
    void Sub_141010FC0(void* a, void* b, void* c, bool d);
    void ServerWeapon_SetClipWithCooldown_141013010(u8* weapon, int count, bool checkLess, bool resetCooldown);
    void Sub_1410101C0(void* a, const char* name, void* c, void* d);
    void Sub_140FBB600(void* a, void* ent, void* c, void* d);
    void RegisterDataMap_1410987F0(uint64_t hash, void* desc);
    void SetNextThink_140B5CEC0(void* self, float time, int32_t ctx);
    void Sub_140FBFB40(void* self);
}

static inline void MarkEntityDirty_S5E(ServerEnt_S5E* self)
{
    int16_t idx = self->m_entIdx;
    if (idx != -1)
    {
        _InterlockedOr16(&g_pGlobals_14D4EC368->edictFlags->flags[idx], 0x200);
    }
}

// @decomp va=0x1410111f0 symbol=Sub_1410111F0 status=cleaned name=sub_1410111f0 subsys=weapons_and_combat
extern "C" void Sub_1410111F0(void* a, void* b, void* c)
{
    Sub_141010FC0(a, b, c, false);
}

// @decomp va=0x141013120 symbol=Sub_141013120 status=cleaned name=SetWeaponPrimaryClipCountAbsolute_Script subsys=weapons_and_combat
extern "C" void Sub_141013120(u8* weapon, int count)
{
    ServerWeapon_SetClipWithCooldown_141013010(weapon, count, false, true);
}

// @decomp va=0x1410105c0 symbol=PlayWeaponSoundChecked_1410105C0 status=cleaned name=sub_1410105c0 subsys=weapons_and_combat
extern "C" void PlayWeaponSoundChecked_1410105C0(void* a, const char* name, void* c, void* d)
{
    if (!name || name[0] == '\0')
    {
        Error_1408DDB70("Null string for sound");
        return;
    }
    Sub_1410101C0(a, name, c, d);
}

// @decomp va=0x141018770 symbol=SmartAmmo_TrackEntityB_141018770 status=cleaned name=sub_141018770 subsys=weapons_and_combat
extern "C" void SmartAmmo_TrackEntityB_141018770(void* a, void* ent, void* c, void* d)
{
    if (!ent)
    {
        Error_1408DDB70("SmartAmmo_TrackEntity(): no entity given.\n");
        return;
    }
    Sub_140FBB600(a, ent, c, d);
}

// @decomp va=0x140f81440 symbol=SetFlagB76_140F81440 status=cleaned name=sub_140f81440 subsys=weapons_and_combat
extern "C" void SetFlagB76_140F81440(ServerEnt_S5E* self)
{
    if (self->m_bB76 != 1)
    {
        MarkEntityDirty_S5E(self);
        self->m_bB76 = 1;
    }
}

// @decomp va=0x140f85340 symbol=ScaleMetric_140F85340 status=cleaned name=sub_140f85340 subsys=weapons_and_combat
extern "C" float ScaleMetric_140F85340(ScaleEnt_F85340* self, FloatArg_F85340* arg)
{
    return (arg->m_f0c * 0.001f) * self->m_p0->m_f08;
}

// @decomp va=0x140fcea60 symbol=CZiplineEnd_InitDataMap_140FCEA60 status=cleaned name=sub_140fcea60 subsys=weapons_and_combat
extern "C" void CZiplineEnd_InitDataMap_140FCEA60()
{
    if (!g_ZiplineEndInit_16A358719)
    {
        DataMapDesc_S5E* desc = reinterpret_cast<DataMapDesc_S5E*>(&g_DataDesc_1427CF320);
        g_ZiplineEndInit_16A358719 = 1;
        desc->m_p2 = &g_Zero_141324120;
        const char* name = "CZiplineEnd";
        desc->m_pName = name;
        desc->m_pName2 = name;
        desc->m_p3 = &g_BaseMapA_1423A29D0;
        desc->m_p70 = &g_BaseMapB_1423A31D8;

        uint64_t hash = 0;
        for (const char* s = name; *s; ++s)
        {
            hash = 0x401 * (hash + static_cast<int64_t>(*s));
            hash ^= (hash >> 6);
        }
        RegisterDataMap_1410987F0(hash, desc);
    }
}

// @decomp va=0x140f826d0 symbol=DeactivateVortexThink_140F826D0 status=cleaned name=sub_140f826d0 subsys=weapons_and_combat
extern "C" void DeactivateVortexThink_140F826D0(ServerEnt_S5E* self)
{
    if (self->m_bB10 != 0)
    {
        MarkEntityDirty_S5E(self);
        self->m_bB10 = 0;
    }
    ServerGlobals_S5E* g = g_pGlobals_14D4EC368;
    self->m_pThink38 = nullptr;
    SetNextThink_140B5CEC0(self, g->curtime, 0);
}

// @decomp va=0x140f85440 symbol=CheckRange3D_140F85440 status=cleaned name=sub_140f85440 subsys=weapons_and_combat
extern "C" bool CheckRange3D_140F85440(RangeEnt_F85440* self, PosArg_F85440* pos)
{
    float dx = pos->m_x08 - self->m_x54;
    float dy = pos->m_y0c - self->m_y58;
    float dz = pos->m_z10 - self->m_z5c;
    float d2 = (dy * dy + dx * dx) + dz * dz;
    if (d2 > self->m_maxSq50)
        return false;
    return !(self->m_minSq4c > d2);
}

// @decomp va=0x140fc1950 symbol=VortexForceStartFade_140FC1950 status=cleaned name=sub_140fc1950 subsys=weapons_and_combat
extern "C" void VortexForceStartFade_140FC1950(ServerEnt_S5E* self)
{
    if (self->m_bB10 != 1)
    {
        MarkEntityDirty_S5E(self);
        self->m_bB10 = 1;
    }
    if (self->m_iB20 != 0)
    {
        MarkEntityDirty_S5E(self);
        self->m_iB20 = 0;
    }
    ServerGlobals_S5E* g = g_pGlobals_14D4EC368;
    *reinterpret_cast<uint32_t*>(&self->m_fB58) = *reinterpret_cast<uint32_t*>(&g->curtime);
    self->m_pThink38 = reinterpret_cast<void*>(&Sub_140FBFB40);
    SetNextThink_140B5CEC0(self, g->curtime, 0);
}

// @decomp va=0x141013840 symbol=GetWeaponField1B48_141013840 status=cleaned name=sub_141013840 subsys=weapons_and_combat
extern "C" int32_t GetWeaponField1B48_141013840(ServerEnt_S5E* self)
{
    return self->m_i1b48;
}

// @decomp va=0x141013850 symbol=SetWeaponEnergyCost_141013850 status=cleaned name=sub_141013850 subsys=weapons_and_combat
extern "C" void SetWeaponEnergyCost_141013850(ServerEnt_S5E* self, int32_t cost)
{
    if (cost < 0)
    {
        Error_1408DDB70("Can't set weapon energy cost to %i. Negative not allowed\n", cost);
        return;
    }
    if (self->m_energyCost1580 != cost)
    {
        MarkEntityDirty_S5E(self);
        self->m_energyCost1580 = cost;
    }
}
} // namespace ag_u1

// --- Merged from sh_combat_ops_fpprecise_18.cpp ---
namespace ag_u2 {
// Client weapon cooldown query helper.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

#define DECOMP_NOINLINE __declspec(noinline)

struct ClientEntInfo_w3e_pr {
    void* pEntity;
    s32 serial;
    u8 pad0c[0x14];
};

struct ClientWepCooldown_w3e_pr {
    u8 pad00[0x1300];
    u32 m_hOwner;       // +0x1300
    u8 pad1304[0x8e0];
    f32 m_f1be4;        // +0x1be4
    f32 m_f1be8;        // +0x1be8
    u8 pad1bec[0x704];
    f32 m_f22f0;        // +0x22f0
    f32 m_f22f4;        // +0x22f4
};

extern "C" {
    extern ClientEntInfo_w3e_pr g_ClientEntList_w3e_pr[];
}

static __forceinline void* ClientLookup_w3e_pr(u32 h) {
    if (h == 0xFFFFFFFFu) {
        return nullptr;
    }
    ClientEntInfo_w3e_pr* p = &g_ClientEntList_w3e_pr[static_cast<u16>(h)];
    if (p->serial != static_cast<s32>(h >> 16)) {
        return nullptr;
    }
    return p->pEntity;
}

// @decomp va=0x140a57080 size=145 status=cleaned symbol=ClientWep_GetCooldown_w3e
extern "C" DECOMP_NOINLINE f32 ClientWep_GetCooldown_w3e(ClientWepCooldown_w3e_pr* self) {
    void* owner = ClientLookup_w3e_pr(self->m_hOwner);
    if (owner && reinterpret_cast<bool(*)(void*)>((*reinterpret_cast<void***>(owner))[0x598 / 8])(owner) &&
        self->m_f22f0 >= 0.0f) {
        return (self->m_f22f4 > 0.0f) ? self->m_f22f4 : self->m_f22f0;
    }
    return (self->m_f1be8 > 0.0f) ? self->m_f1be8 : self->m_f1be4;
}
} // namespace ag_u2
