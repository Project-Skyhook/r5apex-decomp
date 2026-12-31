// @decomp-flags /favor:AMD64
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
extern "C" byte* ClientObj62B7_Ctor(byte*);

template<class T>
static FORCEINLINE T& Field(byte* entity, size_t offset)
{
    return *reinterpret_cast<T*>(entity + offset);
}

extern "C" byte VTable_1413CE760[];
extern "C" byte VTable_1413DEB18[];
extern "C" byte VTable_1413DE008[];
extern "C" byte VTable_1413CE710[];
extern "C" byte VTable_1413CB078[];
extern "C" byte VTable_1413E3330[];
}

// @decomp va=0x1406483a0 symbol=ConstructStatueProp_1406483A0 status=cleaned name=ConstructStatueProp subsys=client_entities
extern "C" byte* ConstructStatueProp_1406483A0(byte* self)
{
    ClientObj62B7_Ctor(self);
    Field<byte>(self, 0x754) = 2;
    Field<void*>(self, 0x0) = VTable_1413CE760;
    Field<void*>(self, 0x10) = VTable_1413DEB18;
    Field<void*>(self, 0x18) = VTable_1413DE008;
    Field<void*>(self, 0x20) = VTable_1413CE710;
    Field<void*>(self, 0x28) = VTable_1413CB078;
    Field<void*>(self, 0x1300) = VTable_1413E3330;

    u64 cleared;
    _addcarry_u64(0, 0, 0, &cleared);
    Field<u32>(self, 0x98) |= 0x800;
    Field<u64>(self, 0x778) = cleared;
    std::memcpy(self + 0x130c, &cleared, sizeof(cleared));
    Field<byte>(self, 0x130a) = cleared;
    Field<u64>(self, 0x1318) = 0;

    Field<byte>(self, 0x1314) = 1;
    Field<byte>(self, 0x1315) = 0;
    return PointerOps::ThroughCarry(PointerOps::ThroughSimd(self));
}
