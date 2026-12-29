// Source Engine: KeyValues::GetWString lookup with numeric/narrow string widening fallback.

#include "tier0/platform.h"
#include <string.h>
#include <wchar.h>

namespace KeyValueWideRead
{
struct Key
{
    u64 symbol;
    char* string;
    wchar_t* wideString;
    union { int integer; float number; u64 value; };
    byte reserved[8];
    signed char type;
    Key* peer;
    Key* child;
    Key* chain;
};

struct System
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void FreeKey(Key*) = 0;
};
extern "C" byte g_KeyValues_141F105C0[];

struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}
static FORCEINLINE void Release(void* p)
{
    Memory()->Free(p);
}
extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" void* Copy_14119E100(void*, const void*, size_t);
}
using namespace KeyValueWideRead;

struct KeyStorage {};
FORCEINLINE void* operator new[](size_t bytes, KeyStorage)
{
    return Memory()->Alloc(bytes);
}


extern "C" int FormatWide_14046D020(wchar_t*, int, const wchar_t*, ...);
extern "C" long long Convert_1405A0560(const char*, wchar_t*, size_t);
extern "C" void SetWString_1404750F0(Key*, const char*, const wchar_t*);

// @decomp va=0x140474c80 symbol=GetWString_140474C80 status=cleaned name=GetWString_140474C80 subsys=engine_core
extern "C" DECOMP_NOINLINE const wchar_t* GetWString_140474C80(Key* key, const char* name, const wchar_t* fallback)
{
    Key* field = FindKey_1404744E0(key, name, false);
    if (field)
    {
        wchar_t buffer[64];
        switch (field->type)
        {
        case 3:
            FormatWide_14046D020(buffer, 64, L"%f", field->number);
            SetWString_1404750F0(key, name, buffer);
            break;
        case 2:
        case 4:
            FormatWide_14046D020(buffer, 64, L"%d", field->integer);
            SetWString_1404750F0(key, name, buffer);
            break;
        case 7:
            FormatWide_14046D020(buffer, 64, L"%lld", *reinterpret_cast<const long long*>(field->string));
            SetWString_1404750F0(key, name, buffer);
            break;
        case 1:
        {
            size_t n = strlen(field->string) + 1;
            wchar_t* text = new (KeyStorage{}) wchar_t[n];
            if (field->string && Convert_1405A0560(field->string, text, n * sizeof(wchar_t)) < 0)
            {
                Release(text);
                return fallback;
            }
            SetWString_1404750F0(key, name, text);
            Release(text);
            break;
        }
        case 5:
            break;
        default:
            return fallback;
        }
        return field->wideString;
    }
    return fallback;
}
