#include "search_path_types.h"
#include <string.h>

static FORCEINLINE FileSymbol::Path* Paths(FilePathVec* vec)
{
    return reinterpret_cast<FileSymbol::Path*>(vec->m_Memory.m_pMemory);
}

// @decomp va=0x14038d480 symbol=FilePathVec_InsertAt status=cleaned name=FilePathVec_InsertAt subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 FilePathVec_InsertAt(FilePathVec* vec, s32 pos)
{
    AppendVector_14038D620(vec, 1);
    s32 remain = vec->m_Size - pos - 1;
    s64 n = remain;
    if (n > 0)
        memmove(&Paths(vec)[pos + 1], &Paths(vec)[pos], static_cast<size_t>(n) * sizeof(FileSymbol::Path));
    FilePath_Initialize_38BEC0(&Paths(vec)[pos]);
    return pos;
}
