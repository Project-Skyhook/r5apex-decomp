// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <string.h>
#include <new>

// --- Merged from zqfr_initialize_log.cpp ---
namespace src_m0 {
// Filesystem: initializes thread-safe filesystem logging state.

namespace
{
union Lock
{
    struct
    {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};
struct FileSystem
{
    byte pad[0x160];
    void* log;
    bool debug;
};
extern "C" Lock g_SymbolLock_1635A3C70;
extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(Lock*);
extern "C" u8 g_PathSymbols_1635A3C10[];
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" u16 g_Bsp_14172DC8C;
extern "C" u16 g_Game_14172DA2C;
extern "C" void* g_CVar_14D40B348;
extern "C" void ConVar_Register_14046F2A0(int, void*);
extern "C" byte g_FileState_1635A3FC0[];
extern "C" void** g_CommandLine_141F07600;
extern "C" bool g_HasCommandLine_167208B0D;
extern "C" void InitializeFileState_1403993B0(void*);
extern "C" const char* GetEnvironment_1411BB8F0(const char*);
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" void* OpenStream_1411B2A54(const char*, const char*);

__forceinline void InitializePathSymbol(u16& result, const char* name)
{
    auto& lock = g_SymbolLock_1635A3C70;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
    u16 symbol;
    FindSymbol_140480280(g_PathSymbols_1635A3C10, &symbol, name);
    result = symbol;
    lock.word = 0;
}

__forceinline const char* GetOption(const char* name)
{
    auto* line = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
    return reinterpret_cast<const char*(*)(void*, const char*, const char*)>((*line)[9])(line, name, nullptr);
}
}

// @decomp va=0x14037ed60 symbol=InitializeFileSystemLog status=cleaned name=InitializeFileSystemLog subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int InitializeFileSystemLog(FileSystem* self)
{
    if (g_CVar_14D40B348)
        ConVar_Register_14046F2A0(0, nullptr);
    InitializePathSymbol(g_Bsp_14172DC8C, "BSP");
    InitializePathSymbol(g_Game_14172DA2C, "GAME");
    if (GetEnvironment_1411BB8F0("fs_debug") || GetOption("-fs_debug"))
        self->debug = true;
    if (const char* path = GetOption("-fs_log"))
    {
        self->log = OpenStream_1411B2A54(path, "w");
        if (!self->log)
            return 0;
        PrintStream_1401DBCB0(self->log, "@echo off\n");
        PrintStream_1401DBCB0(self->log, "setlocal\n");
        if (const char* target = GetOption("-fs_target"))
            PrintStream_1401DBCB0(self->log, "set fs_target=\"%s\"\n", target);
        PrintStream_1401DBCB0(self->log, "if \"%%fs_target%%\" == \"\" goto error\n");
        PrintStream_1401DBCB0(self->log, "@echo on\n");
    }
    InitializeFileState_1403993B0(g_FileState_1635A3FC0);
    return 1;
}
} // namespace src_m0

// --- Merged from zqfr_input_entries.cpp ---
namespace src_m1 {
// Input system: implements ReleaseInputEntries, UpdateLookupWeight.

extern "C" void FreeInputEntry_14117FCF0(void*, u64);
extern "C" void*** g_InputService_14D40B348;
extern "C" bool g_InputRegistered_14D40BB0A;
extern "C" int g_InputToken_14171C19C;
struct InputEntries
{
    void* vtable;
    void** entries;
    byte pad[16];
    int count;
};
extern "C" int g_LookupIds_14C199FC8[];
extern "C" float g_LookupValues_14C19A048[][11];

// @decomp va=0x14039e490 symbol=ReleaseInputEntries status=cleaned name=ReleaseInputEntries subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseInputEntries(InputEntries* self)
{
    while (self->count)
    {
        void* entry = self->entries[self->count - 1];
        --self->count;
        FreeInputEntry_14117FCF0(entry, 16);
    }
    if (g_InputService_14D40B348 && g_InputRegistered_14D40BB0A)
    {
        reinterpret_cast<void(*)(void*, int)>((*g_InputService_14D40B348)[11])(g_InputService_14D40B348, g_InputToken_14171C19C);
        g_InputToken_14171C19C = -1;
        g_InputRegistered_14D40BB0A = false;
    }
}

// @decomp va=0x1403aaad0 symbol=UpdateLookupWeight status=cleaned name=UpdateLookupWeight subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UpdateLookupWeight(int id, float weight)
{
    for (u64 i = 0; i != 32; ++i)
    {
        if (g_LookupIds_14C199FC8[i] == id)
        {
            float* lookup = g_LookupValues_14C19A048[i];
            if (lookup)
                lookup[8] = weight;
            return;
        }
    }
}
} // namespace src_m1

// --- Merged from zqfr_input_init.cpp ---
namespace src_m2 {
// Input system: initializes input subsystem state from CVars and command-line flags.

namespace
{
extern "C" void* g_CVar_14D40B348;
extern "C" void ConVar_Register_14046F2A0(int, void*);
extern "C" void** g_CommandLine_141F07600;
extern "C" bool g_HasCommandLine_167208B0D;
extern "C" unsigned Plat_MSTime();
extern "C" void InitKeyTranslation_1403A1620();
extern "C" void InitControllerKeys_1403A1C50();
extern "C" void* LoadModule_1404727B0(const char*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void CInputSystem_InitControllerSlot(void*, void*, int);
extern "C" void PollControllers_1403A0620(void*);
extern "C" __declspec(dllimport) unsigned RegisterWindowMessageA(const char*);
extern "C" __declspec(dllimport) void* CreateEventA(void*, int, int, const char*);
extern "C" __declspec(dllimport) void* LoadCursorA(void*, const char*);
extern "C" __declspec(dllimport) void* GetProcAddress(void*, const char*);
extern "C" void* memset(void*, int, u64);
extern "C" void* g_GetState_14C199FA0;
extern "C" void* g_SetState_14C199F98;
extern "C" void* g_GetCapabilities_14C199FA8;
extern "C" void* g_RegisterDevices_14C199F80;
extern "C" void* g_GetRawInput_14C199EB8;

__forceinline int FindArgument(const char* name)
{
    auto* line = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
    return reinterpret_cast<int(*)(void*, const char*)>((*line)[11])(line, name);
}

struct InputSystem
{
    byte reserved[0x1e];
    bool initialized;
    byte pad0[0xcd4 - 0x1f];
    unsigned time;
    byte pad1[0x10];
    unsigned wheelMessage;
    int controllerCount;
    byte pad2[0x1080 - 0xcf0];
    byte slots[4][0x1c0];
    byte pad3[4];
    bool rawInput;
    byte pad4[0x17c8 - 0x1785];
    void* event;
    void* cursors[14];
    byte pad5[0x80];
    void* xinput;
    void* user32;
    byte pad6[8];
    bool ignoreLocal;
};
}

// @decomp va=0x14039e9b0 symbol=InitInputSystem status=cleaned name=InitInputSystem subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int InitInputSystem(InputSystem* __restrict self)
{
    self->initialized = false;
    if (g_CVar_14D40B348)
        ConVar_Register_14046F2A0(0, nullptr);
    self->time = Plat_MSTime();
    self->wheelMessage = RegisterWindowMessageA("MSWHEEL_ROLLMSG");
    self->event = CreateEventA(nullptr, 0, 0, nullptr);
    if (!self->event)
        return 0;

    InitKeyTranslation_1403A1620();
    InitControllerKeys_1403A1C50();
    self->xinput = LoadModule_1404727B0("XInput1_3.dll");
    if (!self->xinput)
        Error_140464C60("Unable to load '%s'.\n", "XInput1_3.dll");
    self->controllerCount = 0;
    g_GetState_14C199FA0 = GetProcAddress(self->xinput, "XInputGetState");
    g_SetState_14C199F98 = GetProcAddress(self->xinput, "XInputSetState");
    g_GetCapabilities_14C199FA8 = GetProcAddress(self->xinput, "XInputGetCapabilities");
    if (g_GetState_14C199FA0 && g_SetState_14C199F98 && g_GetCapabilities_14C199FA8 && !FindArgument("-nojoy"))
    {
        self->ignoreLocal = FindArgument("-gamepad_ignore_local") != 0;
        auto* slot = self->slots;
        for (int i = 0; i < 4; ++i, ++slot)
            CInputSystem_InitControllerSlot(self, *slot, i);
    }
    memset(self->cursors, 0, sizeof(self->cursors));
    self->cursors[0] = nullptr;
    self->cursors[1] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f00));
    self->cursors[2] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f01));
    self->cursors[3] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f02));
    self->cursors[4] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f03));
    self->cursors[5] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f8a));
    self->cursors[6] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f04));
    self->cursors[7] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f82));
    self->cursors[8] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f83));
    self->cursors[9] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f84));
    self->cursors[10] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f85));
    self->cursors[11] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f86));
    self->cursors[12] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f88));
    self->cursors[13] = LoadCursorA(nullptr, reinterpret_cast<const char*>(0x7f89));

    self->rawInput = false;
    self->user32 = LoadModule_1404727B0("USER32.dll");
    if (self->user32)
    {
        g_RegisterDevices_14C199F80 = GetProcAddress(self->user32, "RegisterRawInputDevices");
        g_GetRawInput_14C199EB8 = GetProcAddress(self->user32, "GetRawInputData");
        if (g_RegisterDevices_14C199F80 && g_GetRawInput_14C199EB8)
            self->rawInput = true;
    }
    PollControllers_1403A0620(self);
    self->initialized = true;
    return 1;
}
} // namespace src_m2

