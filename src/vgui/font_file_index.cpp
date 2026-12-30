#include "tier0/platform.h"
#include <string.h>

namespace
{
struct FontFile
{
    char path[260];
    byte pad[4];
    byte data[0x58];
};
static_assert(sizeof(FontFile) == 0x160, "Font file stride");

extern "C" int g_Count_14D4109CC;
extern "C" FontFile g_Files_1641E6360[];

static FORCEINLINE int Uppercase(int c)
{
    return c >= 'a' && c <= 'z' ? c - 32 : c;
}

static FORCEINLINE bool Equal(const char* a, const char* b, size_t remaining)
{
    do
    {
        --remaining;
        int left = *a++;
        int right = *b++;
        if (left != right)
        {
            left = Uppercase(left);
            right = Uppercase(right);
            if (left != right)
                return false;
        }
        if (!left)
            break;
    } while (remaining);
    return true;
}
}

// @decomp va=0x140533e60 symbol=FontFile_Find status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int FontFile_Find(const char* name)
{
    for (int index = 0; index < g_Count_14D4109CC; ++index)
    {
        const char* file = g_Files_1641E6360[index].path;
        if (Equal(file, name, sizeof(FontFile::path)))
            return index;
    }
    return -1;
}

namespace
{
struct FileSystem
{
    struct Methods
    {
        void* pad00[14];
        bool (*ReadFile)(FileSystem*, const char*, const char*, void*, size_t, size_t, void*);
    }* methods;
};

struct FileService
{
    void* primary;
    FileSystem files;
};
extern "C" FileService* g_Service_14D40B390;
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
extern "C" const char* Environment_1411BB8F0(const char*);

static FORCEINLINE bool Read(const char* name, byte* dest)
{
    FileSystem* fs = &g_Service_14D40B390->files;
    return fs->methods->ReadFile(fs, name, nullptr, dest, 0, 0, nullptr);
}
}

// @decomp va=0x140533f20 symbol=FontFile_Load status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int FontFile_Load(const char* name)
{
    int index = FontFile_Find(name);
    if (index < 0)
    {
        index = g_Count_14D4109CC;
        FontFile& file = g_Files_1641E6360[index];
        ++g_Count_14D4109CC;
        Copy_1411BD6D0(file.path, name, sizeof(file.path));
        if (!Read(name, file.data))
        {
            const char* root = Environment_1411BB8F0("windir");
            if (root)
            {
                size_t length = strlen(root);
                char path[260];
                Copy_1411BD6D0(path, root, sizeof(path));
                Append_1411C1A80(path, "\\", sizeof(path) - length);
                Append_1411C1A80(path, name, sizeof(path) - length - 1);
                if (!Read(path, file.data))
                    return -1;
            }
        }
    }
    return index;
}
