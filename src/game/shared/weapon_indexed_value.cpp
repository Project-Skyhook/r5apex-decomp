#include "tier0/platform.h"

extern "C" void DevWarning_8ddb70(const char*, ...);

namespace
{
template<int Offset> struct NetworkInt
{
    int value;
    FORCEINLINE void Set(int next)
    {
        if (value != next)
        {
            u8* owner = reinterpret_cast<u8*>(this) - Offset;
            using Notify = void (*)(u8*, int*);
            reinterpret_cast<Notify>(**reinterpret_cast<void***>(owner))(owner, &value);
            value = next;
        }
    }
};
struct Entity
{
    u8 reserved[0x12d4];
    NetworkInt<0x7c> first;
    NetworkInt<0x80> second;
    NetworkInt<0x84> third;
};
}

// @decomp va=0x141020390 size=119 symbol=SetIndexedValue_141020390 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetIndexedValue_141020390(Entity* self, int index, int value)
{
    if (unsigned(index) <= 2)
    {
        switch (index)
        {
        case 1: self->second.Set(value); break;
        case 2: self->third.Set(value); break;
        default: self->first.Set(value); break;
        }
    }
    else
        DevWarning_8ddb70("Invalid index #%d.", index);
}