// --- Merged from zqfr_localization.cpp ---
namespace src_m3 {
// Localization: loads a list of localization string files from the GAME search path.

namespace
{
struct FileSystem
{
    void** methods;
    void** base;
};
extern "C" FileSystem* g_FileSystem_14D40B390;
extern "C" u64 SkipChars_1411BEF34(const char*, const char*);
extern "C" u64 UntilChars_1411BEE94(const char*, const char*);
extern "C" int FormatCount_Dynamic(char*, int, const char*, ...);
extern "C" void AddLocalizationFile_1403A4830(void*, const char*, int);

__forceinline char* NextToken(char*& text, const char* separators)
{
    text += SkipChars_1411BEF34(text, separators);
    char* start = text;
    if (!*text)
        return nullptr;
    text += UntilChars_1411BEE94(text, separators);
    if (*text)
        *text++ = 0;
    return start;
}
}

// @decomp va=0x1403a3ac0 symbol=LoadLocalizationList status=cleaned name=LoadLocalizationList subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void LoadLocalizationList(void* self, const char* path)
{
    auto*& fs = g_FileSystem_14D40B390;
    using Open = void* (*)(void*, const char*, const char*, const char*, int);
    using Size = u64 (*)(void*, void*);
    using Alignment = bool (*)(void*, void*, u64*, void*, void*);
    using Allocate = char* (*)(void*, void*, u64, int);
    using Read = u64 (*)(void*, void*, u64, u64, void*);
    using Close = void (*)(void*, void*);
    using Free = void (*)(void*, void*);
    void* file = reinterpret_cast<Open>(fs->base[2])(&fs->base, path, "rt", "GAME", 0);
    if (!file)
        return;

    u64 length = reinterpret_cast<Size>(fs->base[7])(&fs->base, file);
    u64 capacity = length + 2;
    u64 alignment;
    if (reinterpret_cast<Alignment>(fs->methods[69])(fs, file, &alignment, nullptr, nullptr))
        capacity = (capacity + alignment - 1) & ~(alignment - 1);

    char* buffer = reinterpret_cast<Allocate>(fs->methods[70])(fs, file, capacity, 0);
    char* cursor = buffer;
    char resource[512];
    resource[0] = 0;
    u64 count = reinterpret_cast<Read>(fs->methods[60])(fs, buffer, capacity, length, file);
    if (count)
    {
        buffer[count] = 0;
        buffer[count + 1] = 0;
        while (char* line = NextToken(cursor, "\r\n"))
        {
            while (char* token = NextToken(line, " \t"))
            {
                const char* comment = "//";
                u64 i = 0;
                while (comment[i])
                {
                    if (token[i] != comment[i])
                        goto addResource;
                    ++i;
                }
                if (i)
                    break;
            addResource:
                FormatCount_Dynamic(resource, sizeof(resource), "resource/%s_%%language%%.txt", token);
                AddLocalizationFile_1403A4830(self, resource, 0);
                if (line == cursor)
                    break;
            }
        }
    }
    reinterpret_cast<Close>(fs->base[3])(&fs->base, file);
    reinterpret_cast<Free>(fs->methods[71])(fs, buffer);
}
} // namespace src_m3

// --- Merged from zqfr_logcopy.cpp ---
namespace src_m4 {
// Filesystem: logs a file copy path relative to the current working directory.

namespace
{
struct FileSystem
{
    byte pad[0x160];
    void* log;
    bool debug;
};
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
extern "C" char* Cwd_1411BA754(char*, ptrdiff_t);
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);

static FORCEINLINE int Upper(int c)
{
    return c >= 'a' && c <= 'z' ? c - 32 : c;
}
static FORCEINLINE bool SamePrefix(const char* a, const char* b, size_t count)
{
    while (count--)
    {
        int left = *a++, right = *b++;
        if (left != right)
        {
            left = Upper(left);
            right = Upper(right);
            if (left != right)
                return false;
        }
        if (!left)
            break;
    }
    return true;
}
}

// @decomp va=0x140386180 symbol=LogFileCopy_140386180 status=cleaned name=LogFileCopy subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void LogFileCopy_140386180(FileSystem* self, const char* path)
{
    if (!self->log)
        return;
    char current[512];
    Cwd_1411BA754(current, 511);
    size_t used = strlen(current);
    size_t count = 1;
    if (used + count >= sizeof(current))
        count = sizeof(current) - used - 1;
    if (count)
        Append_1411C1A80(current, "\\", count)[511] = 0;
    size_t len = strlen(current);
    u64 n;
    _addcarry_u64(0, len, 0, &n);
    if (!SamePrefix(current, path, n))
        return;
    char dest[512];
    strcpy(dest, "%fs_target%\\");
    strcat(dest, path + len);
    char command[1024];
    Format_14047CBE0(command, sizeof(command), "copy \"%s\" \"%s\"\n", path, dest);
    char directory[512];
    CopyText_1411BD6D0(directory, dest, sizeof(directory));
    directory[511] = 0;
    ptrdiff_t i = strlen(directory) - 1;
    if (i > 0)
    {
        while (directory[i] != '\\' && directory[i] != '/' && --i > 0)
        {
        }
        directory[i] = 0;
    }
    PrintStream_1401DBCB0(self->log, "mkdir \"%s\"\n", directory);
    PrintStream_1401DBCB0(self->log, "%s", command);
}
} // namespace src_m4

// --- Merged from zqfr_lookups.cpp ---
namespace src_m5 {
// Filesystem: implements DispatchQueuedBoolCall, GetMaterialEntryValues, CreateRegisteredMaterial.

struct CallbackEntry
{
    bool (*invoke)(byte*, void*, void*, void*, void*);
    int offset;
    bool* result;
    byte* context;
    void* args[4];
};
struct CallbackQueue
{
    void* vtable;
    byte* data;
    unsigned size;
    unsigned cursor;
};
struct MaterialEntry
{
    unsigned key;
    unsigned (*values)[7];
    MaterialEntry* next;
};
extern "C" MaterialEntry* g_MaterialEntries_163F0EA50[];
extern "C" void*** CreateMaterial_1403AB4E0(const char*, bool, int, void*);
extern "C" void RegisterMaterial_1403B20E0(void*, void*);


// @decomp va=0x1403b1d90 symbol=DispatchQueuedBoolCall status=cleaned name=DispatchQueuedBoolCall subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DispatchQueuedBoolCall(CallbackQueue* queue)
{
    auto* entry = reinterpret_cast<CallbackEntry*>(queue->data + queue->cursor);
    bool result = entry->invoke(entry->context + entry->offset, entry->args[0], entry->args[1], entry->args[2], entry->args[3]);
    bool* out = entry->result;
    queue->cursor += sizeof(*entry);
    *out = result;
}

// @decomp va=0x1403bd6a0 symbol=GetMaterialEntryValues status=cleaned name=GetMaterialEntryValues subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void GetMaterialEntryValues(void*, int bucket, unsigned key, unsigned index, unsigned* out)
{
    for (auto* entry = g_MaterialEntries_163F0EA50[bucket]; entry; entry = entry->next)
    {
        if (entry->key == key)
        {
            const auto* values = entry->values[index];
            out[0] = values[0];
            out[1] = values[1];
            out[4] = 0;
            out[2] = values[2];
            out[3] = values[3];
            return;
        }
    }
}

// @decomp va=0x1403bf040 symbol=CreateRegisteredMaterial status=cleaned name=CreateRegisteredMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CreateRegisteredMaterial(u8* self, const char* name, bool procedural, void* data)
{
    auto material = CreateMaterial_1403AB4E0(name, procedural, 10, data);
    reinterpret_cast<void(*)(void*)>((*material)[12])(material);
    RegisterMaterial_1403B20E0(self + 0x3d0, material);
    return material;
}
} // namespace src_m5

