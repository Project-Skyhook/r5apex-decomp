#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Entry
{
    const char* name;
    int next;
    int reserved;
};
struct Table
{
    byte pad[8];
    int* buckets;
    byte unused[16];
    unsigned count;
    Entry* entries;
    byte tail[32];
};
struct Paths
{
    Table directories, files;
    volatile long lock;
};
union Handle
{
    unsigned value;
    struct { u16 directory, file; };
};

extern "C" bool V_RemoveDotSlashes_14047D2E0(char*, char);
extern "C" void WaitForRead_1404631F0(volatile long*);
extern "C" unsigned HashAligned_14046CB70(const char*);
extern "C" unsigned HashUnaligned_14046CC50(const char*);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

static FORCEINLINE int Find(Table& table, const char* name)
{
    auto hash = ((u64)name & 3) ? HashUnaligned_14046CC50 : HashAligned_14046CB70;
    int index = table.buckets[(int)(hash(name) % table.count)];
    while (index && CompareType((const byte*)table.entries[index].name, (const byte*)name))
        index = table.entries[index].next & 0xffffff;
    return index;
}
}

// @decomp va=0x140480740 symbol=FindFileNameHandle_140480740 status=cleaned name=FindFileNameHandle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE unsigned FindFileNameHandle_140480740(Paths* paths, const char* name)
{
    if (!name)
        return 0;
    char path[260], directory[260], file[260];
    strncpy(path, name, sizeof(path));
    path[259] = 0;
    V_RemoveDotSlashes_14047D2E0(path, 92);
    _strlwr(path);

    size_t size = strlen(path);
    const char* p = path + (size ? size - 1 : 0);
    while (p != path && p[-1] != 92 && p[-1] != '/')
        --p;
    s64 length = p - path;
    length = length < 259 ? length : 259;
    memcpy(directory, path, length);
    directory[length] = 0;
    strncpy(file, path + strlen(directory), sizeof(file));
    file[259] = 0;

    Handle result;
    result.value = 0;
    long count;
    if ((paths->lock & 0x10000) ||
        (count = (u16)paths->lock, _InterlockedCompareExchange(&paths->lock, count + 1, count) != count))
        WaitForRead_1404631F0(&paths->lock);

    int dirIndex = Find(paths->directories, directory);
    int fileIndex = Find(paths->files, file);
    _InterlockedDecrement(&paths->lock);
    result.directory = dirIndex;
    result.file = fileIndex;
    if (result.directory && result.file)
        return result.value;
    return 0;
}
