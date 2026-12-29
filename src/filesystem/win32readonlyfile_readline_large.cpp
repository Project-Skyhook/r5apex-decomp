// Source Engine filesystem: CWin32ReadOnlyFile::FS_fgets implementation.
#include "tier0/platform.h"
#include <string.h>

struct ReadOnlyFile
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual int Eof() = 0;
    virtual s64 Read(char*, s64, s64) = 0;
    s64 position;
};

// @decomp va=0x14038efc0 symbol=Win32ReadOnlyFile_ReadLine_14038EFC0 status=cleaned name=CWin32ReadOnlyFile::FS_fgets subsys=files_and_rpak
extern "C" DECOMP_NOINLINE char* Win32ReadOnlyFile_ReadLine_14038EFC0(ReadOnlyFile* file, char* dest, s64 size)
{
    if (file->Eof())
        return nullptr;
    s64 start = file->position;
    s64 bytes = file->Read(dest, size, size);
    if (!bytes)
        return nullptr;
    dest[bytes < size - 1 ? bytes : size - 1] = 0;
    char* end = strchr(dest, '\n');
    if (end)
        *++end = 0;
    else
        end = dest + (bytes < size - 1 ? bytes : size - 1);
    file->position = start + (end - dest) + 1;
    return dest;
}