// --- Merged from zqfr_mapvpk.cpp ---
namespace src_m6 {
namespace
{
struct FileStat
{
    byte data[48];
};
struct FileSystem
{
    struct Ops
    {
        void* slots[12];
        void (*AddSearchPath)(FileSystem*, const char*, const char*, int);
        void* more[5];
        void (*GetSearchPath)(FileSystem*, const char*, bool, char*, size_t);
        void* reserved[102];
        int (*Stat)(FileSystem*, const char*, FileStat*);
    }* ops;
};
struct Pack
{
    struct Methods
    {
        void* reserved[4];
        bool (*Find)(Pack*, const char*, int*, size_t*, size_t*);
    }* methods;
    byte reserved[0x40];
    const char* name;
    size_t capacity, grow, length;
    bool isMap;
};
struct SearchPath
{
    byte reserved[16];
    u16 symbol;
    byte pad[14];
    Pack* pack;
};
struct alignas(16) Search
{
    int index;
    byte reserved[28];
    int count;
    byte paths[28];
    int visited;
    byte pad[4];
    SearchPath fallback;
    byte rest[0x148 - sizeof(SearchPath)];
    bool active;
};
struct alignas(8) AsyncFile
{
    int handle;
    byte state[68];
};
extern "C" {
extern byte g_Mode_1671061C6;
extern FileSystem* g_Files_14D40B390;
const char* FindString_14119E548(const char*, const char*);
void BeginSearch_14037DD80(Search*, void*, const char**, const char*, int);
SearchPath* NextPath_14038BF60(Search*);
void EndSearch_140384B10(Search*);
AsyncFile* OpenAsync_14038B050(FileSystem*, AsyncFile*, const char*);
extern char g_PathSymbols_1635A3C10;
const char* String_14033D690(void*, const u16*);
ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
void Error_140464C60(const char*, ...);
}
static FORCEINLINE void Copy(char* dest, const char* src, ptrdiff_t size)
{
    std::strncpy(dest, src, size);
    if (size > 0)
        dest[size - 1] = 0;
}
static FORCEINLINE void NormalizeSlashes(char* path)
{
    char ch = *path;
    while (ch)
    {
        if (ch == '/' || ch == '\\')
            *path = '\\';
        ch = *++path;
    }
}
}

// @decomp va=0x140383a60 symbol=MapVpkExists_140383A60 status=cleaned name=MapVpkExists subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool MapVpkExists_140383A60(FileSystem* fs, const char* map)
{
    char extension[] = "_dir.vpk";
    bool lobby = false;
    g_Files_14D40B390->ops->AddSearchPath(g_Files_14D40B390, ".", "MAIN", 1);
    if (!g_Mode_1671061C6)
        return false;
    if (FindString_14119E548(map, "mp_lobby"))
        lobby = true;

    char input[260];
    char path[512];
    char mod[260];
    if (g_Mode_1671061C6 == 1)
        Format_14047CBE0(input, sizeof(input), "vpk/%sclient_%s.bsp.pak000%s", "english", lobby ? "mp_common" : map, extension);
    else
        Format_14047CBE0(input, sizeof(input), "vpk/%sserver_%s.bsp.pak000%s", "english", lobby ? "mp_common" : map, extension);

    char out[260];
    union { const char* name; u16 symbol; };
    name = input;
    Copy(out, name, sizeof(out));
    struct { Search search; FileStat stat; AsyncFile file; } work;
    Search& search = work.search;
    BeginSearch_14037DD80(&search, fs, &name, nullptr, 1);
    const char* relative = name;
    SearchPath* current;
    if (search.count)
    {
        search.visited = 0;
        search.index = -1;
        search.active = false;
        current = NextPath_14038BF60(&search);
        if (!current)
        {
missing:
            if (OpenAsync_14038B050(fs, &work.file, relative)->handle != -1)
            {
                fs->ops->GetSearchPath(fs, "MOD", false, mod, sizeof(mod));
                Format_14047CBE0(out, sizeof(out), "%s%s", mod, relative);
                goto found;
            }
            goto failed;
        }
    }
    else
        current = &search.fallback;

    do
    {
        Pack* pack = current->pack;
        if (pack)
        {
            struct alignas(8) { int index; } match;
            struct { size_t bytes, offset; } entry;
            if (pack->methods->Find(pack, relative, &match.index, &entry.offset, &entry.bytes))
            {
                const char* packName = "";
                if (pack->length)
                    packName = pack->name;
                Copy(out, packName, sizeof(out));
                ptrdiff_t len = std::strlen(out);
                if (len > 0 && out[len - 1] != '\\' && out[len - 1] != '/')
                {
                    if (len + 1 >= ptrdiff_t(sizeof(out)) - ptrdiff_t(std::strlen(out)))
                        Error_140464C60("V_AppendSlash: ran out of space on %s.", out);
                    out[len] = '\\';
                    out[len + 1] = 0;
                }
                ptrdiff_t used = std::strlen(out);
                Copy(out + used, relative, ptrdiff_t(sizeof(out)) - used);
                goto found;
            }
        }
        else
        {
            symbol = current->symbol;
            const char* directory = String_14033D690(&g_PathSymbols_1635A3C10, &symbol);
            Format_14047CBE0(path, sizeof(path), "%s%s", directory, relative);
            NormalizeSlashes(path);
            if (fs->ops->Stat(fs, path, &work.stat) != -1)
            {
                Copy(out, path, sizeof(out));
                goto found;
            }
        }
        current = NextPath_14038BF60(&search);
    } while (current);
    goto missing;

failed:
    EndSearch_140384B10(&search);
    return false;
found:
    EndSearch_140384B10(&search);
    return true;
}
} // namespace src_m6

// --- Merged from zqfr_modes.cpp ---
namespace src_m7 {
// Filesystem: implements MaterialPoolHandle, CompareFileNames, AssignResourceHandle, FileSystemGetStat.
extern "C" u8 g_MaterialPool_1635C7990[];
extern "C" int strcmp(const char*, const char*);
extern "C" void* GetResource_1403EF6E0(int, int, int);
extern "C" int FileStat_1411BA30C(const char*, void*);
// @decomp va=0x1403b4270 symbol=MaterialPoolHandle status=cleaned name=MaterialPoolHandle subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u16 MaterialPoolHandle(const u8* self)
{
    return 0x8000 | u16(u64(self - g_MaterialPool_1635C7990) >> 8);
}
// @decomp va=0x140393a80 symbol=CompareFileNames status=cleaned name=CompareFileNames subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CompareFileNames(const char* const* a, const char* const* b)
{
    return strcmp(*a, *b);
}
// @decomp va=0x1403abd80 symbol=AssignResourceHandle status=cleaned name=AssignResourceHandle subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AssignResourceHandle(void** out, int id)
{
    *out = GetResource_1403EF6E0(id, 0, 2);
}
// @decomp va=0x14038e380 symbol=FileSystemGetStat status=cleaned name=FileSystemGetStat subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int FileSystemGetStat(void*, const char* path, void* out)
{
    u64 local[6];
    if (!path)
        return -1;
    return FileStat_1411BA30C(path, out ? out : local);
}
} // namespace src_m7

