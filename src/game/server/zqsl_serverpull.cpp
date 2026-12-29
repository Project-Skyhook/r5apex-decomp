// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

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

struct Engine
{
    struct Methods
    {
        byte pad[0x2e0];
        const char* (*GetOption)(Engine*, const char*);
    }* methods;
};
struct alignas(16) Entry
{
    char name[32];
    float values[4];
};
extern "C" Entry g_Classes_14D4E6FC0[];
extern "C" int g_Count_14D4EB6B8;
extern "C" bool g_Loaded_14D4E6F5B;
extern "C" Engine* g_Engine_14D4EC388;
extern "C" FileSystem* g_FS_14D40B390;
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void Copy_1401F9C10(char*, const char*, size_t);
extern "C" bool AllowOverrides_140BC0090();
extern "C" bool SkipComment_14047DD40(Buffer*);
extern "C" double ParseNumber_1411B2848(const char*, char**);

static FORCEINLINE float Option(const char* name)
{
    const char* value = g_Engine_14D4EC388->methods->GetOption(g_Engine_14D4EC388, name);
    return (float)(value ? ParseNumber_1411B2848(value, nullptr) : -1.0);
}

static FORCEINLINE void CopyClass(char* output, const char* name)
{
    size_t i = 0;
    while ((output[i] = name[i]) != 0)
    {
        if (++i == 32)
        {
            output[i - 1] = 0;
            char* last = output + 30;
            u32 continuation = 0;
            while ((static_cast<u8>(last[-static_cast<size_t>(continuation)]) & 0xc0) == 0x80)
                ++continuation;
            char* lead = last - continuation;
            const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
                *lead = 0;
            break;
        }
    }
}

