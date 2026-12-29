// @decomp-flags /EHs /fp:precise
#include "tier0/platform.h"

namespace OriginCopy
{
// The string copy constructor and destructor are at 0x1410a6c40 and 0x1410a7610.
struct alignas(8) String
{
    byte storage[32];
    String(const String&);
    ~String();
};

struct Placement
{
    static FORCEINLINE void* operator new(size_t, void* dst) { return dst; }
    static void operator delete(void*, void*) noexcept;
};

struct alignas(8) List
{
    byte storage[24];
    List(const List&); // 0x1410b8e20
    ~List();
};

struct PairWithList : Placement
{
    String first, second;
    List entries;
};
extern void DestroyRange_1410B39F0(PairWithList*, PairWithList*, void*);

struct RecordB8 : Placement
{
    u32 id;
    String label;
    u32 a, b, c;
    String first, second, third;
    byte data1[16], data2[16];
};
extern void DestroyRange_1410B3AD0(RecordB8*, RecordB8*, void*);

struct RecordF8 : Placement
{
    String first, second, third, fourth, fifth, sixth;
    u32 id;
    byte data1[16], data2[16], data3[16];
    u32 flags;
};
extern void DestroyRange_1410B3CB0(RecordF8*, RecordF8*, void*);

struct Record138 : Placement
{
    u64 id, key;
    String first, second, third, fourth;
    u32 type, flags;
    String fifth, sixth, seventh, eighth, ninth;
};
extern void DestroyRange_1410B3DE0(Record138*, Record138*, void*);

struct KeyedTriple : Placement
{
    u64 key;
    String first, second, third;
};
extern void DestroyRange_1410B3BB0(KeyedTriple*, KeyedTriple*, void*);

struct Pair : Placement
{
    String first, second;
};
extern void DestroyRange_1410B3E20(Pair*, Pair*, void*);

struct TaggedPair : Placement
{
    String first, second;
    u32 tag;
    u64 value;
};
extern void DestroyRange_1410B3F40(TaggedPair*, TaggedPair*, void*);

struct TaggedTriple : Placement
{
    String first, second, third;
    u64 value;
};
extern void DestroyRange_1410B3FC0(TaggedTriple*, TaggedTriple*, void*);
}

using namespace OriginCopy;

// @decomp va=0x1410b4080 symbol=CopyOriginRange_1410B4080 status=cleaned name=CopyOriginRange_1410B4080 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE PairWithList* CopyOriginRange_1410B4080(PairWithList* first, PairWithList* last, PairWithList* dest, void* alloc)
{
    PairWithList* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) PairWithList(*first);
        }
    }
    catch (...)
    {
        DestroyRange_1410B39F0(start, dest, alloc);
        throw;
    }
    return dest;
}

// @decomp va=0x1410b4100 symbol=CopyOriginRange_1410B4100 status=cleaned name=CopyOriginRange_1410B4100 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE RecordB8* CopyOriginRange_1410B4100(RecordB8* first, RecordB8* last, RecordB8* dest, void* alloc)
{
    RecordB8* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) RecordB8(*first);
        }
    }
    catch (...)
    {
        DestroyRange_1410B3AD0(start, dest, alloc);
        throw;
    }
    return dest;
}

// @decomp va=0x1410b41d0 symbol=CopyOriginRange_1410B41D0 status=cleaned name=CopyOriginRange_1410B41D0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE RecordF8* CopyOriginRange_1410B41D0(RecordF8* first, RecordF8* last, RecordF8* dest, void* alloc)
{
    RecordF8* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) RecordF8(*first);
        }
    }
    catch (...)
    {
        DestroyRange_1410B3CB0(start, dest, alloc);
        throw;
    }
    return dest;
}

// @decomp va=0x1410b42d0 symbol=CopyOriginRange_1410B42D0 status=cleaned name=CopyOriginRange_1410B42D0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Record138* CopyOriginRange_1410B42D0(Record138* first, Record138* last, Record138* dest, void* alloc)
{
    Record138* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) Record138(*first);
        }
    }
    catch (...)
    {
        DestroyRange_1410B3DE0(start, dest, alloc);
        throw;
    }
    return dest;
}

// @decomp va=0x1410b45b0 symbol=CopyOriginRange_1410B45B0 status=cleaned name=CopyOriginRange_1410B45B0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE KeyedTriple* CopyOriginRange_1410B45B0(KeyedTriple* first, KeyedTriple* last, KeyedTriple* dest, void* alloc)
{
    KeyedTriple* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) KeyedTriple(*first);
        }
    }
    catch (...)
    {
        DestroyRange_1410B3BB0(start, dest, alloc);
        throw;
    }
    return dest;
}

// @decomp va=0x1410b4750 symbol=CopyOriginRange_1410B4750 status=cleaned name=CopyOriginRange_1410B4750 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Pair* CopyOriginRange_1410B4750(Pair* first, Pair* last, Pair* dest, void* alloc)
{
    Pair* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) Pair(*first);
        }
    }
    catch (...)
    {
        DestroyRange_1410B3E20(start, dest, alloc);
        throw;
    }
    return dest;
}

// @decomp va=0x1410b4890 symbol=CopyOriginRange_1410B4890 status=cleaned name=CopyOriginRange_1410B4890 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE TaggedPair* CopyOriginRange_1410B4890(TaggedPair* first, TaggedPair* last, TaggedPair* dest, void* alloc)
{
    TaggedPair* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) TaggedPair(*first);
        }
    }
    catch (...)
    {
        DestroyRange_1410B3F40(start, dest, alloc);
        throw;
    }
    return dest;
}

// @decomp va=0x1410b4960 symbol=CopyOriginRange_1410B4960 status=cleaned name=CopyOriginRange_1410B4960 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE TaggedTriple* CopyOriginRange_1410B4960(TaggedTriple* first, TaggedTriple* last, TaggedTriple* dest, void* alloc)
{
    TaggedTriple* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) TaggedTriple(*first);
        }
    }
    catch (...)
    {
        DestroyRange_1410B3FC0(start, dest, alloc);
        throw;
    }
    return dest;
}
