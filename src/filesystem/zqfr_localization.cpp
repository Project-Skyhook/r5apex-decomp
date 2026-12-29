// Localization: loads a list of localization string files from the GAME search path.
#include "tier0/platform.h"

namespace
{
struct FileSystem
{
    void** methods;
    void** base;
};
extern "C" FileSystem* g_FileSystem_14D40B390;
extern "C" u64 SkipChars_1411BEF34(const char*, const char*);
extern "C" u64 UntilChars_1411BEE94(const char*, const char*);
extern "C" int FormatCount_Dynamic(char*, int, const char*, ...);
extern "C" void AddLocalizationFile_1403A4830(void*, const char*, int);

__forceinline char* NextToken(char*& text, const char* separators)
{
    text += SkipChars_1411BEF34(text, separators);
    char* start = text;
    if (!*text)
        return nullptr;
    text += UntilChars_1411BEE94(text, separators);
    if (*text)
        *text++ = 0;
    return start;
}
}

// @decomp va=0x1403a3ac0 symbol=LoadLocalizationList status=cleaned name=LoadLocalizationList subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void LoadLocalizationList(void* self, const char* path)
{
    auto*& fs = g_FileSystem_14D40B390;
    using Open = void* (*)(void*, const char*, const char*, const char*, int);
    using Size = u64 (*)(void*, void*);
    using Alignment = bool (*)(void*, void*, u64*, void*, void*);
    using Allocate = char* (*)(void*, void*, u64, int);
    using Read = u64 (*)(void*, void*, u64, u64, void*);
    using Close = void (*)(void*, void*);
    using Free = void (*)(void*, void*);
    void* file = reinterpret_cast<Open>(fs->base[2])(&fs->base, path, "rt", "GAME", 0);
    if (!file)
        return;

    u64 length = reinterpret_cast<Size>(fs->base[7])(&fs->base, file);
    u64 capacity = length + 2;
    u64 alignment;
    if (reinterpret_cast<Alignment>(fs->methods[69])(fs, file, &alignment, nullptr, nullptr))
        capacity = (capacity + alignment - 1) & ~(alignment - 1);

    char* buffer = reinterpret_cast<Allocate>(fs->methods[70])(fs, file, capacity, 0);
    char* cursor = buffer;
    char resource[512];
    resource[0] = 0;
    u64 count = reinterpret_cast<Read>(fs->methods[60])(fs, buffer, capacity, length, file);
    if (count)
    {
        buffer[count] = 0;
        buffer[count + 1] = 0;
        while (char* line = NextToken(cursor, "\r\n"))
        {
            while (char* token = NextToken(line, " \t"))
            {
                const char* comment = "//";
                u64 i = 0;
                while (comment[i])
                {
                    if (token[i] != comment[i])
                        goto addResource;
                    ++i;
                }
                if (i)
                    break;
            addResource:
                FormatCount_Dynamic(resource, sizeof(resource), "resource/%s_%%language%%.txt", token);
                AddLocalizationFile_1403A4830(self, resource, 0);
                if (line == cursor)
                    break;
            }
        }
    }
    reinterpret_cast<Close>(fs->base[3])(&fs->base, file);
    reinterpret_cast<Free>(fs->methods[71])(fs, buffer);
}
