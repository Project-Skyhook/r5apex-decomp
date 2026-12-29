// Source Engine filesystem: CStdioFile::FS_fwrite implementation.
#include "tier0/platform.h"
#include <stdio.h>

struct StdioFile
{
    void* vtable;
    FILE* stream;
};

// @decomp va=0x14038e4d0 symbol=StdioFile_Write_14038E4D0 status=cleaned name=CStdioFile::FS_fwrite subsys=files_and_rpak
extern "C" DECOMP_NOINLINE size_t StdioFile_Write_14038E4D0(StdioFile* self, const byte* data, size_t length)
{
    const size_t block = 0x40000;
    if (length > block)
    {
        size_t remaining = length;
        size_t total = 0;
        while (remaining)
        {
            size_t bytes = remaining < block ? remaining : block;
            total += fwrite(data, 1, bytes, self->stream);
            remaining -= bytes;
            data += bytes;
        }
        return total;
    }
    return fwrite(data, 1, length, self->stream);
}
