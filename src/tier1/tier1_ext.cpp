// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>
#include <intrin.h>

// --- Merged from ec3_append_string_pair_large.cpp ---
namespace src_u0 {
// Source Engine tier1: AppendStringPair implementation.

struct VecMemAllocEC3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAllocEC3* g_pMemAlloc;
extern "C" VecMemAllocEC3* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAllocEC3* VecAllocEC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlStorageEC3
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VecAllocEC3()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VecAllocEC3()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVectorEC3
{
    UtlStorageEC3<ElemSize> m_Memory; // +0x00
    s32 m_Size;                        // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

};

namespace
{
struct Text
{
    const char* data;
    ptrdiff_t capacity, grow, length;
};
struct Pair { Text first, second; };
extern "C" const char g_EmptyText_141324120[];
extern "C" void SetText_14047FA30(Text*, const char*, size_t);

static FORCEINLINE void CopyText(Text& dst, const Text& src)
{
    dst.data = nullptr;
    dst.capacity = 0;
    dst.grow = 0;
    dst.length = 0;
    const char* text = !src.length ? g_EmptyText_141324120 : src.data;
    SetText_14047FA30(&dst, text, text ? strlen(text) + 1 : 0);
}
}

// @decomp va=0x14044f5e0 symbol=AppendStringPair status=cleaned name=AppendStringPair subsys=engine_core
extern "C" DECOMP_NOINLINE int AppendStringPair(UtlVectorEC3<sizeof(Pair)>* vec, const Pair* src)
{
    int i = vec->m_Size;
    vec->AddMultipleToTail(1);
    Pair& dst = reinterpret_cast<Pair*>(vec->m_Memory.m_pMemory)[i];
    CopyText(dst.first, src->first);
    CopyText(dst.second, src->second);
    return i;
}
} // namespace src_u0