// --- Merged from zqfr_parameter_data.cpp ---
namespace src_m8 {
// Filesystem/material: checks presence and resets parameter data entries.

namespace
{
struct Entry
{
    u16 key, offset;
    u8 type;
    signed char flags;
};

struct ParameterSet
{
    void* table;
    void* base;
    u8 padding[48];
    Entry* entries;
    u8* data;
};
extern "C" void ResetEntry_1403DDBD0(Entry**, int, int);
}

// @decomp va=0x1403b6700 symbol=HasParameterData status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool HasParameterData(ParameterSet* set, short index)
{
    if (index < 1000)
    {
        using Read = bool(*)(void*, short);
        return (*static_cast<Read**>(set->base))[105](set->base, index);
    }
    auto& entry = set->entries[index - 1000];
    auto data = *reinterpret_cast<const char**>(entry.offset + set->data);
    if (!data)
        return false;
    if (entry.flags < 0 && !*data)
        return false;
    return true;
}

// @decomp va=0x1403b69d0 symbol=ResetParameter status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ResetParameter(ParameterSet* set, short index)
{
    int slot = index - 1000;
    if (slot < 0)
    {
        using Reset = void(*)(void*, short);
        (*static_cast<Reset**>(set->base))[114](set->base, index);
        return;
    }
    ResetEntry_1403DDBD0(&set->entries, slot, 0);
}
} // namespace src_m8

// --- Merged from zqfr_parameters.cpp ---
namespace src_m9 {
// Filesystem/material: reads 2-, 3-, and 4-component parameter values.

namespace
{
struct Entry
{
    unsigned short type, offset, length;
};

struct ParameterSet
{
    void* table;
    void* base;
    u8 padding[48];
    Entry* entries;
    u8* data;
};

template<int Count, int Slot>
__forceinline void ReadParameter(ParameterSet* set, short index, unsigned* result)
{
    if (index < 1000)
    {
        using Fetch = void (*)(void*, short, unsigned*);
        (*static_cast<Fetch**>(set->base))[Slot](set->base, index, result);
        return;
    }

    auto values = reinterpret_cast<unsigned*>(set->data + set->entries[index - 1000].offset);
    result[0] = values[0];
    result[1] = values[1];
    if (Count >= 3)
        result[2] = values[2];
    if (Count >= 4)
        result[3] = values[3];
}
}

// @decomp va=0x1403b68a0 symbol=ReadParameter2 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReadParameter2(ParameterSet* set, short index, unsigned* result)
{
    ReadParameter<2, 110>(set, index, result);
}

// @decomp va=0x1403b68e0 symbol=ReadParameter3 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReadParameter3(ParameterSet* set, short index, unsigned* result)
{
    ReadParameter<3, 111>(set, index, result);
}

// @decomp va=0x1403b6930 symbol=ReadParameter4 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReadParameter4(ParameterSet* set, short index, unsigned* result)
{
    ReadParameter<4, 112>(set, index, result);
}
} // namespace src_m9

// --- Merged from zqfr_patch_sections.cpp ---
namespace src_m10 {
// Material system: merges insert and replace KeyValues patch sections into a material.

namespace KeyValueTree
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Slot2();
    virtual int Symbol(const char*, bool);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetSymbol(int*, const char*, bool);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    void* string;
    void* wideString;
    void* value;
    byte reserved[8];
    union
    {
        int flags;
        struct { byte type, options; u16 nameHigh; };
    };
    Key* peer;
    static FORCEINLINE Key* Next(Key* key) { return key ? key->peer : nullptr; }
    Key* child;
    Key* chain;
    void* data;

    static void* operator new(size_t size) noexcept
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->Alloc(int(size));
    }

    FORCEINLINE Key(const char* name)
    {
        symbol = 0;
        nameLow = 0;
        flags = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        string = nullptr;
        wideString = nullptr;
        value = nullptr;
        int id = -1;
        int exact = reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetSymbol(&id, name, true);
        symbol = id;
        nameLow = exact;
        nameHigh = exact >> 8;
    }
};
}
using namespace KeyValueTree;

static_assert(sizeof(Key) == 0x50, "KeyValues size");

static FORCEINLINE Key* NewKey(const char* name)
{
    return new Key(name);
}


extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" void CopyMaterialValues_1403AF800(Key*, Key*);

static FORCEINLINE Key* EnsurePatchSection(Key* parent, const char* name)
{
    Key* node = FindKey_1404744E0(parent, name, false);
    if (!node)
    {
        node = NewKey(name);
        if (!parent->child)
            parent->child = node;
        else
        {
            Key* last = parent->child;
            while (Key::Next(last))
                last = Key::Next(last);
            last->peer = node;
        }
    }
    return node;
}

// @decomp va=0x1403afa40 symbol=MergeMaterialPatchSections status=cleaned name=MergeMaterialPatchSections subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MergeMaterialPatchSections(Key* source, Key* dest)
{
    Key* insert = EnsurePatchSection(dest, "insert");
    Key* replace = EnsurePatchSection(dest, "replace");
    if (Key* from = FindKey_1404744E0(source, "insert", false))
        CopyMaterialValues_1403AF800(from, insert);
    if (Key* from = FindKey_1404744E0(source, "replace", false))
        CopyMaterialValues_1403AF800(from, replace);
}
} // namespace src_m10

// --- Merged from zqfr_patchedmaterial.cpp ---
namespace src_m11 {
// Find a registered material or build it from a patched material definition.

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* reserved;
        const char* (*GetName)(KeySystem*, int);
        void* slots[5];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    const char* narrowValue;
    const wchar_t* wideValue;
    union
    {
        void* data;
        int integer;
        float real;
    };
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE static void operator delete(void* storage)
    {
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, storage);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }

    FORCEINLINE ~KeyValues();
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void ClearKeyValues_140473210(KeyValues*);
FORCEINLINE KeyValues::~KeyValues()
{
    ClearKeyValues_140473210(this);
}

struct Allocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Free(void*);
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    int* data;
    s64 capacity, grow;
    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = GetAllocator_140462930();
                g_Allocator_14D40B538->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
    FORCEINLINE ~Storage() { Purge(); }
};
struct Files : Storage
{
    int count;
    FORCEINLINE Files()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setzero_si128());
        grow = 0;
        count = 0;
    }
    FORCEINLINE ~Files()
    {
        count = 0;
        Purge();
    }
};
struct Source
{
    virtual const char* Name() = 0;
    virtual bool Procedural() = 0;
};
struct Material
{
    struct Methods
    {
        void* reserved[12];
        void (*AddRef)(Material*);
        void* slots[123];
        void (*Init)(Material*, bool, void*, void*, Files*);
    }* methods;
};
extern "C" Material* FindMaterial_1403B6BE0(void*, const char*, bool, bool);
extern "C" bool Load_1403AFF80(KeyValues*, KeyValues*, const char*, void*, Files*);
extern "C" void Merge_140478020(KeyValues*, KeyValues*, int);
extern "C" Material* CreateMaterial_1403AB4E0(const char*, bool, int, KeyValues*);
extern "C" void RegisterMaterial_1403B20E0(void*, Material*);
}

// @decomp va=0x1403bf090 symbol=FindPatchedMaterial_1403BF090 status=cleaned name=FindPatchedMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Material* FindPatchedMaterial_1403BF090(byte* self, const char* name, Source* source, KeyValues* overrides)
{
    bool procedural = source->Procedural();
    Material* material = FindMaterial_1403B6BE0(self + 0x3d0, name, procedural, true);
    if (!material)
    {
        Files files;
        KeyValues* values = new KeyValues("vmt");
        KeyValues* patches = new KeyValues("vmt_patches");
        _addcarry_u64(0, reinterpret_cast<u64>(patches), 0, reinterpret_cast<u64*>(&patches));
        if (!Load_1403AFF80(values, patches, source->Name(), nullptr, &files))
        {
            delete values;
            delete patches;
        }
        else
        {
            if (overrides)
                Merge_140478020(values, overrides, 1);
            Material* created = CreateMaterial_1403AB4E0(name, procedural, 10, values);
            created->methods->AddRef(created);
            RegisterMaterial_1403B20E0(self + 0x3d0, created);
            created->methods->Init(created, procedural, nullptr, nullptr, &files);
            material = created;
            delete patches;
        }
    }
    return material;
}
} // namespace src_m11

// --- Merged from zqfr_pdefname.cpp ---
namespace src_m12 {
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
} // namespace src_m12

