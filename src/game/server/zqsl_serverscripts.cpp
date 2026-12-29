// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Count { int count; unsigned extra; };
struct Document;
struct Pool
{
    void* allocator;
    void (*release)(Pool*, Document*);
};
struct VM
{
    byte pad[0x60];
    void* context;
};
struct Scripts
{
    byte pad[8];
    VM* vm;
    byte reserved[0x28];
    int type;
};
struct Variable { byte pad[0x58]; const char* text; };
extern "C" {
extern Variable* g_Map_14D4EC368;
extern Scripts* g_Scripts_14D4EA680;
extern char g_LevelName_16A31CDC0[64];
extern bool g_Reset_14D4E6FBA;
extern bool g_HasLevel_14D4EA6AC[];
extern bool g_Missing_14D4EA6CC[];
extern Pool g_Pool_14171C180;

int Format_14047CBE0(char*, size_t, const char*, ...);
Document* Load_140C957E0(const char*);
void Error_140464C60(const char*, ...);
void Prepare_140C45700(int, Document*);
void Gather_140C958E0(int, const char*, Document*, const char**, int*, const char**, int);
bool Run_140C454B0(Scripts*, int, const char**, int);
void FreeValue_140444890(Document*, Pool*);
void Clean_1410656A0(VM*);
void Finish_140B34FF0(void*);
}
}

// @decomp va=0x140c45770 symbol=LoadScripts_140C45770 status=cleaned name=LoadScripts subsys=server_and_world
extern "C" DECOMP_NOINLINE bool LoadScripts_140C45770(Count param)
{
    Scripts* self = g_Scripts_14D4EA680;
    g_Reset_14D4E6FBA = false;
    int type = self->type;
    const char* name = g_Map_14D4EC368->text;
    strncpy(g_LevelName_16A31CDC0, name ? name : "", 64);
    g_LevelName_16A31CDC0[63] = 0;
    _strlwr(g_LevelName_16A31CDC0);
    char level[128];
    Format_14047CBE0(level, sizeof(level), "%s%s.rson", "scripts/levels/", g_LevelName_16A31CDC0);
    const char* path = "scripts/vscripts/scripts.rson";
    Document* base = Load_140C957E0(path);
    if (!base)
        Error_140464C60("Could not open %s\n", path);
    Document* extra = nullptr;
    if (type != 2)
        extra = Load_140C957E0(level);
    int& count = param.count;
    count = 0;
    const char* files[1024];
    Prepare_140C45700(type, base);
    Gather_140C958E0(type, path, base, files, &count, nullptr, 0);
    int baseCount = count;
    bool success = Run_140C454B0(self, type, files, baseCount);
    g_HasLevel_14D4EA6AC[type] = false;
    g_Missing_14D4EA6CC[type] = false;
    if (success && type != 2)
    {
        count = 0;
        if (extra)
        {
            g_HasLevel_14D4EA6AC[type] = true;
            Prepare_140C45700(type, extra);
            const char* levelFiles[1024];
            Gather_140C958E0(type, level, extra, levelFiles, &count, files, baseCount);
            success = Run_140C454B0(self, type, levelFiles, count);
        }
        else
            g_Missing_14D4EA6CC[type] = true;
    }
    if (extra)
    {
        FreeValue_140444890(extra, &g_Pool_14171C180);
        g_Pool_14171C180.release(&g_Pool_14171C180, extra);
    }
    FreeValue_140444890(base, &g_Pool_14171C180);
    if (base)
        g_Pool_14171C180.release(&g_Pool_14171C180, base);
    Clean_1410656A0(self->vm);
    if (success)
        Finish_140B34FF0(self->vm->context);
    return success;
}
