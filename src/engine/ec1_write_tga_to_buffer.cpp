// Source Engine engine: WriteTgaToBuffer implementation.
#include "tier0/platform.h"

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
};
struct PixelFormat
{
    const char* name;
    u8 bytesPerPixel;
    u8 reserved[6];
    u8 flags;
};
extern "C" PixelFormat g_PixelFormats_141716900[];
extern "C" void Tabs_1401C7E70(Buffer*);
extern "C" void PutChar_1401C8240(Buffer*, byte);
extern "C" void PutShort_1401C7F70(u16, Buffer*);
extern "C" void ConvertExternalBuffer_140269550(Buffer*, ptrdiff_t);
extern "C" void EnsureByteCapacity_1401C78E0(Buffer*, ptrdiff_t);
extern "C" bool ConvertPixels_1401B7510(const void*, int, void*, int, int, int, u32, u32);
extern "C" void AddNullTermination_14047F070(Buffer*, ptrdiff_t);

static FORCEINLINE void PutHeaderByte(Buffer* buffer, byte value)
{
    if ((buffer->flags & 1) && buffer->put &&
        (buffer->data - buffer->offset)[buffer->put - 1] == '\n')
    {
        Tabs_1401C7E70(buffer);
    }
    PutChar_1401C8240(buffer, value);
}
}

// @decomp va=0x1401c7ff0 symbol=WriteTgaToBuffer_1401C7FF0 status=cleaned name=WriteTgaToBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE bool WriteTgaToBuffer_1401C7FF0(const void* pixels, Buffer* buffer, int width, int height, int inputFormat)
{
    constexpr int BGR888 = 3;
    PutHeaderByte(buffer, 0);
    PutHeaderByte(buffer, 0);
    PutHeaderByte(buffer, 2);
    PutShort_1401C7F70(0, buffer);
    PutShort_1401C7F70(0, buffer);
    PutHeaderByte(buffer, 0);
    PutShort_1401C7F70(0, buffer);
    PutShort_1401C7F70(0, buffer);
    PutShort_1401C7F70(u16(width), buffer);
    PutShort_1401C7F70(u16(height), buffer);
    PutHeaderByte(buffer, 24);
    PutHeaderByte(buffer, 32);

    const auto& format = g_PixelFormats_141716900[BGR888 + 1];
    const int bytesPerPixel = format.flags & 1 ? 0 : format.bytesPerPixel;
    const ptrdiff_t bytes = bytesPerPixel * width * height;
    const ptrdiff_t dataEnd = buffer->put + bytes;
    ptrdiff_t required = dataEnd + 1;
    if (buffer->grow < 0)
    {
        if ((buffer->flags & 2) && buffer->capacity < required)
            ConvertExternalBuffer_140269550(buffer, 0);
        else
            required = dataEnd;
    }
    EnsureByteCapacity_1401C78E0(buffer, required);
    byte* output = buffer->data - buffer->offset + buffer->put;
    if (!ConvertPixels_1401B7510(pixels, inputFormat, output, BGR888, width, height, 0, 0))
        return false;
    const ptrdiff_t end = buffer->put + bytes;
    buffer->putOverflow(buffer, ~end);
    buffer->put = end;
    AddNullTermination_14047F070(buffer, end);
    return true;
}
