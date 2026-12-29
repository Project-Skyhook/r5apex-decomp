// @decomp-flags /GA /fp:precise
// @decomp-remove-flags /GT /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct History
{
    byte reserved[0x1040];
    double time[512];
    double frame[512];
};
struct CommandLine
{
    struct Methods
    {
        void* pad[11];
        int (*Find)(CommandLine*, const char*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* read;
        int (*Write)(FileSystem*, const void*, s64, void*);
        void* (*Open)(FileSystem*, const char*, const char*, const char*, int);
        void (*Close)(FileSystem*, void*);
    }* methods;
};
struct Interfaces { void* primary; FileSystem files; };
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct Buffer
{
    char* data;
    s64 capacity, grow;
    int size;

    Buffer()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setzero_si128());
        grow = 0;
        size = 0;
    }
    ~Buffer()
    {
        size = 0;
        if (grow >= 0 && data)
            Memory()->Free(data);
    }
};
extern "C" History g_History_14D3F7F20;
extern "C" double g_FrameTime_14D3FBF60;
extern "C" int g_Previous_14D3FBF68, g_Current_14D3FBF6C, g_Next_14D3FBF70;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_HasCommandLine_167208B0D;
extern "C" Interfaces* g_FS_14D40B390;
extern "C" bool g_Error_1696CC562, g_First_1427D7D10;
extern "C" double Time_140466C00();
extern "C" s64 Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);
extern "C" void Grow_1401C8320(Buffer*, s64);

static FORCEINLINE void Append(Buffer& buffer, const char* text, int length)
{
    int offset = buffer.size;
    if (length)
    {
        int end = _mm_cvtsi128_si32(_mm_cvtsi32_si128(offset)) + length;
        s64 delta = end - buffer.capacity;
        if (delta > 0)
            Grow_1401C8320(&buffer, delta);
        buffer.size += length;
        s64 count = buffer.size - offset - _mm_cvtsi128_si32(_mm_cvtsi32_si128(length));
        if (count > 0 && length > 0)
            MoveBytes_14119E100(buffer.data + end, buffer.data + offset, count);
    }
    MoveBytes_14119E100(buffer.data + offset, text, length);
}
}

// @decomp va=0x140403770 symbol=RecordFrameTime_140403770 status=cleaned name=RecordFrameTime subsys=rendering
extern "C" DECOMP_NOINLINE void RecordFrameTime_140403770()
{
    int index = g_Next_14D3FBF70 & 511;
    g_History_14D3F7F20.time[index] = Time_140466C00();
    g_History_14D3F7F20.frame[index] = g_FrameTime_14D3FBF60;
    g_Previous_14D3FBF68 = g_Current_14D3FBF6C;
    g_Current_14D3FBF6C = g_Next_14D3FBF70;
    g_Next_14D3FBF70 = (g_Next_14D3FBF70 + 1) & 511;
    CommandLine* args = &g_CommandLine_141F07600;
    if (!g_HasCommandLine_167208B0D)
        args = nullptr;
    if (!args->methods->Find(args, "-logfps"))
        return;

    double now = Time_140466C00();
    static Buffer log;
    char line[128];
    s64 length = Format_14047CBE0(line, sizeof(line), "%f\n", now);
    Append(log, line, int(length));
    if (log.size > 8192)
    {
        if (!g_Error_1696CC562)
        {
            auto* fs = &g_FS_14D40B390->files;
            void* file = fs->methods->Open(fs, "c:\\logfps.txt", g_First_1427D7D10 ? "wt" : "at", nullptr, 0);
            g_First_1427D7D10 = false;
            g_Error_1696CC562 = !file ? true : g_Error_1696CC562;
            if (file)
            {
                fs = &g_FS_14D40B390->files;
                fs->methods->Write(fs, log.data, log.size, file);
                fs = &g_FS_14D40B390->files;
                fs->methods->Close(fs, file);
            }
        }
        log.size = 0;
    }
}
