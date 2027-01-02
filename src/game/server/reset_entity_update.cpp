#include "game/server/entity_handle_cast.h"
#include "tier0/wide_bits.h"
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace EntityUpdate
{
struct ChangeHandler
{
    virtual void Notify(void* field) = 0;
};
extern "C" byte* globals_14D4EC368;

template<typename T>
static FORCEINLINE T& Field(byte* object, size_t offset)
{
    return *reinterpret_cast<T*>(object + offset);
}

template<typename T>
static FORCEINLINE void Set(byte* self, size_t offset, const T& value, size_t owner = 0x6888)
{
    T& field = Field<T>(self, offset);
    if (field != value)
    {
        reinterpret_cast<ChangeHandler*>(reinterpret_cast<uintptr_t>(&field) - (offset - owner))->Notify(&field);
        field = value;
    }
}

}
using namespace EntityUpdate;

// @decomp va=0x140dda3a0 size=673 symbol=ResetEntityUpdate_140DDA3A0 status=cleaned name=sub_140dda3a0 subsys=server_and_world
extern "C" void ResetEntityUpdate_140DDA3A0(byte* __restrict self, byte* entity)
{
    u32& handle = Field<u32>(self, 0x6890);
    auto current = ServerHandles::ResolveEntity<void>(handle);
    if (current != entity)
    {
        reinterpret_cast<ChangeHandler*>(self + 0x6888)->Notify(&handle);
        if (entity)
            handle = Field<u32>(entity, 8);
        else
            handle = ~0u;
    }
    Set(self, 0x6894, 0.3f);
    Set(self, 0x6898, 0.3f);
    Set(self, 0x689c, 0.3f);
    Set(self, 0x68a0, byte(0));
    u64 storeAt = 0;
    for (int i = 0; i < 6; ++i)
    {
        auto ptr = self + 0x68a8 + WideOps::ThroughCarry(sizeof(int) * i);
        auto& value = Field<int>(self + WideOps::ThroughSimd(storeAt), 0x68a8);
        reinterpret_cast<ChangeHandler*>(self + 0x6888)->Notify(ptr);
        value = 0;
        storeAt += sizeof(int);
    }
    Set(self, 0x68c0, 0);
    Set(self, 0x68c4, byte(0));
    Set(self, 0x68c5, byte(0));
    Set(self, 0x68c8, -1.0f);
    Set(self, 0x68cc, 0.3f);
    if (Field<int>(self, 0x68d8) < Field<int>(globals_14D4EC368, 0x40))
    {
        Set(self, 0x68d0, int((Field<u32>(self, 0x68d4) + 1u) & 15u));
        Field<int>(self, 0x68d8) = Field<int>(globals_14D4EC368, 0x40);
    }
}
