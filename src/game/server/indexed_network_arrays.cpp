// Server indexed networked array element setters.
#include "tier0/platform.h"
#include <intrin.h>

namespace IndexedNetworkArrays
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
using namespace IndexedNetworkArrays;

// @decomp va=0x140c03680 symbol=SetNetworkElement_140C03680 status=cleaned name=SetNetworkElement subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkElement_140C03680(u8* entity, int index, float value)
{
    if (unsigned(index) <= 12)
    {
        float& field = reinterpret_cast<float*>(entity + 0xc1c)[index];
        if (reinterpret_cast<volatile u32&>(field) != reinterpret_cast<u32&>(value))
        {
            float updated = value;
            if (NetworkStateChanged(entity))
                updated = static_cast<volatile float&>(value);
            field = updated;
        }
    }
    else
        Warn_1408DDB70("Given index %d is not in range [0,%d).\n", index, 13);
}

// @decomp va=0x140c03700 symbol=SetNetworkElement_140C03700 status=cleaned name=SetNetworkElement subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkElement_140C03700(u8* entity, int index, int value)
{
    SetElement<0xc50, 13>(entity, index, value);
}

// @decomp va=0x140c03770 symbol=SetNetworkElement_140C03770 status=cleaned name=SetNetworkElement subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkElement_140C03770(u8* entity, int index, float value)
{
    if (unsigned(index) <= 12)
    {
        float& field = reinterpret_cast<float*>(entity + 0xc84)[index];
        if (reinterpret_cast<volatile u32&>(field) != reinterpret_cast<u32&>(value))
        {
            float updated = value;
            if (NetworkStateChanged(entity))
                updated = static_cast<volatile float&>(value);
            field = updated;
        }
    }
    else
        Warn_1408DDB70("Given index %d is not in range [0,%d).\n", index, 13);
}