static FORCEINLINE bool CheckGet(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE bool CheckLine(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    ptrdiff_t pos = b->get;
    u64 end;
    _addcarry_u64(0, size, pos, &end);
    if (b->maxPut < (s64)end)
    {
        b->error |= 2;
        return false;
    }
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(pos - b->offset)) + size;
    if (pos < b->offset || b->capacity < (s64)offset)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE void Skip(Buffer* b, ptrdiff_t n, ptrdiff_t capacity)
{
    u64 base;
    _subborrow_u64(0, b->get, capacity, &base);
    b->get = base + n - 1;
    ptrdiff_t pos = b->get;
    if (pos > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (pos < b->offset || pos + 1 > b->offset + b->capacity)
        b->getOverflow(b, -1);
}

extern "C" ptrdiff_t PeekLineLength_14047E0E0(Buffer*);

static FORCEINLINE void ReadLineBytes(Buffer* b, void* output, ptrdiff_t size)
{
    if (size > 0 && CheckLine(b, size))
    {
        memcpy(output, Cursor(b->data - b->offset) + b->get, size);
        b->get += size;
    }
}

static FORCEINLINE void GetLine(Buffer* b, char* output, ptrdiff_t capacity)
{
    if (b->error)
    {
        *output = 0;
        return;
    }
    ptrdiff_t n = PeekLineLength_14047E0E0(b);
    if (!n)
    {
        *output = 0;
        b->error |= 2;
    }
    else if (n <= capacity)
    {
        ReadLineBytes(b, output, n - 1);
        output[n - 1] = 0;
    }
    else
    {
        ReadLineBytes(b, output, capacity - 1);
        output[capacity - 1] = 0;
        Skip(b, n, capacity);
    }
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

template<bool Advance>
static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (Advance) lhs = Cursor(lhs + 1);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (Advance) lhs = Cursor(lhs);
            if (!Advance) rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[Advance ? 0 : 1];
        right = rhs[1];
        lhs = Cursor(lhs + (Advance ? 1 : 2));
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (Advance) lhs = Cursor(lhs);
            if (!Advance) rhs = Cursor(rhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

static FORCEINLINE void SkipSpaces(Buffer* b)
{
    if ((b->flags & 1) && !b->error)
    {
        while (CheckGet(b, 1))
        {
            int ch = Cursor(b->data - b->offset)[b->get];
            if (ch < 9 || (ch > 13 && ch != 32))
                break;
            ++b->get;
        }
    }
}
}

// @decomp va=0x140c71a10 symbol=LoadPullClasses_140C71A10 status=cleaned name=LoadPullClasses subsys=server_and_world
extern "C" DECOMP_NOINLINE void LoadPullClasses_140C71A10()
{
    Copy_1401F9C10(g_Classes_14D4E6FC0[0].name, "none", 32);
    _mm_store_ps(g_Classes_14D4E6FC0[0].values, _mm_setzero_ps());
    const char* filename = "cfg/aimassist/adspull_classes.txt";
    alignas(16) Buffer buffer;
    buffer.grow = 0;
    buffer.data = nullptr;
    buffer.capacity = 0;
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
    auto* methods = fs->table;
    g_Count_14D4EB6B8 = 1;
    if (!methods->Read(fs, filename, nullptr, &buffer, 0, 0, nullptr))
        Error_140464C60("Couldn't load aimassist adspull classfile '%s'\n", filename);
    float preciseInner = Option("ads_precise_innerScale");
    float preciseOuter = Option("ads_precise_outerScale");
    float broadInner = Option("ads_broad_innerScale");
    float broadOuter = Option("ads_broad_outerScale");
    char line[260];
    for (;;)
    {
        do
        {
            SkipSpaces(&buffer);
        } while (SkipComment_14047DD40(&buffer));
        GetLine(&buffer, line, sizeof(line));

        if (!*line)
            break;

        char name[260];
        float a, b, c, d;
        if (Scan_1401DBD60(line, "\"%255[^\"]\" %f %f %f %f", name, &a, &b, &c, &d) != 5)
            Error_140464C60("Error parsing line in '%s': %s\n", filename, line);
        if (AllowOverrides_140BC0090())
        {
            if (!strcmp(name, "broad"))
            {
                if (broadInner > -1) a = broadInner;
                if (broadOuter > -1) b = broadOuter;
            }
            else if (!strcmp(name, "precise"))
            {
                if (preciseInner > -1) a = preciseInner;
                if (preciseOuter > -1) b = preciseOuter;
            }
        }
        size_t length = strlen(name);
        if (length > 31)
            Error_140464C60("Classname '%s' is too long (%zu of %zu chars) for this entry in '%s': %s\n", name, length, size_t(31), filename, line);
        if (a < 0)
            Error_140464C60("Innerscale of '%.1f' is invalid for this entry in '%s': %s\n", a, filename, line);
        if (b < 0)
            Error_140464C60("Outerscale of '%.1f' is invalid for this entry in '%s': %s\n", b, filename, line);
        if (a > b)
            Error_140464C60("Innerscale of '%.1f' is larger than outerScale of '%.1f' for this entry in '%s': %s\n", a, b, filename, line);
        if (c < 0)
            Error_140464C60("Innerscale of '%.1f' is invalid for this entry in '%s': %s\n", c, filename, line);
        if (d < 0)
            Error_140464C60("Outerscale of '%.1f' is invalid for this entry in '%s': %s\n", d, filename, line);
        if (c > d)
            Error_140464C60("Innerscale of '%.1f' is larger than outerScale of '%.1f' for this entry in '%s': %s\n", c, d, filename, line);
        if (!CompareType<true>((const byte*)"none", (const byte*)name))
        {
            if (a != 0)
                Error_140464C60("Innerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", a, "none", filename, line);
            if (b != 0)
                Error_140464C60("Outerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", b, "none", filename, line);
            if (c != 0)
                Error_140464C60("Innerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", c, "none", filename, line);
            if (d != 0)
                Error_140464C60("Outerscale of '%.1f' is invalid (must be 0.0) for special classname '%s' for this entry in '%s': %s\n", d, "none", filename, line);
            continue;
        }
        for (int i = 0; i < g_Count_14D4EB6B8; ++i)
            if (!CompareType<false>((const byte*)g_Classes_14D4E6FC0[i].name, (const byte*)name))
                Error_140464C60("File '%s' has duplicate entries for classname '%s'.", filename, name);
        Entry& entry = g_Classes_14D4E6FC0[g_Count_14D4EB6B8];
        CopyClass(entry.name, name);
        entry.values[0] = a;
        entry.values[1] = b;
        entry.values[2] = c;
        entry.values[3] = d;
        ++g_Count_14D4EB6B8;
    }
    g_Loaded_14D4E6F5B = true;
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
