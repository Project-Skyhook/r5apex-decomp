#include "tier0/platform.h"

namespace
{
struct MountedArchive;
struct FileSystem
{
    byte reserved[0x298];
    MountedArchive** archives;
    byte storage[0x10];
    s32 archiveCount;
};

extern "C" int Format_14047CBE0(char*, u32, const char*, ...);
extern "C" char* NormalizeCase_1411C1878(char*);
extern "C" const char* V_stristr_14047C870(const char*, const char*);
}

// @decomp va=0x140383950 symbol=GetMountedVPKHandle_140383950 status=cleaned name=CBaseFileSystem::GetMountedVPKHandle subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 GetMountedVPKHandle_140383950(FileSystem* self, const char* name)
{
    char path[0x104];
    Format_14047CBE0(path, sizeof(path), "%s.pak000", name);
    NormalizeCase_1411C1878(path);
    char* cursor = path;
    char ch = *cursor;
    while (ch)
    {
        if (ch == '/' || ch == '\\')
            *cursor = '\\';
        ch = cursor[1];
        ++cursor;
    }

    const s32 limit = self->archiveCount;
    s32 index = 0;
    if (limit > 0)
    {
        auto** archive = self->archives;
        const s64 count = limit;
        s64 offset = index;
        do
        {
            if (V_stristr_14047C870(reinterpret_cast<const char*>(*archive) + 5, path))
                return index;
            ++index;
            ++offset;
            ++archive;
        } while (offset < count);
    }
    return -1;
}
