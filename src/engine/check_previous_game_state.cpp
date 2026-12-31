// @decomp-flags /GA
// @decomp-remove-flags /GT
// Loads previousgamestate.txt, records crash bucket statistics if the prior session exited uncleanly, then writes a fresh state file.
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct KeyValues
{
    unsigned symbol : 24;
    unsigned low : 8;
    char* text;
    wchar_t* wide;
    union { s64 value; int number; };
    size_t reserved;
    union
    {
        unsigned flags;
        struct
        {
            u8 type, options;
            u16 high;
        };
    };
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    size_t extra;
};
static_assert(sizeof(KeyValues) == 80, "KeyValues layout");

struct KeySystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Alloc)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* slot3;
        const char* (*Name)(KeySystem*, int);
        void* slots[5];
        int (*GetSymbol)(KeySystem*, int*, const char*, bool);
    }* methods;
};

struct Buffer
{
    u8* data;
    ptrdiff_t capacity, grow, get, put;
    u8 error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
    unsigned swapped : 2;
};

struct CommandLine
{
    struct Methods
    {
        void* slots[4];
        const char* (*CheckParm)(CommandLine*, const char*, const char**);
    }* methods;
};

struct BaseFileSystem
{
    struct Methods
    {
        void* slots[10];
        bool (*FileExists)(BaseFileSystem*, const char*, const char*);
        void* slots2[4];
        bool (*WriteFile)(BaseFileSystem*, const char*, const char*, Buffer*);
    }* methods;
};

struct FileSystem
{
    struct Methods
    {
        void* slots[22];
        void (*CreateDirHierarchy)(FileSystem*, const char*, const char*);
    }* methods;
    BaseFileSystem base;
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C"
{
extern KeySystem g_Keys_141F105C0;
extern void Destroy_140473210(KeyValues*);
extern bool LoadFromFile_140473670(KeyValues*, BaseFileSystem*, const char*, const char*, void*);
extern KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern int GetInt_1404748F0(KeyValues*, const char*, int);
extern const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern void SetString_140474FD0(KeyValues*, const char*);
extern Allocator* g_Allocator_14D40B538;
extern Allocator* CreateAllocator_140462930();
extern CommandLine g_CommandLine_141F07600;
extern bool g_CommandLineReady_167208B0D;
extern FileSystem* g_FS_14D40B390;
extern void FillState_140233010(KeyValues*);
extern bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern bool PutOverflow_14047F000(Buffer*, ptrdiff_t);
extern void Put_14047EC90(Buffer*, const char*, ptrdiff_t);
extern void WriteName_140473A50(KeyValues*, void*, void*, Buffer*, const char*);
extern void SaveKeys_140473D60(KeyValues*, void*, void*, Buffer*, int);
extern bool LocalPath_140C93CA0(char*, size_t, const char*, const char*, const char*);
extern ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern int V_snprintf_14022F1C0(char*, size_t, const char*, ...);
extern int g_MapsBuckets_141717E10[16];
extern int g_TimeBuckets_141717B90[9];
extern char g_CrashStats_14B37D090[0x4B0];
}

static FORCEINLINE KeyValues* NewKey(const char* name)
{
    KeyValues* key = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (key)
    {
        key->symbol = 0;
        reinterpret_cast<u8*>(key)[3] = 0;
        key->type = 0;
        key->options = 0;
        key->high = 0;
        key->child = nullptr;
        key->peer = nullptr;
        key->chain = nullptr;
        key->text = nullptr;
        key->wide = nullptr;
        key->value = 0;
        int symbol = -1;
        int code = g_Keys_141F105C0.methods->GetSymbol(&g_Keys_141F105C0, &symbol, name, true);
        key->symbol = symbol;
        reinterpret_cast<u8*>(key)[3] = u8(code);
        key->high = u16(code >> 8);
    }
    else
        key = nullptr;
    return key;
}

static FORCEINLINE void DeleteKey(KeyValues* key)
{
    if (key)
    {
        Destroy_140473210(key);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, key);
    }
}

static FORCEINLINE bool CheckFNF()
{
    CommandLine* line = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    return line->methods->CheckParm(line, "-fnf", nullptr) != nullptr;
}

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pOnce);
extern "C" void _Init_thread_footer(int* pOnce);
extern "C" bool g_fnf_16A321D88;
extern "C" int g_fnfGuard_16A321D8C;

static FORCEINLINE bool LocalPath(char* path)
{
    if (g_fnfGuard_16A321D8C > _Init_thread_epoch)
    {
        _Init_thread_header(&g_fnfGuard_16A321D8C);
        if (g_fnfGuard_16A321D8C == -1)
        {
            g_fnf_16A321D88 = CheckFNF();
            _Init_thread_footer(&g_fnfGuard_16A321D8C);
        }
    }
    const char* directory = g_fnf_16A321D88 ? "/Respawn/Apex_fnf" : "/Respawn/Apex";
    return LocalPath_140C93CA0(path, 512, directory, "/local", "");
}

