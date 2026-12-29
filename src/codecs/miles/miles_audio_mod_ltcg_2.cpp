// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include "vscript/script_numeric.h"

// --- Merged from zqfr_banks.cpp ---
namespace src_m0 {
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

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

extern "C" FileSystem* g_FS_14D40B390;
struct EntryValue
{
    const char* key;
    int type;
    unsigned count;
    const char* name;
    EntryValue* next;
};
struct Root
{
    int type;
    unsigned count;
    union { EntryValue* first; EntryValue** entries; };
};
struct ManifestPool
{
    void* (*allocate)(ManifestPool*, size_t, size_t);
    void (*release)(ManifestPool*, Root*);
};
struct BankList
{
    char names[16][64];
    unsigned count;
};
extern "C" {
extern Allocator* g_Allocator_14D40B538;
Allocator* CreateGlobalMemAlloc_140462930();
bool NoGet_1401F9930(Buffer*, ptrdiff_t);
bool PutOverflow_14047F000(Buffer*, ptrdiff_t);
void FreeValue_140444890(Root*, void*);
extern ManifestPool g_Pool_14171C180;
void Error_140464C60(const char*, ...);
void Copy_1401F9C10(char*, const char*, size_t);
}
struct Token
{
    u32 offset;
    byte reserved[10];
    short type;
    byte payload[8];
};
struct Tokenizer
{
    Token* next;
    const char* name;
    byte* data;
    unsigned pos, strings, errors;
};
struct Document
{
    const char* name;
    byte* data;
    Token* tokens;
    unsigned index, count;
    ManifestPool* pool;
};
struct SystemInfo
{
    unsigned architecture, pageSize;
    byte details[40];
};
struct Span
{
    void* base;
    size_t reserved;
    byte flags, shift;
};
extern "C" {
extern size_t g_Page_167EDD928, g_Granularity_167ED8578;
extern void* g_MemoryFailure_167EDD920;
__declspec(dllimport) void GetSystemInfo(SystemInfo*);
__declspec(dllimport) void* VirtualAlloc(void*, size_t, unsigned, unsigned);
__declspec(dllimport) int VirtualFree(void*, size_t, unsigned);
void CommitSpan_140466450(Span*, void*, size_t, int);
void Describe_1401DBD00(char*, const char*, ...);
void ReportFailure_14045EA30(size_t, const char*);
bool ScanToken_1404454D0(Tokenizer*);
bool ReadObject_140446130(Document*, unsigned, EntryValue**);
bool ReadArray_140446580(Document*, unsigned, Root*);
bool ReadValue_140446C90(Document*, Root*);

static DECOMP_NOINLINE Root* ReadManifest_140446F20(const char* name, byte* data, int type, void*, unsigned** indices)
{
    // Parse small manifests on the stack and commit pages as the token array grows.
    Token local[0x1555];
    Token* begin = local;
    Token* end = local + 0x1555;
    Tokenizer stream = { local, name, data };
    Span span = {};
    size_t used = 0;
    while (ScanToken_1404454D0(&stream) || stream.next->type)
    {
        if (++stream.next != end)
            continue;
        if (begin == local)
        {
            if (!g_Page_167EDD928)
            {
                SystemInfo info;
                GetSystemInfo(&info);
                g_Page_167EDD928 = info.pageSize;
            }
            const size_t page = g_Granularity_167ED8578 = g_Page_167EDD928;
            span.reserved = (0x60000000u + page - 1) & ~(page - 1);
            span.base = VirtualAlloc(nullptr, span.reserved, 0x2000, 4);
            if (!span.base)
            {
                char message[512];
                Describe_1401DBD00(message, "%s failed for size %zu, type %u.", "Sys_VirtualSpan_Create", span.reserved, 0);
                if (!g_MemoryFailure_167EDD920)
                    ReportFailure_14045EA30(span.reserved, message);
            }
            unsigned long shift;
            _BitScanReverse(&shift, unsigned(page) | 1);
            span.shift = static_cast<byte>(shift);
            begin = static_cast<Token*>(span.base);
            used = (sizeof(local) + page - 1) & ~(page - 1);
            CommitSpan_140466450(&span, begin, used, 0);
            memmove(begin, local, sizeof(local));
            stream.next = begin + 0x1555;
        }
        if (size_t(stream.next - begin + 1) > used / sizeof(Token))
        {
            const size_t mask = g_Granularity_167ED8578 - 1;
            size_t required = (size_t(stream.next - begin + 1) * sizeof(Token) + mask) & ~mask;
            if (required > used)
                CommitSpan_140466450(&span, reinterpret_cast<byte*>(begin) + used, required - used, 0);
            used = required;
        }
        end = begin + used / sizeof(Token);
    }

    Root* root = nullptr;
    if (!stream.errors && stream.next + 1 != begin)
    {
        Document doc = {name, data, begin, 0, unsigned(stream.next + 1 - begin), &g_Pool_14171C180};
        root = static_cast<Root*>(g_Pool_14171C180.allocate(&g_Pool_14171C180, 16, 8));
        bool ok;
        if (type == 8)
        {
            root->type = 8;
            root->count = 1;
            ok = ReadObject_140446130(&doc, 0, &root->first);
        }
        else if (type == 0x1004)
            ok = ReadArray_140446580(&doc, 0, root);
        else
            ok = ReadValue_140446C90(&doc, root);
        if (!ok)
        {
            if (root)
                g_Pool_14171C180.release(&g_Pool_14171C180, root);
            root = nullptr;
        }
        else if (indices)
        {
            unsigned* offsets = static_cast<unsigned*>(g_Pool_14171C180.allocate(&g_Pool_14171C180, stream.strings * 4ull, 4));
            unsigned n = 0;
            for (unsigned i = 0; i < doc.count; ++i)
                if (begin[i].type == '"' || begin[i].type > 255)
                    offsets[n++] = begin[i].offset;
            *indices = offsets;
        }
    }
    if (begin != local && span.base)
        VirtualFree(span.base, 0, 0x8000);
    return root;
}
}

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}
}

