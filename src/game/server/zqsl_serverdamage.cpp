#include "tier0/platform.h"
#include <intrin.h>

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

struct Engine
{
    struct Methods
    {
        void* pad[73];
        const char* (*Parse)(Engine*, const char*, char*, int);
    }* methods;
};
extern "C" FileSystem* g_FS_14D4ECC48;
extern "C" Engine* g_Engine_14D4EC388;
extern "C" int g_FlagCount_16950CFB8;
extern "C" const char* g_DamageFlags_169509720[];
extern "C" const char* g_CodeNames_1417267E0[];
extern "C" unsigned g_CodeFlags_14D4E6F60[];
extern "C" byte g_StringPool_1657893A8[];
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" void Error_140464C60(const char*, ...);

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

static FORCEINLINE int Upper(int c)
{
    return (unsigned)(c - 'a') <= 25 ? c - 32 : c;
}

static FORCEINLINE bool HasCodePrefix(const char* text)
{
    size_t count = 7;
    size_t index = 0;
    do
    {
        int a = text[index], b = "CODE_DF"[index];
        count = _mm_cvtsi128_si64(_mm_cvtsi64_si128(count - 1));
        ++index;
        if (a != b)
        {
            count = _mm_cvtsi128_si64(_mm_cvtsi64_si128(count));
            a = Upper(a);
            b = Upper(b);
            if (a != b)
                return false;
        }
        if (!a)
            break;
    } while (count);
    return true;
}

static FORCEINLINE const char* Parse(const char* input, char* token)
{
    return g_Engine_14D4EC388->methods->Parse(g_Engine_14D4EC388, input, token, 128);
}
}

// @decomp va=0x140c710a0 symbol=LoadDamageFlags_140C710A0 status=cleaned name=LoadDamageFlags subsys=server_and_world
extern "C" DECOMP_NOINLINE bool LoadDamageFlags_140C710A0()
{
    const char* filename = "scripts/damage/damageFlags.txt";
    g_FlagCount_16950CFB8 = 0;
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D4ECC48 + 1;
    if (!fs->table->Read(fs, filename, "game", &buffer, 0, 0, nullptr))
        Error_140464C60("Couldn't read '%s'!\n", filename);

    char token[128];
    const char* next = Parse((const char*)buffer.data, token);
    while (next)
    {
        if (g_FlagCount_16950CFB8 == 32)
            Error_140464C60("Exceeded max %d flags in '%s'.", 32, filename);
        const char* flag = *token ? Intern_14047BDA0(g_StringPool_1657893A8, token) : nullptr;
        g_DamageFlags_169509720[g_FlagCount_16950CFB8] = flag && *flag ? flag : nullptr;
        next = Parse(next, token);
        if (HasCodePrefix(token))
        {
            int i;
            for (i = 0; i < 4; ++i)
            {
                if (!CompareType((const byte*)token, (const byte*)g_CodeNames_1417267E0[i]))
                {
                    g_CodeFlags_14D4E6F60[i] = 1u << g_FlagCount_16950CFB8;
                    goto found;
                }
            }
            Error_140464C60("Invalid code flag '%s'", token);
        found:
            next = Parse(next, token);
        }
        ++g_FlagCount_16950CFB8;
    }
    bool loaded = g_FlagCount_16950CFB8 > 0;
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
    return loaded;
}
