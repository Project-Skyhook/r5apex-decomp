// Client entities (< 200 B): list tracking, move completion, encoding, and collection helpers.
#include "tier0/platform.h"
#include <string.h>

namespace AgW1cC2Promoted
{

struct Entry683
{
    u8 pad00[0x20];
    void* ptr;
};

struct List683
{
    u8 pad00[0x10];
    Entry683* data;
    u8 pad18[0x10];
    s32 count;
};

struct Vec3
{
    float x, y, z;
};

struct MoveData717
{
    u32 pad00;
    u32 f04;
    u8 pad08[0x1c];
    u32 f24;
    u8 pad28[0x50];
    Vec3 vec78;
    u8 pad84[0x94];
    Vec3 vec118;
    Vec3 vec124;
};

struct Out86F
{
    u64 offset;
    void* buf;
};

struct EntVtbl627
{
    u8 pad00[0x550];
    void* (*Check550)(void* self);
};

struct SubVtbl5EC
{
    u8 pad00[0x58];
    void* (*GetHdr)(void* self);
};

struct EngineVtbl643
{
    u8 pad00[0xa70];
    s32 (*GetTick)(void* self);
};

struct EngineObj643
{
    EngineVtbl643* vtbl;
};

struct EntVtbl643
{
    u8 pad00[0x3a0];
    void (*SetTime)(void* self, float t);
};

struct HandleEntry
{
    void* ptr;
    u32 serial;
    u32 pad0C;
    u8 pad10[0x10];
};

extern "C"
{
    extern HandleEntry g_HandleTable_141F33F58[];
    extern u8* g_Cvar627_142346888;
    extern EngineObj643* g_Engine_14D415040;
    extern u8* g_Globals_14171F448;

    void Remove683_1409045F0(List683* list, void* ptr, s32 a, s32 b, u8 c, u8 d);
    u64 Encode86F_140A25FB0(void* src, u32* outBuf);
    void FinishMoveA_14061EF30(u8* player, Vec3* v);
    void FinishMoveB_14061E9A0(u8* player, Vec3* v);
    bool Check5EC_1405F5580(u8* self);
    void InitModel_1407CA870(u8* self);
    void UpdateVm_140629380(u8* self);
    void BaseInit_14061E8E0(u8* self);
}

static DECOMP_FORCEINLINE u8* ResolveHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    HandleEntry* e = &g_HandleTable_141F33F58[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return static_cast<u8*>(e->ptr);
}

} // namespace AgW1cC2Promoted

using namespace AgW1cC2Promoted;

// @decomp va=0x140683c70 symbol=RemoveTracked683_140683C70 status=cleaned name=sub_140683c70 subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveTracked683_140683C70(u8* self)
{
    void* ptr = *reinterpret_cast<void**>(self + 0x19d8);
    if (!ptr)
        return;
    List683* list = reinterpret_cast<List683*>(self + 0x820);
    for (s32 i = 0; i < list->count; ++i)
    {
        if (ptr == list->data[i].ptr)
        {
            Remove683_1409045F0(list, ptr, 0, 0, 0, 1);
            *reinterpret_cast<u32*>(self + 0x1a20) = 0xffffffffu;
            self[0x19e0] = 0;
            return;
        }
    }
}

// @decomp va=0x14086fea0 symbol=AppendEncoded86F_14086FEA0 status=cleaned name=sub_14086fea0 subsys=client_entities
extern "C" DECOMP_NOINLINE Out86F* AppendEncoded86F_14086FEA0(const u8* self, Out86F* out, void* src)
{
    u8* buf = *reinterpret_cast<u8* const*>(self + 0x3068);
    if (!buf)
    {
        out->offset = 0;
        out->buf = nullptr;
        return out;
    }
    u32 tmp[3] = { 0xffffffffu, 0xffffffffu, 0xffffffffu };
    u64 n = Encode86F_140A25FB0(src, tmp);
    u32 pos = *reinterpret_cast<u32*>(buf + 0x12c);
    out->offset = pos;
    out->buf = buf;
    memcpy(buf + (static_cast<u64>(pos) + 0x71u) * 2, tmp, n * 2);
    *reinterpret_cast<u32*>(buf + 0x12c) += static_cast<u32>(n);
    return out;
}