extern "C" DECOMP_NOINLINE __declspec(dllexport) Root* ReadBankManifestSource(const char* name, byte* data, int type, unsigned** indices)
{
    return ReadManifest_140446F20(name, data, type, nullptr, indices);
}

extern "C" __declspec(dllexport) bool BankKeyEquals(const char* key, const char* name)
{
    return Compare_140466D30(key, name) == 0;
}

static FORCEINLINE unsigned ParseBankNames(BankList* self, Root* root)
{
    const char* error;
    if (root->type != 0x1008)
    {
        error = "Error loading Miles Bank list from 'scripts/audio/banks.rson': Data should be an array of objects.\n";
        goto failed;
    }
    if (root->count > 16)
    {
        Error_140464C60("Error loading Miles Bank list from 'scripts/audio/banks.rson': Too many banks -- code limit is %d.\n", 16);
        return 0;
    }
    for (unsigned i = 0; i < root->count; ++i)
    {
        bool found = false;
        for (EntryValue* entry = root->entries[i]; entry; entry = entry->next)
        {
            const char* key = entry->key;
            if (Compare_140466D30(key, "name"))
            {
                Error_140464C60("Error loading Miles Bank list from 'scripts/audio/banks.rson': Only valid key is 'name', not '%s'.\n", key);
                return 0;
            }
            if (found)
                goto invalid;
            if (entry->type != 2)
            {
                error = "Error loading Miles Bank list from 'scripts/audio/banks.rson': 'name' must be a single string.\n";
                goto failed;
            }
            Copy_1401F9C10(self->names[i], entry->name, 64);
            found = true;
        }
        if (!found)
        {
        invalid:
            error = "Error loading Miles Bank list from 'scripts/audio/banks.rson': Each bank must have exactly one name.\n";
            goto failed;
        }
    }
    return root->count;
failed:
    Error_140464C60(error);
    return 0;
}

