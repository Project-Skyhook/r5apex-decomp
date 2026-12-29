// Source Engine: Deserializes typed property variants from a packed byte buffer.

#include "tier0/platform.h"

namespace
{
struct Variant
{
    union
    {
        int number;
        float floats[4];
        const char* text;
        s64 wide;
    };
    int type;
};

struct Buffer
{
    byte* data;
    unsigned size, pos;

    template<class T>
    FORCEINLINE T Read()
    {
        T result = *reinterpret_cast<const T*>(data + pos);
        pos += sizeof(T);
        return result;
    }
};
}

// @decomp va=0x14021b0e0 symbol=ReadStoredProperty_14021B0E0 status=cleaned name=ReadStoredProperty_14021B0E0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ReadStoredProperty_14021B0E0(Buffer* __restrict buffer, Variant* value, bool compact, int bits)
{
    switch (value->type)
    {
    case 0:
        if (compact && bits > 0)
        {
            if (bits < 8)
            {
                value->number = buffer->Read<signed char>();
                break;
            }
            if (bits < 16)
            {
                value->number = buffer->Read<short>();
                break;
            }
        }
    case 1:
    case 5:
    case 8:
    case 9:
        value->number = buffer->Read<int>();
        break;
    case 2:
        value->floats[0] = buffer->Read<float>();
        value->floats[1] = buffer->Read<float>();
        value->floats[2] = buffer->Read<float>();
        break;
    case 3:
        for (int i = 0; i < 2; ++i)
            value->floats[i] = buffer->Read<float>();
        break;
    case 4:
    {
        u16 len = buffer->Read<u16>();
        unsigned index = buffer->pos;
        buffer->pos += len;
        value->text = reinterpret_cast<const char*>(buffer->data + index);
        break;
    }
    case 6:
        value->floats[0] = buffer->Read<float>();
        value->floats[1] = buffer->Read<float>();
        value->floats[2] = buffer->Read<float>();
        value->floats[3] = buffer->Read<float>();
        break;
    case 7:
        value->wide = buffer->Read<s64>();
        break;
    }
}
