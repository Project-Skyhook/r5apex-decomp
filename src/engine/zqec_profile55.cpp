// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Job { byte data[64]; };
struct Profile
{
    char path[264];
    struct Buffer
    {
        u64 values[5];
        byte error, flags;
        u32 length;
        void* data;
        void* extra;
        void (*get)();
        void (*put)();
        u32 state;
    } buffer;
};
struct FileSystem
{
    struct Methods
    {
        void* pad[22];
        void (*CreateDir)(FileSystem*, char*, void*);
    }* methods;
};
struct Files
{
    struct Methods
    {
        void* pad[10];
        bool (*Exists)(Files*, char*, void*);
        bool (*Writable)(Files*, char*, void*);
    }* methods;
};
struct Manager { void* pad; Files files; };
struct Memory
{
    struct Methods
    {
        void* pad;
        Profile* (*Alloc)(Memory*, size_t);
    }* methods;
};
struct Unused {};
extern "C"
{
extern Job g_Jobs_167EE3E00[];
extern byte g_Queue_14D40B3FE;
extern u32 g_Handle_141716E5C;
extern FileSystem* g_FS_14D40B390;
extern Manager* g_Manager_14171A598;
extern Memory* g_Memory_14D40B538;
Memory* Init_140462930();
bool Path_140C93ED0(char*, size_t, int);
bool ProfileDirectory(char*, int);
static DECOMP_NOINLINE bool Directory_140C93DD0(char* path, Unused, int mode)
{
    return ProfileDirectory(path, mode);
}
void Read_1401F9930();
void Write_14047F000();
void InitBuffer_140241030(Profile::Buffer*);
void FillProfile(Profile::Buffer*, int);
static DECOMP_NOINLINE void Fill_140212260(Unused, Profile::Buffer* buffer, int count)
{
    FillProfile(buffer, count);
}
void Free_14022FC30(Profile*);
void Save_14022FBF0();
u32 Allocate_14045CDF0();

u32 SubmitJob(byte, u32, void (*)(), Profile*, int, u32*, u32, Job*, bool);
static DECOMP_NOINLINE u32 Submit_14045AB90(byte queue, u32 parent, void (*data)(), Profile* done, Unused,
    int count, u32* handle, u32 index, Job* job, bool flag)
{
    return SubmitJob(queue, parent, data, done, count, handle, index, job, flag);
}
__declspec(dllexport) u32 Profile_SubmitJob(byte queue, u32 parent, void (*data)(), Profile* done,
    int count, u32* handle, u32 index, Job* job, bool flag)
{
    return Submit_14045AB90(queue, parent, data, done, {}, count, handle, index, job, flag);
}
}
}

// @decomp va=0x14022fcb0 symbol=SaveProfile_14022FCB0 status=cleaned name=sub_14022fcb0 subsys=engine_core
extern "C" DECOMP_NOINLINE void SaveProfile_14022FCB0(int mode)
{
    char path[1024], directory[512];
    if (!Path_140C93ED0(path, sizeof(path), mode))
        return;
    if (Directory_140C93DD0(directory, {}, mode))
        g_FS_14D40B390->methods->CreateDir(g_FS_14D40B390, directory, nullptr);
    if (g_Manager_14171A598->files.methods->Exists(&g_Manager_14171A598->files, path, nullptr)
        && !g_Manager_14171A598->files.methods->Writable(&g_Manager_14171A598->files, path, nullptr))
        return;
    if (!g_Memory_14D40B538)
        g_Memory_14D40B538 = Init_140462930();
    Profile* profile = g_Memory_14D40B538->methods->Alloc(g_Memory_14D40B538, sizeof(Profile));
    if (!profile)
        return;
    Profile::Buffer* buffer = &profile->buffer;
    buffer->values[0] = 0;
    buffer->values[1] = 0;
    buffer->values[2] = 0;
    _WriteBarrier();
    buffer->error = 0;
    buffer->flags = 1;
    _WriteBarrier();
    buffer->state &= ~3;
    buffer->values[3] = 0;
    buffer->values[4] = 0;
    buffer->length = 0;
    buffer->extra = nullptr;
    buffer->data = nullptr;
    buffer->get = Read_1401F9930;
    buffer->put = Write_14047F000;
    if (!mode)
    {
        InitBuffer_140241030(buffer);
        Fill_140212260({}, buffer, 128);
    }
    else if (mode == 1)
        Fill_140212260({}, buffer, 0x1000000);
    if (!profile->buffer.data)
    {
        Free_14022FC30(profile);
        return;
    }
    strcpy(profile->path, path);
    byte queue = g_Queue_14D40B3FE;
    u32 index = Allocate_14045CDF0();
    g_Handle_141716E5C = Submit_14045AB90(queue, 0, Save_14022FBF0, profile, {}, 1, &g_Handle_141716E5C, index, &g_Jobs_167EE3E00[index], false);
}
