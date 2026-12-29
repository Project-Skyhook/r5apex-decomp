#include "tier0/platform.h"
#include <string.h>

namespace
{
struct FileSystem
{
    void** methods;
    void** baseMethods;
};
extern "C" FileSystem* g_FileSystem_14D40B390;
extern "C" void ReadVersion_14035C800(void*, u64*);
extern "C" void ReadDefinition_140360080(void*, size_t, const char*, size_t);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void Error_140464C60(const char*, ...);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Copy_1401F9C10(char*, const char*, size_t);

static FORCEINLINE void CopyFilename(char* output, const char* name)
{
    size_t i = 0;
    while ((output[i] = name[i]) != 0)
    {
        if (++i == 260)
        {
            output[i - 1] = 0;
            char* last = output + 258;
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
}

// @decomp va=0x140360420 symbol=LoadLatestDefinition_140360420 status=cleaned name=LoadLatestDefinition subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void LoadLatestDefinition_140360420(void* data, u64* version, char* filename)
{
    FileSystem* fs = g_FileSystem_14D40B390;
    if (!reinterpret_cast<bool (*)(void*, const char*, const char*)>(fs->baseMethods[10])(
            &fs->baseMethods, "cfg/server/persistent_player_data.pdef", nullptr))
    {
        const char* pattern = "cfg/server/persistent_player_data_version_*.pdef";
        const char* format = "persistent_player_data_version_%d.pdef";
        u64 latest = 0;
        void* handle;
        fs = g_FileSystem_14D40B390;
        const char* file = reinterpret_cast<const char* (*)(FileSystem*, const char*, const char*, void**)>(
            fs->methods[36])(fs, pattern, nullptr, &handle);
        while (file)
        {
            int parsed = -1;
            if (Scan_1401DBD60(file, format, &parsed) < 1 || parsed < 0)
                Error_140464C60("Persistent def filename \"%s\" matched search pattern \"%s\" but doesn't match parse pattern \"%s\".\n", file, pattern, format);
            const u64 value = parsed;
            if (value < 1 || value > 65535)
                Error_140464C60("Persistent def filename \"%s\" matched search pattern \"%s\" but has invalid version.\n", file, pattern);
            if (!latest || latest < value)
                latest = value;
            fs = g_FileSystem_14D40B390;
            file = reinterpret_cast<const char* (*)(FileSystem*, void*)>(fs->methods[33])(fs, handle);
        }
        fs = g_FileSystem_14D40B390;
        reinterpret_cast<void (*)(FileSystem*, void*)>(fs->methods[35])(fs, handle);

        char path[260];
        if (latest)
        {
            Format_14047CBE0(path, sizeof(path), format, static_cast<int>(latest));
            *version = latest;
        }
        else
            Error_140464C60("Couldn't find any legacy persistence pdefs in '%s'\n", pattern);
        ReadDefinition_140360080(data, 0, path, strlen(path));
        CopyFilename(filename, path);
        return;
    }

    const char* current = "persistent_player_data.pdef";
    ReadDefinition_140360080(data, 0, current, strlen(current));
    Copy_1401F9C10(filename, current, 260);
    ReadVersion_14035C800(data, version);
}
