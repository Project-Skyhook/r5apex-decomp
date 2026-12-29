// Source Engine: Serializes typed property variants into a packed byte buffer.

#include "tier0/platform.h"

#include <string.h>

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

    FORCEINLINE void Write(T value)
    {
        *reinterpret_cast<T*>(data + pos) = value;
        pos += sizeof(T);
    }
};
}

// @decomp va=0x14021b270 symbol=WriteStoredProperty_14021B270 status=cleaned name=WriteStoredProperty_14021B270 subsys=engine_core
extern "C" DECOMP_NOINLINE void WriteStoredProperty_14021B270(const Variant* value, Buffer* __restrict buffer, bool compact, int bits)
{
    switch (value->type)
    {
    case 0:
        if (compact && bits > 0)
        {
            if (bits < 8)
            {
                buffer->Write<signed char>(value->number);
                break;
            }
            if (bits < 16)
            {
                buffer->Write<short>(value->number);
                break;
            }
        }
    case 1:
    case 5:
    case 8:
    case 9:
        buffer->Write<int>(value->number);
        break;
    case 2:
        for (int i = 0; i < 3; ++i)
            buffer->Write<float>(value->floats[i]);
        break;
    case 3:
        buffer->Write<float>(value->floats[0]);
        buffer->Write<float>(value->floats[1]);
        break;
    case 4:
    {

        const char* str = value->text;
        u16 len = static_cast<u16>(strlen(str) + 1);
        buffer->Write<u16>(len);
        memcpy(buffer->data + buffer->pos, str, len);
        buffer->pos += len;
        break;
    }
    case 6:
        buffer->Write<float>(value->floats[0]);
        buffer->Write<float>(value->floats[1]);
        buffer->Write<float>(value->floats[2]);
        buffer->Write<float>(value->floats[3]);
        break;
    case 7:
        buffer->Write<s64>(value->wide);
        break;
    }
}