// @decomp va=0x140bbfdf0 symbol=CSOM_InitializeBankList status=cleaned name=CSOM_InitializeBankList subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void CSOM_InitializeBankList(BankList* self)
{
    Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = NoGet_1401F9930;
    static_cast<volatile Buffer*>(&buffer)->putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    const char* path = "scripts/audio/banks.rson";
    if (!fs->table->Read(fs, path, nullptr, &buffer, 0, 0, nullptr))
    {
        Error_140464C60("Could not load file 'scripts/audio/banks.rson'.\n");
        self->count = 0;
    }
    else
    {
        Root* root = ReadManifest_140446F20(path, buffer.data, 0x1004, nullptr, nullptr);
        self->count = ParseBankNames(self, root);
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
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
} // namespace src_m0

// --- Merged from zqfr_event.cpp ---
namespace src_m1 {
// Queue a script signal with its object and optional sender.

using namespace ScriptNumeric;

namespace
{
static FORCEINLINE void PushObject(VM* vm, const Value& src)
{
    Value tmp = src;
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    ReplaceSlot(slot, tmp);
    if (tmp.type & 0x8000000)
    {
        auto* ref = tmp.object;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
}

static FORCEINLINE void Pop(VM* vm)
{
    unsigned index = reinterpret_cast<volatile VM*>(vm)->top - 1;
    vm->top = index;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), u64(vm->stack), &address);
    Value& value = *reinterpret_cast<Value*>(address);
    u32 type = value.type;
    value.type = 0x1000001;
    reinterpret_cast<u32*>(&value)[1] = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto* ref = value.object;
        value.object = nullptr;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
    else
        value.object = nullptr;
}

struct Variant { byte data[14]; u16 type; };
struct Handle { Value object; int refs; };
struct Context
{
    void* methods;
    VM* vm;
    byte gap[0x24];
    int depth, mode, reserved;
    byte gap2[0x98];
    Value keys[40];
};

extern "C" int MainThread_14171BC84, CurrentThread_1641E443C;
extern "C" int Deferred_14D4EE8BC, Active_14D4EE8B8;

static FORCEINLINE void Leave(Context* context)
{
    int* count;
    int depth;
    if (context->mode == 0 && MainThread_14171BC84 != -1 && MainThread_14171BC84 != CurrentThread_1641E443C)
    {
        depth = Deferred_14D4EE8BC;
        count = &Deferred_14D4EE8BC;
    }
    else
    {
        depth = Active_14D4EE8B8;
        count = &Active_14D4EE8B8;
    }
    --context->depth;
    _subborrow_u32(0, depth, 1, reinterpret_cast<unsigned*>(count));
}

struct Scheduler;
extern "C" Scheduler* Schedulers_14131FFD0[];
extern "C" void NewTable_141061FB0(VM*);
extern "C" void Set_141064250(VM*, int);
extern "C" void PushArg_141059660(Context*, Variant*);
extern "C" void Signal_14104AC30(VM*, Scheduler*, Handle*, Value*, Value*);
extern "C" Context* Stack_14D4EE8C0[];
static FORCEINLINE void Enter(Context* ctx)
{
    int* count;
    int depth;
    size_t base;
    if (!ctx->mode && MainThread_14171BC84 != -1 && MainThread_14171BC84 != CurrentThread_1641E443C)
    {
        depth = Deferred_14D4EE8BC;
        base = 512;
        count = &Deferred_14D4EE8BC;
    }
    else
    {
        depth = Active_14D4EE8B8;
        base = 0;
        count = &Active_14D4EE8B8;
    }
    ++ctx->depth;
    Stack_14D4EE8C0[base + depth] = ctx;
    *count = depth + 1;
}
extern "C" {
static DECOMP_NOINLINE void Push_1410576D0(Context* ctx) { Enter(ctx); }
}

struct Argument { int key; int pad; Variant value; };
}

// @decomp va=0x141059c00 symbol=SignalEvent_141059C00 status=cleaned name=ScriptSignalEvent subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SignalEvent_141059C00(Context* ctx, Handle* target, int name, Handle* sender, Variant* value, Argument* args, int count)
{
    if (target) ++target->refs;
    if (sender) ++sender->refs;
    Push_1410576D0(ctx);
    NewTable_141061FB0(ctx->vm);
    PushObject(ctx->vm, ctx->keys[29]);
    PushObject(ctx->vm, target->object);
    Set_141064250(ctx->vm, -3);
    PushObject(ctx->vm, ctx->keys[4]);
    PushObject(ctx->vm, target->object);
    Set_141064250(ctx->vm, -3);
    if (sender)
    {
        PushObject(ctx->vm, ctx->keys[0]);
        PushObject(ctx->vm, sender->object);
        Set_141064250(ctx->vm, -3);
    }
    if (value->type)
    {
        PushObject(ctx->vm, ctx->keys[36]);
        PushArg_141059660(ctx, value);
        Set_141064250(ctx->vm, -3);
    }
    for (int i = 0; i < count; ++i)
    {
        PushObject(ctx->vm, ctx->keys[args[i].key]);
        PushArg_141059660(ctx, &args[i].value);
        Set_141064250(ctx->vm, -3);
    }
    {
        // Use the interned name for this event and copy the completed table.
        Value* key;
        _addcarry_u64(0, u64(&ctx->keys[name]), 0, reinterpret_cast<u64*>(&key));
        VM* vm = ctx->vm;
        Value top = vm->stack[vm->top - 1];
        SharedState* state = vm->shared;

        Value table;
        _mm_storeu_ps((float*)&table, _mm_loadu_ps((float*)&top));
        int index = *reinterpret_cast<int*>(reinterpret_cast<byte*>(state) + 0x4430);
        Signal_14104AC30(vm, Schedulers_14131FFD0[index], target, key, &table);
        Pop(ctx->vm);
    }
    Leave(ctx);
    if (sender) --sender->refs;
    --target->refs;
}
} // namespace src_m1

