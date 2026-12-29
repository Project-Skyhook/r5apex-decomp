// @decomp-ltcg
// Client entities (< 200 B): LTCG functions with interprocedural callee stubs.
#include "tier0/platform.h"

namespace AgW1cLtcg
{

struct GlobalsLtcg
{
    u8 pad00[0x10];
    float curtime;
};

struct Ent24Vtbl
{
    u8 pad00[0x328];
    void (*OnChange)(void* self);
};

struct Ent24
{
    Ent24Vtbl* vtbl;
};

extern "C"
{
    extern s32 g_nRangeIdA_1685A5058;
    extern s32 g_nRangeIdB_16859D658;
    extern GlobalsLtcg* g_pGlobals_14171F448;
    extern u32* g_pClassFlags_141720698;
    extern u8 g_Vtbl8A5_1414523B0;
    extern u8 g_Vtbl8A5_14144EC20;
    extern u8 g_Vtbl8A5_1414521B0;
    extern u8 g_Vtbl8A5_141451430;
    extern u8 g_Vtbl8A5_14144CED8;

    void Player_PrePostThink_140623050(u8* self);
    void BaseDtor8A5_1405B8F00(u8* self);
    void Edict_ClearBit_Inner_1405C8870(u16 id);
}

static DECOMP_NOINLINE void Player_CopyState_14042E410(u8* dst, u8* src)
{
    *reinterpret_cast<u32*>(dst) = *reinterpret_cast<u32*>(src);
}

static DECOMP_NOINLINE void Float_QueryRange_14089D7C0(void* self, s32 id, float* mn, float* mx, u8 f)
{
    static volatile float sink;
    sink = *mn + *mx + static_cast<float>(id + f);
    if (mn)
        *mn = static_cast<float>(id);
    if (mx)
        *mx = static_cast<float>(f);
    (void)self;
}

static DECOMP_NOINLINE void Float_ApplyRange_1408A0680(float v, float e)
{
    static volatile float sink;
    sink = v + e;
}

static DECOMP_NOINLINE void FreeSlot8A5_1405C8870(u8* self, u16 id)
{
    (void)self;
    Edict_ClearBit_Inner_1405C8870(id);
}

extern "C" __declspec(dllexport) void AgW1cKeep_Player_CopyState_14042E410(u8* dst, u8* src)
{
    Player_CopyState_14042E410(dst, src);
}

extern "C" __declspec(dllexport) void AgW1cKeep_Float_Range_14089D7C0(void* self, s32 id, float* mn, float* mx, u8 f)
{
    Float_QueryRange_14089D7C0(self, id, mn, mx, f);
    Float_ApplyRange_1408A0680(0.0f, 1.0f);
}

extern "C" __declspec(dllexport) void AgW1cKeep_FreeSlot8A5_1405C8870(u8* self, u16 id)
{
    FreeSlot8A5_1405C8870(self, id);
}

} // namespace AgW1cLtcg

using namespace AgW1cLtcg;

// @decomp va=0x140670650 symbol=C_Player_vfunc131_140670650 status=cleaned name=C_Player::vfunc_131 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Player_vfunc131_140670650(u8* self)
{
    Player_PrePostThink_140623050(self);
    if (self[0x3a93])
        Player_CopyState_14042E410(self + 0x2104, self + 0x1c58);
    self[0xa2e] = self[0xa2c];
}

// @decomp va=0x1408a0950 symbol=Float_UpdateRangeA_1408A0950 status=cleaned name=sub_1408a0950 subsys=client_entities
extern "C" DECOMP_NOINLINE void Float_UpdateRangeA_1408A0950(void* self)
{
    float minVal = 0.0f;
    float maxVal = 0.0f;
    Float_QueryRange_14089D7C0(self, g_nRangeIdA_1685A5058, &minVal, &maxVal, 0);
    Float_ApplyRange_1408A0680(minVal, 0.001f);
}

// @decomp va=0x1408a09a0 symbol=Float_UpdateRangeB_1408A09A0 status=cleaned name=sub_1408a09a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Float_UpdateRangeB_1408A09A0(void* self)
{
    float minVal = 0.0f;
    float maxVal = 0.0f;
    Float_QueryRange_14089D7C0(self, g_nRangeIdB_16859D658, &minVal, &maxVal, 0);
    Float_ApplyRange_1408A0680(minVal, 0.0f);
}

// @decomp va=0x1408a5870 symbol=Dtor8A5_1408A5870 status=cleaned name=sub_1408a5870 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* Dtor8A5_1408A5870(u8* self)
{
    BaseDtor8A5_1405B8F00(self);
    u16 id = *reinterpret_cast<u16*>(self + 0x742);
    *reinterpret_cast<void**>(self + 0x00) = &g_Vtbl8A5_1414523B0;
    *reinterpret_cast<void**>(self + 0x10) = &g_Vtbl8A5_14144EC20;
    *reinterpret_cast<void**>(self + 0x18) = &g_Vtbl8A5_1414521B0;
    *reinterpret_cast<void**>(self + 0x20) = &g_Vtbl8A5_141451430;
    *reinterpret_cast<void**>(self + 0x28) = &g_Vtbl8A5_14144CED8;
    if (id != 0xfffdu && id != 0xffffu)
        FreeSlot8A5_1405C8870(self, id);
    *reinterpret_cast<u16*>(self + 0x742) = 0xfffdu;
    return self;
}

// @decomp va=0x14088e7b0 symbol=DoorMover_Client_vfunc24_14088E7B0 status=cleaned name=DoorMover_Client::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE void DoorMover_Client_vfunc24_14088E7B0(u8* self)
{
    *reinterpret_cast<float*>(self + 0x7ac) = g_pGlobals_14171F448->curtime;
    u32* flags = reinterpret_cast<u32*>(reinterpret_cast<u8*>(g_pClassFlags_141720698) + 0x40);
    s32 idx = *reinterpret_cast<s32*>(self + 0x4d8);
    if ((flags[idx] & 0x100u) == 0 && *reinterpret_cast<u32*>(self + 0x3ec) != 0x100u)
    {
        *reinterpret_cast<u32*>(self + 0x3ec) = 0x100u;
        reinterpret_cast<Ent24*>(self)->vtbl->OnChange(self);
    }
    *reinterpret_cast<u32*>(self + 0x750) |= 1u;
    self[0x452] = 0;
    self[0x453] = 0;
}
