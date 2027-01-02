#include <cassert>
#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include "vscript/script_numeric.h"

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

static FORCEINLINE ptrdiff_t ThroughSimdInt(ptrdiff_t n) {return _mm_cvtsi128_si64(_mm_cvtsi64_si128(n));}
static FORCEINLINE bool CheckLine(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    ptrdiff_t pos = b->get;
    u64 end;
    _addcarry_u64(0, size, pos, &end);
    if (b->maxPut < (s64)end)
    {
        b->error |= 2;
        return false;
    }
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(pos - b->offset)) + size;
    if (pos < b->offset || b->capacity < (s64)offset)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE void Skip(Buffer* b, ptrdiff_t n, ptrdiff_t capacity)
{
    u64 base;
    _subborrow_u64(0, ThroughSimdInt(b->get), capacity, &base);
    b->get = base + n - 1;
    ptrdiff_t pos = b->get;
    if (pos > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (pos < b->offset || pos + 1 > b->offset + b->capacity)
        b->getOverflow(b, -1);
}

extern "C" ptrdiff_t PeekLineLength_14047E0E0(Buffer*);

static FORCEINLINE void ReadLineBytes(Buffer* b, void* output, ptrdiff_t size)
{
    // PeekLineLength has already established this range in the loaded file.
    assert(size >= 0 && b->get >= b->offset && size <= b->maxPut - b->get);
    if (size > 0 && CheckLine(b, size))
    {
        const u64 address = u64(b->data) - b->offset + ThroughSimdInt(b->get);
        memcpy(output, reinterpret_cast<const void*>(address), size);
        b->get += size;
    }
}

static FORCEINLINE void GetLine(Buffer* b, char* output, ptrdiff_t capacity)
{
    if (b->error)
    {
        *output = 0;
        return;
    }
    ptrdiff_t n = PeekLineLength_14047E0E0(b);
    if (!n)
    {
        *output = 0;
        b->error |= 2;
    }
    else if (n <= capacity)
    {
        ReadLineBytes(b, output, n - 1);
        output[n - 1] = 0;
    }
    else
    {
        ReadLineBytes(b, output, capacity - 1);
        output[capacity - 1] = 0;
        Skip(b, n, capacity);
    }
}

struct FileSystemRoot
{
    void* primaryTable;
    FileSystem files;
};
extern "C" FileSystemRoot* g_FS_14D40B390;
}

using namespace ScriptNumeric;
extern "C" void NewArray_141062040(VM*, int);
extern "C" void Append_1410621F0(VM*, int);
struct InternedString : RefCounted
{
    byte reserved[0x18];
    SharedState* shared;
};
static_assert(offsetof(InternedString, shared) == 0x28, "String owner offset");
extern "C" InternedString* SQ_InternString_140B34C60(void*, const char*, int);

// @decomp va=0x1408ce770 symbol=GetModelViewerList_1408CE770 status=cleaned name=GetModelViewerList subsys=client_entities
extern "C" DECOMP_NOINLINE int GetModelViewerList_1408CE770(VM* vm)
{
    NewArray_141062040(vm, 0);
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    alignas(16) Buffer buffer;
    buffer.grow = zero;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.flags = 1;
    buffer.get = zero;
    buffer.put = zero;
    buffer.error = 0;
    buffer.tabs = zero;
    buffer.offset = zero;
    buffer.maxPut = zero;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = &g_FS_14D40B390->files;
    auto* methods = fs->table;
    char line[256];
    if (methods->Read(fs, "scripts/model_viewer_list.txt", nullptr, &buffer, zero, zero, reinterpret_cast<void*>(zero)))
    {
        for (;;)
        {
            GetLine(&buffer, line, sizeof(line));
            int length = static_cast<int>(strlen(line));
            if (!length)
                break;
            line[length - 1] = char(zero);
            SharedState* shared = vm->shared;
            void* table;
            memcpy(&table, shared->pad + 0x4048, sizeof(table));
            Value value;
            InternedString* model = SQ_InternString_140B34C60(table, PointerOps::ThroughSimd(line), length - 1);
            value.object = model;
            value.tag = 0x08000400;
            PointerOps::ThroughCarry(model)->shared = shared;
            assert(model->refs <= 0xfffffffcu);
            model->refs += 2;
            u32 index = vm->top++;
            Value& slot = vm->stack[index];
            ++model->refs;
            ReplaceSlot(slot, value);
            u32 refs = --model->refs;
            _ReadBarrier();
            u32 remaining = model->refs;
            if (!refs)
            {
                model->Release();
                remaining = model->refs;
            }
            _subborrow_u32(0, remaining, 1, &remaining);
            model->refs = remaining;
            if (!remaining)
                model->Release();

            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
