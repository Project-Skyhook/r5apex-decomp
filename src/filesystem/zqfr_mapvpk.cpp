#include "tier0/platform.h"
#include <cstring>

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
        void* slots[12];
        void (*AddSearchPath)(FileSystem*, const char*, const char*, int);
        void* more[5];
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
extern byte g_Mode_1671061C6;
extern FileSystem* g_Files_14D40B390;
const char* FindString_14119E548(const char*, const char*);
void BeginSearch_14037DD80(Search*, void*, const char**, const char*, int);
SearchPath* NextPath_14038BF60(Search*);
void EndSearch_140384B10(Search*);
AsyncFile* OpenAsync_14038B050(FileSystem*, AsyncFile*, const char*);
extern char g_PathSymbols_1635A3C10;
const char* String_14033D690(void*, const u16*);
ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
void Error_140464C60(const char*, ...);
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

// @decomp va=0x140383a60 symbol=MapVpkExists_140383A60 status=cleaned name=MapVpkExists subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool MapVpkExists_140383A60(FileSystem* fs, const char* map)
{
    char extension[] = "_dir.vpk";
    bool lobby = false;
    g_Files_14D40B390->ops->AddSearchPath(g_Files_14D40B390, ".", "MAIN", 1);
    if (!g_Mode_1671061C6)
        return false;
    if (FindString_14119E548(map, "mp_lobby"))
        lobby = true;

    char input[260];
    char path[512];
    char mod[260];
    if (g_Mode_1671061C6 == 1)
        Format_14047CBE0(input, sizeof(input), "vpk/%sclient_%s.bsp.pak000%s", "english", lobby ? "mp_common" : map, extension);
    else
        Format_14047CBE0(input, sizeof(input), "vpk/%sserver_%s.bsp.pak000%s", "english", lobby ? "mp_common" : map, extension);

    char out[260];
    union { const char* name; u16 symbol; };
    name = input;
    Copy(out, name, sizeof(out));
    struct { Search search; FileStat stat; AsyncFile file; } work;
    Search& search = work.search;
    BeginSearch_14037DD80(&search, fs, &name, nullptr, 1);
    const char* relative = name;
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
            if (OpenAsync_14038B050(fs, &work.file, relative)->handle != -1)
            {
                fs->ops->GetSearchPath(fs, "MOD", false, mod, sizeof(mod));
                Format_14047CBE0(out, sizeof(out), "%s%s", mod, relative);
                goto found;
            }
            goto failed;
        }
    }
    else
        current = &search.fallback;

    do
    {
        Pack* pack = current->pack;
        if (pack)
        {
            struct alignas(8) { int index; } match;
            struct { size_t bytes, offset; } entry;
            if (pack->methods->Find(pack, relative, &match.index, &entry.offset, &entry.bytes))
            {
                const char* packName = "";
                if (pack->length)
                    packName = pack->name;
                Copy(out, packName, sizeof(out));
                ptrdiff_t len = std::strlen(out);
                if (len > 0 && out[len - 1] != '\\' && out[len - 1] != '/')
                {
                    if (len + 1 >= ptrdiff_t(sizeof(out)) - ptrdiff_t(std::strlen(out)))
                        Error_140464C60("V_AppendSlash: ran out of space on %s.", out);
                    out[len] = '\\';
                    out[len + 1] = 0;
                }
                ptrdiff_t used = std::strlen(out);
                Copy(out + used, relative, ptrdiff_t(sizeof(out)) - used);
                goto found;
            }
        }
        else
        {
            symbol = current->symbol;
            const char* directory = String_14033D690(&g_PathSymbols_1635A3C10, &symbol);
            Format_14047CBE0(path, sizeof(path), "%s%s", directory, relative);
            NormalizeSlashes(path);
            if (fs->ops->Stat(fs, path, &work.stat) != -1)
            {
                Copy(out, path, sizeof(out));
                goto found;
            }
        }
        current = NextPath_14038BF60(&search);
    } while (current);
    goto missing;

failed:
    EndSearch_140384B10(&search);
    return false;
found:
    EndSearch_140384B10(&search);
    return true;
}
