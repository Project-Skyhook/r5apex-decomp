// @decomp-flags /fp:precise
// Source Engine: Server weapon, combat, and entity helper routines (< 400 B).
#include "tier0/platform.h"
#include <intrin.h>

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
    void Sub_141013010(void* a, void* b, bool c, bool d);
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

// @decomp va=0x141013120 symbol=Sub_141013120 status=cleaned name=sub_141013120 subsys=weapons_and_combat
extern "C" void Sub_141013120(void* a, void* b)
{
    Sub_141013010(a, b, false, true);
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
