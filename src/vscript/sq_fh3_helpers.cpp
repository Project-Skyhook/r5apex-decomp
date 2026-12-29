// @decomp-flags /EHs /fp:precise
// Origin SDK string destruction and range-copy helpers
#include "tier0/platform.h"
#include <new>

namespace Origin
{
    void Free(void* p);
    struct String
    {
        union { char* ptr; char buf[16]; };
        u64 length, capacity;

        String(const String&);
        ~String() noexcept
        {
            if (capacity >= 16)
                Free(ptr);
            length = 0;
            capacity = 15;
            buf[0] = 0;
        }
    };
}

using namespace Origin;

// @decomp va=0x1410a7f00 symbol=Origin_FreeNoexcept status=cleaned name=Origin::FreeNoexcept subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_FreeNoexcept(void* ptr) noexcept
{
    Free(ptr);
}

// @decomp va=0x1410a43e0 symbol=Origin_DestroyStrings status=cleaned name=Origin::DestroyStrings subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyStrings(String* first, String* last, void*)
{
    for (; first != last; ++first)
        first->~String();
}

// @decomp va=0x1410b11a0 symbol=Origin_DestroyStringRange status=cleaned name=Origin::DestroyStringRange subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Origin_DestroyStringRange(void*, String* first, String* last)
{
    for (; first != last; ++first)
        first->~String();
}

// Each event record has its own copy constructor and range cleanup.
template<size_t Size, uintptr_t CopyAddress>
struct OriginRecord
{
    static FORCEINLINE void* operator new(size_t, void* dst) { return dst; }
    static void operator delete(void*, void*) noexcept;
    byte payload[Size];
    OriginRecord(const OriginRecord&);
};

using Record_A6C40 = OriginRecord<0x20, 0x1410a6c40>;
void Origin_DestroyRange_A43E0(Record_A6C40*, Record_A6C40*, void*);

// @decomp va=0x1410a5490 symbol=Origin_CopyRange_A5490 status=cleaned name=Origin::CopyRange_A5490 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Record_A6C40* Origin_CopyRange_A5490(
    Record_A6C40* first, Record_A6C40* last, Record_A6C40* dest, void* alloc)
{
    Record_A6C40* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) Record_A6C40(*first);
        }
    }
    catch (...)
    {
        Origin_DestroyRange_A43E0(start, dest, alloc);
        throw;
    }
    return dest;
}

using Record_B8D50 = OriginRecord<0x18, 0x1410b8d50>;
void Origin_DestroyRange_B3A90(Record_B8D50*, Record_B8D50*, void*);

// @decomp va=0x1410b44a0 symbol=Origin_CopyRange_B44A0 status=cleaned name=Origin::CopyRange_B44A0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Record_B8D50* Origin_CopyRange_B44A0(
    Record_B8D50* first, Record_B8D50* last, Record_B8D50* dest, void* alloc)
{
    Record_B8D50* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) Record_B8D50(*first);
        }
    }
    catch (...)
    {
        Origin_DestroyRange_B3A90(start, dest, alloc);
        throw;
    }
    return dest;
}

using Record_B9160 = OriginRecord<0x68, 0x1410b9160>;
void Origin_DestroyRange_B3BF0(Record_B9160*, Record_B9160*, void*);

// @decomp va=0x1410b4630 symbol=Origin_CopyRange_B4630 status=cleaned name=Origin::CopyRange_B4630 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Record_B9160* Origin_CopyRange_B4630(
    Record_B9160* first, Record_B9160* last, Record_B9160* dest, void* alloc)
{
    Record_B9160* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) Record_B9160(*first);
        }
    }
    catch (...)
    {
        Origin_DestroyRange_B3BF0(start, dest, alloc);
        throw;
    }
    return dest;
}

using Record_B9090 = OriginRecord<0x18, 0x1410b9090>;
void Origin_DestroyRange_B3C30(Record_B9090*, Record_B9090*, void*);

// @decomp va=0x1410b4690 symbol=Origin_CopyRange_B4690 status=cleaned name=Origin::CopyRange_B4690 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Record_B9090* Origin_CopyRange_B4690(
    Record_B9090* first, Record_B9090* last, Record_B9090* dest, void* alloc)
{
    Record_B9090* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) Record_B9090(*first);
        }
    }
    catch (...)
    {
        Origin_DestroyRange_B3C30(start, dest, alloc);
        throw;
    }
    return dest;
}

using Record_B91E0 = OriginRecord<0x110, 0x1410b91e0>;
void Origin_DestroyRange_B3C70(Record_B91E0*, Record_B91E0*, void*);

// @decomp va=0x1410b46f0 symbol=Origin_CopyRange_B46F0 status=cleaned name=Origin::CopyRange_B46F0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Record_B91E0* Origin_CopyRange_B46F0(
    Record_B91E0* first, Record_B91E0* last, Record_B91E0* dest, void* alloc)
{
    Record_B91E0* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) Record_B91E0(*first);
        }
    }
    catch (...)
    {
        Origin_DestroyRange_B3C70(start, dest, alloc);
        throw;
    }
    return dest;
}

using Record_B8FC0 = OriginRecord<0x18, 0x1410b8fc0>;
void Origin_DestroyRange_B3F80(Record_B8FC0*, Record_B8FC0*, void*);

// @decomp va=0x1410b4830 symbol=Origin_CopyRange_B4830 status=cleaned name=Origin::CopyRange_B4830 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Record_B8FC0* Origin_CopyRange_B4830(
    Record_B8FC0* first, Record_B8FC0* last, Record_B8FC0* dest, void* alloc)
{
    Record_B8FC0* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) Record_B8FC0(*first);
        }
    }
    catch (...)
    {
        Origin_DestroyRange_B3F80(start, dest, alloc);
        throw;
    }
    return dest;
}

using Record_B92A0 = OriginRecord<0x90, 0x1410b92a0>;
void Origin_DestroyRange_B4000(Record_B92A0*, Record_B92A0*, void*);

// @decomp va=0x1410b49e0 symbol=Origin_CopyRange_B49E0 status=cleaned name=Origin::CopyRange_B49E0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Record_B92A0* Origin_CopyRange_B49E0(
    Record_B92A0* first, Record_B92A0* last, Record_B92A0* dest, void* alloc)
{
    Record_B92A0* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) Record_B92A0(*first);
        }
    }
    catch (...)
    {
        Origin_DestroyRange_B4000(start, dest, alloc);
        throw;
    }
    return dest;
}

using Record_B8EF0 = OriginRecord<0x18, 0x1410b8ef0>;
void Origin_DestroyRange_B4040(Record_B8EF0*, Record_B8EF0*, void*);

// @decomp va=0x1410b4a40 symbol=Origin_CopyRange_B4A40 status=cleaned name=Origin::CopyRange_B4A40 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Record_B8EF0* Origin_CopyRange_B4A40(
    Record_B8EF0* first, Record_B8EF0* last, Record_B8EF0* dest, void* alloc)
{
    Record_B8EF0* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            __assume(dest != nullptr);
            new (dest) Record_B8EF0(*first);
        }
    }
    catch (...)
    {
        Origin_DestroyRange_B4040(start, dest, alloc);
        throw;
    }
    return dest;
}
