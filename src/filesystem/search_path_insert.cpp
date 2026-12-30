#include "tier0/platform.h"
#include <string.h>

extern "C" void AppendVector_14038D620(void*, s32);
extern "C" void FilePath_Initialize_38BEC0(void*);

struct FilePathElem
{
    u8 raw[0x30];
};
struct FilePathVec
{
    FilePathElem* data;
    u8 pad[0x10];
    s32 size;
};

// @decomp va=0x14038d480 symbol=FilePathVec_InsertAt status=cleaned name=FilePathVec_InsertAt subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 FilePathVec_InsertAt(FilePathVec* vec, s32 pos)
{
    AppendVector_14038D620(vec, 1);
    s32 remain = vec->size - pos - 1;
    s64 n = remain;
    if (n > 0)
        memmove(&vec->data[pos + 1], &vec->data[pos], static_cast<size_t>(n) * sizeof(FilePathElem));
    FilePath_Initialize_38BEC0(&vec->data[pos]);
    return pos;
}
