// @decomp-ltcg
// Reads a SVC_Menu message type, length, and KeyValues payload from a bit-stream reader.
#include <intrin.h>
#include "tier0/platform.h"

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word = bits == 32 ? 0 : word >> bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};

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

static FORCEINLINE KeyValues* NewKey(const char* name)
{
    KeyValues* key = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (key)
    {
        key->symbol = 0;
        reinterpret_cast<byte*>(key)[3] = 0;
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

    unsigned swap : 1;
    unsigned bigEndian : 1;

    FORCEINLINE bool CheckPut(ptrdiff_t size)
    {
        if ((error & 1) || (flags & 8))
            return false;
        if (put < offset || capacity < put - offset + size)
        {
            if (!putOverflow(this, size))
            {
                error |= 1;
                return false;
            }
        }
        return true;
    }

    FORCEINLINE void Terminate(ptrdiff_t end)
    {
        if (end > maxPut)
        {
            if (!(flags & 8) && !(error & 1))
            {
                if (CheckPut(1))
                    *(reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)data - offset))) + end) = 0;
                else
                    error &= ~1;
            }
            maxPut = end;
        }
    }
};
}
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

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

extern "C" {
static DECOMP_NOINLINE Buffer* InitBuffer_14047DAB0(Buffer* b, ptrdiff_t, ptrdiff_t size, int flags)
{
    b->data = nullptr;
    b->capacity = size;
    b->grow = 0;
    if (size)
        b->data = static_cast<byte*>(Memory()->Alloc(size));
    b->error = 0;
    _ReadWriteBarrier();
    b->swap = false;
    b->bigEndian = false;
    b->get = 0;
    b->put = 0;
    b->tabs = 0;
    b->offset = 0;
    b->flags = byte(flags);
    if (size && !(flags & 8))
    {
        b->maxPut = -1;
        b->Terminate(0);
    }
    else
        b->maxPut = 0;
    b->getOverflow = GetOverflow_1401F9930;
    b->putOverflow = PutOverflow_14047F000;
    return b;
}
}

extern "C" void ReadBits_14047A470(MessageReader*, void*, int);
extern "C" bool ReadBinary_1404773D0(KeyValues*, Buffer*);

struct MenuMessage
{
    byte header[32];
    KeyValues* data;
    int type, length;
};

// @decomp va=0x14035c390 symbol=ReadMenu_14035C390 status=cleaned name=SVC_Menu::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ReadMenu_14035C390(MenuMessage* msg, MessageReader* reader)
{
    msg->type = short(reader->Read(16));
    msg->length = reader->Read(16);
    Buffer b;
    InitBuffer_14047DAB0(&b, 0, msg->length, 0);
    ReadBits_14047A470(reader, b.data, msg->length * 8);
    ptrdiff_t length = msg->length;
    b.putOverflow(&b, ~length);
    b.put = length;
    b.Terminate(length);
    if (auto* old = msg->data)
    {
        Destroy_140473210(old);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, old);
    }
    msg->data = NewKey("menu");
    ReadBinary_1404773D0(msg->data, &b);
    bool success = !reader->overflow;
    if (b.grow >= 0 && b.data)
        Memory()->Free(b.data);
    return success;
}

extern "C" __declspec(dllexport) Buffer* InitMenuBuffer(Buffer* buffer, ptrdiff_t length, int flags)
{
    return InitBuffer_14047DAB0(buffer, 0, length, flags);
}
