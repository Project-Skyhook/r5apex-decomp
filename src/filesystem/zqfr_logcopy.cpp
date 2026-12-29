// Filesystem: logs a file copy path relative to the current working directory.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct FileSystem
{
    byte pad[0x160];
    void* log;
    bool debug;
};
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
extern "C" char* Cwd_1411BA754(char*, ptrdiff_t);
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);

static FORCEINLINE int Upper(int c)
{
    return c >= 'a' && c <= 'z' ? c - 32 : c;
}
static FORCEINLINE bool SamePrefix(const char* a, const char* b, size_t count)
{
    while (count--)
    {
        int left = *a++, right = *b++;
        if (left != right)
        {
            left = Upper(left);
            right = Upper(right);
            if (left != right)
                return false;
        }
        if (!left)
            break;
    }
    return true;
}
}

// @decomp va=0x140386180 symbol=LogFileCopy_140386180 status=cleaned name=LogFileCopy subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void LogFileCopy_140386180(FileSystem* self, const char* path)
{
    if (!self->log)
        return;
    char current[512];
    Cwd_1411BA754(current, 511);
    size_t used = strlen(current);
    size_t count = 1;
    if (used + count >= sizeof(current))
        count = sizeof(current) - used - 1;
    if (count)
        Append_1411C1A80(current, "\\", count)[511] = 0;
    size_t len = strlen(current);
    u64 n;
    _addcarry_u64(0, len, 0, &n);
    if (!SamePrefix(current, path, n))
        return;
    char dest[512];
    strcpy(dest, "%fs_target%\\");
    strcat(dest, path + len);
    char command[1024];
    Format_14047CBE0(command, sizeof(command), "copy \"%s\" \"%s\"\n", path, dest);
    char directory[512];
    CopyText_1411BD6D0(directory, dest, sizeof(directory));
    directory[511] = 0;
    ptrdiff_t i = strlen(directory) - 1;
    if (i > 0)
    {
        while (directory[i] != '\\' && directory[i] != '/' && --i > 0)
        {
        }
        directory[i] = 0;
    }
    PrintStream_1401DBCB0(self->log, "mkdir \"%s\"\n", directory);
    PrintStream_1401DBCB0(self->log, "%s", command);
}
