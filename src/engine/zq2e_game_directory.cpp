#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" bool HasGameInfo_140449EA0(const char*);
extern "C" bool StripLastDir_14047D180(char*, size_t);
extern "C" char* FindString_14047C870(const char*, const char*);
extern "C" int Format_1401DBD00(char*, const char*, ...);
extern "C" void Delete_14117FCF0(void*, size_t);

FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}

struct PathBuffer
{
    char* data;
    PathBuffer() : data(static_cast<char*>(Memory()->Alloc(512))) {}
    ~PathBuffer()
    {
        Memory()->Free(data);
        Delete_14117FCF0(nullptr, 1);
    }
};

FORCEINLINE bool Search(char* path, bool bubble)
{
    do
    {
        if (HasGameInfo_140449EA0(path))
            return true;
    } while (bubble && StripLastDir_14047D180(path, 512));
    return false;
}
}

// @decomp va=0x140449fb0 symbol=FindGameInfoDirectory status=cleaned name=FindGameInfoDirectory subsys=engine_core
extern "C" DECOMP_NOINLINE int FindGameInfoDirectory(char* __restrict path, int, bool bubble)
{
    PathBuffer buffer;
    char* copy = buffer.data;
    strncpy(copy, path, 512);
    copy[511] = 0;
    const size_t length = u64(copy) > u64(copy) + 512 ? 0 : 512;
    u64 remaining;
    _addcarry_u64(0, 0, length, &remaining);
    char* p = copy;
    if (remaining)
    {
        do
        {
            if (*p == '\\')
                *p = '/';
            ++p;
        } while (_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(p - copy))) < length);
    }

    int status = 0;
    if (!Search(path, bubble))
    {
        strncpy(path, copy, 512);
        path[511] = 0;
        char* content = FindString_14047C870(path, "/content/");
        if (content)
        {
            Format_1401DBD00(content, "/game/");
            memmove(content + 6, content + 9, 503 - (content - path));
        }
        if (!content || !Search(path, bubble))
            status = 1;
    }
    return status;
}
