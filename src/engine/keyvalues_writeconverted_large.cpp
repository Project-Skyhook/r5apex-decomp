// Source Engine: Writes an escaped/converted KeyValues string to a filesystem stream.
#include "tier0/platform.h"
#include <malloc.h>
#include <string.h>

namespace
{
struct Key
{
    byte pad[0x29];
    bool escapes;
};
struct FileSystem
{
    virtual void Slot0() = 0;
    virtual int Write(const void*, size_t, void*) = 0;
};
extern "C" void Put_14047EC90(void*, const void*, size_t);
}

// @decomp va=0x140473a50 symbol=WriteConvertedString_140473A50 status=cleaned name=WriteConvertedString subsys=engine_core
extern "C" DECOMP_NOINLINE void WriteConvertedString_140473A50(Key* key, FileSystem* fs, void* file, void* buffer, const char* text)
{
    ptrdiff_t length = strlen(text);
    char* output = static_cast<char*>(_alloca((length + 1) * 2));
    ptrdiff_t j = 0;
    for (ptrdiff_t i = 0; i <= length; ++i)
    {
        if (text[i] == '"')
            output[j++] = '\\';
        else if (key->escapes && text[i] == '\\')
            output[j++] = '\\';
        output[j++] = text[i];
    }

    size_t bytes = strlen(output);
    if (fs)
        fs->Write(output, bytes, file);
    if (buffer)
        Put_14047EC90(buffer, output, bytes);
}
