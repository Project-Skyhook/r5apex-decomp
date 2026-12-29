// Source Engine filesystem exact-matched helpers (Wave 4G).
#include "tier0/platform.h"

namespace
{
struct FileStreamObj
{
    void** vtbl;
    void*  fp;
    void*  hFile;
};

struct ZipObj
{
    u8  pad_00[0x0c];
    u32 align;
    u8  b10;
    u8  b11;
    u8  pad_12[0x8e];
    u8  bA0;
};
} // namespace

extern "C" {
__declspec(dllimport) u32 __stdcall SetFilePointer(void* hFile, s32 lDistanceToMove, s32* lpDistanceToMoveHigh, u32 dwMoveMethod);
__declspec(dllimport) u32 __stdcall GetLastError(void);

s32 __cdecl sub_1411bd0e0(void* fp); // 0x1411bd0e0
}

// @decomp va=0x14038f410 symbol=CFileStream_Tell status=cleaned name=CFileStream::Tell subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 CFileStream_Tell(FileStreamObj* self)
{
    if (self->fp)
        return static_cast<s64>(sub_1411bd0e0(self->fp));
    union { s64 QuadPart; struct { u32 LowPart; s32 HighPart; }; } pos;
    pos.QuadPart = 0;
    pos.LowPart = SetFilePointer(self->hFile, 0, &pos.HighPart, 1);
    if (pos.LowPart == 0xffffffffu && GetLastError() != 0)
        pos.QuadPart = -1;
    return pos.QuadPart;
}

// @decomp va=0x1403926f0 symbol=CZip_vfunc_15 status=cleaned name=CZip::vfunc_15 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZip_vfunc_15(ZipObj* self, bool bEnable, u8 bFlag, u32 align)
{
    self->bA0 = 0;
    if (align == 0xffffffffu)
    {
        bEnable = false;
        self->bA0 = 1;
        align = 0;
    }
    self->b10 = bEnable ? 1 : 0;
    self->align = align;
    self->b11 = bFlag;
    if (!bEnable)
        self->align = 0;
    else if ((align & (align - 1)) != 0)
        self->align = 0;
}
