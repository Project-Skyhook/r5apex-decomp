// Filesystem: flushes and shuts down filesystem logging state.
#include "tier0/platform.h"

namespace
{
struct FileSystem
{
    void** methods;
    byte pad[0x158];
    void* log;
};
extern "C" byte g_FileState_1635A3FC0[];
extern "C" void** g_CommandLine_141F07600;
extern "C" bool g_HasCommandLine_167208B0D;
extern "C" void*** g_InputService_14D40B348;
extern "C" bool g_InputRegistered_14D40BB0A;
extern "C" int g_InputToken_14171C19C;
extern "C" void ShutdownFileState_1403995A0(void*);
extern "C" char* GetCurrentDirectory_1411BA754(char*, int);
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" int CloseStream_1411B2AE4(void*);
extern "C" void CleanupFileSystem_14037FB50(FileSystem*);
}

// @decomp va=0x14037ef80 symbol=ShutdownFileSystemLog status=cleaned name=ShutdownFileSystemLog subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ShutdownFileSystemLog(FileSystem* self)
{
    reinterpret_cast<void(*)(FileSystem*, int)>(self->methods[83])(self, 0);
    ShutdownFileState_1403995A0(g_FileState_1635A3FC0);
    if (self->log)
    {
        auto* commandLine = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
        if (reinterpret_cast<int(*)(void*, const char*)>((*commandLine)[11])(commandLine, "-fs_logbins") >= 0)
        {
            char path[512];
            GetCurrentDirectory_1411BA754(path, 511);
            PrintStream_1401DBCB0(self->log, "set binsrc=\"%s\"\n", path);
            PrintStream_1401DBCB0(self->log, "mkdir \"%%fs_target%%\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\hl2.exe\" \"%%fs_target%%\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\hl2.dat\" \"%%fs_target%%\"\n");
            PrintStream_1401DBCB0(self->log, "mkdir \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\*.asi\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\materialsystem.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\shaderapidx9.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\filesystem_stdio.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\soundemittersystem.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\stdshader*.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\shader_nv*.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\launcher.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\engine.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\mss32.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\tier0.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\vgui2.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\vguimatsurface.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\voice_miles.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\vphysics.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\vstdlib.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\studiorender.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\bin\\vaudio_miles.dll\" \"%%fs_target%%\\bin\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\hl2\\resource\\*.ttf\" \"%%fs_target%%\\hl2\\resource\"\n");
            PrintStream_1401DBCB0(self->log, "copy \"%%binsrc%%\\hl2\\bin\\gameui.dll\" \"%%fs_target%%\\hl2\\bin\"\n");
        }
        PrintStream_1401DBCB0(self->log, "goto done\n");
        PrintStream_1401DBCB0(self->log, ":error\n");
        PrintStream_1401DBCB0(self->log, "echo !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\"\n");
        PrintStream_1401DBCB0(self->log, "echo ERROR: must set fs_target=targetpath (ie. \"set fs_target=u:\\destdir\")!\n");
        PrintStream_1401DBCB0(self->log, "echo !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\"\n");
        PrintStream_1401DBCB0(self->log, ":done\n");
        CloseStream_1411B2AE4(self->log);
    }
    reinterpret_cast<void(*)(FileSystem*)>(self->methods[14])(self);
    CleanupFileSystem_14037FB50(self);
    if (g_InputService_14D40B348 && g_InputRegistered_14D40BB0A)
    {
        reinterpret_cast<void(*)(void*, int)>((*g_InputService_14D40B348)[11])(g_InputService_14D40B348, g_InputToken_14171C19C);
        g_InputToken_14171C19C = -1;
        g_InputRegistered_14D40BB0A = false;
    }
}
