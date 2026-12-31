// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace SendBit
{
static FORCEINLINE int StageSize(int size)
{
    u32 bits;
    _addcarry_u32(0, static_cast<u32>(size), 0, &bits);
    return static_cast<int>(bits);
}

struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    const char* exclude;
    u8 reserved[8];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;
};
static_assert(sizeof(Property) == 136, "Send property layout");
static_assert(offsetof(Property, index) == 128, "Send property index offset");
}
using namespace SendBit;

// @decomp va=0x140e05ef0 size=232 symbol=SendBool_140E05EF0 status=cleaned name=SendPropBool subsys=server_and_world
extern "C" DECOMP_NOINLINE Property SendBool_140E05EF0(const char* name, int offset, int sizeInput, int flags, int encoding)
{
    unsigned sizeBits = static_cast<unsigned>(sizeInput);
    int size = static_cast<int>(sizeBits);
    Property prop;
    int kind = 0;
    Clear_14119FFD0(&prop, 0, offsetof(Property, index));
    prop.count = 1;
    prop.stride = -1;
    prop.encoding = 128;
    prop.index = -1;
    Proxy proxy = StageSize(size) == 1 ? Proxy_14034F770 : size == 2 ? Proxy_14034F780 : nullptr;
    if (size == 8)
        kind = 7;
    prop.type = kind;
    prop.size = size;
    prop.name = name;
    prop.offset = offset;
    prop.flags = flags | 1;
    prop.encoding = static_cast<byte>(encoding);
    prop.bits = 1;
    prop.proxy = proxy;
    if (proxy == Proxy_14034F770)
        prop.proxy = Proxy_14034F7A0;
    else if (proxy == Proxy_14034F780)
        prop.proxy = Proxy_14034F7B0;
    return prop;
}