// --- Merged from ec3_bit_read_angle_large.cpp ---
namespace src_u1 {
// Source Engine tier1: CBitRead__ReadBitAngle implementation.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct BitReaderEC3
{
    byte pad[8];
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
                word >>= bits;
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

// @decomp va=0x14047a960 symbol=BitRead_ReadAngle status=cleaned name=CBitRead__ReadBitAngle subsys=engine_core
extern "C" DECOMP_NOINLINE float BitRead_ReadAngle(BitReaderEC3* reader)
{
    return int(reader->Read(16)) * (360.0f / 65536.0f);
}
} // namespace src_u1

// --- Merged from ec3_bit_read_long_long_large.cpp ---
namespace src_u2 {
// Source Engine tier1: CBitRead__ReadLongLong implementation.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct BitReaderEC3
{
    byte pad[8];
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
                word >>= bits;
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

// @decomp va=0x14047a230 symbol=BitRead_ReadLongLong status=cleaned name=CBitRead__ReadLongLong subsys=engine_core
extern "C" DECOMP_NOINLINE s64 BitRead_ReadLongLong(BitReaderEC3* reader)
{
    union
    {
        u32 words[2];
        s64 value;
    } result;
    result.words[0] = reader->Read(32);
    result.words[1] = reader->Read(32);
    return result.value;
}
} // namespace src_u2

// --- Merged from ec3_bit_read_string_large.cpp ---
namespace src_u3 {
// Source Engine tier1: CBitRead__ReadString implementation.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct BitReaderEC3
{
    byte pad[8];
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
                word >>= bits;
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

// @decomp va=0x140479fe0 symbol=BitRead_ReadString status=cleaned name=CBitRead__ReadString subsys=engine_core
extern "C" DECOMP_NOINLINE bool BitRead_ReadString(BitReaderEC3* reader, char* output, int capacity, bool, int* length)
{
    bool truncated = false;
    int count = 0;
    while (char c = char(reader->Read(8)))
    {
        if (count < capacity - 1)
            output[count++] = c;
        else
            truncated = true;
    }
    output[count] = 0;
    if (length)
        *length = count;
    return !reader->overflow && !truncated;
}
} // namespace src_u3

// --- Merged from ec3_collect_handles_large.cpp ---
namespace src_u4 {
// Source Engine tier1: CollectHandles_List0 and CollectHandles_List1 implementations.

struct VecMemAllocEC3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAllocEC3* g_pMemAlloc;
extern "C" VecMemAllocEC3* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAllocEC3* VecAllocEC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlStorageEC3
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VecAllocEC3()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VecAllocEC3()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVectorEC3
{
    UtlStorageEC3<ElemSize> m_Memory; // +0x00
    s32 m_Size;                        // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

};

namespace
{
struct Entry
{
    u16 id, serial;
    byte data[12];
    u16 next[2];
    byte padding[4];
};
struct Head { u16 index[5]; };
struct Registry
{
    byte pad00[24];
    Entry* entries;
    byte pad20[16];
    Head* heads;
    byte pad38[64];
    u16 active[2];
};

template<int Direction>
FORCEINLINE void Collect(Registry* registry, UtlVectorEC3<8>* result)
{
    int index = registry->heads[registry->active[Direction]].index[1 - Direction];
    while (index != 0xffff)
    {
        u64 handle = (u64(registry->entries[index].serial) << 16) | u16(index + 1);
        int slot = result->m_Size;
        result->AddMultipleToTail(1);
        reinterpret_cast<u64*>(result->m_Memory.m_pMemory)[slot] = handle;
        index = registry->entries[index].next[Direction];
    }
}
}

// @decomp va=0x140471a00 symbol=CollectHandles_140471A00 status=cleaned name=CollectHandles_List0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CollectHandles_140471A00(Registry* registry, UtlVectorEC3<8>* result)
{
    Collect<0>(registry, result);
}

// @decomp va=0x140471ba0 symbol=CollectHandles_140471BA0 status=cleaned name=CollectHandles_List1 subsys=engine_core
extern "C" DECOMP_NOINLINE void CollectHandles_140471BA0(Registry* registry, UtlVectorEC3<8>* result)
{
    Collect<1>(registry, result);
}
} // namespace src_u4

// --- Merged from ec3_command_dispatch_large.cpp ---
namespace src_u5 {
// Source Engine tier1: ConCommand::Dispatch implementation.

namespace
{
struct Args;
struct Handler
{
    virtual void Execute(const Args&) = 0;
};

struct Command
{
    byte base[64];
    void (*notify)(const Args&, void*);
    void* context;
    union
    {
        void (*legacy)();
        void (*callback)(const Args&);
        Handler* handler;
    };
    void* completion;
    byte flags;
};
}

// @decomp va=0x14046f850 symbol=ConCommand_Dispatch status=cleaned name=ConCommand::Dispatch subsys=engine_core
extern "C" DECOMP_NOINLINE void ConCommand_Dispatch(Command* cmd, int, const Args& args, bool notify)
{
    if (cmd->flags & 2)
    {
        if (cmd->callback)
            cmd->callback(args);
    }
    else if (cmd->flags & 4)
    {
        if (cmd->handler)
            cmd->handler->Execute(args);
    }
    else if (cmd->legacy)
        cmd->legacy();

    if (notify)
        cmd->notify(args, cmd->context);
}
} // namespace src_u5

// --- Merged from ec3_compare_no_case_large.cpp ---
namespace src_u6 {
// Source Engine tier1: V_strnicmp implementation.

// @decomp va=0x14047c3d0 symbol=CompareNoCaseN_14047C3D0 status=cleaned name=V_strnicmp subsys=engine_core
extern "C" DECOMP_NOINLINE int CompareNoCaseN_14047C3D0(const char* a, const char* b, size_t n)
{
    while (n--)
    {
        int x = *a++;
        int y = *b++;
        if (x != y)
        {
            if (unsigned(x - 'a') <= 25)
                x -= 32;
            if (unsigned(y - 'a') <= 25)
                y -= 32;
            if (x != y)
                return x < y ? -1 : 1;
        }
        if (!x)
            break;
    }
    return 0;
}
} // namespace src_u6

// --- Merged from ec3_concommand_large.cpp ---
namespace src_u7 {
// Source Engine tier1: ConCommandBase_Delete, ConCommand_Delete, ConCommandBase_SetText, and ConVar_SetText implementations.

struct VecMemAllocEC3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAllocEC3* g_pMemAlloc;
extern "C" VecMemAllocEC3* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAllocEC3* VecAllocEC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

namespace
{
extern "C" char* CopyString_1401B3310(const char*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" byte g_BaseTable_14136BB38[];

struct CommandBase
{
    void* vtable;
    byte fields[0x28];
    char* text;

    FORCEINLINE void SetText(const char* value)
    {
        if (text)
            VecAllocEC3()->Free(text);
        text = value ? CopyString_1401B3310(value) : nullptr;
    }

    FORCEINLINE void Destroy(unsigned flags, size_t size)
    {
        vtable = g_BaseTable_14136BB38;
        if (text)
        {
            VecAllocEC3()->Free(text);
            text = nullptr;
        }
        if (flags & 1)
            Delete_14117FCF0(this, size);
    }
};

struct Variable
{
    byte fields[0x48];
    CommandBase* parent;
};
}

// @decomp va=0x14046f360 symbol=ConCommandBase_Delete_14046F360 status=cleaned name=ConCommandBase_Delete subsys=engine_core
extern "C" DECOMP_NOINLINE CommandBase* ConCommandBase_Delete_14046F360(CommandBase* self, unsigned flags)
{
    self->Destroy(flags, 0x40);
    return self;
}

// @decomp va=0x14046f7d0 symbol=ConCommand_Delete_14046F7D0 status=cleaned name=ConCommand_Delete subsys=engine_core
extern "C" DECOMP_NOINLINE CommandBase* ConCommand_Delete_14046F7D0(CommandBase* self, unsigned flags)
{
    self->Destroy(flags, 0x68);
    return self;
}

// @decomp va=0x14046f4f0 symbol=ConCommandBase_SetText_14046F4F0 status=cleaned name=ConCommandBase_SetText subsys=engine_core
extern "C" DECOMP_NOINLINE void ConCommandBase_SetText_14046F4F0(CommandBase* self, const char* value)
{
    self->SetText(value);
}

// @decomp va=0x14046fee0 symbol=ConVar_SetText_14046FEE0 status=cleaned name=ConVar_SetText subsys=engine_core
extern "C" DECOMP_NOINLINE void ConVar_SetText_14046FEE0(Variable* self, const char* value)
{
    self->parent->SetText(value);
}
} // namespace src_u7

// --- Merged from ec3_format_temp_large.cpp ---
namespace src_u8 {
// Source Engine tier1: FormatTemp implementation.

extern "C" int g_formatIndex_1696CC588;
extern "C" char g_formatText_16A184D30[8][512];

// @decomp va=0x14044b9f0 symbol=FormatTemp_14044B9F0 status=cleaned name=FormatTemp subsys=engine_core
extern "C" DECOMP_NOINLINE char* FormatTemp_14044B9F0(const char* fmt, ...)
{
    g_formatIndex_1696CC588 = (g_formatIndex_1696CC588 + 1) % 8;
    char* dst = g_formatText_16A184D30[g_formatIndex_1696CC588];
    va_list args;
    va_start(args, fmt);
    int length = _vsnprintf(dst, 512, fmt, args);
    va_end(args);
    if (unsigned(length) > 511)
        dst[511] = 0;
    return g_formatText_16A184D30[g_formatIndex_1696CC588];
}
} // namespace src_u8

// --- Merged from ec3_format_text_large.cpp ---
namespace src_u9 {
// Source Engine tier1: V_snprintf, V_snwprintf, and V_snprintfTruncated implementations.

// @decomp va=0x14047cbe0 symbol=Format_14047CBE0 status=cleaned name=V_snprintf subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t Format_14047CBE0(char* dst, ptrdiff_t capacity, const char* format, ...)
{
    if (capacity <= 0)
        return 0;
    va_list args;
    va_start(args, format);
    ptrdiff_t length = _vsnprintf(dst, capacity, format, args);
    va_end(args);
    if (length < 0 || length >= capacity)
    {
        length = capacity - 1;
        dst[length] = 0;
    }
    return length;
}

// @decomp va=0x14047cac0 symbol=FormatWide_14047CAC0 status=cleaned name=V_snwprintf subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t FormatWide_14047CAC0(wchar_t* dst, ptrdiff_t capacity, const wchar_t* format, ...)
{
    if (capacity <= 0)
        return 0;
    va_list args;
    va_start(args, format);
    ptrdiff_t length = _vsnwprintf(dst, capacity, format, args);
    va_end(args);
    if (length < 0 || length >= capacity)
    {
        length = capacity - 1;
        dst[length] = 0;
    }
    return length;
}

// @decomp va=0x14047cb50 symbol=FormatTruncated_14047CB50 status=cleaned name=V_snprintfTruncated subsys=engine_core
extern "C" DECOMP_NOINLINE bool FormatTruncated_14047CB50(char* dst, ptrdiff_t capacity, const char* format, ...)
{
    if (capacity <= 0)
        return true;
    va_list args;
    va_start(args, format);
    ptrdiff_t length = _vsnprintf(dst, capacity, format, args);
    va_end(args);
    if (length < 0 || length >= capacity)
    {
        dst[capacity - 1] = 0;
        return true;
    }
    return false;
}
} // namespace src_u9

// --- Merged from ec3_kv_resolution_large.cpp ---
namespace src_u10 {
// Source Engine tier1: KeyValues__ProcessResolutionKeys implementation.

namespace
{
struct Key
{
    unsigned symbol : 24;
    unsigned low : 8;
    byte pad[38];
    u16 high;
    Key* peer;
    Key* child;
};

struct Symbols
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual const char* Name(int);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int Intern(int&, const char*, bool);
};
extern "C" byte g_Symbols_141F105C0[];
extern "C" char* FindString_14047C870(const char*, const char*);
extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" void DeleteKey_140475A30(Key*);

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

static DECOMP_NOINLINE void Remove_140474890(Key* parent, Key* key)
{
    if (!key)
        return;
    if (parent->child == key)
        parent->child = key->peer;
    else
    {
        Key* prev = parent->child;
        while (prev->peer && prev->peer != key)
            prev = prev->peer;
        if (prev->peer)
            prev->peer = key->peer;
    }
    key->peer = nullptr;
}
}

// @decomp va=0x140477e90 symbol=ApplyResolutionSuffix status=cleaned name=KeyValues__ProcessResolutionKeys subsys=engine_core
extern "C" DECOMP_NOINLINE bool ApplyResolutionSuffix(Key* parent, const char* suffix)
{
    if (!suffix)
        return false;
    if (!parent || !parent->child)
        return false;
    for (Key* key = parent->child; key; key = key->peer)
    {
        ApplyResolutionSuffix(key, suffix);
        if (!FindString_14047C870(reinterpret_cast<Symbols*>(g_Symbols_141F105C0)->Name(key->low | (key->high << 8)), suffix))
            continue;
        char name[128];
        strncpy(name, reinterpret_cast<Symbols*>(g_Symbols_141F105C0)->Name(key->low | (key->high << 8)), sizeof(name));
        name[127] = 0;
        char* ending = FindString_14047C870(name, suffix);
        if (!ending || Compare_140466D30(ending, suffix))
            continue;
        *ending = 0;
        if (Key* old = FindKey_1404744E0(parent, name, false))
        {
            Remove_140474890(parent, old);
            DeleteKey_140475A30(old);
        }
        int symbol = -1;
        int exact = reinterpret_cast<Symbols*>(g_Symbols_141F105C0)->Intern(symbol, name, true);
        key->symbol = symbol;
        key->low = exact;
        key->high = u16(exact >> 8);
    }
    return true;
}
} // namespace src_u10

// --- Merged from ec3_kv_text_large.cpp ---
namespace src_u11 {
// Source Engine tier1: KeyValues__LoadFromBuffer implementation.

struct VecMemAllocEC3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAllocEC3* g_pMemAlloc;
extern "C" VecMemAllocEC3* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAllocEC3* VecAllocEC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

namespace
{
struct Buffer
{
    char* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
    unsigned swap : 1;
    unsigned bigEndian : 1;

