// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Source Engine engine: StartGameState and EndGameState helpers.
#include "tier0/platform.h"
#include <intrin.h>

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}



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
            byte type, options;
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
extern "C" KeySystem g_Keys_141F105C0;
extern "C" void Destroy_140473210(KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

static FORCEINLINE KeyValues* NewKey(const char* name)
{
    KeyValues* key = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (key)
    {
        key->symbol = 0;
        reinterpret_cast<byte*>(key)[3] = 0;
        key->flags = 0;
        key->child = nullptr;
        key->peer = nullptr;
        key->chain = nullptr;
        key->text = nullptr;
        key->wide = nullptr;
        key->value = 0;
        int symbol = -1;
        int code = g_Keys_141F105C0.methods->GetSymbol(&g_Keys_141F105C0, &symbol, name, true);
        key->symbol = symbol;
        reinterpret_cast<byte*>(key)[3] = byte(code);
        key->high = u16(code >> 8);
    }
    else
        key = nullptr;
    return key;
}


struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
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
        void* slots[15];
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
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" FileSystem* g_FS_14D40B390;
extern "C" void FillState_140233010(KeyValues*);
extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);
extern "C" void Put_14047EC90(Buffer*, const char*, ptrdiff_t);
extern "C" void WriteName_140473A50(KeyValues*, void*, void*, Buffer*, const char*);
extern "C" void SaveKeys_140473D60(KeyValues*, void*, void*, Buffer*, int);
extern "C" bool LocalPath_140C93CA0(char*, size_t, const char*, const char*, const char*);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);

static FORCEINLINE bool CheckFNF()
{
    CommandLine* line = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    return line->methods->CheckParm(line, "-fnf", nullptr) != nullptr;
}

static FORCEINLINE bool LocalPath(char* path)
{
    static bool fnf = CheckFNF();
    const char* directory = fnf ? "/Respawn/Apex_fnf" : "/Respawn/Apex";
    directory = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(directory))));
    return LocalPath_140C93CA0(path, 512, directory, "/local", "");
}

static FORCEINLINE int CompareName(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }
    }
}

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return CompareName(left, right);
}

extern "C" int g_MapCount_14B37C528;
extern "C" size_t CopyMap_1401F9C10(char *, const char *, size_t);
extern "C" int LowerCase_1411BC5AC(int);

static FORCEINLINE void SaveState(const char *map)
{
    if (Compare_140466D30(map, reinterpret_cast<const char *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t("mp_lobby"))))))
        ++g_MapCount_14B37C528;
    KeyValues* root;
    union alignas(16) { char name[64]; Buffer buf; };
    {
        name[0] = 0;
        size_t length = CopyMap_1401F9C10(name, *map ? map : "no_map", sizeof(name));
        for (int i = 0; i < length; ++i)
            name[i] = char(LowerCase_1411BC5AC(name[i]));
        root = NewKey("GameState");
        FillState_140233010(root);
        if (auto* key = FindKey_1404744E0(root, "state.wasGameRunning", true))
        {
            key->number = 1;
            key->type = 2;
        }
        if (auto* key = FindKey_1404744E0(root, "state.lastMapFullyConnectedTo", true))
            SetString_140474FD0(key, name);
    }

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
    const char* keyName = root ? g_Keys_141F105C0.methods->Name(&g_Keys_141F105C0,
        (root->high << 8) | root->low) : "";
    WriteName_140473A50(root, nullptr, nullptr, &buf, keyName);
    Put_14047EC90(&buf, "\"\n", 2);
    Put_14047EC90(&buf, "{\n", 2);
    SaveKeys_140473D60(root, nullptr, nullptr, &buf, 1);
    Put_14047EC90(&buf, "}\n", 2);

    char directory[512];
    if (LocalPath(directory))
        g_FS_14D40B390->methods->CreateDirHierarchy(g_FS_14D40B390, directory, nullptr);
    char path[512];
    char file[260];
    if (LocalPath(path))
        Format_14047CBE0(file, sizeof(file), "%s/%s", path, "previousgamestate.txt");
    g_FS_14D40B390->base.methods->WriteFile(&g_FS_14D40B390->base, file, nullptr, &buf);

    if (buf.grow >= 0 && buf.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, buf.data);
    }
    if (root)
    {
        Destroy_140473210(root);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, root);
    }
}
}

// @decomp va=0x1402338b0 symbol=SaveMapState_1402338B0 status=cleaned name=SaveMapState subsys=engine_core
extern "C" DECOMP_NOINLINE void SaveMapState_1402338B0(const char *map, bool running)
{
    bool flag = *(&running);
    SaveState(map);
}