// --- Merged from zqfr_release_instance.cpp ---
namespace src_m2 {
// Miles audio: decrements script instance refcount, invokes release hook, and frees storage at zero.

namespace
{
struct State
{
    byte pad[0x4430];
    int context;
};
struct Heap;
struct Methods
{
    void* unused[5];
    void (*free)(Heap*, void*);
};
struct Heap { Methods* methods; };
static Heap* Heap_14D40B538;
extern "C" Heap* CreateGlobalMemAlloc();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
using ReleaseHook = void (*)(void*, unsigned, int);
struct Object
{
    virtual void Destroy(unsigned flags) = 0;
    unsigned refs;
    void* weakRef;
    int context;
    byte pad[28];
    State* state;
    void* delegate;
};
struct UserData : Object
{
    unsigned size;
    ReleaseHook hook;
    void* typeTag;
};
struct Instance : Object
{
    void* cls;
    void* user;
    ReleaseHook hook;
    unsigned size;
};
}

// @decomp va=0x1410679f0 symbol=Miles_ReleaseInstance_1410679F0 status=cleaned name=SQInstance::Release subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ReleaseInstance_1410679F0(Instance* self)
{
    ++self->refs;
    if (self->hook)
        self->hook(self->user, 0, self->context);
    if (--self->refs == 0)
    {
        unsigned size = self->size;
        self->Destroy(0);
        State* state = self->state;
        u64& bytes = Bytes_14D4F3900[state->context];
        Total_14D4F38F8 -= size;
        bytes -= size;
        if (!Heap_14D40B538)
            Heap_14D40B538 = CreateGlobalMemAlloc();
        Heap_14D40B538->methods->free(Heap_14D40B538, self);
    }
}
} // namespace src_m2