    void Free()
    {
        if (grow >= 0 && data)
            VecAllocEC3()->Free(data);
    }
};
}
extern "C" bool NoGet_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool GrowPut_14047F000(Buffer*, ptrdiff_t);
extern "C" int ConvertText_1405A05C0(const wchar_t*, char*, ptrdiff_t);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned, const wchar_t*, int, char*, int, const char*, int*);
extern "C" bool LoadBuffer_140475DC0(void*, const char*, Buffer*, void*, const char*, void*, int);

// @decomp va=0x1404763c0 symbol=KeyValues_LoadText status=cleaned name=KeyValues__LoadFromBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE bool KeyValues_LoadText(void* kv, const char* name, const char* text, void* fs, const char*, void*, int flags)
{
    if (!text)
        return true;
    ptrdiff_t len = strlen(text);
    Buffer b;
    b.data = const_cast<char*>(text);
    b.capacity = len;
    b.grow = -1;
    b.error = 0;
    b.flags = 9;
    b.get = 0;
    b.tabs = 0;
    b.offset = 0;
    b.put = len;
    b.maxPut = len;
    b.getOverflow = NoGet_1401F9930;
    b.putOverflow = GrowPut_14047F000;
    b.swap = b.bigEndian = false;
    if (len > 2 && byte(text[0]) == 0xff && byte(text[1]) == 0xfe)
    {
        auto wide = reinterpret_cast<const wchar_t*>(text + 2);
        ptrdiff_t n = WideCharToMultiByte(65001, 0, wide, -1, nullptr, 0, nullptr, nullptr);
        char* converted = static_cast<char*>(VecAllocEC3()->Alloc(n));
        ConvertText_1405A05C0(wide, converted, n);
        b.Free();
        b.data = converted;
        b.capacity = n;
        b.get = 0;
        b.put = n;
        b.tabs = 0;
        b.error = 0;
        b.flags = 9;
        b.maxPut = n > -1 ? n : -1;
        b.offset = 0;
    }
    bool ok = LoadBuffer_140475DC0(kv, name, &b, fs, nullptr, nullptr, flags);
    b.Free();
    return ok;
}
} // namespace src_u11

// --- Merged from ec3_paths_large.cpp ---
namespace src_u12 {
// Source Engine tier1: V_FixDoubleSlashes, V_UnqualifiedFileName, and V_AppendSlash implementations.

// @decomp va=0x14047d0f0 symbol=V_FixDoubleSlashes status=cleaned name=V_FixDoubleSlashes subsys=engine_core
extern "C" DECOMP_NOINLINE void V_FixDoubleSlashes(char* path)
{
    ptrdiff_t length = strlen(path);
    for (ptrdiff_t i = 1; i < length - 1; ++i)
    {
        if ((path[i] == '/' || path[i] == '\\') &&
            (path[i + 1] == '/' || path[i + 1] == '\\'))
        {
            memmove(path + i, path + i + 1, length - i);
            --length;
        }
    }
}

// @decomp va=0x14047d280 symbol=V_UnqualifiedFileName status=cleaned name=V_UnqualifiedFileName subsys=engine_core
extern "C" DECOMP_NOINLINE const char* V_UnqualifiedFileName(const char* path)
{
    if (!path || !*path)
        return path;
    const char* name = path + strlen(path) - 1;
    while (name > path && name[-1] != '\\' && name[-1] != '/')
        --name;
    return name;
}

extern "C" void Error_140464C60(const char*, ...);

// @decomp va=0x14047d470 symbol=V_AppendSlash status=cleaned name=V_AppendSlash subsys=engine_core
extern "C" DECOMP_NOINLINE void V_AppendSlash(char* path, ptrdiff_t capacity)
{
    const ptrdiff_t length = strlen(path);
    if (length > 0 && path[length - 1] != '\\' && path[length - 1] != '/')
    {
        if (length + 1 >= capacity)
            Error_140464C60("V_AppendSlash: ran out of space on %s.", path);
        path[length] = '\\';
        path[length + 1] = 0;
    }
}
} // namespace src_u12

// --- Merged from ec3_read_cell_coord_large.cpp ---
namespace src_u13 {
// Source Engine tier1: CBitRead__ReadBitCellCoord implementation.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct BitReaderEC3
{
    byte pad[8];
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

    FORCEINLINE int One()
    {
        int result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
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

// @decomp va=0x14047b0f0 symbol=BitRead_ReadCellCoord status=cleaned name=CBitRead__ReadBitCellCoord subsys=engine_core
extern "C" DECOMP_NOINLINE float BitRead_ReadCellCoord(BitReaderEC3* reader, int bits, int type)
{
    if (type == 2)
        return float(reader->Read(bits));
    int integer = reader->Read(bits);
    int fraction = reader->Read(type == 1 ? 3 : 5);
    return integer + fraction * (type == 1 ? 0.125f : 0.03125f);
}
} // namespace src_u13

// --- Merged from ec3_read_coord_large.cpp ---
namespace src_u14 {
// Source Engine tier1: CBitRead__ReadBitCoord implementation.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct BitReaderEC3
{
    byte pad[8];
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

    FORCEINLINE int One()
    {
        int result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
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

// @decomp va=0x14047aac0 symbol=BitRead_ReadCoord status=cleaned name=CBitRead__ReadBitCoord subsys=engine_core
extern "C" DECOMP_NOINLINE float BitRead_ReadCoord(BitReaderEC3* reader)
{
    float result = 0.f;
    int integer = reader->One();
    int fraction = reader->One();
    if (integer || fraction)
    {
        int negative = reader->One();
        if (integer)
            integer = reader->Read(16) + 1;
        if (fraction)
            fraction = reader->Read(5);
        result = integer + fraction * (1.f / 32.f);
        if (negative)
            result = -result;
    }
    return result;
}
} // namespace src_u14

// --- Merged from ec3_read_vec_coord_large.cpp ---
namespace src_u15 {
// Source Engine tier1: CBitRead__ReadBitVec3Coord implementation.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct BitReaderEC3
{
    byte pad[8];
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

    FORCEINLINE int One()
    {
        int result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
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

extern "C" float BitRead_ReadCoord(BitReaderEC3*);

// @decomp va=0x14047b510 symbol=BitRead_ReadVec3Coord status=cleaned name=CBitRead__ReadBitVec3Coord subsys=engine_core
extern "C" DECOMP_NOINLINE void BitRead_ReadVec3Coord(BitReaderEC3* reader, float* out)
{
    out[0] = 0.f;
    out[1] = 0.f;
    out[2] = 0.f;
    int x = reader->One();
    int y = reader->One();
    int z = reader->One();
    if (x)
        out[0] = BitRead_ReadCoord(reader);
    if (y)
        out[1] = BitRead_ReadCoord(reader);
    if (z)
        out[2] = BitRead_ReadCoord(reader);
}
} // namespace src_u15

// --- Merged from ec3_record_iterator_large.cpp ---
namespace src_u16 {
// Source Engine tier1: IsRecordAfterIterator implementation.

namespace
{
struct Record
{
    byte data[24];
};
struct Block
{
    Block* next;
    ptrdiff_t count;
    Record records[1];
};
struct Iterator
{
    Block* block;
    ptrdiff_t index;
};
}

// @decomp va=0x1402a0980 symbol=IsRecordAfterIterator_1402A0980 status=cleaned name=IsRecordAfterIterator subsys=engine_core
extern "C" DECOMP_NOINLINE bool IsRecordAfterIterator_1402A0980(void*, const Record* record, const Iterator& iterator)
{
    Block* block = iterator.block;
    if (!block || iterator.index < 0 || iterator.index >= block->count)
        return false;

    const Record* first = block->records;
    if (record >= first && record < first + block->count)
        return reinterpret_cast<intptr_t>(record) > reinterpret_cast<intptr_t>(block->records + iterator.index);

    for (block = block->next; block; block = block->next)
    {
        const Record* blockFirst = block->records;
        if (record >= blockFirst && record < blockFirst + block->count)
            return true;
    }
    return false;
}
} // namespace src_u16

// --- Merged from ec3_remove_callback_large.cpp ---
namespace src_u17 {
// Source Engine tier1: ConVar__RemoveChangeCallback implementation.

namespace
{
using ChangeFn = void (*)(void*, const char*, float, void*);

struct Callback
{
    ChangeFn fn;
    void* context;
};

struct CallbackList
{
    Callback* entries;
    ptrdiff_t capacity, grow;
    int count;

    FORCEINLINE int Find(const Callback& item) const
    {
        for (int i = 0; i < count; ++i)
            if (entries[i].fn == item.fn && entries[i].context == item.context)
                return i;
        return -1;
    }
};

struct Variable
{
    byte base[0x40];
    void* interfaceTable;
    Variable* parent;
    const char* defaultValue;
    const char* value;
    ptrdiff_t length;
    float number;
    byte limits[20];
    CallbackList callbacks;
};

extern "C" int AppendCallback_1403455A0(CallbackList*, const Callback*);
}

// @decomp va=0x14046fe00 symbol=ConVar_RemoveChangeCallback status=cleaned name=ConVar__RemoveChangeCallback subsys=engine_core
extern "C" DECOMP_NOINLINE void ConVar_RemoveChangeCallback(Variable* var, ChangeFn fn, void* context)
{
    CallbackList& list = var->parent->callbacks;
    int i = list.Find({fn, context});
    if (i != -1)
    {
        ptrdiff_t remaining = list.count - i - 1;
        if (remaining > 0)
            memmove(list.entries + i, list.entries + (i + 1), remaining * sizeof(Callback));
        --list.count;
    }
}
} // namespace src_u17

// --- Merged from ec3_resource_destroy_large.cpp ---
namespace src_u18 {
// Source Engine tier1: DestroyResource implementation.

struct IMemAlloc_EC3
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_EC3* g_pMemAlloc;
extern "C" IMemAlloc_EC3* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_EC3* GetMemAlloc_EC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct UtlMem_EC3
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_EC3()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec32_EC3
{
    UtlMem_EC3 m_Memory; // +0x00
    s32        m_Size;   // +0x18
    u32        m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};
static_assert(sizeof(UtlVec32_EC3) == 0x20, "UtlVec32_EC3");

struct Resource
{
    void* vtable;
    byte pad08[0x28];
    void* name;
    byte pad38[8];
    void* subTable;
    byte pad48[0x10];
    void* data;
    byte pad60[0x20];
    UtlVec32_EC3 values;
};

extern "C" byte g_ResourceTable_14136BE00[];
extern "C" byte g_SubTable_14136BBB0[];
extern "C" byte g_BaseTable_14136BB38[];

// @decomp va=0x14046fbf0 symbol=DestroyResource_14046FBF0 status=cleaned name=DestroyResource subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyResource_14046FBF0(Resource* self)
{
    self->vtable = g_ResourceTable_14136BE00;
    self->subTable = g_SubTable_14136BBB0;
    void* data = self->data;
    if (data)
    {
        GetMemAlloc_EC3()->Free(data);
        self->data = nullptr;
    }
    self->values.ClearAndPurge();
    self->vtable = g_BaseTable_14136BB38;
    if (self->name)
    {
        GetMemAlloc_EC3()->Free(self->name);
        self->name = nullptr;
    }
}
} // namespace src_u18

// --- Merged from ec3_string_pool_lookup_large.cpp ---
namespace src_u19 {
// Source Engine tier1: CStringPool__Find implementation.
namespace StringPoolTree
{
struct Node
{
    u16 left, right, parent, color;
    const char* item;
};
struct Tree
{
    bool (*less)(const char* const&, const char* const&);
    Node* nodes;
    ptrdiff_t capacity, grow;
    u16 root, count, free, last;
    Node* elements;
    u16 invalid, reserved;
};
extern "C" Node* At_140481D30(Tree*, u16);
}
using namespace StringPoolTree;

extern "C" u16 Find_140480FF0(Tree*, const char* const&);

// @decomp va=0x14047bd30 symbol=StringPool_Find status=cleaned name=CStringPool__Find subsys=engine_core
extern "C" DECOMP_NOINLINE const char* StringPool_Find(Tree* pool, const char* text)
{
    u16 index = Find_140480FF0(pool, text);
    if (index < u16(pool->capacity) && index <= pool->last && At_140481D30(pool, index)->left != index)
        return pool->nodes[index].item;
    return nullptr;
}
} // namespace src_u19

// --- Merged from ec3_strip_last_dir_large.cpp ---
namespace src_u20 {
// Source Engine tier1: V_StripLastDir implementation.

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

extern "C" ptrdiff_t V_snprintf_14047CBE0(char*, size_t, const char*, ...);

// @decomp va=0x14047d180 symbol=V_StripLastDir status=cleaned name=V_StripLastDir subsys=engine_core
extern "C" DECOMP_NOINLINE bool V_StripLastDir(char* path, size_t capacity)
{
    if (!*path || !Compare_140466D30(path, "./") || !Compare_140466D30(path, ".\\"))
        return false;

    ptrdiff_t length = strlen(path);
    if (path[length - 1] == '\\' || path[length - 1] == '/')
        --length;
    bool drive = false;
    while (length > 0)
    {
        const char c = path[length - 1];
        if (c == '\\' || c == '/')
        {
            path[length] = 0;
            for (char* p = path; *p; ++p)
                if (*p == '/' || *p == '\\')
                    *p = '\\';
            return true;
        }
        if (c == ':')
            drive = true;
        --length;
    }
    if (drive)
    {
        *path = 0;
        return false;
    }
    if (length == 0)
        V_snprintf_14047CBE0(path, capacity, ".%c", '\\');
    return true;
}
} // namespace src_u20

// --- Merged from ec3_utlbuffer_check_get_large.cpp ---
namespace src_u21 {
// Source Engine tier1: CheckGet implementation.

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
};
}
// @decomp va=0x14047e850 symbol=CheckGet_14047E850 status=cleaned name=CheckGet subsys=engine_core
extern "C" DECOMP_NOINLINE bool CheckGet_14047E850(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}
} // namespace src_u21

// --- Merged from ec3_utlbuffer_delimited_char_large.cpp ---
namespace src_u22 {
// Source Engine tier1: GetDelimitedChar implementation.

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
};
}
static FORCEINLINE bool CheckGet(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

extern "C" bool CheckGet_14047E850(Buffer*, ptrdiff_t);

static FORCEINLINE byte ReadByte(Buffer* b)
{
    if (CheckGet(b, 1))
    {
        byte c = b->data[b->get - b->offset];
        ++b->get;
        return c;
    }
    return 0;
}

namespace
{
struct Conversion
{
    virtual char FindConversion(const char*, ptrdiff_t*) = 0;
    char escape;
    byte reserved[31];
    ptrdiff_t maxLength;
};
}

static FORCEINLINE bool CheckPeek(Buffer* b, ptrdiff_t& size)
{
    if (b->get >= b->maxPut)
        return false;
    if (b->get + size > b->maxPut)
        size = b->maxPut - b->get;
    if (!(b->error & 2))
    {
        CheckGet_14047E850(b, size);
        b->error &= ~2;
    }
    ptrdiff_t available = b->maxPut - b->get;
    if (available < size)
        size = available;
    return size != 0;
}

static FORCEINLINE void Skip(Buffer* b, ptrdiff_t delta)
{
    b->get += delta;
    if (b->get > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (b->get < b->offset || b->get >= b->offset + b->capacity)
        b->getOverflow(b, -1);
}

// @decomp va=0x14047e520 symbol=GetDelimitedChar_14047E520 status=cleaned name=GetDelimitedChar subsys=engine_core
extern "C" DECOMP_NOINLINE char GetDelimitedChar_14047E520(Buffer* b, Conversion* conversion)
{
    char c = ReadByte(b);
    if (c == conversion->escape)
    {
        ptrdiff_t size = conversion->maxLength;
        if (!CheckPeek(b, size))
            return 0;
        u64 index;
        _subborrow_u64(0, b->get, b->offset, &index);
        u64 addr;
        _addcarry_u64(0, index, uintptr_t(b->data), &addr);
        const char* p = reinterpret_cast<const char*>(addr);
        c = conversion->FindConversion(p, &size);
        Skip(b, size);
    }
    return c;
}
} // namespace src_u22

// --- Merged from ec3_utlstring_access_large.cpp ---
namespace src_u23 {
// Source Engine tier1: StringInit, StringSet, and StringGet implementations.

namespace
{
struct String;
extern "C" void Grow_1401C8320(String*, ptrdiff_t);

struct String
{
    char* data;
    ptrdiff_t capacity, grow, size;

    FORCEINLINE ptrdiff_t Length() const { return size ? size - 1 : 0; }

    FORCEINLINE void SetSize(ptrdiff_t total)
    {
        size = total;
        _ReadWriteBarrier();
        if (total > capacity)
        {
            Grow_1401C8320(this, total - capacity);
            if (total > capacity)
                size = capacity;
        }
    }

    FORCEINLINE char* Get()
    {
        if (!size)
        {
            SetSize(1);
            data[0] = 0;
        }
        return data;
    }
};
}

extern "C" void SetBytes_14047FA30(String*, const char*, ptrdiff_t);

// @decomp va=0x14047fac0 symbol=StringInit_14047FAC0 status=cleaned name=StringInit subsys=engine_core
extern "C" DECOMP_NOINLINE String* StringInit_14047FAC0(String* s, const char* text)
{
    s->data = nullptr;
    s->capacity = 0;
    s->grow = 0;
    s->size = 0;
    SetBytes_14047FA30(s, text, text ? strlen(text) + 1 : 0);
    return s;
}

// @decomp va=0x14047fb10 symbol=StringSet_14047FB10 status=cleaned name=StringSet subsys=engine_core
extern "C" DECOMP_NOINLINE void StringSet_14047FB10(String* s, const char* text)
{
    SetBytes_14047FA30(s, text, text ? strlen(text) + 1 : 0);
}

// @decomp va=0x14047fb40 symbol=StringGet_14047FB40 status=cleaned name=StringGet subsys=engine_core
extern "C" DECOMP_NOINLINE char* StringGet_14047FB40(String* s)
{
    return s->Get();
}
} // namespace src_u23
