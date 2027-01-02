#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

struct TextBuffer { char* value; };

// @decomp va=0x140395530 symbol=CompactText_140395530 status=cleaned name=CompactText subsys=files_and_rpak
extern "C" DECOMP_NOINLINE size_t CompactText_140395530(size_t sourceSize, TextBuffer bufferInput)
{

    char* buffer = bufferInput.value;
    char last = 0;
    char* output = buffer;
    const uintptr_t base = reinterpret_cast<uintptr_t>(buffer);
    const uintptr_t end = reinterpret_cast<uintptr_t>(PointerOps::ThroughCarry(buffer)) + sourceSize;
    const size_t length = base > end ? 0 : sourceSize;
    size_t written = sourceSize;
    char* input = buffer;
    if (!length)
        return written;
    do
    {
        if (last == '\r' && *input == '\n')
        {
            --output;
            --written;
        }
        last = *input++;
        *output++ = last;
    } while (static_cast<size_t>(input - PointerOps::ThroughCarry(buffer)) < length);
    return written;
}