static FORCEINLINE void FormatBucket(char* out, int value, const int* buckets, unsigned count, int subtractEnd)
{
    for (int i = 1; static_cast<unsigned>(i) < count; ++i)
    {
        if (value < buckets[i])
        {
            V_snprintf_14022F1C0(out, 0x80, "%d-%d", buckets[static_cast<s64>(i) - 1], buckets[i] - subtractEnd);
            return;
        }
    }
    V_snprintf_14022F1C0(out, 0x80, "%d+", buckets[count - 1]);
}
static FORCEINLINE void FormatCrashStats(KeyValues* prev)
{
    KeyValues* buildKey = FindKey_1404744E0(prev, "state.buildString", false);
    KeyValues* mapKey = FindKey_1404744E0(prev, "state.lastMapFullyConnectedTo", false);
    KeyValues* timeKey = FindKey_1404744E0(prev, "state.lastTimeStampInMinutes", false);
    KeyValues* totalMapsKey = FindKey_1404744E0(prev, "state.totalMapsFullyConnectedTo", false);
    if (buildKey && mapKey && timeKey && totalMapsKey)
    {
        const char* build = GetString_140474AE0(buildKey, nullptr, "");
        int totalMaps = GetInt_1404748F0(totalMapsKey, nullptr, 0);
        char mapsBuf[0x80];
        FormatBucket(mapsBuf, totalMaps, g_MapsBuckets_141717E10, 16, 1);

        int minutes = GetInt_1404748F0(timeKey, nullptr, 0);
        char timeBuf[0x80];
        FormatBucket(timeBuf, minutes, g_TimeBuckets_141717B90, 9, 0);

        const char* mapName = GetString_140474AE0(mapKey, nullptr, "");
        V_snprintf_14022F1C0(
            g_CrashStats_14B37D090,
            sizeof(g_CrashStats_14B37D090),
            "clientCrashes.%s.lastMap.%s:1|c\nclientCrashes.%s.totalMaps.%s:1|c\nclientCrashes.%s.lastTimeStamp.%s:1|c\n",
            build, mapName,
            build, mapsBuf,
            build, timeBuf);
    }
}
}

// @decomp va=0x1402330b0 symbol=CheckPreviousGameState_1402330B0 status=cleaned name=sub_1402330b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CheckPreviousGameState_1402330B0()
{
    KeyValues* prev = NewKey("GameState");
    char dir[512];
    char file[260];
    if (LocalPath(dir))
        Format_14047CBE0(file, sizeof(file), "%s/%s", dir, "previousgamestate.txt");

    if (g_FS_14D40B390->base.methods->FileExists(&g_FS_14D40B390->base, PointerOps::ThroughSimd(file), nullptr))
    {
        LoadFromFile_140473670(prev, g_FS_14D40B390 ? &g_FS_14D40B390->base : nullptr, file, nullptr, nullptr);
        KeyValues* wasRunning = FindKey_1404744E0(prev, "state.wasGameRunning", false);
        if (wasRunning && GetInt_1404748F0(wasRunning, nullptr, 0))
            FormatCrashStats(prev);
        DeleteKey(prev);
    }

    {
        KeyValues* root = NewKey("GameState");
        FillState_140233010(root);
        if (KeyValues* key = FindKey_1404744E0(root, "state.wasGameRunning", true))
        {
            key->number = 1;
            key->type = 2;
        }
        if (KeyValues* key = FindKey_1404744E0(root, "state.lastMapFullyConnectedTo", true))
            SetString_140474FD0(key, "no_map");

        alignas(16) Buffer buf;
        buf.data = nullptr;
        buf.capacity = 0;
        buf.grow = 0;
        buf.error = buf.flags = 0;
        buf.get = 0;
        buf.put = 0;
        buf.tabs = 0;
        buf.offset = 0;
        buf.maxPut = 0;
        buf.getOverflow = GetOverflow_1401F9930;
        buf.putOverflow = PutOverflow_14047F000;
        buf.swapped = 0;
        Put_14047EC90(&buf, "\"", 1);
        const char* name = root ? g_Keys_141F105C0.methods->Name(&g_Keys_141F105C0,
            (root->high << 8) | root->low) : "";
        WriteName_140473A50(root, nullptr, nullptr, &buf, name);
        Put_14047EC90(&buf, "\"\n", 2);
        Put_14047EC90(&buf, "{\n", 2);
        SaveKeys_140473D60(root, nullptr, nullptr, &buf, 1);
        Put_14047EC90(&buf, "}\n", 2);

        if (LocalPath(dir))
            g_FS_14D40B390->methods->CreateDirHierarchy(g_FS_14D40B390, dir, nullptr);
        char outDir[512];
        if (LocalPath(outDir))
            Format_14047CBE0(file, sizeof(file), "%s/%s", outDir, "previousgamestate.txt");
        g_FS_14D40B390->base.methods->WriteFile(&g_FS_14D40B390->base, file, nullptr, &buf);

        if (buf.grow >= 0 && buf.data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, buf.data);
        }
        DeleteKey(root);
    }
}
