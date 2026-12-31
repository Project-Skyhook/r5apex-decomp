#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "game/server/entity_handle_lookup.h"
#include "tier0/index_bits.h"

namespace
{
using ServerHandles::g_EntInfoList_14241F1A8;

struct Entity
{
    void* methods;
    u32 handle;
};

static FORCEINLINE Entity* Resolve(u32 handle)
{
    return handle != ~0u && g_EntInfoList_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? reinterpret_cast<Entity*>(g_EntInfoList_14241F1A8[u16(handle)].entity) : nullptr;
}
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

extern "C" bool BaseTitanTest_140EBCAB0(byte*, Entity*);
extern "C" bool IsWeaponLockActive_1410314B0(byte*);
extern "C" byte* g_TitanMinMass_1427D52C8;

}

// @decomp va=0x141031690 size=232 symbol=TitanCanCollide_141031690 status=cleaned name=CNPC_Titan::vfunc_477 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TitanCanCollide_141031690(byte* self, Entity* other)
{
    if (!BaseTitanTest_140EBCAB0(self, other))
        return false;
    if (IsWeaponLockActive_1410314B0(self) && other == Resolve(Field<u32>(self, 0x6ac4)))
        return false;
    u32 handle = Field<u32>(self, 0x6ac0);
    const u32 index = IndexOps::ThroughCarry(handle);
    Entity* driver = nullptr;
    if (handle != ~0u)
    {
        const auto& entry = PointerOps::ThroughCarry(g_EntInfoList_14241F1A8)[static_cast<u16>(index)];
        if (entry.serial == (handle >> 16))
            driver = reinterpret_cast<Entity*>(entry.entity);
    }
    if (other == driver)
        return false;

    auto entity = reinterpret_cast<byte*>(other);
    if (entity[0x308] != 7)
        return true;
    auto physics = Field<byte*>(entity, 0x3b8);
    if (!physics)
        return true;
    float minMass = Field<float>(g_TitanMinMass_1427D52C8, 0x68);
    using GetMass = float (*)(byte*);
    return (*reinterpret_cast<GetMass**>(physics))[0xd0 / 8](physics) > minMass;
}