// --- Merged from zqfr_precache.cpp ---
namespace src_m13 {
// Collect the active pack entries for background precaching.

namespace
{
struct Allocator
{
    void** methods;
    FORCEINLINE void* Alloc(size_t n)
    {
        return reinterpret_cast<void* (*)(Allocator*, size_t)>(methods[1])(this, n);
    }
    FORCEINLINE void Free(void* p)
    {
        reinterpret_cast<void (*)(Allocator*, void*)>(methods[5])(this, p);
    }
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
static FORCEINLINE Allocator* GetAllocator()
{
    auto* memory = g_Allocator_14D40B538;
    if (!memory)
        g_Allocator_14D40B538 = memory = InitAllocator_140462930();
    return memory;
}
struct Index
{
    unsigned value;
    static FORCEINLINE void* operator new[](size_t size) noexcept
    {
        return GetAllocator()->Alloc(size);
    }
};
struct Entry
{
    const char* dir;
    const char* name;
    const char* ext;
    byte gap[0x22];
    u16 dirLength, nameLength, extLength;
    byte flags;
    byte rest[15];
};
struct Pack
{
    int id;
    bool started;
    byte gap[0x233];
    int count;
    byte reserved[12];
    Entry* entries;
};
struct Lookup
{
    void* data;
    Entry* entry;
    void** cache;
    void* next;
};
struct Queue
{
    void (*job)();
    void* context;
    void* callback;
    u64 size;
    const char* name;
    u32 priority, batchSize, batchScale;
    byte active;
    byte pad[11];
    u64 limit;
    byte gap[56];
};
struct JobSystem
{
    u32 count, reserved, workers;
    byte pad[4];
    s64 active;
    byte gap[0x2d - 0x18];
    char next;
    byte reserved2[0x44c0 - 0x2e];
    Queue queues[64];
};
extern "C" JobSystem g_Jobs_167EDD940;
extern "C" void PrecacheTaskItem_1403997E0();
extern "C" bool Ready_140399EC0(Pack*);
extern "C" bool Help_14045BAC0(bool (*)(Pack*), Pack*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(bool (*)(Pack*), Pack*, u64, u64, void*, bool);
extern "C" void Reset_140399E10();
extern "C" bool Lookup_140399CE0(const char*, Lookup*);
extern "C" void JT_SetJobTypeAffinity(byte, u32, u32);
extern "C" const float One_1415BB7F4;
extern "C" __declspec(noalias) float Floor_141201848(float);
extern "C" int Submit_14045D0B0(byte, void*, void*, void*, u64, bool, unsigned);
extern "C" u32 g_Count_16710AA7C;
extern "C" Entry* g_Entries_167171090;
extern "C" Index* g_Indices_1671710A0;
extern "C" Pack* g_Pack_1671710A8;
extern "C" int g_Id_167170C80;
extern "C" byte g_Queue_14C198A99;
extern "C" bool g_Cancel_1671061C7;
extern "C" int g_Job_14171A9B0;
static_assert(sizeof(Queue) == 128, "Job queue size");
static_assert(sizeof(Entry) == 0x50, "Pack entry size");
}

// @decomp va=0x140399f80 symbol=Precache_140399F80 status=cleaned name=Pack_Precache subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Precache_140399F80(Pack* __restrict pack)
{
    if (!Help_14045BAC0(Ready_140399EC0, pack, ~u64(0), 0))
        HelpOrSleep_14045A1D0(Ready_140399EC0, pack, ~u64(0), 0, nullptr, true);
    Reset_140399E10();
    int count = pack->count;
    g_Count_16710AA7C = 0;
    g_Indices_1671710A0 = new Index[count];
    Entry* entry = pack->entries;
    g_Entries_167171090 = entry;
    for (unsigned i = 0; i < unsigned(count); ++i, ++entry)
    {
        char path[272];
        size_t dir = entry->dirLength;
        std::memcpy(path, entry->dir, dir);
        size_t name = entry->nameLength;
        path[dir] = '/';
        std::memcpy(path + dir + 1, entry->name, name);
        size_t ext = entry->extLength;
        u64 basename = dir + name;
        path[basename + 1] = '.';
        std::memcpy(path + basename + 2, entry->ext, ext);
        u64 length = _mm_cvtsi128_si64(_mm_cvtsi64_si128(ext + name + dir));
        path[length + 2] = 0;
        Lookup found;
        if ((entry->flags & 1) && Lookup_140399CE0(path, &found) && found.entry == entry && !*found.cache)
        {
            g_Indices_1671710A0[g_Count_16710AA7C].value = i;
            ++g_Count_16710AA7C;
        }
    }
    if (!g_Count_16710AA7C)
    {
        Index* indices = g_Indices_1671710A0;
        GetAllocator()->Free(indices);
        g_Indices_1671710A0 = nullptr;
        g_Entries_167171090 = nullptr;
        return;
    }
    g_Pack_1671710A8 = pack;
    g_Id_167170C80 = pack->id;
    if (!g_Queue_14C198A99)
    {
        unsigned id = byte(_InterlockedExchangeAdd8(&g_Jobs_167EDD940.next, 1));
        _InterlockedOr64(&g_Jobs_167EDD940.active, 1ULL << id);
        Queue& queue = g_Jobs_167EDD940.queues[u64(id)];
        queue.job = PrecacheTaskItem_1403997E0;
        queue.context = nullptr;
        queue.callback = nullptr;
        queue.name = "PrecacheTaskItem";
        g_Queue_14C198A99 = id;
        queue.priority = 1;
        queue.batchSize = 0;
        queue.batchScale = 0;
        queue.active = 0;
        queue.size = 0x20000;
        queue.limit = 0x400000;
        float workers = float(g_Jobs_167EDD940.workers);
        g_Jobs_167EDD940.queues[byte(id)].batchSize = 1;
        float one = One_1415BB7F4;
        float factor = (workers - one) * 10000000.f + one;
        float scale = Floor_141201848((one / factor) * 65536.0f);
        g_Jobs_167EDD940.queues[byte(id)].batchScale = unsigned(_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(one), _mm_set_ss(scale))));
        JT_SetJobTypeAffinity(byte(id), 0xffffffc, 0xffffffc);
    }
    byte queue = g_Queue_14C198A99;
    g_Cancel_1671061C7 = false;
    pack->started = true;
    g_Job_14171A9B0 = Submit_14045D0B0(queue, nullptr, nullptr, nullptr, g_Count_16710AA7C, false, g_Jobs_167EDD940.queues[queue].batchSize);
}
} // namespace src_m13

// --- Merged from zqfr_property.cpp ---
namespace src_m14 {
// Material system: queries whether a material has a given property flag set.

namespace
{
extern "C" void PrepareMaterial_1403AD7E0(u8*, int, int, int);

__forceinline void PrepareIfNeeded(u8* self)
{
    if (!(self[0x26] & 0x18))
        PrepareMaterial_1403AD7E0(self, 0, 0, 0);
}

__forceinline unsigned* CurrentMaterialFlags(u8* self)
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x20));
    u64 table = slots[0];
    int index = *reinterpret_cast<int*>(offset + table);
    return reinterpret_cast<unsigned**>(self + 0x40)[index];
}

__forceinline unsigned SafeMaterialFlags(u8* self)
{
    auto* flags = CurrentMaterialFlags(self);
    return flags ? flags[1] : 0;
}

__forceinline unsigned* PreparedMaterialFlags(u8* self)
{
    PrepareIfNeeded(self);
    return CurrentMaterialFlags(self);
}
}

// @decomp va=0x1403ae240 symbol=CheckMaterialProperty status=cleaned name=CheckMaterialProperty subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CheckMaterialProperty(u8* self, int property)
{
    PrepareIfNeeded(self);
    switch (property)
    {
    case 0:
        return (SafeMaterialFlags(self) & 4) != 0;
    case 1:
        return (SafeMaterialFlags(self) & 8) != 0;
    case 2:
        return (PreparedMaterialFlags(self)[1] & 64) != 0;
    case 3:
        return (PreparedMaterialFlags(self)[1] & 128) != 0;
    case 4:
        return (PreparedMaterialFlags(self)[0] & 0x600) != 0;
    default:
        return false;
    }
}
} // namespace src_m14

