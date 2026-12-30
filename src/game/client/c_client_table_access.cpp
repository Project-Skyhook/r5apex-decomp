#include "tier0/platform.h"

// @decomp va=0x14071bb10 symbol=Client_GetValue_14071BB10 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE u32 Client_GetValue_14071BB10(const u8* self)
{
    return *reinterpret_cast<const u32*>(self + 0xC0);
}

extern "C" void ClientTable_RegisterAll_73b5d0();

// @decomp va=0x14073b5c0 symbol=ClientTable_Register status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientTable_Register()
{
    ClientTable_RegisterAll_73b5d0();
}

extern "C" void Datacenters_SelectBest(s32 index);

// @decomp va=0x140789570 symbol=Client_SelectDatacenter status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_SelectDatacenter(s32 index)
{
    Datacenters_SelectBest(index);
}

// @decomp va=0x1407ef280 symbol=Client_CopyField34 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void Client_CopyField34(const u8* src, u8* dst)
{
    *reinterpret_cast<u16*>(dst + 0x34) = *reinterpret_cast<const u16*>(src + 0x20);
}

// @decomp va=0x1407ef290 symbol=Client_CopyField30 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void Client_CopyField30(const u8* src, u8* dst)
{
    *reinterpret_cast<u32*>(dst + 0x30) = *reinterpret_cast<const u32*>(src + 0x20);
}

// @decomp va=0x1408eb4b0 symbol=Client_KeyHash status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE u64 Client_KeyHash(const u64* key)
{
    return *key >> 10;
}

// @decomp va=0x1408eb4c0 symbol=Client_KeyEqual status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_KeyEqual(const u64* lhs, const u64* rhs)
{
    return *lhs == *rhs;
}
