// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <string.h>

// --- Merged from zqfr_relocalize.cpp ---
namespace src_m0 {
namespace
{
struct SymbolNode
{
    u16 left, right, parent, tag;
    unsigned stringIndex;
};
struct SymbolTable
{
    void* compare;
    SymbolNode* nodes;
    size_t capacity, growSize;
    u16 root, count, firstFree, lastAlloc;
    SymbolNode* elements;
    bool insensitive;
    u16 currentPool;
    void* poolBase;
    void** pools;
    size_t poolCapacity, poolGrow;
    int poolCount;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* pad[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// The local symbol table helpers preserve the calling conventions selected by LTCG.
extern "C" {
static DECOMP_NOINLINE SymbolTable* Init_14047FFF0(SymbolTable* table, int, u16 initial, bool insensitive)
{
    table->nodes = nullptr;
    table->capacity = initial;
    table->growSize = 0;
    if (table->capacity)
    {
        size_t bytes = table->capacity * sizeof(SymbolNode);
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        table->nodes = static_cast<SymbolNode*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, bytes));
    }
    table->root = 0xffff;
    table->count = 0;
    table->firstFree = 0xffff;
    table->lastAlloc = 0xffff;
    table->elements = table->nodes;
    table->insensitive = insensitive;
    table->currentPool = 0;
    table->poolBase = nullptr;
    table->pools = nullptr;
    table->poolCapacity = 0;
    table->poolGrow = 8;
    table->poolCount = 0;
    return table;
}
}

extern "C" __declspec(dllexport) SymbolTable* CreateLanguageSymbols(SymbolTable* table, u16 capacity, bool insensitive)
{
    return Init_14047FFF0(table, 0, capacity, insensitive);
}

namespace
{
static FORCEINLINE Allocator* Memory()
{
    auto* memory = g_Allocator_14D40B538;
    if (!memory)
        g_Allocator_14D40B538 = memory = CreateAllocator_140462930();
    return memory;
}

struct File
{
    u16 name, path;
    byte fallback, loaded;
    File() : name(0xffff), path(0xffff) {}
    static FORCEINLINE void* operator new[](size_t size) noexcept
    {
        auto* alloc = Memory();
        return alloc->methods->Alloc(alloc, size);
    }
    static FORCEINLINE void operator delete[](void* block)
    {
        auto* alloc = Memory();
        alloc->methods->Free(alloc, block);
    }
};

struct Localize
{
    byte pad[0x48];
    byte tokens[0x50];
    int count;
    byte pad2[0x1c];
    int values;
    byte pad3[4];
    File* files;
    byte pad4[0x10];
    int fileCount;
};

struct Symbols : SymbolTable
{
    union { u64 lock; volatile long state; };
    static FORCEINLINE void* operator new(size_t size) noexcept
    {
        auto* alloc = Memory();
        return alloc->methods->Alloc(alloc, size);
    }
    Symbols()
    {
        Init_14047FFF0(this, 0, 32, false);
        lock = 0;
    }
};

static_assert(sizeof(Symbols) == 0x68, "Locked symbol table size");
static_assert(sizeof(File) == 6, "Localization file record size");

extern "C" {
extern Symbols* g_Symbols_14D40E7D0;
extern bool g_Initialized_1696CC5C9;
void WaitForRead_1404631F0(void*);
extern const char g_EmptyName_141324120[];
static DECOMP_NOINLINE const char* String_14033D690(Symbols* table, const u16* symbol)
{
    long count;
    if ((table->state & 0x10000) ||
        (count = static_cast<u16>(table->state), _InterlockedCompareExchange(&table->state, count + 1, count) != count))
        WaitForRead_1404631F0(&table->lock);
    const u16 index = *symbol;
    const char* name;
    if (index == 0xffff)
        name = g_EmptyName_141324120;
    else
    {
        u32 offset = table->nodes[index].stringIndex;
        name = static_cast<const char*>(table->pools[u16(offset)]) + 0x12 + (offset >> 16);
    }
    _InterlockedDecrement(&table->state);
    return name;
}
void ClearTokens_1403A6990(void*);
void AddFile_1403A4830(Localize*, const char*, const char*);
}

static FORCEINLINE const char* Text(u16& index, u16 symbol)
{
    index = symbol;
    if (!g_Initialized_1696CC5C9)
    {
        g_Symbols_14D40E7D0 = new Symbols;
        g_Initialized_1696CC5C9 = true;
    }
    return String_14033D690(g_Symbols_14D40E7D0, &index);
}
extern "C" __declspec(dllexport) const char* GetLocalizationSymbol(Symbols* table, const u16* index)
{
    return String_14033D690(table, index);
}
}

// @decomp va=0x1403a5380 symbol=Localize_ReloadFiles_1403A5380 status=cleaned name=Localize_ReloadFiles subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Localize_ReloadFiles_1403A5380(Localize* self)
{
    ptrdiff_t count = self->fileCount;
    auto* files = new File[count];
    for (ptrdiff_t i = 0; i < count; ++i)
    {
        u64 addr;
        _addcarry_u64(0, i * sizeof(File), reinterpret_cast<u64>(self->files), &addr);
        const File& src = *reinterpret_cast<const File*>(addr);
        files[i].name = src.name;
        files[i].path = src.path;
        files[i].fallback = src.fallback;
        files[i].loaded = src.loaded;
    }
    ClearTokens_1403A6990(self->tokens);
    self->count = 0;
    self->values = 0;
    self->fileCount = 0;
    if (count > 0)
    {
        ptrdiff_t i = 0;
        do
        {
            u16 symbol;
            auto* path = *Text(symbol, files[i].path) ? Text(symbol, files[i].path) : nullptr;
            AddFile_1403A4830(self, Text(symbol, files[i].name), path);
        } while (++i < count);
    }
    delete[] files;
}
} // namespace src_m0

// --- Merged from zqfr_setfield.cpp ---
namespace src_m1 {
// Persistence: sets a named persistence field value for a client from string arguments.

namespace
{
extern "C" {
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

}

struct Field
{
    const char* name;
    int type;
    byte reserved[0x1c];
    size_t info;
};
struct Entry
{
    Field* field;
    size_t offset;
    size_t index;
    size_t flags;
};
struct Enumeration { byte data[40]; };
struct Schema
{
    byte reserved[0x20728];
    Enumeration enums[192];
};
struct Client
{
    byte reserved[0x3b0];
    int status;
    byte pad3b4[0x5bc - 0x3b4];
    int signon;
    byte pad5c0[0x616 - 0x5c0];
    byte data[0x4a4c0 - 0x616];
};
extern "C" {
extern Client g_Clients_16073B200[];
extern Schema g_Schema_1634F4630;
extern Entry g_Entries_1635172E8[];
bool Find_140360E90(Schema*, const char*, size_t*);
bool LookupObjectIndex_14035D930(Schema*, Enumeration*, const char*, size_t*);
bool IsNumeric_14035DF40(const char*);
double Atof_1411B2F0C(const char*);
int Atoi_1411ADD80(const char*);
void Copy_1405A0620(char*, const char*, size_t);
void Persist_SendIntVar(Client*, size_t, int);
void Persist_SendFloatVar(Client*, size_t, float);
void Persist_SendStringVar(Client*, size_t, const char*);
void Persist_SendEnumVar(Client*, size_t, size_t);
void Persist_SendBoolVar_140360FA0(Client*, size_t, int);
}
}

// @decomp va=0x1403626a0 symbol=SetPersistenceField_1403626A0 status=cleaned name=SetPersistenceField subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetPersistenceField_1403626A0(int clientIndex, const char** args, int argc)
{
    auto client = &g_Clients_16073B200[clientIndex];
    if (!client || client->status < 2 || client->signon < 5)
        return;
    auto data = client->data;
    if (!data || argc < 2)
        return;
    size_t handle;
    if (!Find_140360E90(&g_Schema_1634F4630, args[1], &handle))
        return;
    size_t index = handle;
    auto& entry = g_Entries_1635172E8[index];
    if (argc < 3)
        return;
    auto field = entry.field;
    auto value = args[2];
    switch (field->type)
    {
    case 0:
    {
        bool flag = false;
        if (!Compare_140466D30(value, "true") || !strcmp(value, "1"))
            flag = true;
        auto offset = entry.offset;
        u32 value32 = _mm_cvtsi128_si32(_mm_cvtsi32_si128(flag));
        _ReadWriteBarrier();
        u64 addr;
        _addcarry_u64(0, u64(data), offset, &addr);
        *reinterpret_cast<byte*>(addr) = flag;
        Persist_SendBoolVar_140360FA0(client, index, value32);
        break;
    }
    case 1:
        if (IsNumeric_14035DF40(value))
        {
            int number = Atoi_1411ADD80(value);
            *reinterpret_cast<int*>(data + entry.offset) = number;
            Persist_SendIntVar(client, index, number);
        }
        break;
    case 2:
        if (IsNumeric_14035DF40(value))
        {
            float number = float(Atof_1411B2F0C(value));
            *reinterpret_cast<float*>(data + entry.offset) = number;
            Persist_SendFloatVar(client, index, number);
        }
        break;
    case 3:
    {
        char* dest = reinterpret_cast<char*>(data + entry.offset);
        if (*value)
            Copy_1405A0620(dest, value, field->info);
        else
            *dest = 0;
        Persist_SendStringVar(client, index, value);
        break;
    }
    case 4:
    {
        u64 off;
        _addcarry_u64(0, entry.offset, 0, &off);
        auto dest = data + off;
        bool found = LookupObjectIndex_14035D930(&g_Schema_1634F4630, &g_Schema_1634F4630.enums[field->info], value, &handle);
        auto result = handle;
        if (found)
            *dest = byte(result);
        Persist_SendEnumVar(client, index, result);
        break;
    }
    }
}

extern "C" DECOMP_NOINLINE __declspec(dllexport) int ComparePersistenceText(const char* a, const char* b)
{
    return Compare_140466D30(a, b);
}
} // namespace src_m1

// --- Merged from zqfr_setpatch.cpp ---
namespace src_m2 {
// Resolve material patch includes and retain referenced file identifiers.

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
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct FileSystem
{
    struct Methods
    {
        void* slots[41];
        int (*Find)(FileSystem*, const char*);
    }* methods;
    void* base;
};
extern "C" FileSystem* g_Files_14D40B390;
struct Files
{
    int* data;
    s64 capacity, grow;
    int count;
};
struct Path
{
    char* data;
    s64 capacity, grow, count;
    FORCEINLINE ~Path()
    {
        if (grow >= 0 && data)
        {
            Allocator* memory = Memory();
            memory->Free(data);
        }
    }
};

extern "C" void Reset_1404759D0(KeyValues*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" KeyValues* Copy_140475760(KeyValues*);
extern "C" void Extract_1403AFA40(KeyValues*, KeyValues*);
extern "C" const char* ReadString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void Assign_14047FA30(Path*, const char*, size_t);
extern "C" bool Load_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" void Grow_140225F70(Files*, int);
static FORCEINLINE const char* Name(KeyValues* kv)
{
    return kv ? g_KeySystem_141F105C0.methods->GetName(&g_KeySystem_141F105C0,
        reinterpret_cast<byte*>(&kv->keyName)[3] | (reinterpret_cast<u16*>(&kv->type)[1] << 8)) : "";
}
}

extern "C" {
static DECOMP_NOINLINE bool ExpandPatch_1403AFC50(void*, KeyValues* result, KeyValues** out, KeyValues* base, const char* pathId, Files* files)
{
    if (files)
    {
        files->count = 0;
        if (files->grow >= 0)
        {
            if (files->data)
            {
                Allocator* memory = Memory();
                memory->Free(files->data);
                files->data = nullptr;
            }
            files->capacity = 0;
        }
    }
    Reset_1404759D0(result);
    if (Compare_140466D30(Name(base), "patch"))
    {
        if (out)
            *out = nullptr;
        return true;
    }
    KeyValues* current = Copy_140475760(base);
    for (int i = 0; i < 10;)
    {
        if (Compare_140466D30(Name(current), "patch"))
            break;
        Extract_1403AFA40(current, result);
        const char* include = ReadString_140474AE0(current, "include", "");
        if (!include)
            break;
        Path path;
        memset(&path, 0, sizeof(path));
        Assign_14047FA30(&path, include, strlen(include) + 1);
        if (current->child)
        {
            delete current->child;
            current->child = nullptr;
        }
        *reinterpret_cast<byte*>(&current->type) = 0;
        if (!Load_140473670(current, g_Files_14D40B390 ? &g_Files_14D40B390->base : nullptr, path.count ? path.data : "", pathId, nullptr))
        {
            delete current;
            return false;
        }
        if (files)
        {
            int handle = g_Files_14D40B390->methods->Find(g_Files_14D40B390, path.count ? path.data : "");
            int slot = files->count;
            Grow_140225F70(files, 1);
            files->data[slot] = handle;
        }
        ++i;
    }
    if (out)
        *out = current;
    else
        delete current;
    return true;
}

}
extern "C" __declspec(dllexport) DECOMP_NOINLINE bool Material_ExpandPatch(KeyValues* result, KeyValues** out,
    KeyValues* base, const char* pathId, Files* files)
{
    return ExpandPatch_1403AFC50(nullptr, result, out, base, pathId, files);
}
namespace
{
struct Material
{
    byte gap[0x1c];
    u16 name;
    byte gap2[8];
    union { u16 flags; struct { u16 pad : 7; u16 absolute : 1; }; };
    byte gap3[0x110];
    KeyValues* values;
};
extern "C" void Clear_1403ADD50(Material*);
extern "C" void InitSymbols_14047FDC0();
extern "C" void* g_Symbols_14D40E7D0;
extern "C" const char* Resolve_14033D690(void*, u16*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void ApplyPatch_1403AF780(KeyValues*, KeyValues*);
extern "C" void Reload_1403AB3C0(Material*);
extern "C" int g_Mode_14171A9B4;
extern "C" bool g_Enabled_14D3F143C;
}

// @decomp va=0x1403ab9c0 symbol=SetPatch_1403AB9C0 status=cleaned name=SetPatch subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetPatch_1403AB9C0(Material* self, KeyValues* values)
{
    Clear_1403ADD50(self);
    if (self->values)
    {
        delete self->values;
        self->values = nullptr;
    }
    self->values = values ? Copy_140475760(values) : nullptr;
    if (self->values)
        self->flags |= 0x40;
    const char* name;
    {
        u16 symbol = self->name;
        InitSymbols_14047FDC0();
        name = Resolve_14033D690(g_Symbols_14D40E7D0, &symbol);
    }
    if (!*name)
        return;
    char filename[260];
    const char* pathId = "GAME";
    bool absolute = self->absolute;
    if (!absolute)
        Format_14047CBE0(filename, sizeof(filename), "materials/%s.vmt", name);
    else
    {
        Format_14047CBE0(filename, sizeof(filename), "%s.vmt", name);
        if (name[0] == '/' && name[1] == '/' && name[2] != '/')
            pathId = nullptr;
    }

    KeyValues* source = new KeyValues("vmt");
    if (Load_140473670(source, g_Files_14D40B390 ? &g_Files_14D40B390->base : nullptr, filename, pathId, nullptr)
        && !Compare_140466D30(Name(source), "patch"))
    {
        KeyValues* patch = new KeyValues("vmt_patch");
        if (ExpandPatch_1403AFC50(self, patch, nullptr, source, pathId, nullptr))
            ApplyPatch_1403AF780(self->values, patch);
        delete patch;
    }
    delete source;
    if (g_Mode_14171A9B4 < 2 && g_Enabled_14D3F143C)
        Reload_1403AB3C0(self);
}
} // namespace src_m2

// --- Merged from zqfr_updatecontrollers.cpp ---
namespace src_m3 {
namespace
{
struct State
{
    unsigned packet;
    byte gamepad[12];
};
struct Controller
{
    int index;
    bool connected;
    byte pad[3];
    State frames[2];
    int frame;
    byte pad2[0x29];
    bool running;
    byte pad3[0xaa];
    void* lock;
    byte pad4[0x38];
    State state;
    bool disconnected;
    byte tail[0x6f];
};
struct Input
{
    byte pad[0xcd4];
    int startTick;
    int lastTick;
    int tick;
    byte pad2[0x10];
    byte mappings[4][0xe0];
    byte pad3[0x10];
    Controller controllers[4];
};
static_assert(offsetof(Input, controllers) == 0x1080, "Controller array offset");
static_assert(sizeof(Controller) == 0x1c0, "Controller stride");
extern "C" {
int Milliseconds_140466C70();
extern int (*GetState_14C199FA0)(int, State*);
extern bool g_UseCached_1634F169B;
__declspec(dllimport) void AcquireSRWLockExclusive(void**);
__declspec(dllimport) void ReleaseSRWLockExclusive(void**);
void CloseDevice_1403A2060(Input*, Controller*);
void ResetKeys_1403A0260(Input*, int, int);
void ResetAnalog_1403A0350(Input*, int, int);
void QueueInput_14039F470(Input*, int, int, int, int, int);
void ProcessButtons_1403A24A0(Input*, Controller*);
void ProcessAxes_1403A2390(Input*, Controller*);
}
}

// @decomp va=0x14039fce0 symbol=UpdateControllers_14039FCE0 status=cleaned name=UpdateControllers subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UpdateControllers_14039FCE0(Input* self)
{
    self->tick = Milliseconds_140466C70() - self->startTick;
    if (!GetState_14C199FA0)
        return;

    Controller* device = self->controllers;
    for (int i = 0; i < 4; ++i, ++device)
    {
        if (!device->connected)
            continue;
        int result = 0x48f;
        if (GetState_14C199FA0)
        {
            State* frame = &device->frames[device->frame];
            if (device->running)
            {
                if (g_UseCached_1634F169B)
                    result = 0;
                else
                {
                    AcquireSRWLockExclusive(&device->lock);
                    bool disconnected = device->disconnected;
                    *frame = device->state;
                    ReleaseSRWLockExclusive(&device->lock);
                    result = disconnected ? 0x48f : 0;
                }
            }
            else
                result = GetState_14C199FA0(i, frame);
        }
        if (result)
        {
            if (result != 0x48f)
                continue;
            int index = device->index;
            CloseDevice_1403A2060(self, device);
            ResetKeys_1403A0260(self, 115 + 32 * index, 146 + 32 * index);
            ResetKeys_1403A0260(self, 259 + 12 * index, 270 + 12 * index);
            ResetAnalog_1403A0350(self, 2 + 6 * index, 7 + 6 * index);
            memset(self->mappings[index], 0, sizeof(self->mappings[index]));
            QueueInput_14039F470(self, 102, self->tick, index, 0, 0);
        }
        else
        {
            ProcessButtons_1403A24A0(self, device);
            ProcessAxes_1403A2390(self, device);
        }
    }
}
} // namespace src_m3

// --- Merged from zqfr_video_defaults.cpp ---
namespace src_m4 {
// Material system: loads default video resolution and settings from config KeyValues.

namespace VideoConfigTree
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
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
using namespace VideoConfigTree;

static_assert(sizeof(Key) == 0x50, "KeyValues size");

static FORCEINLINE Key* NewKey(const char* name)
{
    return new Key(name);
}


extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);

extern "C" {
void KeyValues_deleteThis(Key*);
void DestroyKeyValues_140473210(Key*);
float KeyValues_GetFloat_140474A20(Key*, const char*, float);
int ParseInteger_1411ADD80(void*);
int ParseWideInteger_1411ADD54(void*);
extern int g_ConfigMode_14171A9B4;
extern int g_ConfigState_1635A651C;
extern int g_DefaultWidth_14C1DB068;
extern int g_DefaultHeight_14C1DB06C;
struct MaterialSystem;
struct MaterialMethods
{
    void* slots[142];
    bool (*LoadConfig)(MaterialSystem*, Key*);
};
struct MaterialSystem { MaterialMethods* methods; };
extern MaterialSystem* g_MaterialSystem_14D40B378;
}

static FORCEINLINE int ReadInt(Key* value)
{
    switch (static_cast<signed char>(value->type))
    {
        case 1:
            return ParseInteger_1411ADD80(value->string);
        case 3:
            return static_cast<int>(*reinterpret_cast<float*>(&value->value));
        case 5:
            return ParseWideInteger_1411ADD54(value->wideString);
        case 7:
            return 0;
        default:
            return *reinterpret_cast<int*>(&value->value);
    }
}

// @decomp va=0x1403ba850 symbol=LoadVideoDefaults_1403BA850 status=cleaned name=LoadVideoDefaults subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void LoadVideoDefaults_1403BA850()
{
    Key* config = NewKey("config");
    if (!config) return;
    if (g_ConfigMode_14171A9B4 < 2 && !g_MaterialSystem_14D40B378->methods->LoadConfig(g_MaterialSystem_14D40B378, config))
    {
        KeyValues_deleteThis(config);
        return;
    }
    g_ConfigState_1635A651C = 0;
    Key* width = FindKey_1404744E0(config, "setting.defaultres", false);
    g_DefaultWidth_14C1DB068 = width ? ReadInt(width) : 1280;
    Key* height = FindKey_1404744E0(config, "setting.defaultresheight", false);
    g_DefaultHeight_14C1DB06C = height ? ReadInt(height) : 720;
    KeyValues_GetFloat_140474A20(config, "setting.aspectratio", 16.0f / 9.0f);
    DestroyKeyValues_140473210(config);
    reinterpret_cast<System*>(g_KeyValues_141F105C0)->Free(config);
}
} // namespace src_m4

// --- Merged from zqfr_zipadd.cpp ---
namespace src_m5 {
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

struct Symbols
{
    byte storage[0x60];
    Lock lock;
};

struct Entry
{
    u16 symbol;
    int size;
    void* data;
    u64 storage;
    int storedSize;
    u64 offset;
    u64 fileOffset;
};

extern "C" void NormalizeCase_1411C1878(char*);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" void InitSymbols_14047FDC0();
extern "C" Symbols* g_Symbols_14D40E7D0;
extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(Lock*);
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" __declspec(dllimport) u32 SetFilePointer(intptr_t, s32, s32*, u32);
extern "C" __declspec(dllimport) u32 GetLastError();

union FileOffset
{
    u64 value;
    struct
    {
        u32 low;
        s32 high;
    } words;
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
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

extern "C" int Zip_InsertEntry_140392750(void*, const Entry*);

static FORCEINLINE u64 Seek(intptr_t file, u64 pos, u32 origin)
{
    FileOffset offset;
    offset.value = pos;
    offset.words.low = SetFilePointer(file, offset.words.low, &offset.words.high, origin);
    if (offset.words.low == 0xffffffffu && GetLastError())
        offset.value = u64(-1);
    return offset.value;
}

struct Node { u64 links[2]; Entry entry; };
struct Directory { size_t flags; Node* nodes; byte pad[48]; };
struct Archive { byte storage[16]; Directory directory; intptr_t file; };
extern "C" __declspec(dllimport) int WriteFile(intptr_t, const void*, u32, u32*, void*);
extern "C" int Zip_FindEntry_140392850(Directory*, Entry*);

extern "C" {
static DECOMP_NOINLINE void Zip_Convert_140390AF0(char* out, const char* data, int, int size)
{
    const char* end = data + size;
    for (; data < end; ++data)
    {
        if (*data == 10)
        {
            *out++ = 13;
            *out++ = 10;
        }
        else
            *out++ = *data;
    }
}
}

static FORCEINLINE void Store(Archive* zip, Entry& entry)
{
    if (zip->file != -1)
    {
        entry.offset = Seek(zip->file, 0, 1);
        u32 written;
        WriteFile(zip->file, entry.data, entry.size, &written, nullptr);
        Memory()->Free(entry.data);
        entry.data = nullptr;
    }
}

}

// @decomp va=0x140390b40 symbol=Zip_Add_140390B40 status=cleaned name=Zip_Add subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Zip_Add_140390B40(Archive* zip, const char* name, const char* data, int size, bool text)
{
    char path[512];
    strcpy(path, name);
    NormalizeCase_1411C1878(path);
    int bytes = size;
    if (text)
    {
        const char* p = data;
        bytes = 0;
        for (; p < data + size; ++p)
            bytes += 1 + (*p == 10);
    }

    Entry key;
    key.symbol = u16(-1);
    InitSymbol_14047FE40(&key.symbol, "");
    key.size = 0;
    key.data = nullptr;
    key.storage = 0;
    key.storedSize = 0;
    key.offset = 0;
    key.fileOffset = 0;

    InitSymbols_14047FDC0();
    Symbols* symbols = g_Symbols_14D40E7D0;
    Lock& lock = symbols->lock;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
    u16 symbol;
    FindSymbol_140480280(symbols, &symbol, path);
    u16 value = symbol;
    lock.word = 0;
    key.symbol = value;

    int index = Zip_FindEntry_140392850(&zip->directory, &key);
    if (index != -1)
    {
        Entry& entry = zip->directory.nodes[index].entry;
        if (entry.data)
            Memory()->Free(entry.data);
        if (text)
        {
            entry.data = Memory()->Alloc(bytes);
            char* out = static_cast<char*>(entry.data);
            size_t i = 0;
            size_t n = data <= data + size ? size_t(size) : 0;
            for (; i < n; ++i)
            {
                if (data[i] == 10)
                {
                    *out++ = 13;
                    *out++ = 10;
                }
                else
                    *out++ = data[i];
            }
        }
        else
        {
            entry.data = Memory()->Alloc(size);
            memcpy(entry.data, data, size);
            bytes = size;
        }
        entry.size = bytes;
        Store(zip, entry);
    }
    else
    {
        key.size = bytes;
        if (bytes > 0)
        {
            if (text)
            {
                key.data = Memory()->Alloc(bytes);
                Zip_Convert_140390AF0(static_cast<char*>(key.data), data, bytes, size);
            }
            else
            {
                key.data = Memory()->Alloc(size);
                memcpy(key.data, data, size);
            }
            Store(zip, key);
        }
        else
            key.data = nullptr;
        Zip_InsertEntry_140392750(&zip->directory, &key);
    }
    if (key.data)
        Memory()->Free(key.data);
}
} // namespace src_m5