// --- Merged from zqfr_readdef.cpp ---
namespace src_m15 {
namespace
{
struct Buffer
{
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

struct Definition
{
    char* bytes;
    ptrdiff_t capacity, grow;
    int count;
};
extern "C" FileSystem* g_FS_14D40B390;
extern "C" void UtlVec1_AddMultipleToTail(Definition*, int);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Error_140464C60(const char*, ...);
extern "C" int Compare_1411BC620(const char*, const char*, size_t);
extern "C" size_t Span_1411BEF34(const char*, const char*);
extern "C" size_t FindAny_1411BEE94(const char*, const char*);

static FORCEINLINE void Append(Definition* out, const char* line, int n)
{
    int start = out->count;
    if (!n)
        return;
    UtlVec1_AddMultipleToTail(out, n);
    ptrdiff_t tail = out->count - n - start;
    if (tail > 0 && n > 0)
        memmove(out->bytes + (start + n), out->bytes + start, tail);
    for (int i = 0; i < n; ++i)
        out->bytes[start + i] = line[i];
}
}

// @decomp va=0x140360080 symbol=ReadDefinition_140360080 status=cleaned name=ReadDefinition subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReadDefinition_140360080(Definition* out, int depth, const char* name, size_t length)
{
    const char include[] = "#include";
    char filename[260];
    Format_14047CBE0(filename, sizeof(filename), "%s%.*s", "cfg/server/", length, name);
    if (depth > 8)
        Error_140464C60("Max #include depth exceeded (loop?) preprocessing persistent data definition file: \"%s\"\n", filename);

    Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    if (!fs->table->Read(fs, filename, nullptr, &buffer, 0, 0, nullptr))
        Error_140464C60("Error loading persistent data definition file: \"%s\"\n", filename);

    const char* p = reinterpret_cast<const char*>(buffer.data);
    int number = 0;
    while (*p)
    {
        ++number;
        p += Span_1411BEF34(p, " \t");
        if (!Compare_1411BC620(p, include, sizeof(include) - 1))
        {
            p += sizeof(include) - 1;
            p += Span_1411BEF34(p, " \t");
            if (*p != '"')
                Error_140464C60("Invalid #include on line %d while preprocessing persistent data definition file: \"%s\"\n", number, filename);
            const char* start = ++p;
            p += FindAny_1411BEE94(p, "\"\r\n");
            if (*p != '"')
                Error_140464C60("Invalid #include on line %d while preprocessing persistent data definition file: \"%s\"\n", number, filename);
            ReadDefinition_140360080(out, depth + 1, start, p - start);
        }
        else
        {
            char line[1024];
            size_t n = 0;
            bool space = false;
            p += Span_1411BEF34(p, " \t");
            while (*p)
            {
                char c = *p;
                if (c == '\r' || c == '\n' || (c == '/' && p[1] == '/'))
                    break;
                if (c == ' ' || c == '\t')
                    space = true;
                else
                {
                    if (n + 2 >= sizeof(line))
                        Error_140464C60("Too-long line on line %d while preprocessing persistent data definition file: \"%s\"\n", number, filename);
                    if (space)
                    {
                        space = false;
                        line[n++] = ' ';
                    }
                    line[n++] = c;
                }
                ++p;
            }
            if (n)
            {
                line[n++] = '\n';
                Append(out, line, static_cast<int>(n));
            }
        }
        p += FindAny_1411BEE94(p, "\r\n");
        if (*p == '\r')
            ++p;
        if (*p == '\n')
            ++p;
    }
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
} // namespace src_m15

// --- Merged from zqfr_register_material.cpp ---
namespace src_m16 {
// Material system: inserts a material entry into the material lookup tree.

namespace
{
struct Material
{
    void** methods;
};

struct Record
{
    Material* material;
    u16 symbol;
    byte group;
    byte flags;
};

struct Links { u16 left, right, parent, color; };
struct Node { Links links; Record value; };
struct MaterialTree
{
    bool (*Less)(const Record&, const Record&);
    Node* nodes;
    byte padding[16];
    u16 root;
    u16 count;
    byte reserved[0x68 - 0x24];
    byte lock[40];
};

union SymbolLock
{
    struct { volatile long state; u32 thread; };
    u64 value;
};
struct SymbolTable
{
    byte reserved[0x60];
    SymbolLock lock;
};

extern "C" {
__declspec(dllimport) void EnterCriticalSection(void*);
__declspec(dllimport) void LeaveCriticalSection(void*);
__declspec(dllimport) u32 GetCurrentThreadId();
void InitializeSymbols_14047FDC0();
extern SymbolTable* g_SymbolTable_14D40E7D0;
void AcquireSymbolLock_1404630A0(SymbolLock*);
void InternName_140480280(SymbolTable*, u16*, const char*);
Links* TreeLinks_1403B2D20(MaterialTree*, u16);
u16 AllocateMaterialNode_1403B2B50(MaterialTree*);
void Tree_InsertRebalanceShort_1403B34C0(MaterialTree*, u16);
}

static FORCEINLINE u16 Intern(const char* name)
{
    InitializeSymbols_14047FDC0();
    auto table = g_SymbolTable_14D40E7D0;
    auto& lock = table->lock;
    if (!(lock.state & 0x10000) && !_InterlockedCompareExchange(&lock.state, 0x10000, 0))
        lock.thread = GetCurrentThreadId();
    else
        AcquireSymbolLock_1404630A0(&lock);
    u16 symbol;
    InternName_140480280(table, &symbol, name);
    lock.value = 0;
    return symbol;
}
}

// @decomp va=0x1403b20e0 symbol=RegisterMaterial_1403B20E0 status=cleaned name=RegisterMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RegisterMaterial_1403B20E0(MaterialTree* tree, Material* material)
{
    struct Guard
    {
        void* lock;
        Guard(void* p) : lock(p) { EnterCriticalSection(lock); }
        ~Guard() { LeaveCriticalSection(lock); }
    } guard(tree->lock);

    Record item;
    item.symbol = 0xffff;
    item.material = material;
    item.symbol = Intern(reinterpret_cast<const char* (*)(Material*)>(material->methods[0])(material));
    item.group = reinterpret_cast<byte (*)(Material*)>(material->methods[1])(material);
    item.flags = reinterpret_cast<byte (*)(Material*)>(material->methods[0x4a0 / 8])(material);

    u16 current = tree->root;
    u16 parent = 0xffff;
    bool left = false;
    while (current != 0xffff)
    {
        parent = current;
        bool less = tree->Less(item, tree->nodes[current].value);
        auto links = TreeLinks_1403B2D20(tree, current);
        if (less)
        {
            current = links->left;
            left = true;
        }
        else
        {
            current = links->right;
            left = false;
        }
    }

    u16 index = AllocateMaterialNode_1403B2B50(tree);
    auto& links = tree->nodes[index].links;
    links.parent = parent;
    links.left = links.right = 0xffff;
    links.color = 0;
    if (parent != 0xffff)
    {
        if (left)
            tree->nodes[parent].links.left = index;
        else
            tree->nodes[parent].links.right = index;
    }
    else
        tree->root = index;
    Tree_InsertRebalanceShort_1403B34C0(tree, index);
    ++tree->count;
    Record& dest = tree->nodes[index].value;
    dest.material = item.material;
    dest.symbol = item.symbol;
    dest.group = item.group;
    dest.flags = item.flags;
    reinterpret_cast<void (*)(Material*, u16)>(material->methods[0x428 / 8])(material, index);
}
} // namespace src_m16

// --- Merged from zqfr_register_name.cpp ---
namespace src_m17 {
// Material system: interns a name in the material registry table.

namespace
{
struct Links { int left, right, parent, color; };
struct Node { Links links; u16 symbol; };
struct Tree
{
    bool (*Less)(const u16&, const u16&);
    Node* nodes;
    byte padding[16];
    int root;
    int count;
};
struct Registry { byte reserved[0x30]; Tree names; };

union SymbolLock
{
    struct { volatile long state; u32 thread; };
    u64 value;
};
struct SymbolTable
{
    byte reserved[0x60];
    SymbolLock lock;
};

extern "C" {
__declspec(dllimport) u32 GetCurrentThreadId();
void InitializeSymbols_14047FDC0();
extern SymbolTable* g_SymbolTable_14D40E7D0;
void AcquireSymbolLock_1404630A0(SymbolLock*);
void InternName_140480280(SymbolTable*, u16*, const char*);
Links* TreeLinks_1403B3190(Tree*, int);
int AllocateNode_1403CBB80(Tree*);
void Rebalance_1403CBD90(Tree*, int);
}

static FORCEINLINE u16 Intern(const char* name)
{
    InitializeSymbols_14047FDC0();
    auto table = g_SymbolTable_14D40E7D0;
    auto& lock = table->lock;
    if (!(lock.state & 0x10000) && !_InterlockedCompareExchange(&lock.state, 0x10000, 0))
        lock.thread = GetCurrentThreadId();
    else
        AcquireSymbolLock_1404630A0(&lock);
    struct Guard
    {
        SymbolLock& lock;
        ~Guard() { lock.value = 0; }
    } guard{lock};
    u16 symbol;
    InternName_140480280(table, &symbol, name);
    return symbol;
}
}

// @decomp va=0x1403b6d30 symbol=RegisterName_1403B6D30 status=cleaned name=RegisterName subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool RegisterName_1403B6D30(Registry* self, const char* name)
{
    u16 item = 0xffff;
    item = Intern(name);
    Tree* tree = &self->names;
    int current = tree->root;
    while (current != -1)
    {
        if (tree->Less(item, tree->nodes[current].symbol))
            current = TreeLinks_1403B3190(tree, current)->left;
        else if (tree->Less(tree->nodes[current].symbol, item))
            current = TreeLinks_1403B3190(tree, current)->right;
        else
            break;
    }
    if (current != -1)
        return false;

    current = tree->root;
    int parent = -1;
    bool left = false;
    while (current != -1)
    {
        parent = current;
        bool less = tree->Less(item, tree->nodes[current].symbol);
        auto links = TreeLinks_1403B3190(tree, current);
        if (less)
        {
            current = links->left;
            left = true;
        }
        else
        {
            current = links->right;
            left = false;
        }
    }

    int index = AllocateNode_1403CBB80(tree);
    auto& links = tree->nodes[index].links;
    links.parent = parent;
    links.left = links.right = -1;
    links.color = 0;
    if (parent != -1)
    {
        auto nodes = tree->nodes;
        if (left)
            nodes[parent].links.left = index;
        else
            nodes[parent].links.right = index;
    }
    else
        tree->root = index;
    Rebalance_1403CBD90(tree, index);
    ++tree->count;
    u64 addr;
    _addcarry_u64(0, u64(tree->nodes), 0, &addr);
    reinterpret_cast<Node*>(addr)[index].symbol = item;
    return true;
}
} // namespace src_m17

// --- Merged from zqfr_release_material_tree.cpp ---
namespace src_m18 {
// Material system: releases all nodes and backing storage in a material/texture tree.

namespace
{
struct Texture
{
    void** methods;
};
struct Links
{
    u16 left;
    u16 right;
    u16 parent;
    u16 tag;
};
struct Node
{
    u16 freeIndex;
    u16 nextFree;
    u32 reserved;
    Texture* texture;
    Links links;
};
struct TextureTree
{
    void* less;
    Node* nodes;
    u8 reserved[16];
    u16 root;
    u16 size;
    u16 freeHead;
};

static FORCEINLINE Node& NodeAt(TextureTree* tree, u16 index)
{
    u64 base = _mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(tree->nodes)));
    return reinterpret_cast<Node*>(base)[index];
}

extern "C" Links* TreeLinks_1403B2D20(TextureTree*, u16);
extern "C" void Tree_Unlink_1403B28A0(TextureTree*, u16);
extern "C" void TreeRemoveAll_1403B2740(TextureTree*);

FORCEINLINE u16 Leftmost(TextureTree* tree, u16 index)
{
    while (TreeLinks_1403B2D20(tree, index)->left != 0xffff)
        index = TreeLinks_1403B2D20(tree, index)->left;
    return index;
}

FORCEINLINE u16 NextTexture(TextureTree* tree, u16 index)
{
    const u16 right = TreeLinks_1403B2D20(tree, index)->right;
    const auto* links = TreeLinks_1403B2D20(tree, index);
    if (right != 0xffff)
        return Leftmost(tree, links->right);

    u16 parent = links->parent;
    while (TreeLinks_1403B2D20(tree, TreeLinks_1403B2D20(tree, index)->parent)->right == index)
    {
        index = parent;
        if (index == 0xffff)
            break;
        parent = TreeLinks_1403B2D20(tree, index)->parent;
    }
    return parent;
}
}

// @decomp va=0x1403b2460 symbol=ReleaseMaterialTree_1403B2460 status=cleaned name=ReleaseMaterialTree subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseMaterialTree_1403B2460(TextureTree* tree)
{
    for (u16 index = Leftmost(tree, tree->root); index != 0xffff;)
    {
        u16 next = NextTexture(tree, index);
        Texture* material = NodeAt(tree, index).texture;
        if (reinterpret_cast<Texture* (*)(Texture*)>(material->methods[0x58 / 8])(material) != material)
        {
            reinterpret_cast<void (*)(Texture*, int)>(material->methods[0x4b8 / 8])(material, 1);
            if (index != 0xffff)
            {
                Tree_Unlink_1403B28A0(tree, index);
                tree->nodes[index].freeIndex = index;
                NodeAt(tree, index).nextFree = tree->freeHead;
                --tree->size;
                tree->freeHead = index;
            }
        }
        index = next;
    }
    for (u16 index = Leftmost(tree, tree->root); index != 0xffff; index = NextTexture(tree, index))
    {
        Texture* material = tree->nodes[index].texture;
        if (material)
            reinterpret_cast<void (*)(Texture*, int)>(material->methods[0x4b8 / 8])(material, 1);
    }
    TreeRemoveAll_1403B2740(tree);
}
} // namespace src_m18

