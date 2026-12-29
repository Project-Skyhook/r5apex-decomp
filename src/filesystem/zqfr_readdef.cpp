#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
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

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);


struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Definition
{
    char* bytes;
    ptrdiff_t capacity, grow;
    int count;
};
extern "C" FileSystem* g_FS_14D40B390;
extern "C" void UtlVec1_AddMultipleToTail(Definition*, int);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Error_140464C60(const char*, ...);
extern "C" int Compare_1411BC620(const char*, const char*, size_t);
extern "C" size_t Span_1411BEF34(const char*, const char*);
extern "C" size_t FindAny_1411BEE94(const char*, const char*);

static FORCEINLINE void Append(Definition* out, const char* line, int n)
{
    int start = out->count;
    if (!n)
        return;
    UtlVec1_AddMultipleToTail(out, n);
    ptrdiff_t tail = out->count - n - start;
    if (tail > 0 && n > 0)
        memmove(out->bytes + (start + n), out->bytes + start, tail);
    for (int i = 0; i < n; ++i)
        out->bytes[start + i] = line[i];
}
}

// @decomp va=0x140360080 symbol=ReadDefinition_140360080 status=cleaned name=ReadDefinition subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReadDefinition_140360080(Definition* out, int depth, const char* name, size_t length)
{
    const char include[] = "#include";
    char filename[260];
    Format_14047CBE0(filename, sizeof(filename), "%s%.*s", "cfg/server/", length, name);
    if (depth > 8)
        Error_140464C60("Max #include depth exceeded (loop?) preprocessing persistent data definition file: \"%s\"\n", filename);

    Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    if (!fs->table->Read(fs, filename, nullptr, &buffer, 0, 0, nullptr))
        Error_140464C60("Error loading persistent data definition file: \"%s\"\n", filename);

    const char* p = reinterpret_cast<const char*>(buffer.data);
    int number = 0;
    while (*p)
    {
        ++number;
        p += Span_1411BEF34(p, " \t");
        if (!Compare_1411BC620(p, include, sizeof(include) - 1))
        {
            p += sizeof(include) - 1;
            p += Span_1411BEF34(p, " \t");
            if (*p != '"')
                Error_140464C60("Invalid #include on line %d while preprocessing persistent data definition file: \"%s\"\n", number, filename);
            const char* start = ++p;
            p += FindAny_1411BEE94(p, "\"\r\n");
            if (*p != '"')
                Error_140464C60("Invalid #include on line %d while preprocessing persistent data definition file: \"%s\"\n", number, filename);
            ReadDefinition_140360080(out, depth + 1, start, p - start);
        }
        else
        {
            char line[1024];
            size_t n = 0;
            bool space = false;
            p += Span_1411BEF34(p, " \t");
            while (*p)
            {
                char c = *p;
                if (c == '\r' || c == '\n' || (c == '/' && p[1] == '/'))
                    break;
                if (c == ' ' || c == '\t')
                    space = true;
                else
                {
                    if (n + 2 >= sizeof(line))
                        Error_140464C60("Too-long line on line %d while preprocessing persistent data definition file: \"%s\"\n", number, filename);
                    if (space)
                    {
                        space = false;
                        line[n++] = ' ';
                    }
                    line[n++] = c;
                }
                ++p;
            }
            if (n)
            {
                line[n++] = '\n';
                Append(out, line, static_cast<int>(n));
            }
        }
        p += FindAny_1411BEE94(p, "\r\n");
        if (*p == '\r')
            ++p;
        if (*p == '\n')
            ++p;
    }
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
