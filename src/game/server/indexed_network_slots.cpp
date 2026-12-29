// Server indexed networked slot element setters.
#include "tier0/platform.h"
#include <intrin.h>

namespace IndexedNetworkSlots
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
extern "C" void Warn_1408DDB70(const char*, ...);

static FORCEINLINE bool NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
    {
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
        return true;
    }
    return false;
}
template<size_t Offset, unsigned Count>
static FORCEINLINE void SetElement(u8* entity, int index, int& value)
{
    if (unsigned(index) <= (Count - 1))
    {
        int& field = reinterpret_cast<int*>(entity + Offset)[index];
        if (field != value)
        {
            int updated = value;
            if (NetworkStateChanged(entity))
                updated = static_cast<volatile int&>(value);
            field = updated;
        }
    }
    else
        Warn_1408DDB70("Given index %d is not in range [0,%d).\n", index, Count);
}

}
using namespace IndexedNetworkSlots;

// @decomp va=0x140c07740 symbol=SetNetworkElement_140C07740 status=cleaned name=SetNetworkElement subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkElement_140C07740(u8* entity, int index, float value)
{
    if (unsigned(index) <= 7)
    {
        float& field = reinterpret_cast<float*>(entity + 0xb98)[index];
        if (reinterpret_cast<volatile u32&>(field) != reinterpret_cast<u32&>(value))
        {
            float updated = value;
            if (NetworkStateChanged(entity))
                updated = static_cast<volatile float&>(value);
            field = updated;
        }
    }
    else
        Warn_1408DDB70("Given index %d is not in range [0,%d).\n", index, 8);
}

// @decomp va=0x140c077c0 symbol=SetNetworkElement_140C077C0 status=cleaned name=SetNetworkElement subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkElement_140C077C0(u8* entity, int index, int value)
{
    SetElement<0xbb8, 8>(entity, index, value);
}

// @decomp va=0x140c07830 symbol=SetNetworkElement_140C07830 status=cleaned name=SetNetworkElement subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkElement_140C07830(u8* entity, int index, float value)
{
    if (unsigned(index) <= 7)
    {
        float& field = reinterpret_cast<float*>(entity + 0xbd8)[index];
        if (reinterpret_cast<volatile u32&>(field) != reinterpret_cast<u32&>(value))
        {
            float updated = value;
            if (NetworkStateChanged(entity))
                updated = static_cast<volatile float&>(value);
            field = updated;
        }
    }
    else
        Warn_1408DDB70("Given index %d is not in range [0,%d).\n", index, 8);
}