// @decomp va=0x140717aa0 symbol=CPrediction_FinishMove_140717AA0 status=cleaned name=CPrediction::FinishMove subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_FinishMove_140717AA0(void* unused, u8* player, void* cmd, MoveData717* mv)
{
    (void)unused;
    (void)cmd;
    *reinterpret_cast<u32*>(player + 0x08) = mv->f04;
    FinishMoveA_14061EF30(player, &mv->vec124);
    FinishMoveB_14061E9A0(player, &mv->vec118);
    *reinterpret_cast<float*>(player + 0x309c) = mv->vec118.x;
    *reinterpret_cast<float*>(player + 0x30a0) = mv->vec118.y;
    *reinterpret_cast<float*>(player + 0x30a4) = mv->vec118.z;
    *reinterpret_cast<u32*>(player + 0x1a3c) = mv->f24;
    *reinterpret_cast<float*>(player + 0x2a0c) = mv->vec78.x;
    *reinterpret_cast<float*>(player + 0x2a10) = mv->vec78.y;
    *reinterpret_cast<float*>(player + 0x2a14) = mv->vec78.z;
}

// @decomp va=0x1405ec1c0 symbol=SharedCollect5EC_1405EC1C0 status=cleaned name=shared_vfunc_5ec1c0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SharedCollect5EC_1405EC1C0(u8* self, void** out, s32 maxOut)
{
    if (Check5EC_1405F5580(self))
    {
        u8* list = *reinterpret_cast<u8**>(self + 0xb88);
        s32 i = 0;
        for (; i < *reinterpret_cast<s32*>(list) && i < maxOut; ++i)
        {
            out[i] = *reinterpret_cast<void**>(list + i * 0x28 + 0x18);
            list = *reinterpret_cast<u8**>(self + 0xb88);
        }
        return i;
    }
    void* p = *reinterpret_cast<void**>(self + 0x778);
    if (p && maxOut > 0)
    {
        out[0] = p;
        return 1;
    }
    return 0;
}

// @decomp va=0x140627120 symbol=C_BaseViewModel_vfunc109_140627120 status=cleaned name=C_BaseViewModel::vfunc_109 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_BaseViewModel_vfunc109_140627120(u8* self)
{
    if (!*reinterpret_cast<void**>(self + 0x10e0))
    {
        u8* sub = self + 0x10;
        if ((*reinterpret_cast<SubVtbl5EC**>(sub))->GetHdr(sub))
            InitModel_1407CA870(self);
    }
    if (!*reinterpret_cast<void**>(self + 0x10e0))
        return;
    if (*reinterpret_cast<s32*>(g_Cvar627_142346888 + 0x6c) == 0)
    {
        u8* owner = ResolveHandle(*reinterpret_cast<u32*>(self + 0x16d8));
        if (!owner || !(*reinterpret_cast<EntVtbl627**>(owner))->Check550(owner))
            return;
    }
    UpdateVm_140629380(self);
}

// @decomp va=0x140643380 symbol=C_ParticleSystem_vfunc22_140643380 status=cleaned name=C_ParticleSystem::vfunc_22 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ParticleSystem_vfunc22_140643380(u8* self)
{
    BaseInit_14061E8E0(self);
    if (self[0x9f1])
    {
        u8* base = self - 0x18;
        EntVtbl643* vtbl = *reinterpret_cast<EntVtbl643**>(base);
        s32 tick = g_Engine_14D415040->vtbl->GetTick(g_Engine_14D415040);
        vtbl->SetTime(base, static_cast<float>(tick) * *reinterpret_cast<float*>(g_Globals_14171F448 + 0x44));
    }
}
