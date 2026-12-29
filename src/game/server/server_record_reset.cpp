// Server record reset helper.
#include "tier0/platform.h"

namespace
{
template<typename T>
FORCEINLINE T& Field(u8* object, size_t offset)
{
    return *reinterpret_cast<T*>(object + offset);
}
}

// @decomp va=0x140c73860 symbol=ResetServerRecord_140C73860 status=cleaned name=ResetServerRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetServerRecord_140C73860(u8* object)
{
    Field<u8>(object, 0x6f8) = 0;
    Field<u64>(object, 0x4550) = 0;
    Field<volatile u16>(object, 2) = 0;
    Field<u8>(object, 4) = 0;
    Field<u8>(object, 6) = 0;
    Field<u16>(object, 0x258) = 0;
    Field<u32>(object, 0x270) = 0;
    Field<u16>(object, 0x27f) = 0;
    Field<u8>(object, 0x281) = 0;
    Field<u32>(object, 0x288) = 0;
    Field<u64>(object, 0x294) = 0;
    Field<u64>(object, 0x29c) = 0;
    Field<u32>(object, 0x2a4) = 0;
    Field<int>(object, 0x12f8) = 1;
    Field<int>(object, 0x25c) = -1;
    Field<float>(object, 0x260) = 1.0f;
    Field<u8>(object, 0x279) = 1;
    Field<u8>(object, 0x27a) = 0;
    Field<u8>(object, 0x27c) = 1;
    Field<u8>(object, 0x2a8) = 1;
    Field<u8>(object, 0x2a9) = 0;
    Field<float>(object, 0x2ac) = 2.0f;
    const char** names = reinterpret_cast<const char**>(object + 0x2b0);
    names[13] = names[12] = names[11] = names[10] = names[9] = names[8] = names[7] =
        names[6] = names[5] = names[4] = names[3] = names[2] = names[1] = names[0] = "";
    Field<int>(object, 0x320) = 0;
    Field<int>(object, 0x688) = 0;
    Field<int>(object, 0x4580) = 0;
    Field<u64>(object, 0x4588) = 0;
    Field<u64>(object, 0x4590) = 0;
    Field<u64>(object, 0x4598) = 0;
    Field<u64>(object, 0x6a6) = 0;
    Field<u64>(object, 0x6ae) = 0;
    Field<u64>(object, 0x6b6) = 0;
    Field<u64>(object, 0x6be) = 0;
    Field<u64>(object, 0x6c6) = 0;
    Field<u64>(object, 0x6ce) = 0;
    Field<u64>(object, 0x6d6) = 0;
    Field<u64>(object, 0x6de) = 0;
    Field<u32>(object, 0x6e6) = 0;
    Field<u64>(object, 0x4578) = 0;
}
