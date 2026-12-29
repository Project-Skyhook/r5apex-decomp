// Filesystem: implements MaterialPoolHandle, CompareFileNames, AssignResourceHandle, FileSystemGetStat.
#include "tier0/platform.h"
extern "C" u8 g_MaterialPool_1635C7990[];
extern "C" int strcmp(const char*, const char*);
extern "C" void* GetResource_1403EF6E0(int, int, int);
extern "C" int FileStat_1411BA30C(const char*, void*);
// @decomp va=0x1403b4270 symbol=MaterialPoolHandle status=cleaned name=MaterialPoolHandle subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u16 MaterialPoolHandle(const u8* self)
{
    return 0x8000 | u16(u64(self - g_MaterialPool_1635C7990) >> 8);
}
// @decomp va=0x140393a80 symbol=CompareFileNames status=cleaned name=CompareFileNames subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CompareFileNames(const char* const* a, const char* const* b)
{
    return strcmp(*a, *b);
}
// @decomp va=0x1403abd80 symbol=AssignResourceHandle status=cleaned name=AssignResourceHandle subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AssignResourceHandle(void** out, int id)
{
    *out = GetResource_1403EF6E0(id, 0, 2);
}
// @decomp va=0x14038e380 symbol=FileSystemGetStat status=cleaned name=FileSystemGetStat subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int FileSystemGetStat(void*, const char* path, void* out)
{
    u64 local[6];
    if (!path)
        return -1;
    return FileStat_1411BA30C(path, out ? out : local);
}