// --- Merged from zqfr_resize_display.cpp ---
namespace src_m19 {
// Material system: updates display surface dimensions on resize.

namespace
{
struct Block
{
    Block* next;
    u32 capacity;
    u32 used;
};
struct QueueAllocator
{
    Block* (*Allocate)(QueueAllocator*, u32, u32);
};
struct Resize
{
    void (*callback)(u32, u32);
    u32 width, height;
};
extern "C" {
extern void* g_Window_1671FC580;
extern bool g_Minimized_1671FC590;
extern bool g_Fullscreen_1671FC591;
extern void* g_Device_1671FC598;
extern bool g_Restore_1671FC5B0;
extern byte g_DisplayFlags_14C1DB07C;
extern u32 g_Width_14D3F7F50, g_Height_14D3F7F54;
extern QueueAllocator* g_QueueAllocator_1635A6F40;
extern u32 g_BlockSize_1635A6F48;
extern Block* g_Tail_1635A6F58;
extern u64 g_QueueLock_1635A6F80;
void RunRenderCallbacks_1404036C0();
void ResetWindow_140407330();
void EnqueueRenderCallback_140407D40(void (*)(), int);
void SetDisplay_140407430(u32, u32, bool, bool);
void* CQ_ExecU32U32_140407DB0(byte*);
void ResizeWindow_1404076E0(u32, u32);
__declspec(dllimport) int ShowWindow(void*, int);
__declspec(dllimport) void AcquireSRWLockExclusive(void*);
__declspec(dllimport) void ReleaseSRWLockExclusive(void*);
}
}

// @decomp va=0x1403b9ed0 symbol=HandleDisplayResize_1403B9ED0 status=cleaned name=HandleDisplayResize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void HandleDisplayResize_1403B9ED0(void*, u32 width, u32 height)
{
    if (!g_Device_1671FC598)
        return;
    if (!width && !height)
    {
        g_Minimized_1671FC590 = true;
        return;
    }
    if (g_Minimized_1671FC590)
    {
        RunRenderCallbacks_1404036C0();
        g_Minimized_1671FC590 = false;
        if (g_Restore_1671FC5B0)
        {
            if (g_Device_1671FC598)
                ShowWindow(g_Window_1671FC580, 9);
            return;
        }
    }
    else if (g_Restore_1671FC5B0 && !g_Fullscreen_1671FC591)
    {
        EnqueueRenderCallback_140407D40(ResetWindow_140407330, 0);
        return;
    }
    if (g_Fullscreen_1671FC591)
    {
        SetDisplay_140407430(width, height, false, (g_DisplayFlags_14C1DB07C & 8) != 0);
        return;
    }
    if (width == g_Width_14D3F7F50 && height == g_Height_14D3F7F54)
        return;
    AcquireSRWLockExclusive(&g_QueueLock_1635A6F80);
    Block* block = g_Tail_1635A6F58;
    if (block->used + 32 + (-(u32)(u64(block) + block->used) & 7) > block->capacity)
    {
        block = g_QueueAllocator_1635A6F40->Allocate(g_QueueAllocator_1635A6F40, g_BlockSize_1635A6F48, 8);
        block->next = nullptr;
        block->capacity = g_BlockSize_1635A6F48 - sizeof(Block);
        block->used = 0;
        g_Tail_1635A6F58->next = block;
        g_Tail_1635A6F58 = block;
    }
    auto callback = ResizeWindow_1404076E0;
    _ReadWriteBarrier();
    u64 used = block->used;
    byte* cursor = reinterpret_cast<byte*>(block + 1) + used;
    *reinterpret_cast<decltype(&CQ_ExecU32U32_140407DB0)*>(cursor) = CQ_ExecU32U32_140407DB0;
    u64 base;
    _addcarry_u64(0, u64(block), used, &base);
    cursor = reinterpret_cast<byte*>(base + 16);
    u32 start;
    _addcarry_u32(0, u32(u64(cursor)), 8, &start);
    u32 pad = (-start) & 7;
    Resize* cmd = reinterpret_cast<Resize*>(cursor + pad + 8);
    cmd->callback = callback;
    cmd->width = width;
    cmd->height = height;
    g_Tail_1635A6F58->used += (u32)pad + 24;
    ReleaseSRWLockExclusive(&g_QueueLock_1635A6F80);
}
} // namespace src_m19

