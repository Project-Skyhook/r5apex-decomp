#include "tier0/platform.h"

namespace
{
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
extern "C" {
extern bool g_Reset_14D4E6FBA;
extern bool g_HasLevel_14D4D9694[];
extern bool g_Missing_14D4D969C[];
extern Pool g_Pool_14171C180;
const char* LevelName_1408B1A70();
int Format_14047CBE0(char*, size_t, const char*, ...);
Document* Load_140C957E0(const char*);
void Error_140464C60(const char*, ...);
void Prepare_1408B16D0(int, Document*);
void Gather_140C958E0(int, const char*, Document*, const char**, int*, const char**, int);
bool Run_1408B14B0(Scripts*, int, const char**, int);
void FreeValue_140444890(Document*, Pool*);
void Clean_1410656A0(VM*);
void Finish_140B34FF0(void*);
}
}

// @decomp va=0x1408b1740 symbol=LoadScripts_1408B1740 status=cleaned name=LoadScripts subsys=client_entities
extern "C" DECOMP_NOINLINE bool LoadScripts_1408B1740(Scripts* self)
{
    int type = self->type;
    g_Reset_14D4E6FBA = false;
    char level[128];
    Format_14047CBE0(level, sizeof(level), "%s%s.rson", "scripts/levels/", LevelName_1408B1A70());
    const char* path = "scripts/vscripts/scripts.rson";
    Document* base = Load_140C957E0(path);
    if (!base)
        Error_140464C60("Could not open %s\n", path);
    Document* extra = nullptr;
    if (type != 2)
        extra = Load_140C957E0(level);
    int count = 0;
    const char* files[1024];
    Prepare_1408B16D0(type, base);
    Gather_140C958E0(type, path, base, files, &count, nullptr, 0);
    int baseCount = count;
    bool success = Run_1408B14B0(self, type, files, baseCount);
    g_HasLevel_14D4D9694[type] = false;
    g_Missing_14D4D969C[type] = false;
    if (success && type != 2)
    {
        count = 0;
        if (extra)
        {
            g_HasLevel_14D4D9694[type] = true;
            Prepare_1408B16D0(type, extra);
            const char* levelFiles[1024];
            Gather_140C958E0(type, level, extra, levelFiles, &count, files, baseCount);
            success = Run_1408B14B0(self, type, levelFiles, count);
        }
        else
            g_Missing_14D4D969C[type] = true;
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
