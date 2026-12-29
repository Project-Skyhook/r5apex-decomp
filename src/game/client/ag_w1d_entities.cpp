// Client entities (< 200 B): compact entity helpers, item lookup,
// client-only slot allocator, and vector forwarder.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW1dEntities
{

struct EntInfo
{
    u8* entity;
    u32 serial;
    u8 pad0C[0x14];
};

struct EHandle
{
    u16 index;
    u16 serial;
};

struct EntVtbl548
{
    u8 pad00[0x548];
    void (*Func548)(void* self);
};

struct Vec3
{
    float x, y, z;
};

struct ItemSysVtbl
{
    u8 pad00[0x70];
    u8* (*GetItem)(void* self, s32 idx);
};

struct ItemSys
{
    ItemSysVtbl* vtbl;
};

extern "C"
{
    extern EntInfo g_EntList_141F33F58[];
    extern EHandle g_LocalPlayer_14172E9CC;
    extern ItemSys* g_pSys771_14D4138F0;
    extern const char g_Str771_141411048[];
    extern Vec3 g_ZeroVec_167215060;
    extern u64 g_ClientEntBits_1681A0B00[128];

    void Warning_1408DDB70(const char* fmt, s32 idx);
    void Error_140464C60(const char* fmt);
    void Call7F9D20_1407F9D20(void* a, void* b, s32 c, s32 d, Vec3* v, u64 zero, s32 neg1, s32 neg2, u8 flag);
    bool ProxyBase_Init_1406E7910(void* self, void* mat, void* kv);
    float KV_GetFloat_140474A20(void* kv, const char* key, float defVal);
    const char* KV_GetString_140474AE0(void* kv, const char* key, const char* defVal);
    char* strncpy_1411BD6D0(char* dst, const char* src, size_t n);
}

struct CHoloSightOffsetProxy
{
    u8 m_pad00[0x20];
    float m_flHorizontalScalar;
    float m_flVerticalScalar;
    char m_szAttachment[260];
};

static DECOMP_FORCEINLINE u8* ResolveLocal()
{
    if (*reinterpret_cast<u32*>(&g_LocalPlayer_14172E9CC) != 0xffffffffu)
    {
        EntInfo* info = &g_EntList_141F33F58[g_LocalPlayer_14172E9CC.index];
        if (info->serial == g_LocalPlayer_14172E9CC.serial)
            return info->entity;
    }
    return nullptr;
}

} // namespace AgW1dEntities

using namespace AgW1dEntities;

// @decomp va=0x140609ba0 symbol=LocalPlayer_Call548_140609BA0 status=cleaned name=sub_140609ba0 subsys=client_entities
extern "C" DECOMP_NOINLINE void LocalPlayer_Call548_140609BA0()
{
    u8* local = ResolveLocal();
    reinterpret_cast<EntVtbl548*>(*reinterpret_cast<void**>(local))->Func548(local);
}

// @decomp va=0x140771f70 symbol=GetItemVec771_140771F70 status=cleaned name=sub_140771f70 subsys=client_entities
extern "C" DECOMP_NOINLINE Vec3 GetItemVec771_140771F70(s32 idx)
{
    if (idx >= 1)
    {
        Warning_1408DDB70(g_Str771_141411048, idx);
        return g_ZeroVec_167215060;
    }
    u8* item = g_pSys771_14D4138F0->vtbl->GetItem(g_pSys771_14D4138F0, idx);
    if (!item)
    {
        Warning_1408DDB70(g_Str771_141411048, idx);
        return g_ZeroVec_167215060;
    }
    return *reinterpret_cast<Vec3*>(item + 0xd0);
}

// @decomp va=0x1406167a0 symbol=AllocClientOnlySlot_1406167A0 status=cleaned name=sub_1406167a0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 AllocClientOnlySlot_1406167A0()
{
    for (s32 i = 0; i < 128; ++i)
    {
        u64 mask = g_ClientEntBits_1681A0B00[i];
        if (mask != ~0ULL)
        {
            u64 inv = ~mask;
            u32 bit = static_cast<u32>(__popcnt64((inv - 1) & ~inv));
            g_ClientEntBits_1681A0B00[i] = mask | (1ULL << bit);
            return -2 - (i * 64) - static_cast<s32>(bit);
        }
    }
    Error_140464C60("Too many client-only entities.\n");
    return -1;
}

// @decomp va=0x1406eadb0 symbol=CallWithZeroVec_1406EADB0 status=cleaned name=sub_1406eadb0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CallWithZeroVec_1406EADB0(void* a, void* b, s32, s32 d)
{
    Vec3 v = g_ZeroVec_167215060;
    Call7F9D20_1407F9D20(a, b, 7, d, &v, 0, -1, -1, 0);
}

// @decomp va=0x14073cf50 symbol=HoloSightOffsetProxy_Init_14073CF50 status=cleaned name=HoloSightOffsetProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool HoloSightOffsetProxy_Init_14073CF50(CHoloSightOffsetProxy* self, void* mat, void* kv)
{
    if (!ProxyBase_Init_1406E7910(self, mat, kv))
        return false;

    self->m_flHorizontalScalar = KV_GetFloat_140474A20(kv, "horizontalScalar", 0.5f);
    self->m_flVerticalScalar = KV_GetFloat_140474A20(kv, "verticalScalar", -0.5f);

    const char* attachment = KV_GetString_140474AE0(kv, "attachmentName", "");
    if (!attachment || !attachment[0])
        return false;

    char* dst = self->m_szAttachment;
    strncpy_1411BD6D0(dst, attachment, 260);
    dst[259] = '\0';
    return true;
}