// --- Merged from zqfr_rui.cpp ---
namespace src_m20 {
// RUI: script binding that creates an RUI instance from an asset name.

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    u32 type, padding;
    union { Ref* ref; int integer; float number; };

    FORCEINLINE int Int() const
    {
        return type == 0x05000002 ? integer : static_cast<int>(number);
    }

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct VM
{
    u8 pad[0x58];
    Value* args;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseError(VM*, const char*, ...);
extern "C" int* GetRuiTarget_140720DC0(VM*, int);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void* FindRuiAsset_140720EA0(const char*);
extern "C" int CreateRui_140720FC0(void*, u8, short, int, int);
extern "C" void sq_pushuserpointer(VM*, void*);

static FORCEINLINE const char* AssetArgument(VM* vm)
{
    const char* result = "";
    Value* arg = &vm->args[1];
    if (u32(arg->type) != 0x08000400)
    {
        Value tmp;
        tmp.type = 0x01000001;
        tmp.padding = 0;
        tmp.ref = nullptr;
        SQVM_Throw_14109AED0(vm, arg, &tmp);
        SQVM_RaiseError(vm, "wrong argument type, expected '%s' got '%.50s'", "asset", tmp.Text());
        if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
            tmp.ref->Release();
    }
    else
        result = arg->Text();
    return result;
}
}

// @decomp va=0x140721340 symbol=ScriptCreateRui status=cleaned name=ScriptCreateRui subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int ScriptCreateRui(VM* vm)
{
    const char* name = AssetArgument(vm);
    int* target = GetRuiTarget_140720DC0(vm, 2);
    if (!target)
        return -1;
    int group = vm->args[3].Int();
    if (unsigned(group) >= 8)
    {
        ScriptError_1408DDB70("Draw group \"%i\" must be one of RUI_DRAW_WORLD, RUI_DRAW_VIEW_MODEL, RUI_DRAW_COCKPIT, RUI_DRAW_HUD, RUI_DRAW_POSTEFFECTS", group);
        return -1;
    }
    int sortKey = vm->args[4].Int();
    if (unsigned(sortKey) + 32768u > 65535u)
    {
        ScriptError_1408DDB70("Sort key \"%i\" isn't in the range [%i, %i]", sortKey, -32768, 32767);
        return -1;
    }
    void* asset = FindRuiAsset_140720EA0(name);
    if (!asset)
        return -1;
    int result = CreateRui_140720FC0(asset, u8(group), short(sortKey), *target, 0);
    if (result == -1)
        return -1;
    sq_pushuserpointer(vm, reinterpret_cast<void*>(unsigned(result)));
    return 1;
}
} // namespace src_m20

// --- Merged from zqfr_schema.cpp ---
namespace src_m21 {
// Persistence: advances a persistence schema iterator to the next field.

namespace
{
struct Field
{
    byte pad[8];
    int type;
    int reserved;
    int offset;
    int pad2;
    long long count;
    int stride;
    int reserved2;
    u64 structure;
};
struct Definition
{
    byte pad[24];
    Field* fields;
    byte reserved[8];
    int count;
};
struct Frame
{
    int offset;
    int field;
    int item;
    Definition* definition;

    Frame() : offset(0), field(0), item(0), definition(nullptr) {}
};
struct Iterator
{
    byte* schema;
    byte pad[8];
    bool active;
    int current;
    int total;
    int depth;
    byte reserved[0x300];
    Frame stack[32];
};
}

// @decomp va=0x140361d50 symbol=AdvanceSchemaIterator status=cleaned name=AdvanceSchemaIterator subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void AdvanceSchemaIterator(Iterator* self)
{
    if (!self->active || ++self->current >= self->total)
        return;

    while (self->active)
    {
        auto& frame = self->stack[self->depth];
        long long count = frame.definition->fields[frame.field].count;
        if (count <= 0)
            count = *reinterpret_cast<long long*>(self->schema + 0x20740 - count * 40);
        if (++frame.item < int(count))
            break;
        frame.item = 0;
        if (++frame.field < frame.definition->count)
            break;
        if (self->active)
        {
            self->stack[self->depth] = {};
            --self->depth;
        }
    }
    while (self->active)
    {
        auto& frame = self->stack[self->depth];
        auto& field = frame.definition->fields[frame.field];
        if (field.type != 5)
            break;
        auto* nested = reinterpret_cast<Definition*>(self->schema) + 0xb71 + field.structure;
        int offset = frame.offset + field.offset + frame.item * field.stride;
        if (self->active)
        {
            ++self->depth;
            self->stack[self->depth].offset = offset;
            self->stack[self->depth].field = 0;
            self->stack[self->depth].item = 0;
            self->stack[self->depth].definition = nested;
        }
    }
}
} // namespace src_m21

// --- Merged from zqfr_schema_path.cpp ---
namespace src_m22 {
// Persistence: formats the current persistence schema iterator path as a string.

namespace
{
struct Field
{
    const char* name;
    int type;
    int reserved;
    int offset;
    int pad2;
    long long count;
    int stride;
    int reserved2;
    u64 structure;
};
struct Definition
{
    byte pad[24];
    Field* fields;
    byte reserved[8];
    int count;
};
struct Frame
{
    int offset;
    int field;
    int item;
    Definition* definition;

    Frame() : offset(0), field(0), item(0), definition(nullptr) {}
};
struct Iterator
{
    byte* schema;
    byte pad[8];
    bool active;
    int current;
    int total;
    int depth;
    char name[256];
    char path[256];
    byte reserved[256];
    Frame stack[32];
};

struct Enumeration
{
    const char** names;
    byte reserved[32];
};
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" char* Copy_1411BD6D0(char*, const char*, u64);
extern "C" char* Append_1411C1A80(char*, const char*, u64);
extern "C" u64 strlen(const char*);

__forceinline const char* FieldName(Iterator* self, const Frame& frame, const Field& field)
{
    if (!self->active)
        return "invalid";
    char* name = self->name;
    if (field.count <= 0)
    {
        const auto* enums = reinterpret_cast<const Enumeration*>(self->schema);
        const char* key = enums[0xcfb - static_cast<long long>(int(field.count))].names[frame.item];
        if (*key)
            Format_14047CBE0(name, 256, "%s[%s]", field.name, key);
        else
            Format_14047CBE0(name, 256, "%s[null]", field.name);
    }
    else if (field.count > 1)
        Format_14047CBE0(name, 256, "%s[%d]", field.name, frame.item);
    else
    {
        Copy_1411BD6D0(name, field.name, 256);
        name[255] = 0;
    }
    return name;
}

__forceinline void AppendPath(char* path, const char* name)
{
    u64 used = strlen(path);
    u64 count = strlen(name);
    if (used + count >= 256)
        count = 255 - used;
    if (count)
        Append_1411C1A80(path, name, count)[255] = 0;
}
}

// @decomp va=0x140361f10 symbol=SchemaIteratorPath status=cleaned name=SchemaIteratorPath subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* SchemaIteratorPath(Iterator* self)
{
    if (!self->active)
        return "invalid";
    char* path = self->path;
    path[0] = 0;
    for (int i = 0; i <= self->depth; ++i)
    {
        const auto& frame = self->stack[i];
        const auto& field = frame.definition->fields[frame.field];
        AppendPath(path, FieldName(self, frame, field));
        if (i != self->depth)
            AppendPath(path, ".");
    }
    return path;
}
} // namespace src_m22

// --- Merged from zqfr_shutdown_log.cpp ---
namespace src_m23 {
// Filesystem: flushes and shuts down filesystem logging state.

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
} // namespace src_m23
