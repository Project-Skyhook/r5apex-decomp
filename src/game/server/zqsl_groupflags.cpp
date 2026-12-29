#include <intrin.h>
#include <new>
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int*);
extern "C" void _Init_thread_footer(int*);
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"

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
struct Object { void** methods; };
template<int Offset, class Ret, class... Args>
static FORCEINLINE Ret Call(Object* obj, Args... args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Offset / 8])(obj, args...);
}
extern "C" Object* g_Allocator_14D40B538;
extern "C" Object* Allocator_140462930();
extern "C" Object* g_Groups_14D4ECF00[];
extern "C" void SetFlags_140F44EC0(Object*, int, int);
extern "C" void* g_ReaderMethods_141510568[];

struct Storage
{
    int* data;
    s64 capacity, grow;

    void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            Object* allocator = g_Allocator_14D40B538;
            int* items = data;
            if (!allocator)
            {
                allocator = Allocator_140462930();
                items = data;
                g_Allocator_14D40B538 = allocator;
            }
            Call<0x28, void>(allocator, items);
            data = nullptr;
        }
        capacity = 0;
    }
    ~Storage() { Purge(); }
};
struct Values : Storage
{
    int count;
    Values()
    {
        data = nullptr;
        capacity = 0;
        grow = 0;
        count = 0;
    }
    ~Values()
    {
        count = 0;
        Purge();
    }
};
struct Reader : Object
{
    Reader() { methods = g_ReaderMethods_141510568; }
};
struct Field
{
    Values* values;
    u64 offset, size;
};
static FORCEINLINE Reader& GetReader()
{
    static int guard;
    alignas(Reader) static byte storage[sizeof(Reader)];
    if (guard > _Init_thread_epoch)
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            new (storage) Reader;
            _Init_thread_footer(&guard);
        }
    }
    return *reinterpret_cast<Reader*>(storage);
}
}

// @decomp va=0x140c97610 symbol=ReadGroupFlags_140C97610 status=cleaned name=ReadGroupFlags subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadGroupFlags_140C97610(void*, Object* stream)
{
    int count = Call<0x70, int>(stream);
    int version = Call<0x70, int>(stream);
    for (int i = 0; i < count; ++i)
    {
        Call<0x28, void>(stream);
        if (version == 4 && i < 5)
        {
            Values first, second;
            Field field;
            Reader& a = GetReader();
            field.values = &first;
            _mm_storeu_si128(reinterpret_cast<__m128i*>(&field.offset), _mm_set1_epi32(0));
            Call<8, void>(&a, &field, stream);
            Reader& b = GetReader();
            field.values = &second;
            _mm_storeu_si128(reinterpret_cast<__m128i*>(&field.offset), _mm_setzero_si128());
            Call<8, void>(&b, &field, stream);
            auto address = reinterpret_cast<u64>(g_Groups_14D4ECF00);
            auto groups = reinterpret_cast<Object**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(address)));
            if (Object* group = groups[i])
            {
                for (int j = 0; j < first.count; ++j)
                    SetFlags_140F44EC0(group, first.data[j], 0x200);
                for (int j = 0; j < second.count; ++j)
                    SetFlags_140F44EC0(group, second.data[j], 0x100);
            }
        }
        Call<0x40, void>(stream);
    }
}
