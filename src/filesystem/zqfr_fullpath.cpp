// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct FileStat
{
    byte data[48];
};
struct FileSystem
{
    struct Ops
    {
        void* slots[18];
        void (*GetSearchPath)(FileSystem*, const char*, bool, char*, size_t);
        void* reserved[102];
        int (*Stat)(FileSystem*, const char*, FileStat*);
    }* ops;
};
struct Pack
{
    struct Methods
    {
        void* reserved[4];
        bool (*Find)(Pack*, const char*, int*, size_t*, size_t*);
    }* methods;
    byte reserved[0x40];
    const char* name;
    size_t capacity, grow, length;
    bool isMap;
};
struct SearchPath
{
    byte reserved[16];
    u16 symbol;
    byte pad[14];
    Pack* pack;
};
struct alignas(16) Search
{
    int index;
    byte reserved[28];
    int count;
    byte paths[28];
    int visited;
    byte pad[4];
    SearchPath fallback;
    byte rest[0x148 - sizeof(SearchPath)];
    bool active;
};
struct alignas(8) AsyncFile
{
    int handle;
    byte state[68];
};
extern "C" {
void BeginSearch_14037DD80(Search*, void*, const char**, const char*, int);
SearchPath* NextPath_14038BF60(Search*);
void EndSearch_140384B10(Search*);
AsyncFile* OpenAsync_14038B050(FileSystem*, AsyncFile*, const char*);
extern char g_PathSymbols_1635A3C10;
const char* String_14033D690(void*, const u16*);
ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
void Error_140464C60(const char*, ...);
}
static FORCEINLINE const char* PathPointer(const char* text)
{
    __m128i ptr = _mm_cvtsi64_si128(reinterpret_cast<u64>(text));
    return reinterpret_cast<const char*>(_mm_cvtsi128_si64(ptr));
}

static FORCEINLINE void Copy(char* dest, const char* src, ptrdiff_t size)
{
    std::strncpy(dest, src, size);
    if (size > 0)
        dest[size - 1] = 0;
}
static FORCEINLINE void NormalizeSlashes(char* path)
{
    char ch = *path;
    while (ch)
    {
        if (ch == '/' || ch == '\\')
            *path = '\\';
        ch = *++path;
    }
}
}

// @decomp va=0x14038b1d0 symbol=RelativePathToFullPath_14038B1D0 status=cleaned name=CBaseFileSystem::vfunc_17 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE char* RelativePathToFullPath_14038B1D0(FileSystem* fs, const char* name, const char* pathID, char* out, ptrdiff_t size, int mode, int* flags)
{
    if (flags)
        *flags = 0;
    Copy(out, name, size);

    struct { Search search; FileStat stat; AsyncFile file; } work;
    Search& search = work.search;
    BeginSearch_14037DD80(&search, fs, &name, pathID, mode ? mode : 1);
    char* result = nullptr;
    char path[512];
    SearchPath* current;
    if (search.count)
    {
        search.visited = 0;
        search.index = -1;
        search.active = false;
        current = NextPath_14038BF60(&search);
        if (!current)
        {
missing:
            // Try an asynchronous file under the mod directory after exhausting the search paths.
            const char* relative = name;
            if (OpenAsync_14038B050(fs, &work.file, relative)->handle != -1)
            {
                fs->ops->GetSearchPath(fs, "MOD", false, path, 260);
                Format_14047CBE0(out, size, "%s%s", path, relative);
                result = out;
            }
            goto done;
        }
    }
    else
        current = &search.fallback;

    do
    {
        Pack* pack = current->pack;
        if (pack)
        {
            int index;
            size_t offset, bytes;
            if (pack->methods->Find(pack, name, &index, &offset, &bytes))
            {
                if (flags)
                {
                    int bits = *flags;
                    if (pack->isMap)
                        bits |= 2;
                    else
                        bits |= 1;
                    *flags = bits;
                }
                const char* packName = "";
                if (pack->length)
                    packName = pack->name;
                Copy(out, packName, size);
                ptrdiff_t len = std::strlen(out);
                if (len > 0 && out[len - 1] != '\\' && out[len - 1] != '/')
                {
                    if (len + 1 >= size - ptrdiff_t(std::strlen(PathPointer(out))))
                        Error_140464C60("V_AppendSlash: ran out of space on %s.", out);
                    out[len] = '\\';
                    out[len + 1] = 0;
                }
                ptrdiff_t used = std::strlen(out);
                Copy(out + used, name, size - used);
                goto found;
            }
        }
        else
        {
            u16 symbol = current->symbol;
            const char* directory = String_14033D690(&g_PathSymbols_1635A3C10, &symbol);
            u64 addr;
            _addcarry_u64(0, reinterpret_cast<u64>(name), 0, &addr);
            Format_14047CBE0(path, sizeof(path), "%s%s", PathPointer(directory), reinterpret_cast<const char*>(addr));
            NormalizeSlashes(path);
            if (fs->ops->Stat(fs, path, &work.stat) != -1)
            {
                Copy(out, path, size);
                goto found;
            }
        }
        current = NextPath_14038BF60(&search);
    } while (current);
    goto missing;

found:
    result = out;
done:
    EndSearch_140384B10(&search);
    return result;
}
