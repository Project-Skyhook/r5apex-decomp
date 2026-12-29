// @decomp-flags /Oi-
// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Buffer
{
    ~Buffer();
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

FORCEINLINE Buffer::~Buffer()
{
    if (grow >= 0 && data)
        Memory()->Free(data);
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Field
{
    const char* name;
    int type;
    unsigned count;
    union { Field* first; u64 enabled; const char* str; double number; };
    Field* next;
};
struct Root { int type; unsigned count; Field** first; };
struct Pool
{
    void* allocate;
    void (*release)(Pool*, Root*);
};
extern "C" {
extern Pool g_Pool_14171C180;
extern FileSystem* g_FS_14D40B390;
void FreeValue_140444890(Root*, Pool*);
void Error_140464C60(const char*, ...);
Root* ParseDocument(const char*, byte*, int, unsigned**);
}

// This LTCG adapter models the bounded UTF-8 copy performed by the engine.
static DECOMP_NOINLINE void Copy_1401F9C10(char* output, const char* name, size_t capacity)
{
    if (!capacity)
        return;
    size_t i = 0;
    while ((output[i] = name[i]) != 0)
    {
        if (++i == capacity)
        {
            output[i - 1] = 0;
            if (capacity == 1)
                break;
            char* last = output + capacity - 2;
            u32 continuation = 0;
            while (continuation < capacity - 2 && (static_cast<u8>(last[-static_cast<ptrdiff_t>(continuation)]) & 0xc0) == 0x80)
                ++continuation;
            char* lead = last - continuation;
            const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
                *lead = 0;
            break;
        }
    }
}


static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Meter
{
    float scale;
    char name[64];
    byte pad[8];
};
extern "C" {
extern Object CommandLine_141F07600;
extern bool Ready_167208B0D;
extern void* Driver_1655B96F0;
extern char Error_165600B60[];
struct Meters { unsigned count; byte pad[12]; Meter list[4]; };
extern Meters g_State_1655FC4EC;
extern byte g_Filter_141723748[];
extern const char* g_FilterName_141723750;
extern const char* g_Index_141723838;
void Report_1401EAF50(int, const char*, ...);
__declspec(dllimport) int MilesFilterRegister(void*, void*);
__declspec(dllimport) void* MilesFilterGetByName(void*, const char*);
__declspec(dllimport) void* MilesFilterGetPropertyByName(void*, const char*);
__declspec(dllimport) void* MilesProjectGetBus(void*, const char*);
__declspec(dllimport) void* MilesBusAddFilter(void*, void*);
__declspec(dllimport) void MilesFilterSetPropertyValue(void*, void*, float);
}

static FORCEINLINE void Fail(const char* operation)
{
    char* end = Error_165600B60;
    while (*end)
        ++end;
    Object* cmd = !Ready_167208B0D ? nullptr : &CommandLine_141F07600;
    if (!Call<0x20, const char*>(cmd, "-nosound", (const char**)nullptr))
        Report_1401EAF50(5, "Couldn't initialize sound.\nPlease make sure you have a sound playback device that is enabled and properly configured.\nFailed in: %s\nMiles output follows:\n%s\n", operation, Error_165600B60);
}

static DECOMP_NOINLINE Root* ReadManifest_140446F20(const char* name, byte* data, int type, void*, unsigned** indices)
{
    return ParseDocument(name, data, type, indices);
}

}
extern "C" __declspec(dllexport) Root* ParseBusDocument(const char* name, byte* data, int type, unsigned** indices)
{
    return ReadManifest_140446F20(name, data, type, nullptr, indices);
}

extern "C" __declspec(dllexport) void CopyMeterName(char* output, const char* name, size_t size)
{
    Copy_1401F9C10(output, name, size);
}

// @decomp va=0x1409599a0 symbol=InitSoundMeters_1409599A0 status=cleaned name=CSOM_SoundMeterFilterInit subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void InitSoundMeters_1409599A0()
{
    if (!MilesFilterRegister(Driver_1655B96F0, g_Filter_141723748))
        Fail("CSOM_SoundMeterFilterInit - MilesFilterRegister");
    void* filter = MilesFilterGetByName(Driver_1655B96F0, g_FilterName_141723750);
    if (!filter)
        Fail("CSOM_SoundMeterFilterInit - MilesFilterGetByName");
    void* index = MilesFilterGetPropertyByName(filter, g_Index_141723838);
    if (!index)
        Fail("CSOM_SoundMeterFilterInit - soundMeterFilterIndexProperty");

    const char* path = "scripts/audio/soundmeter_busses.rson";
    {
        alignas(16) Buffer buffer;
        buffer.grow = 0;
        buffer.data = nullptr;
        buffer.capacity = 0;
        buffer.flags = 0;
        buffer.get = 0;
        buffer.put = 0;
        buffer.error = 0;
        buffer.tabs = 0;
        buffer.offset = 0;
        buffer.maxPut = 0;
        buffer.getOverflow = GetOverflow_1401F9930;
        static_cast<volatile Buffer&>(buffer).putOverflow = PutOverflow_14047F000;
        buffer.swap = buffer.bigEndian = 0;

        FileSystem* fs = g_FS_14D40B390 + 1;
        auto* methods = fs->table;
        if (!methods->Read(fs, path, nullptr, &buffer, 0, 0, nullptr))
        {
            Error_140464C60("Could not load file 'scripts/audio/soundmeter_busses.rson'.\n");
            g_State_1655FC4EC.count = 0;
            return;
        }

        Root* root = ReadManifest_140446F20(path, buffer.data, 0x1004, nullptr, nullptr);
        if (root->type != 0x1008)
        {
            Error_140464C60("Error loading Miles Sound Meter info from 'scripts/audio/soundmeter_busses.rson': Data should be an array of objects.\n");
            goto invalid;
        }
        for (unsigned i = 0; i < root->count; ++i)
        {
            const char* bus = nullptr;
            float scale = 1.0f;
            for (Field* entry = root->first[i]; entry; entry = entry->next)
            {
                if (g_State_1655FC4EC.count == 4)
                {
                    Error_140464C60("Error loading Miles Sound Meter info from 'scripts/audio/soundmeter_busses.rson': Too many sound meters -- code limit is %d.\n", 4);
                    goto invalid;
                }
                if (!Compare_140466D30(entry->name, "bus"))
                {
                    if (entry->type != 2)
                    {
                        Error_140464C60("Error loading Miles Sound Meter info from 'scripts/audio/soundmeter_busses.rson': 'bus' must be a single string.\n");
                        goto invalid;
                    }
                    bus = entry->str;
                }
                else if (!Compare_140466D30(entry->name, "scale"))
                    scale = (float)entry->number;
                else
                {
                    Error_140464C60("Error loading Miles Sound Meter info from 'scripts/audio/soundmeter_busses.rson': only valid keys are 'bus' and 'scale', not '%s'.\n", entry->name);
                    goto invalid;
                }
            }
            if (!bus)
            {
                Error_140464C60("Error loading Miles Sound Meter info from 'scripts/audio/soundmeter_busses.rson': Sound meter must provide 'bus' value (a string).\n");
                goto invalid;
            }
            Copy_1401F9C10(g_State_1655FC4EC.list[g_State_1655FC4EC.count].name, bus, 64);
            _ReadBarrier();
            g_State_1655FC4EC.list[g_State_1655FC4EC.count].scale = scale;
            ++g_State_1655FC4EC.count;
        }
        goto cleanup;
    invalid:
        g_State_1655FC4EC.count = 0;
    cleanup:
        FreeValue_140444890(root, &g_Pool_14171C180);
        g_Pool_14171C180.release(&g_Pool_14171C180, root);
        buffer.get = 0;
        buffer.put = 0;
        buffer.offset = 0;
        buffer.maxPut = 0;
        buffer.error = 0;
        if (buffer.grow >= 0)
        {
            if (buffer.data)
            {
                Memory()->Free(buffer.data);
                buffer.data = nullptr;
            }
            buffer.capacity = 0;
        }
    }

    for (unsigned i = 0; i != g_State_1655FC4EC.count; ++i)
    {
        void* bus = MilesProjectGetBus(Driver_1655B96F0, g_State_1655FC4EC.list[i].name);
        if (!bus)
            Fail("CSOM_SoundMeterFilterInit - MilesProjectGetBus");
        void* effect = MilesBusAddFilter(bus, filter);
        if (!effect)
            Fail("CSOM_SoundMeterFilterInit - MilesBusAddFilter");
        MilesFilterSetPropertyValue(effect, index, (float)i);
    }
}
