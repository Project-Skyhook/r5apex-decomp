// Source Engine filesystem: CFileSystem_Stdio::GetOptimalIoConstraints implementation.
#include "tier0/platform.h"

namespace FileAlignment {
struct Archive {
    struct Methods {
        void* reserved[9];
        u64 (*baseOffset)(Archive*);
    }* ops;
};
struct Member {
    u64 start;
    u64 cursor;
    Archive* archive;
};
struct Handle {
    u8 pad[16];
    Member* member;
    int packIndex;
};
extern "C" bool SupportsAlignedIo_14038DC60();
extern "C" u64 SectorSize_14038CEB0(Handle*);
}
using namespace FileAlignment;

// @decomp va=0x14038dda0 symbol=FileSystem_GetOptimalIoConstraints_38DDA0 status=cleaned name=CFileSystem_Stdio::GetOptimalIoConstraints subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool FileSystem_GetOptimalIoConstraints_38DDA0(void*, Handle* file, u64* offset, u64* size, u64* buffer)
{
    u64 alignment;
    if (file && file->packIndex == -1 && SupportsAlignedIo_14038DC60() &&
        (alignment = SectorSize_14038CEB0(file)) != 0)
    {
        Member* member = file->member;
        if (member && (member->archive->ops->baseOffset(member->archive) + member->start) % alignment)
            alignment = 1;
    }
    else
        alignment = 1;
    if (offset)
        *offset = alignment;
    if (size)
        *size = alignment;
    if (buffer)
        *buffer = alignment;
    return alignment > 1;
}
